#include "texture_io.hpp"
#include <windows.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <algorithm>
namespace ft {
using Microsoft::WRL::ComPtr;
namespace {
void append(Bytes& b,const Bytes& v) { b.insert(b.end(),v.begin(),v.end()); }
void word(Bytes& b,uint32_t v) { size_t n=b.size(); b.resize(n+4); put(b,n,v); }
Bytes build(uint32_t w,uint32_t h,uint32_t format,const std::vector<Bytes>& levels) {
    Bytes tex(12+levels.size()*4); put<uint32_t>(tex,0,0x04505854); put<uint32_t>(tex,4,static_cast<uint32_t>(levels.size())); put<uint32_t>(tex,8,0x01010000|0x100|static_cast<uint32_t>(levels.size()));
    for(size_t i=0;i<levels.size();++i) { put<uint32_t>(tex,12+i*4,static_cast<uint32_t>(tex.size())); word(tex,0x02505854); word(tex,w); word(tex,h); word(tex,format); word(tex,static_cast<uint32_t>(i)); word(tex,static_cast<uint32_t>(levels[i].size())); append(tex,levels[i]); tex.resize((tex.size()+3)&~size_t(3)); w=std::max(1u,w/2); h=std::max(1u,h/2); } return tex;
}
void check(HRESULT h) { if(FAILED(h)) throw std::runtime_error("Image decoder could not read this file"); }
ImportedTexture dds(const Bytes& b) {
    if(b.size()<128 || get<uint32_t>(b,0)!=0x20534444 || get<uint32_t>(b,4)!=124) throw std::runtime_error("Invalid DDS header");
    ImportedTexture t; t.height=get<uint32_t>(b,12); t.width=get<uint32_t>(b,16); uint32_t count=std::max(1u,get<uint32_t>(b,28)),cc=get<uint32_t>(b,84); size_t at=128;
    if(get<uint32_t>(b,112)&0xFE200) throw std::runtime_error("Import a 2D DDS, not a cubemap or volume");
    switch(cc) { case 0x31545844:t.format=6;break; case 0x33545844:t.format=8;break; case 0x35545844:t.format=9;break; case 0x31495441:case 0x55344342:t.format=10;break; case 0x32495441:case 0x55354342:t.format=11;break;
    case 0x30315844: { if(b.size()<148 || get<uint32_t>(b,132)!=3 || get<uint32_t>(b,140)!=1 || (get<uint32_t>(b,136)&4)) throw std::runtime_error("Only single 2D DDS textures are supported"); auto f=get<uint32_t>(b,128); if(f==71 || f==72) t.format=6; else if(f==74 || f==75) t.format=8; else if(f==77 || f==78) t.format=9; else if(f==80) t.format=10; else if(f==83) t.format=11; else if(f==28 || f==29) t.format=2; else throw std::runtime_error("DDS format is not supported by FT (use BC1/BC3/BC4/BC5/RGBA8)"); at=148; break; }
    case 0: if(get<uint32_t>(b,88)!=32) throw std::runtime_error("Use RGBA8 or BC DDS"); t.format=2; break;
    default: throw std::runtime_error("Unsupported DDS compression"); }
    if(!t.width || !t.height || t.width>8192 || t.height>8192 || count>14) throw std::runtime_error("Image dimensions / mip count out of range");
    std::vector<Bytes> levels; uint32_t w=t.width,h=t.height;
    for(uint32_t i=0;i<count;++i) { size_t bytes=t.format==2?size_t(w)*h*4:size_t((w+3)/4)*((h+3)/4)*((t.format==6 || t.format==10)?8:16); if(at>b.size() || bytes>b.size()-at) throw std::runtime_error("Truncated DDS mip data"); levels.emplace_back(b.begin()+at,b.begin()+at+bytes);
        if(t.format==2 && cc==0) { uint32_t masks[4]={get<uint32_t>(b,92),get<uint32_t>(b,96),get<uint32_t>(b,100),get<uint32_t>(b,104)}; auto& rgba=levels.back(); for(size_t p=0;p<bytes;p+=4) { uint32_t pixel=get<uint32_t>(rgba,p); for(int k=0;k<4;++k) { if(!masks[k]) { rgba[p+k]=k==3?255:0; continue; } int shift=0; while(!(masks[k]&(1u<<shift))) ++shift; auto max=masks[k]>>shift; rgba[p+k]=static_cast<uint8_t>(((pixel&masks[k])>>shift)*255ull/max); } } }
        at+=bytes; w=std::max(1u,w/2); h=std::max(1u,h/2);
    } t.txp=build(t.width,t.height,t.format,levels); return t;
}
}
ImportedTexture import_image(const std::filesystem::path& p) {
    auto b=read(p); if(b.size()>=4 && get<uint32_t>(b,0)==0x20534444) return dds(b);
    HRESULT init=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED); bool undo=SUCCEEDED(init);
    struct Apartment { bool owned; ~Apartment(){if(owned)CoUninitialize();} } apartment{undo};
    try {
        ComPtr<IWICImagingFactory> factory; check(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory)));
        ComPtr<IWICBitmapDecoder> decoder; check(factory->CreateDecoderFromFilename(p.c_str(),nullptr,GENERIC_READ,WICDecodeMetadataCacheOnLoad,&decoder));
        ComPtr<IWICBitmapFrameDecode> frame; check(decoder->GetFrame(0,&frame)); ImportedTexture t; check(frame->GetSize(&t.width,&t.height));
        if(!t.width || !t.height || t.width>8192 || t.height>8192) throw std::runtime_error("Image must be between 1 and 8192 pixels per side");
        ComPtr<IWICFormatConverter> convert; check(factory->CreateFormatConverter(&convert)); check(convert->Initialize(frame.Get(),GUID_WICPixelFormat32bppRGBA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom));
        std::vector<Bytes> levels(1); levels[0].resize(size_t(t.width)*t.height*4); check(convert->CopyPixels(nullptr,t.width*4,static_cast<UINT>(levels[0].size()),levels[0].data()));
        uint32_t w=t.width,h=t.height; while(w>1 || h>1) { uint32_t nw=std::max(1u,w/2),nh=std::max(1u,h/2); Bytes next(size_t(nw)*nh*4); auto& prev=levels.back();
            for(uint32_t y=0;y<nh;++y) for(uint32_t x=0;x<nw;++x) for(unsigned c=0;c<4;++c) { unsigned value=0; for(unsigned dy=0;dy<2;++dy) for(unsigned dx=0;dx<2;++dx) value+=prev[(size_t(std::min(h-1,y*2+dy))*w+std::min(w-1,x*2+dx))*4+c]; next[(size_t(y)*nw+x)*4+c]=static_cast<uint8_t>((value+2)/4); }
            levels.push_back(std::move(next)); w=nw;h=nh;
        } t.txp=build(t.width,t.height,2,levels); return t;
    } catch(...) { throw; }
}
void import_texture(Document& doc,const ImportedTexture& image,int replace,uint64_t new_hash) {
    if(replace<-1 || (replace>=0 && size_t(replace)>=doc.textures.size())) throw std::runtime_error("Invalid texture selection");
    auto entries=doc.entries; auto roots=doc.roots; size_t drs=entries.size(); std::vector<Node> rs; Node* tx=nullptr;
    for(size_t i=0;i<entries.size();++i) if(std::filesystem::path(entries[i].name).extension()==".drs") { drs=i; rs=unpack_nodes(entries[i].data); for(auto& r:rs) { tx=r.sig=="TXPC"?&r:r.child("TXPC"); if(tx) break; } break; }
    if(!tx) throw std::runtime_error("Source FARC has no editable TXPC resource set");
    auto& data=tx->data; uint32_t count=get<uint32_t>(data,4); std::vector<Bytes> textures;
    for(uint32_t i=0;i<count;++i) { size_t at=get<uint32_t>(data,12+i*4),end=i+1<count?get<uint32_t>(data,16+i*4):data.size(); if(at>end || end>data.size()) throw std::runtime_error("Invalid TXP texture bounds"); textures.emplace_back(data.begin()+at,data.begin()+end); }
    if(replace>=0) textures.at(replace)=image.txp; else textures.push_back(image.txp);
    Bytes packed(12+textures.size()*4); put<uint32_t>(packed,0,0x03505854); put<uint32_t>(packed,4,static_cast<uint32_t>(textures.size())); put<uint32_t>(packed,8,(get<uint32_t>(data,8)&0xFFFFFF00)|(static_cast<uint32_t>(textures.size())&255));
    for(size_t i=0;i<textures.size();++i) { packed.resize((packed.size()+3)&~size_t(3)); put<uint32_t>(packed,12+i*4,static_cast<uint32_t>(packed.size())); append(packed,textures[i]); } packed.resize((packed.size()+15)&~size_t(15)); tx->data=std::move(packed); tx->children.clear();
    std::vector<uint64_t> hashes; for(auto& t:doc.textures) hashes.push_back(t.hash);
    if(replace<0) hashes.push_back(new_hash);
    Node* dvrs=nullptr; for(auto& r:roots) if(r.sig=="DVEF") dvrs=r.child("DVRS"); if(!dvrs) throw std::runtime_error("Source FARC has no DVRS hashes");
    dvrs->data.assign((8+hashes.size()*8+15)&~size_t(15),0); put<uint32_t>(dvrs->data,0,static_cast<uint32_t>(hashes.size())); for(size_t i=0;i<hashes.size();++i) put(dvrs->data,8+i*8,hashes[i]); dvrs->children.clear();
    entries.at(drs).data=pack_nodes(rs); doc.entries=std::move(entries); doc.roots=std::move(roots); doc.dirty=true;
    Texture t; t.hash=replace>=0?doc.textures.at(replace).hash:new_hash; t.width=image.width;t.height=image.height;t.format=image.format; uint32_t mip_count=get<uint32_t>(image.txp,4); for(uint32_t i=0;i<mip_count;++i) t.stored+=get<uint32_t>(image.txp,get<uint32_t>(image.txp,12+i*4)+20);
    if(replace>=0) doc.textures.at(replace)=t; else doc.textures.push_back(t);
}
}
