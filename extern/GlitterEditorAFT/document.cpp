#include "document.hpp"
#include <windows.h>
#include <bcrypt.h>
#include <zlib.h>
#include <algorithm>
#include <fstream>
#include <cmath>
#include <limits>

namespace ft {
namespace {
constexpr size_t Limit=512ull*1024*1024;
uint32_t be(const Bytes& b,size_t p) { uint32_t n=get<uint32_t>(b,p); return _byteswap_ulong(n); }
void append(Bytes& b,const void* p,size_t n) { if(!n) return; auto q=static_cast<const uint8_t*>(p); b.insert(b.end(),q,q+n); }
template<class T> void push(Bytes& b,T v) { append(b,&v,sizeof(v)); }
void pushbe(Bytes& b,uint32_t v) { push(b,_byteswap_ulong(v)); }
size_t align(size_t n,size_t a) { if(!a || a>0x100000) throw std::runtime_error("Invalid alignment"); return (n+a-1)/a*a; }
Bytes slice(const Bytes& b,size_t p,size_t n) {
    if(p>b.size() || n>b.size()-p) throw std::runtime_error("Truncated archive");
    return Bytes(b.begin()+p,b.begin()+p+n);
}
std::string cstring(const Bytes& b,size_t& p,size_t end) {
    size_t a=p; while(p<end && b[p]) ++p;
    if(p==end || p-a>4096) throw std::runtime_error("Invalid archive name");
    std::string s(reinterpret_cast<const char*>(b.data()+a),p-a); ++p; return s;
}
Bytes inflate_data(const Bytes& data,size_t expected) {
    if(expected>Limit) throw std::runtime_error("Decompressed entry too large");
    for(int mode: {31,15,-15}) {
        z_stream z{}; if(inflateInit2(&z,mode)!=Z_OK) continue;
        Bytes out(expected ? expected:1); z.next_in=const_cast<Bytef*>(data.data()); z.avail_in=static_cast<uInt>(data.size());
        z.next_out=out.data(); z.avail_out=static_cast<uInt>(out.size());
        int result=inflate(&z,Z_FINISH); size_t used=z.total_out; inflateEnd(&z);
        if(result==Z_STREAM_END && used==expected) { out.resize(used); return out; }
    }
    throw std::runtime_error("Invalid compressed FARC entry");
}
Bytes aes(const Bytes& input,bool cbc) {
    static const uint8_t ftkey[16]={0x13,0x72,0xD5,0x7B,0x6E,0x9E,0x31,0xEB,0xA2,0x39,0xB8,0x3C,0x15,0x57,0xC6,0xBB};
    static const uint8_t legacy[]="project_diva.bin";
    if(input.size()%16 || input.size()<(cbc?32:16)) throw std::runtime_error("Invalid AES block");
    BCRYPT_ALG_HANDLE alg=nullptr; BCRYPT_KEY_HANDLE key=nullptr;
    auto check=[](NTSTATUS s) { if(s<0) throw std::runtime_error("AES decoding failed"); };
    Bytes out(input.size()); ULONG n=0; uint8_t iv[16]{};
    try {
        check(BCryptOpenAlgorithmProvider(&alg,BCRYPT_AES_ALGORITHM,nullptr,0));
        const wchar_t* chain=cbc?BCRYPT_CHAIN_MODE_CBC:BCRYPT_CHAIN_MODE_ECB;
        check(BCryptSetProperty(alg,BCRYPT_CHAINING_MODE,reinterpret_cast<PUCHAR>(const_cast<wchar_t*>(chain)),static_cast<ULONG>((wcslen(chain)+1)*2),0));
        check(BCryptGenerateSymmetricKey(alg,&key,nullptr,0,const_cast<PUCHAR>(cbc?ftkey:legacy),16,0));
        if(cbc) std::memcpy(iv,input.data(),16);
        check(BCryptDecrypt(key,const_cast<PUCHAR>(input.data())+(cbc?16:0),static_cast<ULONG>(input.size()-(cbc?16:0)),nullptr,cbc?iv:nullptr,cbc?16:0,out.data(),static_cast<ULONG>(out.size()),&n,cbc?BCRYPT_BLOCK_PADDING:0));
    } catch(...) { if(key) BCryptDestroyKey(key); if(alg) BCryptCloseAlgorithmProvider(alg,0); throw; }
    BCryptDestroyKey(key); BCryptCloseAlgorithmProvider(alg,0); out.resize(n); return out;
}
Node parse_node(const Bytes& b,size_t& p,size_t end,unsigned depth) {
    if(depth>32 || p>end || end-p<32) throw std::runtime_error("Invalid F2 nesting");
    size_t start=p; Node n; n.sig.assign(reinterpret_cast<const char*>(b.data()+p),4);
    size_t total=get<uint32_t>(b,p+4), head=get<uint32_t>(b,p+8), own=get<uint32_t>(b,p+20);
    n.attrib=get<uint32_t>(b,p+12); n.version=get<uint32_t>(b,p+24);
    if((n.attrib>>28)>=2) { total*=16; head*=16; own*=16; }
    if(head<32 || head>end-start || total>end-start-head || own>total) throw std::runtime_error("Invalid F2 section bounds");
    if(n.attrib&0x08000000) throw std::runtime_error("Big endian F2 is not an AFT FT document");
    n.data=slice(b,start+head,own); p=start+head+own; const size_t finish=start+head+total;
    while(p<finish) { Node child=parse_node(b,p,finish,depth+1); if(child.sig=="EOFC") break; n.children.push_back(std::move(child)); }
    p=finish; return n;
}
Bytes encode_node(const Node& n,unsigned depth) {
    Bytes own=n.data; own.resize(align(own.size(),16)); Bytes children;
    for(auto& c:n.children) { Bytes raw=encode_node(c,depth+1); append(children,raw.data(),raw.size()); }
    if(!n.children.empty()) { Node eof; eof.sig="EOFC"; auto raw=encode_node(eof,depth+1); append(children,raw.data(),raw.size()); }
    Bytes b(32); std::memcpy(b.data(),n.sig.data(),4);
    put<uint32_t>(b,4,static_cast<uint32_t>(own.size()+children.size())); put<uint32_t>(b,8,32);
    put<uint32_t>(b,12,(n.attrib&0x0FFFFFFF)|0x10000000); b[16]=static_cast<uint8_t>(depth);
    put<uint32_t>(b,20,static_cast<uint32_t>(own.size())); put<uint32_t>(b,24,n.version);
    append(b,own.data(),own.size()); append(b,children.data(),children.size()); return b;
}
void validate(const Node& n,uint32_t group_version=7) {
    if(n.sig=="DVEF") { group_version=n.version; if(group_version>9) throw std::runtime_error("Not an FT DVEF group"); }
    size_t min=0;
    if(n.sig=="EFCT") { if(n.version>=8) throw std::runtime_error("GlitterX document: FT only"); min=n.version==7?64:60; }
    if(n.sig=="EMIT") { if(n.version>=3) throw std::runtime_error("GlitterX emitter: FT only"); min=96; }
    if(n.sig=="PTCL") { if(n.version>=4) throw std::runtime_error("GlitterX particle: FT only"); min=204+(n.version==3?8:0)+44; }
    if(n.sig=="CURV") min=22;
    if(n.data.size()<min) throw std::runtime_error("Truncated FT object");
    if(n.sig=="CURV") { auto parsed=keys(n); (void)parsed; }
    if(n.sig=="PTCL") { size_t at=texture_offset(n); size_t section=group_version>=7?48:44; if(n.data.size()<at+section+((get<uint32_t>(n.data,92)&0x100)?16:0)) throw std::runtime_error("Truncated FT texture fields"); }
    if(n.sig=="EFCT") { size_t at=n.version==7?60:56; int type=get<int32_t>(n.data,at); size_t required=at+4+(type==2?12:type==3?140:0); if(n.data.size()<required) throw std::runtime_error("Truncated FT attachment"); }
    for(auto& c:n.children) validate(c,group_version);
}
}
Node* Node::child(const char* s) { for(auto& c:children) if(c.sig==s) return &c; return nullptr; }
const Node* Node::child(const char* s) const { for(auto& c:children) if(c.sig==s) return &c; return nullptr; }
Bytes read(const std::filesystem::path& p) {
    std::ifstream f(p,std::ios::binary|std::ios::ate); if(!f) throw std::runtime_error("Cannot open file");
    auto sz=f.tellg(); if(sz<0 || static_cast<uint64_t>(sz)>Limit) throw std::runtime_error("File size out of range");
    Bytes b(static_cast<size_t>(sz)); f.seekg(0); if(!b.empty() && !f.read(reinterpret_cast<char*>(b.data()),sz)) throw std::runtime_error("Cannot read file"); return b;
}
void atomic_write(const std::filesystem::path& p,const Bytes& b) {
    auto tmp=p; tmp+=L".glitter-edit.tmp";
    { std::ofstream f(tmp,std::ios::binary|std::ios::trunc); if(!f || (!b.empty() && !f.write(reinterpret_cast<const char*>(b.data()),b.size()))) throw std::runtime_error("Cannot write file"); }
    if(!MoveFileExW(tmp.c_str(),p.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) { DeleteFileW(tmp.c_str()); throw std::runtime_error("Cannot replace file (in use?)"); }
}
std::vector<Entry> unpack_archive(const Bytes& b) {
    if(b.size()<12) throw std::runtime_error("Not a FARC archive");
    std::string sig(reinterpret_cast<const char*>(b.data()),4); size_t hl=be(b,4), end=8+hl,p=12; uint32_t flags=0,entrysize=0,alignment=1; Bytes header;
    bool extended=sig=="FARC",ftenc=false;
    if(end>b.size() || hl<4) throw std::runtime_error("Invalid FARC header");
    if(extended) {
        if(hl<8) throw std::runtime_error("Invalid extended FARC"); flags=be(b,8); header=slice(b,16,hl-8);
        if((flags&4) && header.size()>=32 && !(header.size()%16)) { try { header=aes(header,true); ftenc=true; } catch(...) {} }
        if(header.size()<12) throw std::runtime_error("Invalid extended header");
        if(header.size()>=16 && be(header,0)>=16 && be(header,0)<=header.size() && be(header,8)<10000 && be(header,12)>=16 && be(header,12)<=4096) { p=be(header,0); alignment=be(header,4); entrysize=be(header,12); ftenc=true; }
        else { alignment=be(header,0); entrysize=12+be(header,4); p=12+be(header,8); }
        end=header.size();
    } else if(sig!="FArc" && sig!="FArC") throw std::runtime_error("Unknown FARC signature");
    std::vector<Entry> entries;
    while(p<end) {
        const Bytes& h=extended?header:b;
        if(!h[p]) break;
        Entry e; e.name=cstring(h,p,end); size_t off=be(h,p),comp=be(h,p+4),unc=0; uint32_t ef=flags;
        if(sig=="FArc") p+=8;
        else { unc=be(h,p+8); if(extended && ftenc) ef=be(h,p+12); p+=extended?entrysize:12; }
        if(p>end) throw std::runtime_error("Invalid entry header");
        size_t rawlen=comp?comp:unc;
        if(extended && (ef&4)) rawlen=ftenc?align(align(rawlen,16),std::max(1u,alignment)):align(rawlen,16);
        auto raw=slice(b,off,rawlen);
        if(extended && (ef&4)) raw=aes(raw,ftenc);
        bool compressed=sig=="FArC"?unc!=0:(extended && (ef&2));
        if(compressed) { if(comp && comp<raw.size()) raw.resize(comp); e.data=inflate_data(raw,unc); }
        else { if(unc && unc<=raw.size()) raw.resize(unc); e.data=std::move(raw); }
        entries.push_back(std::move(e)); if(entries.size()>10000) throw std::runtime_error("Too many entries");
    }
    return entries;
}
Bytes pack_archive(const std::vector<Entry>& entries) {
    size_t hs=4; for(auto& e:entries) hs+=e.name.size()+9;
    size_t offset=hs+8; Bytes b; append(b,"FArc",4); pushbe(b,static_cast<uint32_t>(hs)); pushbe(b,1);
    for(auto& e:entries) { append(b,e.name.c_str(),e.name.size()+1); pushbe(b,static_cast<uint32_t>(offset)); pushbe(b,static_cast<uint32_t>(e.data.size())); offset+=e.data.size(); if(offset>Limit) throw std::runtime_error("Archive too large"); }
    for(auto& e:entries) append(b,e.data.data(),e.data.size()); return b;
}
std::vector<Node> unpack_nodes(const Bytes& b) {
    size_t p=0; std::vector<Node> result;
    while(p<b.size()) { auto n=parse_node(b,p,b.size(),0); if(n.sig=="EOFC") break; result.push_back(std::move(n)); }
    return result;
}
Bytes pack_nodes(const std::vector<Node>& roots) { Bytes b; for(auto& n:roots) { auto raw=encode_node(n,0); append(b,raw.data(),raw.size()); } Node eof; eof.sig="EOFC"; auto raw=encode_node(eof,0); append(b,raw.data(),raw.size()); return b; }
Node& Document::group() { for(auto& n:roots) if(n.sig=="DVEF") return n; throw std::runtime_error("No DVEF group"); }
void Document::open(const std::filesystem::path& p) {
    Document next; next.path=p; next.entries=unpack_archive(read(p)); bool found=false;
    for(size_t i=0;i<next.entries.size();++i) if(std::filesystem::path(next.entries[i].name).extension()==".dve") {
        if(found) throw std::runtime_error("Multiple DVE entries are not supported"); next.dve=i; next.roots=unpack_nodes(next.entries[i].data); found=true;
    }
    if(!found) throw std::runtime_error("Archive has no FT .dve");
    for(auto& r:next.roots) validate(r); next.group();
    for(auto& e:next.entries) if(std::filesystem::path(e.name).extension()==".lst") {
        for(auto& r:unpack_nodes(e.data)) if(auto n=r.child("GEFF")) {
            auto count=get<uint32_t>(n->data,0); if(count>10000 || 4ull+128ull*count>n->data.size()) throw std::runtime_error("Invalid effect names");
            for(uint32_t i=0;i<count;++i) { size_t q=4+128*i,end=q+128; while(q<end && n->data[q]) ++q; next.names.emplace_back(reinterpret_cast<const char*>(n->data.data()+4+128*i),q-(4+128*i)); }
        }
    }
    std::vector<uint64_t> hashes;
    if(auto n=next.group().child("DVRS")) { uint32_t count=get<uint32_t>(n->data,0); if(count>10000 || 8ull+count*8ull>n->data.size()) throw std::runtime_error("Invalid DVRS"); for(uint32_t i=0;i<count;++i) hashes.push_back(get<uint64_t>(n->data,8+i*8)); }
    for(auto& e:next.entries) if(std::filesystem::path(e.name).extension()==".drs") {
        for(auto& r:unpack_nodes(e.data)) { const Node* tx=r.sig=="TXPC"?&r:r.child("TXPC"); if(!tx) continue;
            auto& b=tx->data; uint32_t count=get<uint32_t>(b,4); if(count>10000) throw std::runtime_error("Invalid texture count");
            for(uint32_t i=0;i<count;++i) { size_t at=get<uint32_t>(b,12+i*4); uint32_t levels=get<uint32_t>(b,at+4); if(levels>1024) throw std::runtime_error("Invalid mip count"); Texture t; if(i<hashes.size()) t.hash=hashes[i];
                for(uint32_t j=0;j<levels;++j) { size_t level=at+get<uint32_t>(b,at+12+j*4); auto size=get<uint32_t>(b,level+20); slice(b,level+24,size); t.stored+=size; if(!j) { t.width=get<uint32_t>(b,level+4); t.height=get<uint32_t>(b,level+8); t.format=get<uint32_t>(b,level+12); } }
                next.textures.push_back(t);
            }
        }
    }
    *this=std::move(next);
}
Bytes Document::archive() const {
    auto copy=entries;
    if(dirty) {
        copy.at(dve).data=pack_nodes(roots);
        std::vector<std::string> actual_names=names; size_t count=0;
        for(auto& r:roots) if(r.sig=="DVEF") for(auto& n:r.children) if(n.sig=="EFCT") ++count;
        actual_names.resize(count);
        Node geff{"GEFF",1}; geff.data.resize((4+count*128+15)&~size_t(15)); put<uint32_t>(geff.data,0,static_cast<uint32_t>(count));
        for(size_t i=0;i<count;++i) std::memcpy(geff.data.data()+4+i*128,actual_names[i].data(),std::min(size_t(127),actual_names[i].size()));
        bool found=false;
        for(auto& e:copy) if(std::filesystem::path(e.name).extension()==".lst") { auto ls=unpack_nodes(e.data); bool replaced=false;
            for(auto& r:ls) if(auto n=r.child("GEFF")) { *n=geff; replaced=true; }
            if(!replaced) { Node list{"LIST",1}; list.children.push_back(geff); ls.push_back(std::move(list)); }
            e.data=pack_nodes(ls); found=true;
        }
        if(!found) { Node list{"LIST",1}; list.children.push_back(std::move(geff)); auto p=std::filesystem::path(copy.at(dve).name); p.replace_extension(".lst"); copy.push_back({p.string(),pack_nodes({list})}); }
    }
    return pack_archive(copy);
}
void Document::save(const std::filesystem::path& p) {
    auto saved=unpack_archive(archive());
    // Native FileReader requests entries by the outer FARC's stem. A Save As
    // must rename the three native member files as well as the outer archive.
    auto stem=p.stem().u8string(); std::string name(stem.begin(),stem.end());
    for(auto& e:saved) { auto ext=std::filesystem::path(e.name).extension().string(); if(ext==".dve" || ext==".drs" || ext==".lst") e.name=name+ext; }
    auto raw=pack_archive(saved); atomic_write(p,raw); path=p; entries=std::move(saved); dirty=false;
}
std::vector<Key> keys(const Node& c) {
    std::vector<Key> result; auto n=c.child("KEYS"); if(!n) return result;
    uint16_t count=get<uint16_t>(c.data,16); bool random=(get<uint32_t>(c.data,8)&2)!=0; size_t p=0;
    for(uint16_t i=0;i<count;++i) { Key k; k.type=get<int16_t>(n->data,p); k.frame=get<int16_t>(n->data,p+2); if(k.type<0 || k.type>2) throw std::runtime_error("Invalid key type");
        // ReDIVA FileReader::UnpackCurve FT branch uses compact keys for
        // every KEYS version. Version zero only changes value units.
        if(k.type==2) { k.left=get<float>(n->data,p+4); k.right=get<float>(n->data,p+8); }
        size_t v=p+(k.type==2?12:4); if(random) { k.random=get<float>(n->data,v); v+=4; }
        k.value=get<float>(n->data,v); p+=k.type==2?(random?20:16):(random?12:8);
        if(n->version==0) { int type=get<int32_t>(c.data,0); float scale=type>=3 && type<=5?0.017453292519943295f:type>=10 && type<=13?1.f/255:1;
            k.value*=scale; k.left*=scale; k.right*=scale; k.random*=scale; }
        if(!std::isfinite(k.value) || !std::isfinite(k.left) || !std::isfinite(k.right)) throw std::runtime_error("Non-finite curve key"); result.push_back(k);
    }
    return result;
}
void set_keys(Node& c,std::vector<Key> ks) {
    std::stable_sort(ks.begin(),ks.end(),[](auto& a,auto& b){return a.frame<b.frame;});
    if(ks.size()>32767) throw std::runtime_error("Too many keys");
    Node* n=c.child("KEYS"); if(!n) { c.children.push_back(Node{"KEYS"}); n=&c.children.back(); }
    bool random=(get<uint32_t>(c.data,8)&2)!=0; n->version=2; n->data.clear(); n->children.clear();
    put<uint32_t>(c.data,8,get<uint32_t>(c.data,8)&~uint32_t(64|128));
    for(auto& k:ks) { push(n->data,k.type); push(n->data,k.frame); if(k.type==2) { push(n->data,k.left); push(n->data,k.right); } if(random) push(n->data,k.random); push(n->data,k.value); }
    put<uint16_t>(c.data,16,static_cast<uint16_t>(ks.size())); if(!ks.empty()) { put<int16_t>(c.data,18,ks.front().frame); put<int16_t>(c.data,20,ks.back().frame); }
    // Endian descriptors describe the old packed key layout; native LE FT
    // accepts KEYS without them, as it does ReDIVA's little endian exports.
    c.children.erase(std::remove_if(c.children.begin(),c.children.end(),[](auto& a){return a.sig=="ENRS" || a.sig=="POF0" || a.sig=="POF1";}),c.children.end());
}
float evaluate(const std::vector<Key>& ks,float f) {
    if(ks.empty()) return 0; if(f<=ks.front().frame) return ks.front().value;
    for(size_t i=1;i<ks.size();++i) if(f<=ks[i].frame) { auto& a=ks[i-1]; auto& b=ks[i]; float dt=float(b.frame-a.frame); if(dt<=0) return b.value; float t=(f-a.frame)/dt;
        if(a.type==0) return a.value; if(a.type!=2) return a.value+(b.value-a.value)*t;
        return (2*t*t*t-3*t*t+1)*a.value+(t*t*t-2*t*t+t)*dt*a.right+(-2*t*t*t+3*t*t)*b.value+(t*t*t-t*t)*dt*b.left;
    } return ks.back().value;
}
size_t texture_offset(const Node& p) { int t=get<int32_t>(p.data,4); return 204+(p.version==3?8:0)+((t==2 || t==3)?4:0); }
}
