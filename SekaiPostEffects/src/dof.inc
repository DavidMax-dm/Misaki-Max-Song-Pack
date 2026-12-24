// D3D11 port of Sekai V2 DoF. Original nine fragment bodies are generated.
#include "dof_shaders.inc"
Params evaluate_params(int,std::int64_t,bool);
struct MmDofTarget {
    ID3D11Texture2D* texture{}; ID3D11RenderTargetView* rtv{}; ID3D11ShaderResourceView* srv{};
    unsigned w{},h{}; DXGI_FORMAT format{};
    void clear(){drop(srv);drop(rtv);drop(texture);w=h=0;}
};
MmDofTarget mm_coc,mm_depth,mm_bg,mm_fg,mm_bg_low,mm_fg_low,mm_tmp,mm_tmp_low,mm_alpha,mm_alpha_low;
ID3D11Device* mm_dof_device{};
ID3D11PixelShader* mm_dof_ps[9]{};
ID3D11PixelShader* mm_depth_ps{};
ID3D11Buffer* mm_dof_cb{};
ID3D11BlendState* mm_dof_rgb{};
ID3D11ShaderResourceView* mm_native_depth{};
std::atomic<bool> mm_dof_active{false};
float mm_near{},mm_far{};
float mm_depth_uv[2]{1,1};
bool mm_dof_enabled(const Params& p){return p.dof[0]>.5f&&p.dof[3]>.00001f;}
void mm_dof_reset(){
    for(auto* t:{&mm_coc,&mm_depth,&mm_bg,&mm_fg,&mm_bg_low,&mm_fg_low,&mm_tmp,&mm_tmp_low,&mm_alpha,&mm_alpha_low})t->clear();
    for(auto& p:mm_dof_ps)drop(p);drop(mm_depth_ps);drop(mm_dof_cb);drop(mm_dof_rgb);drop(mm_dof_device);
}
bool mm_dof_init(ID3D11Device* d){
    if(mm_dof_device!=d)mm_dof_reset();
    if(mm_depth_ps)return true;
    auto compile=[&](const char* s,ID3D11PixelShader** p){ID3DBlob *b{},*e{};HRESULT hr=D3DCompile(s,strlen(s),nullptr,nullptr,nullptr,"PS","ps_5_0",D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&b,&e);
        if(SUCCEEDED(hr))hr=d->CreatePixelShader(b->GetBufferPointer(),b->GetBufferSize(),nullptr,p);
        drop(b);drop(e);return SUCCEEDED(hr);};
    for(int i=0;i<9;++i)if(!compile(kMmDofShaders[i],&mm_dof_ps[i])){mm_dof_reset();return false;}
    const char* depth=R"HLSL(Texture2D depthTex:register(t0);SamplerState linearClamp:register(s0);
cbuffer DofConstants:register(b0){float2 offsets;float2 invSize;float4 depthParams;float4 lens;};
float4 PS(float4 position:SV_Position,float2 uv:TEXCOORD0):SV_Target{
uint w,h;depthTex.GetDimensions(w,h);float z=depthTex.Load(int3(min(uint2(uv*lens.yz*float2(w,h)),uint2(w-1,h-1)),0)).r;
float inverseDepth=(depthParams.x+z*depthParams.y)*lens.x;
return float4((clamp((1-depthParams.z*inverseDepth)*depthParams.w,-1,1)+1)*.5,0,0,1);})HLSL";
    if(!compile(depth,&mm_depth_ps)){mm_dof_reset();return false;}
    D3D11_BUFFER_DESC bd{};bd.ByteWidth=48;bd.Usage=D3D11_USAGE_DEFAULT;bd.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
    if(FAILED(d->CreateBuffer(&bd,nullptr,&mm_dof_cb))){mm_dof_reset();return false;}
    D3D11_BLEND_DESC blend{};blend.RenderTarget[0].RenderTargetWriteMask=7;
    if(FAILED(d->CreateBlendState(&blend,&mm_dof_rgb))){mm_dof_reset();return false;}
    mm_dof_device=d;d->AddRef();return true;
}
bool mm_dof_target(ID3D11Device* d,MmDofTarget& t,unsigned w,unsigned h){
    if(t.texture&&t.w==w&&t.h==h)return true;t.clear();
    D3D11_TEXTURE2D_DESC td{};td.Width=w;td.Height=h;td.MipLevels=td.ArraySize=1;td.SampleDesc.Count=1;
    td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.BindFlags=D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE;
    if(FAILED(d->CreateTexture2D(&td,nullptr,&t.texture))||FAILED(d->CreateRenderTargetView(t.texture,nullptr,&t.rtv))||FAILED(d->CreateShaderResourceView(t.texture,nullptr,&t.srv))){t.clear();return false;}
    t.w=w;t.h=h;t.format=td.Format;return true;
}
struct MmDofState {
    ID3D11DeviceContext* c;ID3D11RenderTargetView* rt[8]{};ID3D11DepthStencilView* ds{};
    ID3D11VertexShader* vs{};ID3D11PixelShader* ps{};ID3D11GeometryShader* gs{};ID3D11HullShader* hs{};ID3D11DomainShader* domain{};
    ID3D11Buffer* cb{};ID3D11ShaderResourceView* srv[3]{};ID3D11SamplerState* smp{};
    ID3D11InputLayout* layout{};D3D11_PRIMITIVE_TOPOLOGY topology{};ID3D11RasterizerState* raster{};
    ID3D11BlendState* blend{};float factors[4]{};UINT mask{},stencil{},count=16;
    ID3D11DepthStencilState* depth{};D3D11_VIEWPORT viewport[16]{};
    MmDofState(ID3D11DeviceContext* ctx):c(ctx){
        c->OMGetRenderTargets(8,rt,&ds);c->VSGetShader(&vs,nullptr,nullptr);c->PSGetShader(&ps,nullptr,nullptr);c->GSGetShader(&gs,nullptr,nullptr);c->HSGetShader(&hs,nullptr,nullptr);c->DSGetShader(&domain,nullptr,nullptr);
        c->PSGetConstantBuffers(0,1,&cb);c->PSGetShaderResources(0,3,srv);c->PSGetSamplers(0,1,&smp);c->IAGetInputLayout(&layout);c->IAGetPrimitiveTopology(&topology);
        c->RSGetState(&raster);c->RSGetViewports(&count,viewport);c->OMGetBlendState(&blend,factors,&mask);c->OMGetDepthStencilState(&depth,&stencil);
    }
    ~MmDofState(){ID3D11ShaderResourceView* none[3]{};c->PSSetShaderResources(0,3,none);c->OMSetRenderTargets(8,rt,ds);
        c->VSSetShader(vs,nullptr,0);c->PSSetShader(ps,nullptr,0);c->GSSetShader(gs,nullptr,0);c->HSSetShader(hs,nullptr,0);c->DSSetShader(domain,nullptr,0);
        c->PSSetConstantBuffers(0,1,&cb);c->PSSetShaderResources(0,3,srv);c->PSSetSamplers(0,1,&smp);c->IASetInputLayout(layout);c->IASetPrimitiveTopology(topology);
        c->RSSetState(raster);c->RSSetViewports(count,viewport);c->OMSetBlendState(blend,factors,mask);c->OMSetDepthStencilState(depth,stencil);
        for(auto& r:rt)drop(r);for(auto& r:srv)drop(r);drop(ds);drop(vs);drop(ps);drop(gs);drop(hs);drop(domain);drop(cb);drop(smp);drop(layout);drop(raster);drop(blend);drop(depth);
    }
};
bool mm_apply_dof(ID3D11DeviceContext* c,ID3D11ShaderResourceView* source,ID3D11ShaderResourceView* depth,
    ID3D11RenderTargetView* destination,unsigned w,unsigned h,float nearClip,float farClip,const Params& p,
    float depthScaleX=1,float depthScaleY=1){
    if(!mm_dof_enabled(p)||!source||!depth||!destination||!(nearClip>0&&farClip>nearClip)||w<2||h<2)return false;
    float focus=p.dof[1],aperture=p.dof[2],focal=p.dof[3],scale=p.dof_extra[1];
    if(!(focus>focal*.001f&&aperture>0&&scale>0))return false;
    ID3D11Device* d{};c->GetDevice(&d);bool ready=ensure_shaders(d)&&mm_dof_init(d);
    float aspect=float(w)/h;unsigned mh=std::max(256u,std::min(h,1024u)),mw=std::max(2u,unsigned(std::nearbyint(aspect*mh))),lw=mw/2,lh=mh/2;
    if(ready)for(auto* t:{&mm_coc,&mm_depth})ready=mm_dof_target(d,*t,w,h)&&ready;
    if(ready)for(auto* t:{&mm_bg,&mm_fg,&mm_tmp,&mm_alpha})ready=mm_dof_target(d,*t,mw,mh)&&ready;
    if(ready)for(auto* t:{&mm_bg_low,&mm_fg_low,&mm_tmp_low,&mm_alpha_low})ready=mm_dof_target(d,*t,lw,lh)&&ready;
    drop(d);if(!ready)return false;MmDofState saved(c);
    c->IASetInputLayout(nullptr);c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);c->VSSetShader(vertex_shader,nullptr,0);
    c->GSSetShader(nullptr,nullptr,0);c->HSSetShader(nullptr,nullptr,0);c->DSSetShader(nullptr,nullptr,0);c->RSSetState(raster_state);c->OMSetDepthStencilState(depth_state,0);c->OMSetBlendState(blend_state,nullptr,~0u);c->PSSetSamplers(0,1,&sampler);c->PSSetConstantBuffers(0,1,&mm_dof_cb);
    float constants[12]{0,0,0,0,1/farClip,1/nearClip-1/farClip,focus,(focal*.001f)*(focal/aperture)/(focus-focal*.001f),scale,depthScaleX,depthScaleY};
    auto draw=[&](ID3D11PixelShader* shader,ID3D11RenderTargetView* target,unsigned tw,unsigned th,ID3D11ShaderResourceView* a,ID3D11ShaderResourceView* b=nullptr,ID3D11ShaderResourceView* f=nullptr,float dx=0,float dy=0,float ix=0,float iy=0,ID3D11RenderTargetView* second=nullptr){
        ID3D11ShaderResourceView* nulls[3]{};c->PSSetShaderResources(0,3,nulls);ID3D11RenderTargetView* outputs[2]{target,second};c->OMSetRenderTargets(second?2:1,outputs,nullptr);
        D3D11_VIEWPORT vp{0,0,float(tw),float(th),0,1};c->RSSetViewports(1,&vp);constants[0]=dx;constants[1]=dy;constants[2]=ix;constants[3]=iy;
        c->UpdateSubresource(mm_dof_cb,0,nullptr,constants,0,0);c->PSSetShader(shader,nullptr,0);ID3D11ShaderResourceView* inputs[3]{a,b,f};c->PSSetShaderResources(0,3,inputs);c->Draw(3,0);
    };
    auto pass=[&](int n,MmDofTarget& t,ID3D11ShaderResourceView* a,ID3D11ShaderResourceView* b=nullptr,ID3D11ShaderResourceView* f=nullptr,float dx=0,float dy=0,float ix=0,float iy=0){draw(mm_dof_ps[n],t.rtv,t.w,t.h,a,b,f,dx,dy,ix,iy);};
    draw(mm_depth_ps,mm_depth.rtv,w,h,depth);pass(0,mm_coc,source,mm_depth.srv);
    draw(mm_dof_ps[1],mm_bg.rtv,mw,mh,mm_coc.srv,nullptr,nullptr,0,0,1.f/mw,1.f/mh,mm_fg.rtv);
    const float radius=1.75f/(2*256),ba=float(std::max(2,int(std::nearbyint(aspect*256))))/256;
    auto blur=[&](int n,MmDofTarget& t,MmDofTarget& tmp,ID3D11ShaderResourceView* alpha=nullptr){pass(n,tmp,t.srv,alpha,alpha,0,radius);pass(n,t,tmp.srv,alpha,alpha,radius/ba,0);};
    blur(2,mm_bg,mm_tmp);pass(4,mm_bg_low,mm_bg.srv,nullptr,nullptr,0,0,2.f/mw,2.f/mh);blur(3,mm_bg_low,mm_tmp_low);
    if(p.dof_extra[0]<.5f){
        c->OMSetRenderTargets(0,nullptr,nullptr);ID3D11ShaderResourceView* none[3]{};c->PSSetShaderResources(0,3,none);c->CopyResource(mm_alpha.texture,mm_fg.texture);
        blur(5,mm_fg,mm_tmp,mm_alpha.srv);pass(4,mm_fg_low,mm_fg.srv,nullptr,nullptr,0,0,2.f/mw,2.f/mh);
        c->OMSetRenderTargets(0,nullptr,nullptr);c->PSSetShaderResources(0,3,none);c->CopyResource(mm_alpha_low.texture,mm_fg_low.texture);blur(6,mm_fg_low,mm_tmp_low,mm_alpha_low.srv);
    }
    c->OMSetBlendState(mm_dof_rgb,nullptr,~0u); // Preserve native scene alpha.
    draw(mm_dof_ps[p.dof_extra[0]>.5f?8:7],destination,w,h,mm_coc.srv,mm_bg_low.srv,mm_fg_low.srv);
    return true;
}
