#include "TextureLoader.hpp"
#include <windows.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <fstream>
#include <algorithm>
#include <stdexcept>
#include <cstring>

namespace mmtex {
namespace {
using Microsoft::WRL::ComPtr;
using U = unsigned;
static_assert(sizeof(U)==4);
struct Size {
    U w,h;
    void validate() const {
        if (!w || !h || w>8192 || h>8192) throw std::runtime_error("Invalid texture dimensions");
    }
    Size half() const { return {std::max(w/2,1u),std::max(h/2,1u)}; }
    U levels() const {
        U count=0;
        for (U n=std::max(w,h); n; n/=2) ++count;
        return count;
    }
};

// Windows x64 uses little endian. TXP4 level offsets are relative to byte 16.
struct Writer {
    Buffer data;
    Size size;
    U index=0;
    void store(size_t pos,U value) { std::memcpy(data.data()+pos,&value,4); }
    Writer(Size s,U count):data(28+4*count),size(s) {
        U pos=0;
        for (U v:{0x03505854u,1u,0x01010101u,16u,0x04505854u,count,0x01010100u|count}) {
            store(pos,v);
            pos+=4;
        }
    }
    void emit(U format,const Buffer& pixels) {
        size_t start=data.size();
        store(28+4*index,static_cast<U>(start-16));
        data.resize(start+24+((pixels.size()+3)&~size_t(3)));
        U len=static_cast<U>(pixels.size());
        for (U field:{0x02505854u,size.w,size.h,format,index,len}) {
            store(start,field);
            start+=4;
        }
        std::memcpy(data.data()+start,pixels.data(),len);
        ++index;
        size=size.half();
    }
};

void readExact(std::istream& in,void* buf,size_t n) {
    if (!in.read(static_cast<char*>(buf),n)) throw std::runtime_error("Incomplete DDS data");
}
U dxgi(U code) {
    switch(code) {
    case 28: case 29: return 2;
    case 71: case 72: return 6;
    case 74: case 75: return 8;
    case 77: case 78: return 9;
    case 80: return 10;
    case 83: return 11;
    default: throw std::runtime_error("Unsupported DDS DXGI format");
    }
}
void unpack(Buffer& pixels,const U* masks) {
    for (U c=0;c<4;++c) {
        U mask=masks[c], shift=0;
        if (mask) while (!(mask&1)) { mask>>=1; ++shift; }
        if (mask & (mask+1)) throw std::runtime_error("Noncontiguous DDS mask");
        // Conversion uses an unmodified input copy below.
    }
    for (size_t i=0;i<pixels.size();i+=4) {
        U pixel;
        std::memcpy(&pixel,&pixels[i],4);
        for(U c=0;c<4;++c) {
            U m=masks[c];
            pixels[i+c]=m ? static_cast<BYTE>(255ull*(pixel&m)/m) : (c==3?255:0);
        }
    }
}
Buffer dds(std::istream& in) {
    U header[31];
    readExact(in,header,sizeof header);
    if(header[0]!=124 || header[18]!=32 || (header[27]&0x20fe00) || header[5]>1)
        throw std::runtime_error("Expected single 2D DDS");
    Size s{header[3],header[2]};
    s.validate();
    U count=std::max(1u,header[6]);
    if(count>s.levels()) throw std::runtime_error("Invalid DDS mip count");
    U format=0;
    switch(header[20]) {
    case 0:
        if(header[21]!=32) throw std::runtime_error("Expected 32-bit DDS");
        format=2;
        break;
    case 0x30315844: {
        U extra[5];
        readExact(in,extra,sizeof extra);
        if(extra[1]!=3 || extra[3]!=1 || (extra[2]&4)) throw std::runtime_error("Unsupported DDS array or cube");
        format=dxgi(extra[0]);
        break;
    }
    case 0x31545844: format=6; break; // DXT1
    case 0x33545844: format=8; break; // DXT3
    case 0x35545844: format=9; break; // DXT5
    case 0x31495441: case 0x55344342: format=10; break;
    case 0x32495441: case 0x55354342: format=11; break;
    default: throw std::runtime_error("Unknown DDS FourCC");
    }
    Writer out(s,count);
    for(U k=0;k<count;++k) {
        auto dim=out.size;
        U blocks=((dim.w+3)/4)*((dim.h+3)/4);
        U blockSize=(format==6 || format==10)?8:16;
        Buffer bytes(format==2?4*dim.w*dim.h:blocks*blockSize);
        readExact(in,bytes.data(),bytes.size());
        if(!header[20]) unpack(bytes,header+22);
        out.emit(format,bytes);
    }
    return std::move(out.data);
}
Buffer shrink(const Buffer& rgba,Size s) {
    auto dst=s.half();
    Buffer result(4*dst.w*dst.h);
    U right=s.w>1?4:0, down=s.h>1?s.w*4:0;
    for(U i=0;i<result.size();++i) {
        U x=(i/4)%dst.w, y=(i/4)/dst.w;
        const BYTE* p=rgba.data()+8*(y*s.w+x)+i%4;
        result[i]=static_cast<BYTE>((p[0]+p[right]+p[down]+p[right+down]+2)/4);
    }
    return result;
}
void check(HRESULT hr) {
    if(FAILED(hr)) throw std::runtime_error("WIC texture decode failed");
}
struct ComScope {
    HRESULT status=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
    ~ComScope(){ if(SUCCEEDED(status)) CoUninitialize(); }
};
} // namespace

Buffer load(const std::filesystem::path& file) {
    std::ifstream stream(file,std::ios::binary);
    U magic;
    readExact(stream,&magic,4);
    if(magic==0x20534444) return dds(stream);
    stream.close();
    ComScope com;
    if(com.status!=RPC_E_CHANGED_MODE) check(com.status);
    ComPtr<IWICImagingFactory> factory;
    check(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory)));
    ComPtr<IWICBitmapDecoder> decoder;
    check(factory->CreateDecoderFromFilename(file.c_str(),nullptr,GENERIC_READ,WICDecodeMetadataCacheOnDemand,&decoder));
    ComPtr<IWICBitmapFrameDecode> frame;
    check(decoder->GetFrame(0,&frame));
    Size s;
    check(frame->GetSize(&s.w,&s.h));
    s.validate();
    ComPtr<IWICBitmapSource> source;
    check(WICConvertBitmapSource(GUID_WICPixelFormat32bppRGBA,frame.Get(),&source));
    Buffer pixels(4*s.w*s.h);
    check(source->CopyPixels(nullptr,4*s.w,static_cast<U>(pixels.size()),pixels.data()));
    Writer out(s,s.levels());
    for(;;) {
        out.emit(2,pixels);
        if(s.w==1 && s.h==1) break;
        pixels=shrink(pixels,s);
        s=s.half();
    }
    return std::move(out.data);
}
}
