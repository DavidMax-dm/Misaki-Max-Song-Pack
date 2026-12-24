#include <Windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>
#include <wincodec.h>
#include <MinHook.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <regex>
#include <string>
#include <mutex>
#include <atomic>
#include <vector>
#include <map>
#include <sstream>
#include "pv_session.hpp"
#include "exe_guard.hpp"

namespace cam_deco {void reset_session();unsigned long long session_revision();void configure(int);void install();void gpu_install(ID3D11DeviceContext*);}
void mm_reset_flare_textures();
namespace {
template<class T> void drop(T*& p) { if (p) { p->Release(); p = nullptr; } }
struct Event { std::int32_t tick, opcode; std::array<std::int32_t, 20> values{}; };
struct alignas(16) Params {
    float bright[4], dark[4], bpos[4], dpos[4];
    float incident[4], ipos[4], flags[4];
    float blur[4], blur_center[4];
    float saturation[4];
    float flare_color[3][4], flare_position[3][4], flare_shape[3][4], flare_options[3][4];
    float distortion[4],dist_noise[4],dist_options[4];
    float chroma[3][4];
    float lut_options[2][4],lut_vector[2][4],lut_nonpoint[2][4];
    float vignette_color[4], vignette_params[4], vignette_shape[4];
    float solarization[4];
    float dof[4],dof_extra[4];
    float flare_native[4];
    float pjsk_near[4];
};
std::mutex mutex;
std::filesystem::path mod_directory;
int loaded_pv = -1;
unsigned long long loaded_session_revision=0;
std::vector<Event> events;
ID3D11Device* shader_device = nullptr;
ID3D11VertexShader* vertex_shader = nullptr;
ID3D11PixelShader* pixel_shader = nullptr;
ID3D11Buffer* constant_buffer = nullptr;
ID3D11SamplerState* sampler = nullptr;
ID3D11SamplerState* noise_sampler=nullptr;
std::vector<std::filesystem::path> lut_paths;
struct LutView {ID3D11ShaderResourceView* view{};int size{};};
std::map<int,LutView> lut_views;
std::map<int,ID3D11ShaderResourceView*> noise_views;
ID3D11RasterizerState* raster_state = nullptr;
ID3D11DepthStencilState* depth_state = nullptr;
ID3D11BlendState* blend_state = nullptr;
ID3D11Texture2D* scene_copy = nullptr;
ID3D11ShaderResourceView* scene_source = nullptr;
ID3D11ShaderResourceView* flare_source[3]{};
std::vector<std::filesystem::path> flare_paths;
D3D11_TEXTURE2D_DESC scene_copy_desc{};
DXGI_FORMAT scene_copy_view_format=DXGI_FORMAT_UNKNOWN;
ID3D11Texture2D* flare_copy=nullptr;
ID3D11ShaderResourceView* flare_copy_source=nullptr;
D3D11_TEXTURE2D_DESC flare_copy_desc{};
DXGI_FORMAT flare_copy_view_format=DXGI_FORMAT_UNKNOWN;
ID3D11Texture2D* pre_flare_texture=nullptr;
ID3D11RenderTargetView* pre_flare_target=nullptr;
ID3D11ShaderResourceView* pre_flare_view=nullptr;
D3D11_TEXTURE2D_DESC pre_flare_desc{};
DXGI_FORMAT pre_flare_view_format=DXGI_FORMAT_UNKNOWN;
SekaiPvSession mm_pv_session;
std::atomic<bool> mm_session_cleanup_pending{false};
std::atomic<int> current_pv{-1};
std::atomic<std::int64_t> current_time_ns{0};
IDXGISwapChain* swap_chain = nullptr;
using PvCtrl = std::int32_t(__fastcall*)(void*,float,std::int64_t);
using SpritePass = void(__fastcall*)(void*,void*);
PvCtrl original_ctrl = nullptr;
SpritePass original_sprite = nullptr;
constexpr std::uintptr_t ctrl_rva = 0x241DF0;
constexpr std::uintptr_t sprite_rva = 0x4DAA00;

constexpr char shader_source[] = R"HLSL(
Texture2D scene : register(t0);
Texture2D flare_tex0 : register(t1);
Texture2D flare_tex1 : register(t2);
Texture2D flare_tex2 : register(t3);
Texture2D noise_texture : register(t4);
Texture3D lut_front : register(t5);
Texture3D lut_back : register(t6);
SamplerState noise_repeat : register(s1);
SamplerState bilinear : register(s0);
cbuffer Parameters : register(b0) {
    float4 bright, dark, bpos, dpos;
    float4 incident, ipos, flags;
    float4 blur, blur_center;
    float4 saturation;
    float4 flare_color[3], flare_position[3], flare_shape[3], flare_options[3];
    float4 distortion,dist_noise,dist_options;
    float4 chroma[3];
    float4 lut_options[2],lut_vector[2],lut_nonpoint[2];
    float4 vignette_color, vignette_params, vignette_shape;
    float4 solarization;
};
struct Vertex { float4 position : SV_Position; float2 uv : TEXCOORD0; };
Vertex VS(uint id : SV_VertexID) {
    Vertex v;
    v.uv = float2((id << 1) & 2, id & 2);
    v.position = float4(v.uv * float2(2, -2) + float2(-1, 1), 0, 1);
    return v;
}
float4 sample_scene(float2 uv) {
    if(all(chroma[0].xyz==0) && all(chroma[1].xyz==0) && all(chroma[2].xyz==0))return scene.Sample(bilinear,uv);
    float2 p=float2(uv.x,1-uv.y),ndc=p*2-1;
    float2 radial=ndc*dot(ndc,ndc)*(-0.0333333351)*chroma[0].w;
    float2 r=p-chroma[0].xy+radial*chroma[0].z;
    float2 g=p-chroma[1].xy+radial*chroma[1].z;
    float2 b=p-chroma[2].xy+radial*chroma[2].z;
    return float4(scene.Sample(bilinear,float2(r.x,1-r.y)).r,
        scene.Sample(bilinear,float2(g.x,1-g.y)).g,scene.Sample(bilinear,float2(b.x,1-b.y)).b,1);
}
float4 PS(Vertex input) : SV_Target {
    float2 effect_uv=float2(input.uv.x,1-input.uv.y);
    if(distortion.x>0) {
        float frequency=((sin(effect_uv.y*2)*.5+.5)*3+1)*distortion.y;
        float3 phase=frequency*effect_uv.y*float3(1.10000002,2.29999995,4.0999999)
            +frequency*distortion.z+float3(.300000012,.200000003,.100000001);
        float3 waves=sin(phase);
        float wave=waves.x+.5*waves.y+.25*waves.z;
        float2 sine_uv=effect_uv+float2(wave*distortion.x,0);
        float2 noise_uv=float2(effect_uv.x*flags.z,effect_uv.y)*dist_noise.xy+dist_noise.zw;
        float displacement=(noise_texture.Sample(noise_repeat,noise_uv).r*2-1)*.100000001*distortion.x;
        effect_uv=lerp(sine_uv,effect_uv+displacement,distortion.w);
    }
    float2 uv=float2(effect_uv.x,1-effect_uv.y);
    float3 original = sample_scene( uv).rgb;
    if (blur.x > 0.001) {
        float angle = radians(blur.y);
        float2 direction_uv = float2(sin(angle), -cos(angle))
            / float2(blur.z, blur.w);
        float3 sum = 0;
        [unroll] for (int tap = 0; tap < 8; ++tap) {
            float t = tap * 0.125;
            float weight = t * (1.0 - t);
            float2 offset_uv = direction_uv * (blur.x * t);
            sum += (sample_scene( saturate(uv + offset_uv)).rgb
                + sample_scene( saturate(uv - offset_uv)).rgb)
                * weight;
        }
        original = sum * 0.380952388;
    }
    if (blur_center.z > 0.001) {
        float2 screen_position = float2((uv.x * 2.0 - 1.0)
            * (blur.z / blur.w), 1.0 - uv.y * 2.0);
        float2 radial_uv = float2(screen_position.x - blur_center.x,
            blur_center.y - screen_position.y) / blur.zw;
        float3 sum = 0;
        [unroll] for (int tap = 0; tap < 16; ++tap) {
            float t = tap * 0.0625;
            float weight = t * (1.0 - t);
            sum += sample_scene(
                saturate(uv - radial_uv * (blur_center.z * t))).rgb
                * weight;
        }
        original = sum * 0.376470596;
    }
    if (saturation.y > 0.001) {
        float2 texel = 3.0 / blur.zw;
        float3 softened = sample_scene( uv).rgb * 4.0;
        softened += sample_scene( saturate(uv + float2(texel.x, 0))).rgb * 2.0;
        softened += sample_scene( saturate(uv - float2(texel.x, 0))).rgb * 2.0;
        softened += sample_scene( saturate(uv + float2(0, texel.y))).rgb * 2.0;
        softened += sample_scene( saturate(uv - float2(0, texel.y))).rgb * 2.0;
        softened += sample_scene( saturate(uv + texel)).rgb;
        softened += sample_scene( saturate(uv - texel)).rgb;
        softened += sample_scene( saturate(uv + float2(texel.x, -texel.y))).rgb;
        softened += sample_scene( saturate(uv + float2(-texel.x, texel.y))).rgb;
        original = lerp(original, softened / 16.0, saturate(saturation.y));
    }
    float luminance = dot(original, float3(0.299, 0.587, 0.114));
    original = lerp(luminance.xxx, original, saturation.x);
    float3 result = original;
    // Full-scene Light Overlay: APK UberPost LIGHT_OVERLAY subprogram224.
    if (flags.x > 1.5) {
        float2 screen = float2((uv.x * 2 - 1) * flags.z, 1 - uv.y * 2);
        float2 axis = bpos.xy - dpos.xy;
        float weight = saturate(dot(screen - dpos.xy, axis) / max(dot(axis,axis), .0001));
        float3 overlay = lerp(dark.rgb, bright.rgb, weight);
        float3 low = 2.0 * result * overlay;
        float3 high = 1.0 - 2.0 * (1.0 - result) * (1.0 - overlay);
        result = saturate(float3(result.r >= .5 ? high.r : low.r,
            result.g >= .5 ? high.g : low.g, result.b >= .5 ? high.b : low.b));
    }
    if(solarization.x>0) {
        // APK UberPost GLES program128, original Solarisation arithmetic.
        float3 clamped=saturate(result);
        float3 inverted=(-clamped)+float3(1,1,1);
        inverted=inverted*solarization.x;
        result=clamped*(1-solarization.x)+inverted;
    }
    float2 screen_pos = float2((uv.x * 2 - 1) * flags.z, 1 - uv.y * 2);
    if(lut_options[0].y>0 || lut_options[1].y>0) {
        float3 lut_input=saturate(result);
        float2 lut_screen=float2((input.uv.x*2-1)*flags.z,1-input.uv.y*2);
        result=lut_input;
        if(lut_options[0].y>0) {
            float3 mapped=lut_front.Sample(bilinear,lut_input*lut_options[0].z+lut_options[0].w).rgb;
            float coverage=saturate(dot(lut_vector[0].xy,lut_screen-lut_nonpoint[0].xy)*lut_vector[0].w);
            result=lerp(result,mapped,lut_options[0].y*coverage);
        }
        if(lut_options[1].y>0) {
            float3 mapped=lut_back.Sample(bilinear,lut_input*lut_options[1].z+lut_options[1].w).rgb;
            float coverage=saturate(dot(lut_vector[1].xy,lut_screen-lut_nonpoint[1].xy)*lut_vector[1].w);
            result=lerp(result,mapped,lut_options[1].y*coverage);
        }
    }
    // Light Overlay is resolved against coverage contributions in overlay_scope.inc.
    if (flags.y > 0.5) {
        float2 delta = screen_pos - ipos.xy;
        // IL2CPP GetIncidentLightVector (0xA7BCE6C) supplies 1 / length^2.
        float inverse_length_squared = ipos.z > 0.0 ? (1.0 / ipos.z) / ipos.z : 0.0;
        float falloff = saturate(length(delta) * inverse_length_squared);
        if (flags.w < 0.5) result = saturate(result + incident.rgb * (1 - falloff));
        else result = saturate(result * lerp(incident.rgb, 1, falloff));
    }
    if (vignette_color.w > 0.5) {
        float2 d = abs(uv - vignette_params.xy) * vignette_params.z * 2.0;
        d.x *= vignette_shape.x;
        float factor = pow(max(1.0 - dot(d, d), 0.0), max(vignette_params.w, 0.001));
        result *= lerp(vignette_color.rgb, float3(1.0, 1.0, 1.0), factor);
    }
    [unroll] for (int order = 0; order < 3; ++order) {
        if (flare_options[order].x < 0.5) continue;
        float2 delta = (float2(uv.x, 1.0 - uv.y) * 100.0
            - flare_position[order].xy) / max(flare_shape[order].xy, 0.001);
        float angle = radians(flare_shape[order].z);
        float2 rotated = float2(delta.x*cos(angle)-delta.y*sin(angle),
            delta.x*sin(angle)+delta.y*cos(angle));
        float2 tuv = rotated / 2.0 * float2(flare_shape[order].w, flare_options[order].w) + 0.5;
        float4 texel = 0;
        if (all(tuv >= 0.0) && all(tuv <= 1.0)) {
            if (order == 0) texel = flare_tex0.Sample(bilinear, tuv);
            if (order == 1) texel = flare_tex1.Sample(bilinear, tuv);
            if (order == 2) texel = flare_tex2.Sample(bilinear, tuv);
        }
        if(any(tuv<0) || any(tuv>1))continue;
        float3 light = texel.rgb * texel.a * flare_color[order].rgb;
        if (flare_options[order].y == 0) result = light;
        else if (flare_options[order].y == 3) result = lerp(result, light, texel.a);
        else if (flare_options[order].y == 4) result *= lerp(1,texel.rgb*flare_color[order].rgb,texel.a);
        else if (flare_options[order].y == 5) result *= 2*lerp(.5,texel.rgb*flare_color[order].rgb,texel.a);
        else result += light;
    }
    return float4(result, 1);
}
)HLSL";

constexpr std::array<std::uint8_t, 107> kFtParameterCounts = {
     0,  1,  4,  2,  2,  2,  7,  4,  2,  6,  2,  1,  6,  2,  1,  1,
     3,  2,  3,  5,  5,  4,  4,  5,  2,  0,  2,  4,  2,  2,  1, 21,
     0,  3,  2,  5,  1,  1,  7,  1,  1,  2,  1,  2,  1,  2,  3,  3,
     1,  2,  2,  3,  6,  6,  1,  1,  2,  3,  1,  2,  2,  4,  4,  1,
     2,  1,  2,  1,  1,  3,  3,  3,  2,  1,  9,  3,  2,  4,  2,  3,
     2, 24,  1,  2,  1,  3,  1,  3,  4,  1,  2,  6,  3,  2,  3,  3,
     4,  1,  1,  3,  3,  4,  1,  3,  3,  8,  2,
};

bool read_dsc(int pv, std::vector<Event>& result) {
    std::filesystem::path path;
    const std::regex key("(^|[.\\s])pv_0*" + std::to_string(pv)
        + R"(\.effect\.script_file\s*=\s*(.+?)\s*$)", std::regex::icase);
    for (const auto* name : {L"mod_pv_db.txt", L"mdata_pv_db.txt", L"pv_db.txt"}) {
        std::ifstream db(mod_directory / L"rom" / name);
        std::string line;
        while (std::getline(db, line)) {
            std::smatch match;
            if (!std::regex_search(line, match, key)) continue;
            std::string relative = match[2].str();
            const auto comment = relative.find('#');
            if (comment != std::string::npos) relative.erase(comment);
            const auto last = relative.find_last_not_of(" \t\r\n\"'");
            if (last == std::string::npos) continue;
            relative.erase(last + 1);
            const auto first = relative.find_first_not_of(" \t\"'");
            relative.erase(0, first);
            std::replace(relative.begin(), relative.end(), '/', '\\');
            const auto candidate = mod_directory / relative;
            if (std::filesystem::exists(candidate)) { path = candidate; break; }
        }
        if (!path.empty()) break;
    }
    if (path.empty()) return false;
    std::ifstream file(path, std::ios::binary);
    if (!file) return false;
    std::vector<char> bytes((std::istreambuf_iterator<char>(file)), {});
    if (bytes.size() < 8) return false;
    auto read = [&](size_t offset) {
        std::int32_t value{};
        std::memcpy(&value, bytes.data()+offset, 4);
        return value;
    };
    const auto signature = static_cast<std::uint32_t>(read(0));
    if (signature != 0x15122517 && signature != 0x14050921) return false;
    size_t at = 4;
    std::int32_t tick = 0;
    while (at + 4 <= bytes.size()) {
        auto op = read(at); at += 4;
        if (op == 0) {std::stable_sort(result.begin(),result.end(),[](const Event& a,const Event& b){return a.tick<b.tick;});return true;}
        int count = 0;
        switch (op) {
        case 1: count = 1; break;
        case 111: case 164: count = 2; break;
        case 165: count = 1; break;
        case 166: count = 7; break;
        case 167: count = 12; break;
        case 168: count = 20; break;
        case 169: count = 9; break;
        case 170: count = 1; break;
        case 171: case 190: count = 10; break;
        case 172: count = 7; break;
        case 173: count = 2; break;
        case 174: count = 3; break;
        case 175: count = 2; break;
        case 176: count = 16; break;
        case 177: count = 9; break;
        case 178: count = 10; break;
        case 179: count = 7; break;
        case 180: count = 3; break; // retired Bloom
        case 181: count = 6; break;
        case 182: count = 1; break; // EYESWAP, consumed only
        case 183: count = 1; break;
        case 184: count = 16; break;
        case 191: case 185: count = 1; break;
        default: if(op>=0&&op<int(kFtParameterCounts.size()))count=kFtParameterCounts[op];else return false;
        }
        if (at + static_cast<size_t>(count)*4 > bytes.size()) return false;
        if (op == 1) tick = read(at);
        if ((op >= 171 && op <= 185 && op!=182) || op==168 || op==190 || op==191) {
            Event event{};
            event.tick = tick; event.opcode = op;
            if(count<0 || size_t(count)>event.values.size())return false;
            for (int i=0; i<count; ++i) event.values[i] = read(at+i*4);
            result.push_back(event);
        }
        at += static_cast<size_t>(count)*4;
    }
    return false;
}

void texture_paths(int pv,std::vector<std::filesystem::path>& flare_paths,std::vector<std::filesystem::path>& lut_paths){
    const std::regex texture_key("(^|[.\\s])pv_0*" + std::to_string(pv)
        + R"(\.effect_texture\.(\d+)\s*=\s*(.+?)\s*$)", std::regex::icase);
    for (const auto* name : {L"mod_pv_db.txt", L"mdata_pv_db.txt", L"pv_db.txt"}) {
        std::ifstream db(mod_directory / L"rom" / name);
        std::string line;
        while (std::getline(db, line)) {
            std::smatch match;
            if (!std::regex_search(line, match, texture_key)) continue;
            const auto index = std::stoi(match[2].str());
            if (index < 0 || index > 32) continue;
            if (flare_paths.size() <= static_cast<size_t>(index)) flare_paths.resize(index+1);
            std::string relative = match[3].str();
            const auto comment = relative.find('#');
            if (comment != std::string::npos) relative.erase(comment);
            const auto last = relative.find_last_not_of(" \t\r\n\"'");
            if (last == std::string::npos) continue;
            relative.erase(last+1);
            relative.erase(0, relative.find_first_not_of(" \t\"'"));
            std::replace(relative.begin(), relative.end(), '/', '\\');
            flare_paths[index] = mod_directory / relative;
        }
    }
    const std::regex lut_key("(^|[.\\s])pv_0*"+std::to_string(pv)+R"(\.lut_texture\.(\d+)\s*=\s*(.+?)\s*$)",std::regex::icase);
    for(const auto* name:{L"mod_pv_db.txt",L"mdata_pv_db.txt",L"pv_db.txt"}) {
        std::ifstream db(mod_directory/L"rom"/name);std::string line;
        while(std::getline(db,line)) {
            std::smatch match;if(!std::regex_search(line,match,lut_key))continue;
            if(match[2].length()>2)continue;int index=std::stoi(match[2].str());if(index<0 || index>32)continue;
            std::string relative=match[3].str();auto comment=relative.find('#');if(comment!=std::string::npos)relative.erase(comment);
            auto last=relative.find_last_not_of(" \t\r\n\"'");if(last==std::string::npos)continue;
            relative.erase(last+1);relative.erase(0,relative.find_first_not_of(" \t\"'"));std::replace(relative.begin(),relative.end(),'/','\\');
            if(lut_paths.size()<=size_t(index))lut_paths.resize(index+1);lut_paths[index]=mod_directory/relative;
        }
    }
}
thread_local std::map<std::filesystem::path,std::string_view> queuedBytes;
struct AssetInput {
    std::ifstream disk;
    std::istringstream memory;
    std::istream& stream;
    explicit AssetInput(const std::filesystem::path& path):stream(open(path)){}
    std::istream& open(const std::filesystem::path& path){
        auto it=queuedBytes.find(path);
        if(it!=queuedBytes.end()){memory.str(std::string(it->second));return memory;}
        disk.open(path,std::ios::binary);return disk;
    }
};
void load_events_for_pv(int pv) {
    const auto session=cam_deco::session_revision();
    if (loaded_pv == pv && loaded_session_revision == session) return;
    loaded_session_revision=session;
    loaded_pv = pv;
    cam_deco::configure(pv);
    mm_reset_flare_textures();
    events.clear();
    flare_paths.clear();lut_paths.clear();
    for(auto& [i,lut]:lut_views)drop(lut.view);lut_views.clear();
    for(auto& [i,view]:noise_views)drop(view);noise_views.clear();
    for (auto& view : flare_source) drop(view);
    texture_paths(pv,flare_paths,lut_paths);
    read_dsc(pv, events);
}

ID3D11ShaderResourceView* load_png(ID3D11Device* device, const std::filesystem::path& path) {
    if(path.empty())return nullptr;
    IWICStream* stream{};
    auto decode=[&](IWICImagingFactory* f,IWICBitmapDecoder** out){
        auto it=queuedBytes.find(path);
        if(it==queuedBytes.end())return f->CreateDecoderFromFilename(path.c_str(),nullptr,GENERIC_READ,WICDecodeMetadataCacheOnLoad,out);
        auto bytes=it->second;
        HRESULT hr=f->CreateStream(&stream);
        if(SUCCEEDED(hr))hr=stream->InitializeFromMemory((BYTE*)bytes.data(),DWORD(bytes.size()));
        return FAILED(hr)?hr:f->CreateDecoderFromStream(stream,nullptr,WICDecodeMetadataCacheOnLoad,out);
    };
    const auto com=CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IWICImagingFactory* factory=nullptr;
    IWICBitmapDecoder* decoder=nullptr;
    IWICBitmapFrameDecode* frame=nullptr;
    IWICFormatConverter* converter=nullptr;
    ID3D11Texture2D* texture=nullptr;
    ID3D11ShaderResourceView* view=nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&factory)))
        && SUCCEEDED(decode(factory,&decoder))
        && SUCCEEDED(decoder->GetFrame(0, &frame))
        && SUCCEEDED(factory->CreateFormatConverter(&converter))
        && SUCCEEDED(converter->Initialize(frame, GUID_WICPixelFormat32bppRGBA,
            WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom))) {
        UINT width=0,height=0;
        if (SUCCEEDED(converter->GetSize(&width,&height)) && width && height
            && width <= 4096 && height <= 4096) {
            std::vector<std::uint8_t> pixels(static_cast<size_t>(width)*height*4);
            if (SUCCEEDED(converter->CopyPixels(nullptr,width*4,static_cast<UINT>(pixels.size()),pixels.data()))) {
                D3D11_TEXTURE2D_DESC desc{};
                desc.Width=width; desc.Height=height; desc.MipLevels=1; desc.ArraySize=1;
                desc.Format=DXGI_FORMAT_R8G8B8A8_UNORM; desc.SampleDesc.Count=1;
                desc.Usage=D3D11_USAGE_IMMUTABLE; desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;
                D3D11_SUBRESOURCE_DATA init{}; init.pSysMem=pixels.data(); init.SysMemPitch=width*4;
                if (SUCCEEDED(device->CreateTexture2D(&desc,&init,&texture)))
                    device->CreateShaderResourceView(texture,nullptr,&view);
            }
        }
    }
    drop(texture); drop(converter); drop(frame); drop(decoder); drop(stream); drop(factory);
    if(SUCCEEDED(com))CoUninitialize();
    return view;
}

LutView load_lut(ID3D11Device* device,const std::filesystem::path& path) {
    AssetInput input(path);auto& in=input.stream;if(!in)return {};
    char magic[8];std::uint32_t n{},format{};in.read(magic,8);in.read(reinterpret_cast<char*>(&n),4);in.read(reinterpret_cast<char*>(&format),4);
    if(!in || std::memcmp(magic,"PJSKLUT1",8) || n<2 || n>64 || (format!=8 && format!=48))return {};
    const unsigned pixel_bytes=format==48?8:4;
    std::vector<unsigned char> pixels(size_t(n)*n*n*pixel_bytes);in.read(reinterpret_cast<char*>(pixels.data()),pixels.size());
    if(!in || in.peek()!=std::char_traits<char>::eof())return {};
    D3D11_TEXTURE3D_DESC desc{};desc.Width=desc.Height=desc.Depth=n;desc.MipLevels=1;desc.Format=format==48?DXGI_FORMAT_R16G16B16A16_FLOAT:DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.Usage=D3D11_USAGE_IMMUTABLE;desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;
    D3D11_SUBRESOURCE_DATA data{};data.pSysMem=pixels.data();data.SysMemPitch=n*pixel_bytes;data.SysMemSlicePitch=n*n*pixel_bytes;
    ID3D11Texture3D* texture{};LutView lut{};
    if(SUCCEEDED(device->CreateTexture3D(&desc,&data,&texture)) && SUCCEEDED(device->CreateShaderResourceView(texture,nullptr,&lut.view)))lut.size=n;
    drop(texture);return lut;
}

bool ensure_shaders(ID3D11Device* device) {
    if (shader_device == device && vertex_shader && pixel_shader) return true;
    drop(vertex_shader); drop(pixel_shader); drop(constant_buffer); drop(sampler);drop(noise_sampler);
    for(auto& [i,lut]:lut_views)drop(lut.view);lut_views.clear();
    for(auto& [i,view]:noise_views)drop(view);noise_views.clear();
    drop(raster_state); drop(depth_state); drop(blend_state); drop(shader_device);
    drop(scene_source); drop(scene_copy); scene_copy_desc={}; scene_copy_view_format=DXGI_FORMAT_UNKNOWN;
    drop(flare_copy_source); drop(flare_copy); flare_copy_desc={}; flare_copy_view_format=DXGI_FORMAT_UNKNOWN;
    drop(pre_flare_view); drop(pre_flare_target); drop(pre_flare_texture);
    pre_flare_desc={}; pre_flare_view_format=DXGI_FORMAT_UNKNOWN;
    for (auto& view : flare_source) drop(view);
    shader_device = device; shader_device->AddRef();
    ID3DBlob *vs = nullptr, *ps = nullptr, *error = nullptr;
    if (FAILED(D3DCompile(shader_source, sizeof(shader_source)-1, nullptr, nullptr,
            nullptr, "VS", "vs_5_0", 0, 0, &vs, &error))) {
        drop(error); return false;
    }
    if (FAILED(D3DCompile(shader_source, sizeof(shader_source)-1, nullptr, nullptr,
            nullptr, "PS", "ps_5_0", 0, 0, &ps, &error))) {
        drop(vs); drop(error); return false;
    }
    const bool okay = SUCCEEDED(device->CreateVertexShader(vs->GetBufferPointer(),vs->GetBufferSize(),nullptr,&vertex_shader))
        && SUCCEEDED(device->CreatePixelShader(ps->GetBufferPointer(),ps->GetBufferSize(),nullptr,&pixel_shader));
    drop(vs); drop(ps); drop(error);
    if (!okay) return false;
    D3D11_BUFFER_DESC cb{}; cb.ByteWidth=sizeof(Params); cb.Usage=D3D11_USAGE_DEFAULT; cb.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
    D3D11_SAMPLER_DESC sd{}; sd.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR; sd.AddressU=sd.AddressV=sd.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP; sd.MaxLOD=D3D11_FLOAT32_MAX;
    D3D11_RASTERIZER_DESC rd{}; rd.FillMode=D3D11_FILL_SOLID; rd.CullMode=D3D11_CULL_NONE; rd.DepthClipEnable=TRUE;
    D3D11_DEPTH_STENCIL_DESC dd{}; dd.DepthEnable=FALSE; dd.StencilEnable=FALSE;
    D3D11_BLEND_DESC bd{}; bd.RenderTarget[0].RenderTargetWriteMask=D3D11_COLOR_WRITE_ENABLE_ALL;
    D3D11_SAMPLER_DESC repeat=sd;repeat.AddressU=repeat.AddressV=repeat.AddressW=D3D11_TEXTURE_ADDRESS_WRAP;
    return SUCCEEDED(device->CreateSamplerState(&repeat,&noise_sampler)) && SUCCEEDED(device->CreateBuffer(&cb,nullptr,&constant_buffer))
        && SUCCEEDED(device->CreateSamplerState(&sd,&sampler))
        && SUCCEEDED(device->CreateRasterizerState(&rd,&raster_state))
        && SUCCEEDED(device->CreateDepthStencilState(&dd,&depth_state))
        && SUCCEEDED(device->CreateBlendState(&bd,&blend_state));
}

void composite(ID3D11DeviceContext* context, ID3D11RenderTargetView* target,
    const Params& values, bool pre_pass=false) {
    ID3D11Device* device=nullptr; context->GetDevice(&device);
    if (!device || !ensure_shaders(device)) { drop(device); return; }
    Params adjusted=values;
    ID3D11ShaderResourceView* legacyViews[3]{};
    for (int order=0;order<3;++order) {
        if (adjusted.flare_options[order][0] < .5f) continue;
        const int index=static_cast<int>(adjusted.flare_options[order][2]);
        if (index < 0 || static_cast<size_t>(index) >= flare_paths.size()) {
            adjusted.flare_options[order][0]=0; continue;
        }
        if (!noise_views.contains(index)) noise_views[index]=flare_source[order] ? (flare_source[order]->AddRef(),flare_source[order]) : load_png(device,flare_paths[index]);
        legacyViews[order]=noise_views[index];
        if (!legacyViews[order]) adjusted.flare_options[order][0]=0;
    }
    ID3D11ShaderResourceView* noise_view{};LutView selected_lut[2]{};
    if(adjusted.distortion[3]>.5f) {
        int index=int(adjusted.dist_options[0]);
        if(index>=0 && size_t(index)<flare_paths.size()) {
            if(!noise_views.contains(index))noise_views[index]=load_png(device,flare_paths[index]);
            noise_view=noise_views[index];
        }
        if(!noise_view)adjusted.distortion[0]=0;
    }
    for(int slot=0;slot<2;++slot) {
        int index=int(adjusted.lut_options[slot][0]);
        if(adjusted.lut_options[slot][1]>0 && index>=0 && size_t(index)<lut_paths.size()) {
            if(!lut_views.contains(index))lut_views[index]=load_lut(device,lut_paths[index]);
            selected_lut[slot]=lut_views[index];
        }
        if(!selected_lut[slot].view)adjusted.lut_options[slot][1]=0;
        else {int n=selected_lut[slot].size;adjusted.lut_options[slot][2]=float(n-1)/n;adjusted.lut_options[slot][3]=.5f/n;}
    }
    ID3D11Resource* resource=nullptr; target->GetResource(&resource);
    ID3D11Texture2D* original=nullptr;
    if (resource) resource->QueryInterface(__uuidof(ID3D11Texture2D),reinterpret_cast<void**>(&original));
    drop(resource);
    if (!original) { drop(device); return; }
    D3D11_TEXTURE2D_DESC desc{}; original->GetDesc(&desc);
    if (desc.SampleDesc.Count != 1 || desc.Width < 2 || desc.Height < 2) { drop(original); drop(device); return; }
    adjusted.flags[2]=static_cast<float>(desc.Width)/static_cast<float>(desc.Height);
    adjusted.blur[2]=static_cast<float>(desc.Width);
    adjusted.blur[3]=static_cast<float>(desc.Height);
    desc.BindFlags=D3D11_BIND_SHADER_RESOURCE; desc.Usage=D3D11_USAGE_DEFAULT;
    desc.CPUAccessFlags=0; desc.MiscFlags=0;
    D3D11_RENDER_TARGET_VIEW_DESC target_view_desc{};
    target->GetDesc(&target_view_desc);
    auto& copy_texture=pre_pass ? flare_copy : scene_copy;
    auto& copy_source=pre_pass ? flare_copy_source : scene_source;
    auto& copy_desc=pre_pass ? flare_copy_desc : scene_copy_desc;
    auto& copy_format=pre_pass ? flare_copy_view_format : scene_copy_view_format;
    if (!copy_texture || copy_desc.Width != desc.Width ||
        copy_desc.Height != desc.Height || copy_desc.Format != desc.Format
        || copy_format != target_view_desc.Format) {
        drop(copy_source); drop(copy_texture);
        D3D11_SHADER_RESOURCE_VIEW_DESC scene_view_desc{};
        scene_view_desc.Format=target_view_desc.Format;
        scene_view_desc.ViewDimension=D3D11_SRV_DIMENSION_TEXTURE2D;
        scene_view_desc.Texture2D.MipLevels=1;
        if (FAILED(device->CreateTexture2D(&desc,nullptr,&copy_texture)) ||
            FAILED(device->CreateShaderResourceView(copy_texture,&scene_view_desc,&copy_source))) {
            drop(copy_source); drop(copy_texture); drop(original); drop(device); return;
        }
        copy_desc=desc;
        copy_format=target_view_desc.Format;
    }
    context->CopyResource(copy_texture,original);
    ID3D11RenderTargetView* old_target=nullptr; ID3D11DepthStencilView* old_dsv=nullptr;
    ID3D11VertexShader* old_vs=nullptr; ID3D11PixelShader* old_ps=nullptr;
    ID3D11GeometryShader* old_gs=nullptr; ID3D11HullShader* old_hs=nullptr; ID3D11DomainShader* old_ds=nullptr;
    ID3D11Buffer* old_cb=nullptr; ID3D11ShaderResourceView* old_srv[7]{}; ID3D11SamplerState* old_samplers[2]{};
    ID3D11InputLayout* old_layout=nullptr; ID3D11RasterizerState* old_raster=nullptr;
    ID3D11BlendState* old_blend=nullptr; ID3D11DepthStencilState* old_depth=nullptr;
    FLOAT blend_factor[4]{}; UINT sample_mask=0, stencil_ref=0, viewport_count=1;
    D3D11_VIEWPORT old_viewport{}; D3D11_PRIMITIVE_TOPOLOGY old_topology{};
    context->OMGetRenderTargets(1,&old_target,&old_dsv);
    context->VSGetShader(&old_vs,nullptr,nullptr); context->PSGetShader(&old_ps,nullptr,nullptr);
    context->GSGetShader(&old_gs,nullptr,nullptr); context->HSGetShader(&old_hs,nullptr,nullptr); context->DSGetShader(&old_ds,nullptr,nullptr);
    context->PSGetConstantBuffers(0,1,&old_cb); context->PSGetShaderResources(0,7,old_srv); context->PSGetSamplers(0,2,old_samplers);
    context->IAGetInputLayout(&old_layout); context->IAGetPrimitiveTopology(&old_topology);
    context->RSGetState(&old_raster); context->RSGetViewports(&viewport_count,&old_viewport);
    context->OMGetBlendState(&old_blend,blend_factor,&sample_mask); context->OMGetDepthStencilState(&old_depth,&stencil_ref);
    context->OMSetRenderTargets(1,&target,nullptr);
    D3D11_VIEWPORT view{}; view.Width=static_cast<FLOAT>(desc.Width); view.Height=static_cast<FLOAT>(desc.Height); view.MaxDepth=1;
    context->RSSetViewports(1,&view); context->RSSetState(raster_state);
    context->OMSetBlendState(blend_state,nullptr,0xffffffff); context->OMSetDepthStencilState(depth_state,0);
    context->IASetInputLayout(nullptr); context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context->VSSetShader(vertex_shader,nullptr,0); context->GSSetShader(nullptr,nullptr,0); context->HSSetShader(nullptr,nullptr,0); context->DSSetShader(nullptr,nullptr,0);
    context->PSSetShader(pixel_shader,nullptr,0); context->UpdateSubresource(constant_buffer,0,nullptr,&adjusted,0,0);
    context->PSSetConstantBuffers(0,1,&constant_buffer);
    ID3D11ShaderResourceView* sources[7]{copy_source,legacyViews[0],legacyViews[1],legacyViews[2],noise_view,selected_lut[0].view,selected_lut[1].view};
    context->PSSetShaderResources(0,7,sources); ID3D11SamplerState* states[2]{sampler,noise_sampler};context->PSSetSamplers(0,2,states);
    context->Draw(3,0);
    ID3D11ShaderResourceView* clear[7]{}; context->PSSetShaderResources(0,7,clear);
    context->OMSetRenderTargets(1,&old_target,old_dsv); context->RSSetViewports(1,&old_viewport); context->RSSetState(old_raster);
    context->OMSetBlendState(old_blend,blend_factor,sample_mask); context->OMSetDepthStencilState(old_depth,stencil_ref);
    context->IASetInputLayout(old_layout); context->IASetPrimitiveTopology(old_topology);
    context->VSSetShader(old_vs,nullptr,0); context->GSSetShader(old_gs,nullptr,0); context->HSSetShader(old_hs,nullptr,0); context->DSSetShader(old_ds,nullptr,0);
    context->PSSetShader(old_ps,nullptr,0); context->PSSetConstantBuffers(0,1,&old_cb); context->PSSetShaderResources(0,7,old_srv); context->PSSetSamplers(0,2,old_samplers);
    drop(old_target); drop(old_dsv); drop(old_vs); drop(old_ps); drop(old_gs); drop(old_hs); drop(old_ds);
    drop(old_cb); for (auto& view : old_srv) drop(view); for(auto& state:old_samplers)drop(state); drop(old_layout); drop(old_raster); drop(old_blend); drop(old_depth);
    drop(original); drop(device);
}
} // namespace

extern "C" __declspec(dllexport) void SekaiPostEffectsRender(ID3D11DeviceContext*,
    ID3D11RenderTargetView*, int, std::int64_t);

std::int32_t __fastcall hooked_ctrl(void* game, float delta, std::int64_t stamp) {
    const auto result = original_ctrl(game,delta,stamp);
    if (game && mm_pv_session.owns(reinterpret_cast<std::uintptr_t>(game))
        && !mm_pv_session.ending(current_pv.load(std::memory_order_acquire))) {
        auto* bytes = static_cast<std::uint8_t*>(game);
        current_pv.store(*reinterpret_cast<std::int32_t*>(bytes+0x10),std::memory_order_release);
        current_time_ns.store(*reinterpret_cast<std::int64_t*>(bytes+0x2D348),std::memory_order_release);
    }
    return result;
}

void __fastcall hooked_sprite(void* context_data, void* pass_data) {
    if (swap_chain) {
        ID3D11Device* device=nullptr;
        if (SUCCEEDED(swap_chain->GetDevice(__uuidof(ID3D11Device),reinterpret_cast<void**>(&device))) && device) {
            ID3D11DeviceContext* context=nullptr;
            device->GetImmediateContext(&context);
            if (context) {
                ID3D11RenderTargetView* target=nullptr;
                context->OMGetRenderTargets(1,&target,nullptr);
                if (target) SekaiPostEffectsRender(context,target,current_pv.load(std::memory_order_acquire),
                    current_time_ns.load(std::memory_order_acquire));
                drop(target); drop(context);
            }
            drop(device);
        }
    }
    original_sprite(context_data,pass_data);
}

extern "C" __declspec(dllexport) void Init() {
    HMODULE module = nullptr;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&Init), &module)) {
        std::wstring path(MAX_PATH, L'\0');
        for (;;) {
            const DWORD length = GetModuleFileNameW(module, path.data(),
                static_cast<DWORD>(path.size()));
            if (!length) break;
            if (length < path.size() - 1) {
                // Release packs put the DLL next to config.toml. Dev packs
                // also support plugins/SekaiPostEffects.dll.
                const auto dir = std::filesystem::path(path.substr(0, length)).parent_path();
                std::error_code ec;
                mod_directory = dir;
                if (_wcsicmp(dir.filename().c_str(), L"plugins") == 0 &&
                    !std::filesystem::is_regular_file(dir / L"config.toml", ec))
                    mod_directory = dir.parent_path();
                break;
            }
            path.resize(path.size() * 2);
        }
    }
    if (mod_directory.empty()) mod_directory = std::filesystem::current_path();
    loaded_pv=-1;events.clear();
}
void mm_install_dof_hook();
void mm_install_session_hooks();
void mm_dof_reset();
void mm_mesh_reset();
extern "C" __declspec(dllexport) void PostInit() {
    cam_deco::install();
    mm_install_session_hooks();
    mm_install_dof_hook();
}
extern "C" __declspec(dllexport) bool SekaiPostEffectsHasEvents(int pv_id) {
    if (pv_id <= 0) return false;
    std::lock_guard lock(mutex);
    load_events_for_pv(pv_id);
    return !events.empty();
}
extern "C" __declspec(dllexport) void D3DInit(IDXGISwapChain* chain,ID3D11Device*,ID3D11DeviceContext* ctx) {
    cam_deco::gpu_install(ctx);
    swap_chain=chain;
}
std::atomic<int> pendingAssets{0};
std::atomic<unsigned> assetRetries{0};

void prepare_assets(IDXGISwapChain* chain);
extern "C" __declspec(dllexport) void OnFrame(IDXGISwapChain* chain) {
    swap_chain=chain;

    if(pendingAssets.load())prepare_assets(chain);
}
extern "C" __declspec(dllexport) void OnResize(IDXGISwapChain*) {
    mm_dof_reset();mm_mesh_reset();
    drop(vertex_shader); drop(pixel_shader); drop(constant_buffer); drop(sampler);drop(noise_sampler);
    for(auto& [i,lut]:lut_views)drop(lut.view);lut_views.clear();
    for(auto& [i,view]:noise_views)drop(view);noise_views.clear();
    drop(raster_state); drop(depth_state); drop(blend_state); drop(shader_device);
    drop(scene_source); drop(scene_copy); scene_copy_desc={}; scene_copy_view_format=DXGI_FORMAT_UNKNOWN;
    drop(flare_copy_source); drop(flare_copy); flare_copy_desc={}; flare_copy_view_format=DXGI_FORMAT_UNKNOWN;
    drop(pre_flare_view); drop(pre_flare_target); drop(pre_flare_texture);
    pre_flare_desc={}; pre_flare_view_format=DXGI_FORMAT_UNKNOWN;
    for (auto& view : flare_source) drop(view);
}
Params evaluate_params(int pv_id, std::int64_t song_time_ns, bool flare_only) {
    Params params{}; params.saturation[0]=1.0f;
    params.bright[0]=params.bright[1]=params.bright[2]=.5f;
    params.dark[0]=params.dark[1]=params.dark[2]=.5f;
    {
        
        
        std::lock_guard lock(mutex);load_events_for_pv(pv_id);
        const std::int32_t tick = static_cast<std::int32_t>(std::max<std::int64_t>(0,song_time_ns/10000));
        auto end = std::upper_bound(events.begin(),events.end(),tick,
            [](std::int32_t t,const Event& e){ return t < e.tick; });
        for (auto i=events.begin(); i!=end; ++i) {
            // Evaluate in both partitions; it is projection state, not a color pass.
            if(i->opcode==191){params.dof_extra[2]=i->values[0]==0?1.f:0.f;continue;}
            if(i->opcode==185){params.pjsk_near[0]=std::max(0.f,i->values[0]/10000.f);continue;}
            if (flare_only != (i->opcode == 176 || i->opcode == 184)) continue;
            if (i->opcode == 183) {
                params.solarization[0]=std::clamp(i->values[0]/10000.f,0.f,1.f);
            } else if (i->opcode == 181) {
                params.dof[0]=float(i->values[0]!=0);
                params.dof[1]=std::max(0.f,i->values[1]/10000.f);
                params.dof[2]=std::clamp(i->values[2]/10000.f,0.f,32.f);
                params.dof[3]=std::clamp(i->values[3]/10000.f,0.f,330.f);
                params.dof_extra[0]=float(i->values[4]!=0);
                params.dof_extra[1]=i->values[5]/10000.f;
            } else if (i->opcode == 168) {
                const double duration=std::max(0,i->values[19])*100000.0/60.0;
                const float t=duration>0?float(std::clamp((tick-i->tick)/duration,0.0,1.0)):1.f;
                for(int channel=0;channel<3;++channel) {
                    for(int axis=0;axis<2;++axis) {
                        int at=1+channel*2+axis;
                        params.chroma[channel][axis]=(i->values[at]*(1.f-t)+i->values[at+6]*t)/1000000.f;
                    }
                    params.chroma[channel][2]=(i->values[13+channel]*(1.f-t)+i->values[16+channel]*t)/1000000.f;
                }
                params.chroma[0][3]=float(i->values[0]);
            } else if (i->opcode == 179) {
                const int slot=i->values[0];
                if(slot<0 || slot>1)continue;
                params.lut_options[slot][0]=float(i->values[1]);
                params.lut_options[slot][1]=i->values[1]<0?0.f:std::clamp(i->values[2]/10000.f,0.f,1.f);
                const float nx=i->values[5]/10000.f,ny=i->values[6]/10000.f;
                const float dx=i->values[3]/10000.f-nx,dy=i->values[4]/10000.f-ny;
                const float length2=dx*dx+dy*dy;
                params.lut_vector[slot][0]=dx;params.lut_vector[slot][1]=dy;
                params.lut_vector[slot][3]=length2>0.f?1.f/length2:0.f;
                params.lut_nonpoint[slot][0]=nx;params.lut_nonpoint[slot][1]=ny;
            } else if (i->opcode == 178) {
                params.distortion[0]=i->values[0]/1000000.f;
                params.distortion[1]=i->values[1]/1000.f;
                params.distortion[2]=i->values[2]/1000000.f;
                params.distortion[3]=float(i->values[3]);
                params.dist_options[0]=float(i->values[4]);
                params.dist_noise[0]=i->values[5]/1000.f;params.dist_noise[1]=i->values[6]/1000.f;
                const double noise_time=double(song_time_ns)/1e9+i->values[9]/1000000.0;
                params.dist_noise[2]=float(noise_time*i->values[7]/1000000.0);
                params.dist_noise[3]=float(noise_time*i->values[8]/1000000.0);
            } else if (i->opcode == 171 || i->opcode == 190) {
                for (int j=0;j<3;++j) { params.bright[j]=i->values[j]/10000.f; params.dark[j]=i->values[j+3]/10000.f; }
                params.bpos[0]=i->values[6]/10000.f; params.bpos[1]=i->values[7]/10000.f;
                params.dpos[0]=i->values[8]/10000.f; params.dpos[1]=i->values[9]/10000.f;
                params.flags[0]=i->opcode == 190 ? 2.f : 1.f;
            } else if (i->opcode == 172) {
                for (int j=0;j<3;++j) params.incident[j]=i->values[j+1]/10000.f;
                params.ipos[0]=i->values[4]/10000.f; params.ipos[1]=i->values[5]/10000.f;
                params.ipos[2]=i->values[6]/10000.f;
                params.flags[1]=i->values[1] || i->values[2] || i->values[3];
                params.flags[3]=static_cast<float>(i->values[0]);
            } else if (i->opcode == 173) {
                params.blur[0]=i->values[0]/10000.f;
                params.blur[1]=i->values[1]/10000.f;
            } else if (i->opcode == 174) {
                params.blur_center[0]=i->values[1]/10000.f;
                params.blur_center[1]=i->values[2]/10000.f;
                params.blur_center[2]=i->values[0]/10000.f;
            } else if (i->opcode == 175) {
                params.saturation[0]=i->values[0]/10000.f;
                params.saturation[1]=i->values[1]/10000.f;
            } else if ((i->opcode == 176 || i->opcode == 184)) {
                const int order=i->values[0];
                if (order < 0 || order >= 3) continue;
                params.flare_native[order]=i->opcode==184?float(1+(i->values[15]!=0?2:0)):0.f;
                params.flare_options[order][0]=static_cast<float>(i->values[1]);
                params.flare_options[order][1]=static_cast<float>(i->values[3]);
                params.flare_options[order][2]=static_cast<float>(i->values[2]);
                for (int j=0;j<3;++j) params.flare_color[order][j]=i->values[4+j]/10000.f;
                for (int j=0;j<3;++j) params.flare_position[order][j]=i->values[7+j]/10000.f;
                params.flare_shape[order][0]=i->values[10]/10000.f;
                params.flare_shape[order][1]=i->values[11]/10000.f;
                params.flare_shape[order][2]=i->values[12]/10000.f;
                params.flare_shape[order][3]=i->values[13]/10000.f;
                params.flare_options[order][3]=i->values[14]/10000.f;
            } else if (i->opcode == 177) {
                params.vignette_color[3]=static_cast<float>(i->values[0]);
                for (int j=0;j<3;++j) params.vignette_color[j]=i->values[j+1]/10000.f;
                params.vignette_params[0]=i->values[4]/10000.f;
                params.vignette_params[1]=i->values[5]/10000.f;
                params.vignette_params[2]=i->values[6]/10000.f;
                params.vignette_params[3]=i->values[7]/10000.f;
                params.vignette_shape[0]=i->values[8]/10000.f;
            }
        }
    }
    return params;
}

bool active_params(const Params& params) {
    for(const auto& c:params.chroma)if(std::abs(c[0])>0.f || std::abs(c[1])>0.f || (params.chroma[0][3]!=0.f && std::abs(c[2])>0.f))return true;
    return params.lut_options[0][1]>0.f || params.lut_options[1][1]>0.f || params.distortion[0]>.0f || params.flags[0] || params.flags[1] || params.blur[0] > .001f
        || params.solarization[0]>0 || params.blur_center[2] > .001f || params.saturation[1] > .001f
        || std::abs(params.saturation[0] - 1.0f) > .001f
        || params.flare_options[0][0] || params.flare_options[1][0] || params.flare_options[2][0]
        || params.vignette_color[3] > .5f;
}


#include "dof.inc"
#ifdef DECO_TEST
#include "cam_deco.inc"
#else
#include "render_bridge.inc"
#endif
#include "overlay_scope.inc"
#include "mesh_native.inc"
#include "dof_hook.inc"
#include "pv_lifecycle.inc"

// Kept for ABI compatibility. All Sekai effects now share the tone-map bridge
// and execute BEFORE native SCENE_FADE; never paint over the final faded scene.
extern "C" __declspec(dllexport) void SekaiPostEffectsRender(ID3D11DeviceContext*,ID3D11RenderTargetView*,int,std::int64_t){}
extern "C" __declspec(dllexport) ID3D11ShaderResourceView* SekaiPostEffectsPrepareFlare(ID3D11DeviceContext*,int,std::int64_t){return nullptr;}

extern "C" __declspec(dllexport) bool SekaiPostEffectsSupportsCommand(int id){return id==191 || id==190 || id==168 || id==178 || id==179 || id==181 || id==183 || id==184 || id==185;}



