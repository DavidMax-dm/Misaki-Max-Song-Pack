// Original Sekai/Live/MeshFlarePara, APK 0f8c00cc... GLES programs1/2.
// Controller recovered from IL2CPP 52B0830; Quad10210 from builtin resources.
#include <DirectXMath.h>
std::atomic<bool> mm_mesh_active{false};
struct MmMeshCamera {float view[16]{},vp[16]{},fov{};bool valid{};};
MmMeshCamera mm_mesh_camera;
ID3D11ShaderResourceView* mm_native_hdr{};
MmDofTarget mm_mesh_hdr,mm_mesh_post;
void mm_capture_mesh_camera(void* camera){
    mm_mesh_camera.valid=false;if(!camera)return;
    auto b=static_cast<unsigned char*>(camera);
    memcpy(mm_mesh_camera.view,b+0x34,48);mm_mesh_camera.view[15]=1;
    memcpy(mm_mesh_camera.vp,b+0xA4,64);mm_mesh_camera.fov=*reinterpret_cast<float*>(b+0x24);
    mm_mesh_camera.valid=std::isfinite(mm_mesh_camera.fov)&&mm_mesh_camera.fov>0&&mm_mesh_camera.fov<3.141593f;
}
bool mm_has_native_flare(const Params& p){for(int i=0;i<3;++i)if(p.flare_native[i]>.5f&&p.flare_options[i][0]>.5f)return true;return false;}
struct alignas(16) MmMeshConstants {
    float objectToWorld[16],viewProjection[16],color[4],tiling[4],depthMap[4],options[4];
};
const char* kMeshNativeHlsl=R"HLSL(
cbuffer Mesh:register(b0){row_major float4x4 ObjectToWorld;row_major float4x4 ViewProjection;float4 Color;float4 Tiling;float4 DepthMap;float4 Options;};
Texture2D Flare:register(t0);Texture2D SceneDepth:register(t1);SamplerState TextureSampler:register(s0);
struct V{float4 position:SV_Position;float2 uv:TEXCOORD0;};
V VS(uint id:SV_VertexID){
    // Original builtin Quad triangles0,3,1 and3,0,2, reflected into DIVA -X,Y,Z.
    const float3 xy[6]={float3(-.5,-.5,-3.0616168005906746e-17),float3(.5,.5,3.0616168005906746e-17),float3(.5,-.5,-3.0616168005906746e-17),float3(.5,.5,3.0616168005906746e-17),float3(-.5,-.5,-3.0616168005906746e-17),float3(-.5,.5,3.0616168005906746e-17)};
    V o;float4 world=mul(ObjectToWorld,float4(xy[id],1));
    o.position=mul(ViewProjection,world);o.uv=(xy[id].xy+.5)*Tiling.xy;return o;
}
float4 PS(V i):SV_Target {
    if(Options.x>.5){
        uint w,h;SceneDepth.GetDimensions(w,h);
        uint2 pixel=min(uint2(i.position.xy*DepthMap.xy*float2(w,h)),uint2(w-1,h-1));
        // Unity LessEqual maps to GreaterEqual with MM+'s reversed-Z.
        if(i.position.z<SceneDepth.Load(int3(pixel,0)).r)discard;
    }
    float4 texel=Flare.Sample(TextureSampler,float2(i.uv.x,1-i.uv.y));
    if(Options.y==4){
        // Original MULTIPLY_BLEND keyword is enabled ONLY for mode4.
        float4 value=float4(texel.rgb*Color.rgb-1,texel.a-1);
        return texel.aaaa*value+float4(1,1,1,1);
    }
    return float4(texel.rgb*Color.rgb,texel.a);
}
)HLSL";
std::map<int,ID3D11ShaderResourceView*> meshAssets;
void mm_reset_flare_textures(){
    for(auto& [i,v]:meshAssets)drop(v);
    meshAssets.clear();
}
ID3D11ShaderResourceView* mm_load_original_mips(ID3D11Device* device,const std::filesystem::path& path){
    AssetInput input(path);auto& f=input.stream;if(!f)return nullptr;
    char magic[8]{};unsigned w{},h{},n{};f.read(magic,8);f.read(reinterpret_cast<char*>(&w),4);f.read(reinterpret_cast<char*>(&h),4);f.read(reinterpret_cast<char*>(&n),4);
    if(!f||memcmp(magic,"PJSKMIP1",8)||!w||!h||w>4096||h>4096||!n||n>13)return nullptr;
    unsigned maxMips=1;for(unsigned dim=std::max(w,h);dim>1;dim>>=1)++maxMips;if(n>maxMips)return nullptr;
    std::vector<std::vector<unsigned char>> pixels(n);std::vector<D3D11_SUBRESOURCE_DATA> init(n);
    for(unsigned i=0;i<n;++i){unsigned width=std::max(1u,w>>i),height=std::max(1u,h>>i);pixels[i].resize(size_t(width)*height*4);f.read(reinterpret_cast<char*>(pixels[i].data()),pixels[i].size());if(!f)return nullptr;init[i].pSysMem=pixels[i].data();init[i].SysMemPitch=width*4;}
    char extra;if(f.read(&extra,1))return nullptr;
    // APK PlayerSettings.ActiveColorSpace=Gamma: no invented sRGB transform.
    D3D11_TEXTURE2D_DESC td{};td.Width=w;td.Height=h;td.MipLevels=n;td.ArraySize=1;td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.SampleDesc.Count=1;td.Usage=D3D11_USAGE_IMMUTABLE;td.BindFlags=D3D11_BIND_SHADER_RESOURCE;
    ID3D11Texture2D* texture{};ID3D11ShaderResourceView* view{};
    if(SUCCEEDED(device->CreateTexture2D(&td,init.data(),&texture)))device->CreateShaderResourceView(texture,nullptr,&view);drop(texture);return view;
}
ID3D11VertexShader* mm_mesh_vs{};ID3D11PixelShader* mm_mesh_ps{};ID3D11Buffer* mm_mesh_cb{};
// Keep the native tone-map shader intact. A GPU-only CB copy disables its fade
// during the first pass, then the native fade expression is applied after mesh.
const char* kMeshToneBridgeHlsl=R"HLSL(
cbuffer Native:register(b0){float4 Words[7];};
RWByteAddressBuffer NeutralConstants:register(u0);
[numthreads(7,1,1)]void NeutralFade(uint3 id:SV_DispatchThreadID){
 float4 value=Words[id.x];if(id.x==1)value.w=0;
 NeutralConstants.Store4(id.x*16,asuint(value));
}
)HLSL";
const char* kMeshNativeFadeHlsl=R"HLSL(
cbuffer ToneMap:register(b1){float4 Exposure;float4 Fade;float4 ToneScale;float4 ToneOffset;float4 Texcoords[3];};
Texture2D Scene:register(t0);SamplerState Linear:register(s0);
struct V{float4 position:SV_Position;float2 uv:TEXCOORD0;};
float4 PS(V i):SV_Target{
 float4 value=Scene.Sample(Linear,i.uv);
 if(Fade.w>0){
  if(ToneScale.w==0)value.rgb=lerp(value.rgb,Fade.rgb,Fade.w);
  else if(ToneScale.w==2)value.rgb+=Fade.rgb;
  else value.rgb*=Fade.rgb;
 }
 return value;
}
)HLSL";
ID3D11ComputeShader* mm_mesh_neutral_cs{};
ID3D11PixelShader* mm_mesh_fade_ps{};
ID3D11Buffer *mm_mesh_neutral_cb{},*mm_mesh_neutral_raw{};
ID3D11UnorderedAccessView* mm_mesh_neutral_uav{};
ID3D11RasterizerState* mm_mesh_raster{};ID3D11BlendState* mm_mesh_blends[6]{};ID3D11Device* mm_mesh_device{};
void mm_mesh_reset(){overlay_scope::clear();mm_mesh_hdr.clear();mm_mesh_post.clear();mm_reset_flare_textures();drop(mm_mesh_vs);drop(mm_mesh_ps);drop(mm_mesh_cb);drop(mm_mesh_raster);drop(mm_mesh_neutral_cs);drop(mm_mesh_fade_ps);drop(mm_mesh_neutral_cb);drop(mm_mesh_neutral_raw);drop(mm_mesh_neutral_uav);for(auto& b:mm_mesh_blends)drop(b);drop(mm_mesh_device);}
bool mm_mesh_init(ID3D11Device* d){
    if(mm_mesh_device==d&&mm_mesh_vs&&mm_mesh_ps)return true;mm_mesh_reset();
    auto compile=[&](const char* entry,const char* profile,ID3DBlob** b){ID3DBlob* errors{};auto hr=D3DCompile(kMeshNativeHlsl,strlen(kMeshNativeHlsl),nullptr,nullptr,nullptr,entry,profile,0,0,b,&errors);drop(errors);return SUCCEEDED(hr);};
    ID3DBlob* b{};if(!compile("VS","vs_5_0",&b))return false;
    auto hr=d->CreateVertexShader(b->GetBufferPointer(),b->GetBufferSize(),nullptr,&mm_mesh_vs);drop(b);if(FAILED(hr))return false;
    if(!compile("PS","ps_5_0",&b))return false;hr=d->CreatePixelShader(b->GetBufferPointer(),b->GetBufferSize(),nullptr,&mm_mesh_ps);drop(b);if(FAILED(hr))return false;
    D3D11_BUFFER_DESC cb{};cb.ByteWidth=sizeof(MmMeshConstants);cb.Usage=D3D11_USAGE_DEFAULT;cb.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
    if(FAILED(d->CreateBuffer(&cb,nullptr,&mm_mesh_cb)))return false;
    // Unity Cull Back with the -X,Y,Z handedness adapter. ZClip=False / ZWrite=False.
    D3D11_RASTERIZER_DESC raster{};raster.FillMode=D3D11_FILL_SOLID;raster.CullMode=D3D11_CULL_BACK;raster.FrontCounterClockwise=FALSE;raster.DepthClipEnable=FALSE;
    if(FAILED(d->CreateRasterizerState(&raster,&mm_mesh_raster)))return false;
    const D3D11_BLEND src[]{D3D11_BLEND_ONE,D3D11_BLEND_ONE,D3D11_BLEND_SRC_ALPHA,D3D11_BLEND_SRC_ALPHA,D3D11_BLEND_DEST_COLOR,D3D11_BLEND_DEST_COLOR};
    // IL2CPP SetBlendModePropertyBlock tables: src 0x1E92D98, dst 0x1E92D80.
    // Unity value 2 is DstColor (SrcColor is 3): MultiplyAdd uses DstColor
    // for BOTH factors, producing src*dst + dst*dst, not 2*src*dst.
    const D3D11_BLEND dst[]{D3D11_BLEND_ZERO,D3D11_BLEND_ONE,D3D11_BLEND_ONE,D3D11_BLEND_INV_SRC_ALPHA,D3D11_BLEND_ZERO,D3D11_BLEND_DEST_COLOR};
    for(int i=0;i<6;++i){D3D11_BLEND_DESC bd{};auto& r=bd.RenderTarget[0];r.BlendEnable=TRUE;r.SrcBlend=src[i];r.DestBlend=dst[i];r.BlendOp=D3D11_BLEND_OP_ADD;r.SrcBlendAlpha=D3D11_BLEND_ONE;r.DestBlendAlpha=D3D11_BLEND_ZERO;r.BlendOpAlpha=D3D11_BLEND_OP_ADD;r.RenderTargetWriteMask=7;if(FAILED(d->CreateBlendState(&bd,&mm_mesh_blends[i])))return false;}
    ID3DBlob* code{};ID3DBlob* errors{};
    hr=D3DCompile(kMeshToneBridgeHlsl,strlen(kMeshToneBridgeHlsl),nullptr,nullptr,nullptr,"NeutralFade","cs_5_0",0,0,&code,&errors);drop(errors);
    if(FAILED(hr))return false;hr=d->CreateComputeShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,&mm_mesh_neutral_cs);drop(code);if(FAILED(hr))return false;
    hr=D3DCompile(kMeshNativeFadeHlsl,strlen(kMeshNativeFadeHlsl),nullptr,nullptr,nullptr,"PS","ps_5_0",0,0,&code,&errors);drop(errors);
    if(FAILED(hr))return false;hr=d->CreatePixelShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,&mm_mesh_fade_ps);drop(code);if(FAILED(hr))return false;
    D3D11_BUFFER_DESC neutral{};neutral.ByteWidth=112;neutral.Usage=D3D11_USAGE_DEFAULT;neutral.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
    if(FAILED(d->CreateBuffer(&neutral,nullptr,&mm_mesh_neutral_cb)))return false;
    neutral.BindFlags=D3D11_BIND_UNORDERED_ACCESS;neutral.MiscFlags=D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
    if(FAILED(d->CreateBuffer(&neutral,nullptr,&mm_mesh_neutral_raw)))return false;
    D3D11_UNORDERED_ACCESS_VIEW_DESC uav{};uav.Format=DXGI_FORMAT_R32_TYPELESS;uav.ViewDimension=D3D11_UAV_DIMENSION_BUFFER;uav.Buffer.NumElements=28;uav.Buffer.Flags=D3D11_BUFFER_UAV_FLAG_RAW;
    if(FAILED(d->CreateUnorderedAccessView(mm_mesh_neutral_raw,&uav,&mm_mesh_neutral_uav)))return false;
    mm_mesh_device=d;d->AddRef();return true;
}
MmMeshConstants mm_mesh_constants(const Params& p,int slot,unsigned w,unsigned h){
    using namespace DirectX;MmMeshConstants c{};
    float position[3];memcpy(position,p.flare_position[slot],12);bool zTest=p.flare_native[slot]>2;
    if(zTest){position[0]=-position[0];}else{
        // Original 52B0C3C adds nearClipPlane to DISTANCE=.1 before
        // both Perspective/ViewportMatrix and near-plane unprojection.
        float tanHalf=std::tan(mm_mesh_camera.fov*.5f);
        // PJSK_NEAR overrides only imported effect projection. Native depth
        // decoding below still uses MM+ near/far for its actual depth texture.
        float nearClip=p.pjsk_near[0]>0?p.pjsk_near[0]:mm_near;
        float distance=.1f+(std::isfinite(nearClip)&&nearClip>0?nearClip:0.f);
        XMFLOAT4X4 v;memcpy(&v,mm_mesh_camera.view,64);auto inv=XMMatrixTranspose(XMMatrixInverse(nullptr,XMLoadFloat4x4(&v)));
        auto point=XMVector4Transform(XMVectorSet((position[0]*.02f-1)*distance*tanHalf*float(w)/h,(position[1]*.02f-1)*distance*tanHalf,-distance,1),inv);
        XMFLOAT4 value;XMStoreFloat4(&value,point);position[0]=value.x/value.w;position[1]=value.y/value.w;position[2]=value.z/value.w;
    }
    float scale=.1f*2*std::tan(mm_mesh_camera.fov*.5f)*.1f;
    float sx=scale*p.flare_shape[slot][0],sy=scale*p.flare_shape[slot][1];
    float theta=p.flare_shape[slot][2]*.017453292519943295f,co=std::cos(theta),si=std::sin(theta);
    // SetupParentTransform(52AF77C) parents the controller to targetCamera,
    // then resets its LOCAL rotation. Theta is LOCAL Z, not world Z.
    // Native view rows are camera Right/Up/Back; Unity forward maps to -Back.
    for(int row=0;row<3;++row){
        float right=mm_mesh_camera.view[row],up=mm_mesh_camera.view[4+row],back=mm_mesh_camera.view[8+row];
        c.objectToWorld[row*4]=(right*co+up*si)*sx;
        c.objectToWorld[row*4+1]=(-right*si+up*co)*sy;
        c.objectToWorld[row*4+2]=-back;
        c.objectToWorld[row*4+3]=position[row];
    }
    c.objectToWorld[15]=1;
    memcpy(c.viewProjection,mm_mesh_camera.vp,64);
    for(int i=0;i<3;++i)c.color[i]=p.flare_color[slot][i]<.001f?0:p.flare_color[slot][i];
    c.tiling[0]=p.flare_shape[slot][3];c.tiling[1]=p.flare_options[slot][3];
    c.depthMap[0]=mm_depth_uv[0]/w;c.depthMap[1]=mm_depth_uv[1]/h;c.options[0]=zTest?1.f:0.f;c.options[1]=p.flare_options[slot][1];return c;
}
ID3D11ShaderResourceView* mesh_asset(ID3D11Device* d,int index){
    auto [it,fresh]=meshAssets.try_emplace(index,nullptr);
    if(fresh){
        auto path=flare_paths[index];path+=L".pjskmips";
        std::error_code ec;
        if(queuedBytes.contains(path)||std::filesystem::exists(path,ec))it->second=mm_load_original_mips(d,path);
        if(!it->second)it->second=load_png(d,flare_paths[index]);
    }
    return it->second;
}
void warm_assets(ID3D11Device* d){
    if(events.empty()||!ensure_shaders(d)||!mm_mesh_init(d))return;
    for(int i=0;i<int(lut_paths.size());++i)
        if(!lut_paths[i].empty()&&!lut_views.contains(i))lut_views[i]=load_lut(d,lut_paths[i]);
    bool dof=false,overlay=false;
    for(const auto& e:events){
        const auto& v=e.values;
        if(e.opcode==181&&v[0])dof=true;
        if(e.opcode==171)overlay=true;
        if(e.opcode==179&&v[1]>=0&&size_t(v[1])<lut_paths.size()&&!lut_views.contains(v[1]))
            lut_views[v[1]]=load_lut(d,lut_paths[v[1]]);
        int i=-1;
        if((e.opcode==176||e.opcode==184)&&v[1])i=v[2];
        if(e.opcode==178&&v[3])i=v[4];
        if(i<0||size_t(i)>=flare_paths.size()||flare_paths[i].empty())continue;
        if(e.opcode==184)mesh_asset(d,i);
        else if(!noise_views.contains(i))noise_views[i]=load_png(d,flare_paths[i]);
    }
    for(int i=0;i<int(flare_paths.size());++i)
        if(!flare_paths[i].empty()&&!meshAssets.contains(i)&&!noise_views.contains(i))
            noise_views[i]=load_png(d,flare_paths[i]);
    if(dof)mm_dof_init(d);
    if(overlay)overlay_scope::prepare(d);
}
void prepare_assets(IDXGISwapChain* chain){
    if(!chain)return;
    int pv=pendingAssets.exchange(0);
    if(!pv)return;
    std::lock_guard guard(mutex);
    if(pv<0){
        if(loaded_pv!=-pv)return;
        mm_reset_flare_textures();
        for(auto& [i,l]:lut_views)drop(l.view);
        lut_views.clear();
        for(auto& [i,v]:noise_views)drop(v);
        noise_views.clear();
        loaded_pv=-1;
        return;
    }
    ID3D11Device* d{};
    if(FAILED(chain->GetDevice(IID_PPV_ARGS(&d))) || !d){
        // Never replace an unload or another song waiting on the render thread.
        unsigned budget=assetRetries.load();
        int empty=0;
        if(budget && mm_pv_session.allows(pv) &&
           assetRetries.compare_exchange_strong(budget,budget-1))
            pendingAssets.compare_exchange_strong(empty,pv);
        else if(!budget) OutputDebugStringA("[Sekai] no device for preloading, using on-demand assets.");
        return;
    }
    try{load_events_for_pv(pv);warm_assets(d);}
    catch(...){OutputDebugStringA("[Sekai] preloading failed, using on-demand assets.");}
    drop(d);
}
bool mm_draw_native_flare(ID3D11DeviceContext* ctx,ID3D11RenderTargetView* target,const Params& p,unsigned w,unsigned h){
    if(!mm_has_native_flare(p)||!mm_mesh_camera.valid)return false;
    ID3D11Device* d{};ctx->GetDevice(&d);if(!d||!mm_mesh_init(d)){drop(d);return false;}
    MmDofState saved(ctx);ID3D11Buffer* vsCb{};ctx->VSGetConstantBuffers(0,1,&vsCb);
    ctx->OMSetRenderTargets(1,&target,nullptr);ctx->OMSetDepthStencilState(depth_state,0);ctx->RSSetState(mm_mesh_raster);
    D3D11_VIEWPORT viewport{0,0,float(w),float(h),0,1};ctx->RSSetViewports(1,&viewport);
    ctx->IASetInputLayout(nullptr);ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ctx->VSSetShader(mm_mesh_vs,nullptr,0);ctx->PSSetShader(mm_mesh_ps,nullptr,0);ctx->GSSetShader(nullptr,nullptr,0);ctx->HSSetShader(nullptr,nullptr,0);ctx->DSSetShader(nullptr,nullptr,0);
    ctx->VSSetConstantBuffers(0,1,&mm_mesh_cb);ctx->PSSetConstantBuffers(0,1,&mm_mesh_cb);ctx->PSSetSamplers(0,1,&noise_sampler);
    bool rendered=false;
    // IL2CPP Setup assigns queues3003,3002,3001: draw slot2 first.
    for(int slot=2;slot>=0;--slot){
        if(p.flare_native[slot]<.5f||p.flare_options[slot][0]<.5f)continue;
        int index=int(p.flare_options[slot][2]),mode=int(p.flare_options[slot][1]);if(index<0||size_t(index)>=flare_paths.size()||mode<0||mode>5)continue;
        if(p.flare_native[slot]>2&&(!mm_native_depth||mm_depth_uv[0]<=0||mm_depth_uv[1]<=0))continue;
        auto* flareView=flare_paths[index].empty()?flare_source[slot]:mesh_asset(d,index);
        if(!flareView)continue;
        auto constants=mm_mesh_constants(p,slot,w,h);ctx->UpdateSubresource(mm_mesh_cb,0,nullptr,&constants,0,0);
        ID3D11ShaderResourceView* views[]{flareView,mm_native_depth};ctx->PSSetShaderResources(0,2,views);
        ctx->OMSetBlendState(mm_mesh_blends[mode],nullptr,0xffffffff);ctx->Draw(6,0);rendered=true;
    }
    ctx->VSSetConstantBuffers(0,1,&vsCb);drop(vsCb);drop(d);return rendered;
}

// Supersedes the old HDR-input replacement. Mesh colors are authored in PJSK's
// Gamma project; injecting them before MM+ exposure/tone mapping amplifies them.
// The bridge now renders native tone mapping once, then the original mesh blend,
// then native SCENE_FADE. No CPU readback, strength multiplier or gamma guess.
extern "C" __declspec(dllexport) ID3D11ShaderResourceView* SekaiPostEffectsPrepareHdr(ID3D11DeviceContext*,int,std::int64_t){return nullptr;}
bool allow_camera_dof(const Params& effects,bool mainHdr){
    return mainHdr || effects.dof_extra[2]<.5f;
}
extern "C" __declspec(dllexport) bool SekaiPostEffectsRenderToneMapped(
    ID3D11DeviceContext* ctx,int pv,std::int64_t time,UINT vertexCount,UINT startVertex){
    const int heldPv=current_pv.load(std::memory_order_acquire);
    if(mm_pv_session.ending(heldPv)){pv=heldPv;time=current_time_ns.load(std::memory_order_acquire);}
    if(!mm_pv_session.allows(pv)||!ctx||vertexCount!=4)return false;
    // Reject ordinary UI before scanning/evaluating the entire DSC. Color-only
    // effects must not depend on a camera/depth hook firing in this PV.
    ID3D11ShaderResourceView* input{};ctx->PSGetShaderResources(0,1,&input);if(!input)return false;
    ID3D11Resource *sourceResource{},*expectedResource{};input->GetResource(&sourceResource);drop(input);
    if(mm_native_hdr)mm_native_hdr->GetResource(&expectedResource);
    bool matches=expectedResource&&sourceResource==expectedResource;drop(expectedResource);
    ID3D11Texture2D* source{};if(sourceResource)sourceResource->QueryInterface(__uuidof(ID3D11Texture2D),reinterpret_cast<void**>(&source));drop(sourceResource);
    if(!source)return false;D3D11_TEXTURE2D_DESC sd{};source->GetDesc(&sd);drop(source);
    if(sd.Format!=DXGI_FORMAT_R16G16B16A16_FLOAT&&sd.Format!=DXGI_FORMAT_R32G32B32A32_FLOAT)return false;
    if(!matches){
        // Native ToneMap t2 is its exposure/tone response table (both real
        // 70221 captures: 512x1 R16G16_FLOAT). No arbitrary HDR/UI pass fallback.
        ID3D11ShaderResourceView* table{};ctx->PSGetShaderResources(2,1,&table);
        ID3D11Resource* resource{};if(table)table->GetResource(&resource);drop(table);
        ID3D11Texture2D* texture{};if(resource)resource->QueryInterface(__uuidof(ID3D11Texture2D),reinterpret_cast<void**>(&texture));drop(resource);
        D3D11_TEXTURE2D_DESC desc{};if(texture)texture->GetDesc(&desc);drop(texture);
        if(desc.Width!=512||desc.Height!=1||desc.Format!=DXGI_FORMAT_R16G16_FLOAT||desc.SampleDesc.Count!=1)return false;
    }
    ID3D11RenderTargetView* target{};ctx->OMGetRenderTargets(1,&target,nullptr);
    ID3D11Resource* targetResource{};if(target)target->GetResource(&targetResource);
    ID3D11Texture2D* targetTexture{};if(targetResource)targetResource->QueryInterface(__uuidof(ID3D11Texture2D),reinterpret_cast<void**>(&targetTexture));drop(targetResource);
    D3D11_TEXTURE2D_DESC td{};if(targetTexture)targetTexture->GetDesc(&td);drop(targetTexture);
    UINT count=1;D3D11_VIEWPORT viewport{};ctx->RSGetViewports(&count,&viewport);
    ID3D11Buffer* nativeCb{};ctx->PSGetConstantBuffers(1,1,&nativeCb);D3D11_BUFFER_DESC cbd{};if(nativeCb)nativeCb->GetDesc(&cbd);
    bool toneMap=target&&nativeCb&&cbd.ByteWidth>=112
        &&(sd.Format==DXGI_FORMAT_R16G16B16A16_FLOAT||sd.Format==DXGI_FORMAT_R32G32B32A32_FLOAT)
        &&td.Format==DXGI_FORMAT_R8G8B8A8_UNORM
        &&sd.Width==td.Width&&sd.Height==td.Height&&viewport.Width==float(td.Width)&&viewport.Height==float(td.Height)
        &&sd.SampleDesc.Count==1&&sd.MipLevels==1&&sd.ArraySize==1;
    if(!toneMap){drop(nativeCb);drop(target);return false;}
    cam_deco::gpu_install(ctx);
    cam_deco::capture_marker(ctx);
    auto params=evaluate_params(pv,time,true);
    auto effects=evaluate_params(pv,time,false);
    const bool useMesh=mm_has_native_flare(params)&&mm_mesh_camera.valid;
    // SUB_DOF(0) limits the depth-dependent pass to the captured main HDR.
    const bool useDof=allow_camera_dof(effects,matches)&&mm_dof_enabled(effects)&&mm_native_depth&&mm_depth_uv[0]>0&&mm_depth_uv[1]>0;
    Params legacy=params;for(int slot=0;slot<3;++slot)if(params.flare_native[slot]>.5f)legacy.flare_options[slot][0]=0;
    if(!useMesh&&!useDof&&!active_params(legacy)&&!active_params(effects)){drop(nativeCb);drop(target);return false;}
    ID3D11Device* device{};ctx->GetDevice(&device);
    bool ready=ensure_shaders(device)&&mm_mesh_init(device)&&mm_dof_target(device,mm_mesh_hdr,td.Width,td.Height);
    drop(device);if(!ready){drop(nativeCb);drop(target);return false;}
    {
        MmDofState saved(ctx);
        ID3D11ComputeShader* oldCs{};ID3D11Buffer* oldCsCb{};ID3D11UnorderedAccessView* oldUav{};
        ctx->CSGetShader(&oldCs,nullptr,nullptr);ctx->CSGetConstantBuffers(0,1,&oldCsCb);ctx->CSGetUnorderedAccessViews(0,1,&oldUav);
        ctx->CSSetShader(mm_mesh_neutral_cs,nullptr,0);ctx->CSSetConstantBuffers(0,1,&nativeCb);ctx->CSSetUnorderedAccessViews(0,1,&mm_mesh_neutral_uav,nullptr);ctx->Dispatch(1,1,1);
        ctx->CSSetUnorderedAccessViews(0,1,&oldUav,nullptr);ctx->CSSetConstantBuffers(0,1,&oldCsCb);ctx->CSSetShader(oldCs,nullptr,0);
        drop(oldCs);drop(oldCsCb);drop(oldUav);ctx->CopyResource(mm_mesh_neutral_cb,mm_mesh_neutral_raw);
        // The game's own PS/VS, tone table, exposure, bloom and other inputs.
        ctx->OMSetRenderTargets(1,&mm_mesh_hdr.rtv,nullptr);ctx->PSSetConstantBuffers(1,1,&mm_mesh_neutral_cb);ctx->Draw(vertexCount,startVertex);
        ID3D11Resource* decoSource{};if(mm_native_hdr)mm_native_hdr->GetResource(&decoSource);
        bool preserveDeco=cam_deco::prepare(ctx,decoSource,mm_mesh_hdr.texture,td.Width,td.Height,vertexCount,startVertex);drop(decoSource);
        ctx->PSSetConstantBuffers(1,1,&nativeCb);
        const bool overlayRequested=effects.flags[0]>.5f && effects.flags[0]<1.5f;
        bool overlayReady=false;
        if(overlayRequested){ID3D11Device* d{};ctx->GetDevice(&d);overlayReady=overlay_scope::begin(d,ctx,mm_mesh_hdr.texture,td.Width,td.Height);drop(d);}
        if(useMesh)mm_draw_native_flare(ctx,mm_mesh_hdr.rtv,params,td.Width,td.Height);
        if(active_params(legacy))composite(ctx,mm_mesh_hdr.rtv,legacy,true);
        // Incident Light is another coverage layer. Other post effects retain their ordinary scope.
        if(effects.flags[1]>.5f){Params incidentOnly{};incidentOnly.saturation[0]=1;memcpy(incidentOnly.incident,effects.incident,sizeof(effects.incident));memcpy(incidentOnly.ipos,effects.ipos,sizeof(effects.ipos));incidentOnly.flags[1]=effects.flags[1];incidentOnly.flags[3]=effects.flags[3];composite(ctx,mm_mesh_hdr.rtv,incidentOnly);}
        if(overlayReady)overlay_scope::resolve(ctx,mm_mesh_hdr,effects,td.Width,td.Height);
        if (effects.flags[0]<1.5f) effects.flags[0]=0;
        effects.flags[1]=0;
        if(useDof){
            ID3D11Device* d{};ctx->GetDevice(&d);
            bool ready=mm_dof_target(d,mm_mesh_post,td.Width,td.Height);drop(d);
            if(ready&&mm_apply_dof(ctx,mm_mesh_hdr.srv,mm_native_depth,mm_mesh_post.rtv,td.Width,td.Height,mm_near,mm_far,effects,mm_depth_uv[0],mm_depth_uv[1]))std::swap(mm_mesh_hdr,mm_mesh_post);
        }
        if(active_params(effects))composite(ctx,mm_mesh_hdr.rtv,effects);
        if(preserveDeco)cam_deco::restore(ctx,mm_mesh_hdr.rtv);
        // Apply only the original native fade, after flare, before final scene/UI.
        ctx->OMSetRenderTargets(1,&target,nullptr);ctx->IASetInputLayout(nullptr);ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ctx->VSSetShader(vertex_shader,nullptr,0);ctx->PSSetShader(mm_mesh_fade_ps,nullptr,0);ctx->GSSetShader(nullptr,nullptr,0);ctx->HSSetShader(nullptr,nullptr,0);ctx->DSSetShader(nullptr,nullptr,0);
        ctx->RSSetState(raster_state);ctx->OMSetDepthStencilState(depth_state,0);ctx->OMSetBlendState(blend_state,nullptr,~0u);
        ctx->PSSetSamplers(0,1,&sampler);ctx->PSSetShaderResources(0,1,&mm_mesh_hdr.srv);ctx->Draw(3,0);
    }
    ctx->PSSetConstantBuffers(1,1,&nativeCb);drop(nativeCb);drop(target);return true;
}
