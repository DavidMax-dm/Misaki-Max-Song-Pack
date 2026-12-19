struct BloomSurface {
 ComPtr<ID3D11BlendState> transBlend;
 ComPtr<ID3D11ShaderResourceView> transmission;
 ComPtr<ID3D11RenderTargetView> transRT;
 ComPtr<ID3D11PixelShader> visible,addHalo;
 ComPtr<ID3D11BlendState> plus;
 ComPtr<ID3D11ShaderResourceView> sceneZ,filtered;
 ComPtr<ID3D11RenderTargetView> filteredRT;
 void trackDepth(ID3D11DepthStencilView* view){
  ComPtr<ID3D11Resource> res,prev;view->GetResource(&res);
  if(sceneZ)sceneZ->GetResource(&prev);
  if(prev==res)return;
  sceneZ.Reset();
  D3D11_SHADER_RESOURCE_VIEW_DESC sd{};sd.Format=DXGI_FORMAT_R32_FLOAT;
  sd.ViewDimension=D3D11_SRV_DIMENSION_TEXTURE2D;sd.Texture2D.MipLevels=1;
  render_device->CreateShaderResourceView(res.Get(),&sd,&sceneZ);
 }

 ComPtr<ID3D11Texture2D> texture;
 ComPtr<ID3D11RenderTargetView> output;
 ComPtr<ID3D11ShaderResourceView> input;
 ComPtr<ID3D11PixelShader> composite,beforeFade;
 ComPtr<ID3D11Buffer> tone;
 bool hasTone=false;
 void saveTone(ID3D11DeviceContext* ctx){
  ComPtr<ID3D11Buffer> source;ctx->PSGetConstantBuffers(1,1,&source);if(!source)return;
  D3D11_BUFFER_DESC desc{},prev{};source->GetDesc(&desc);
  if(desc.ByteWidth<48||desc.ByteWidth>65536)return;
  if(tone)tone->GetDesc(&prev);
  if(prev.ByteWidth!=desc.ByteWidth){
   tone.Reset();desc.Usage=D3D11_USAGE_DEFAULT;desc.CPUAccessFlags=0;desc.MiscFlags=0;
   if(FAILED(render_device->CreateBuffer(&desc,nullptr,&tone)))return;
  }
  ctx->CopyResource(tone.Get(),source.Get());hasTone=true;
 }
 UINT width=0,height=0;
 bool ready=false;
 int generation=0;
 // Identity only. The game owns the HDR texture, never dereference this key.
 ID3D11Resource* sourceKey=nullptr;
 void exchangeTargets(BloomSurface& other){
  using std::swap;
  swap(sourceKey,other.sourceKey);swap(width,other.width);swap(height,other.height);
  swap(ready,other.ready);swap(generation,other.generation);
  swap(texture,other.texture);swap(input,other.input);swap(output,other.output);
  swap(transmission,other.transmission);swap(transRT,other.transRT);
  swap(sceneZ,other.sceneZ);swap(filtered,other.filtered);swap(filteredRT,other.filteredRT);
 }
 bool prepare(ID3D11DeviceContext* ctx,ID3D11RenderTargetView* main){
  ComPtr<ID3D11Resource> res;main->GetResource(&res);
  ComPtr<ID3D11Texture2D> source;if(FAILED(res.As(&source)))return false;
  D3D11_TEXTURE2D_DESC d{};source->GetDesc(&d);
  if(d.ArraySize!=1||d.SampleDesc.Count!=1)return false;
  D3D11_RENDER_TARGET_VIEW_DESC view{};main->GetDesc(&view);
  if(view.Format!=DXGI_FORMAT_R16G16B16A16_FLOAT||view.ViewDimension!=D3D11_RTV_DIMENSION_TEXTURE2D||view.Texture2D.MipSlice)return false;
  if(sourceKey!=res.Get()){ready=false;sourceKey=res.Get();}
  if(!input||width!=d.Width||height!=d.Height){
   transmission.Reset();transRT.Reset();filtered.Reset();filteredRT.Reset();texture.Reset();input.Reset();output.Reset();
   width=d.Width;height=d.Height;
   d.Format=view.Format;d.MipLevels=0;d.Usage=D3D11_USAGE_DEFAULT;d.CPUAccessFlags=0;
   d.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET;d.MiscFlags=D3D11_RESOURCE_MISC_GENERATE_MIPS;
   auto dev=render_device.Get();
   if(FAILED(dev->CreateTexture2D(&d,nullptr,&texture))||
      FAILED(dev->CreateRenderTargetView(texture.Get(),nullptr,&output))||
      FAILED(dev->CreateShaderResourceView(texture.Get(),nullptr,&input)))return false;
  }
  if(!filtered||!filteredRT){
   D3D11_TEXTURE2D_DESC tmp{};texture->GetDesc(&tmp);
   ComPtr<ID3D11Texture2D> t;
   if(FAILED(render_device->CreateTexture2D(&tmp,nullptr,&t))||
      FAILED(render_device->CreateRenderTargetView(t.Get(),nullptr,&filteredRT))||
      FAILED(render_device->CreateShaderResourceView(t.Get(),nullptr,&filtered)))return false;
  }
  if(!transmission||!transRT){
   D3D11_TEXTURE2D_DESC td{};td.Width=width;td.Height=height;td.ArraySize=td.MipLevels=td.SampleDesc.Count=1;
   td.Format=DXGI_FORMAT_R8_UNORM;td.BindFlags=D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE;
   ComPtr<ID3D11Texture2D> t;
   if(FAILED(render_device->CreateTexture2D(&td,nullptr,&t))||
      FAILED(render_device->CreateRenderTargetView(t.Get(),nullptr,&transRT))||
      FAILED(render_device->CreateShaderResourceView(t.Get(),nullptr,&transmission)))return false;
  }
  if(!ready||generation!=xr::token){
   float white[4]={1,1,1,1};ctx->ClearRenderTargetView(transRT.Get(),white);
   float zero[4]{};ctx->ClearRenderTargetView(output.Get(),zero);
   ready=true;generation=xr::token;
  }
  return true;
 }
 bool matches(ID3D11DeviceContext* ctx){
  ComPtr<ID3D11ShaderResourceView> src;ctx->PSGetShaderResources(0,1,&src);
  if(!src)return false;
  ComPtr<ID3D11Resource> res;src->GetResource(&res);
  ComPtr<ID3D11Texture2D> t;if(FAILED(res.As(&t)))return false;
  D3D11_TEXTURE2D_DESC d{};t->GetDesc(&d);
  D3D11_SHADER_RESOURCE_VIEW_DESC view{};src->GetDesc(&view);
  return d.Width==width&&d.Height==height&&view.Format==DXGI_FORMAT_R8G8B8A8_UNORM;
 }
} bloom,spareBloom;
void selectCapture(ID3D11RenderTargetView* rt){
 ComPtr<ID3D11Resource> res;rt->GetResource(&res);
 if(bloom.sourceKey==res.Get())return;
 if(spareBloom.sourceKey==res.Get()||bloom.ready)bloom.exchangeTargets(spareBloom);
}
void selectToneInput(ID3D11DeviceContext* c){
 if(!spareBloom.ready)return;
 ComPtr<ID3D11ShaderResourceView> src;c->PSGetShaderResources(0,1,&src);
 if(!src)return;
 ComPtr<ID3D11Resource> res;src->GetResource(&res);
 if(spareBloom.sourceKey==res.Get())bloom.exchangeTargets(spareBloom);
}
struct BloomBinding {
 ID3D11DeviceContext* c=nullptr;
 ComPtr<ID3D11RenderTargetView> main;
 ComPtr<ID3D11DepthStencilView> depth;
 ComPtr<ID3D11ShaderResourceView> oldLight;
 ComPtr<ID3D11SamplerState> oldSampler;
 ComPtr<ID3D11Buffer> oldBuffer,oldTone;
 bool restoreTone=false;
 ComPtr<ID3D11PixelShader> original;
 void capture(ID3D11DeviceContext* ctx){
  if(!bloom.composite||ctx->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)return;
  ID3D11RenderTargetView* rt[8]{};ctx->OMGetRenderTargets(8,rt,&depth);
  main.Attach(rt[0]);bool single=true;
  for(int i=1;i<8;i++)if(rt[i]){rt[i]->Release();single=false;}
  if(!main||!single||!depth)return;
  selectCapture(main.Get());
  if(!bloom.prepare(ctx,main.Get()))return;
  bloom.trackDepth(depth.Get());
  c=ctx;rt[1]=bloom.output.Get();ctx->OMSetRenderTargets(2,rt,depth.Get());
 }
 void compose(ID3D11DeviceContext* ctx,ID3D11PixelShader* ps,bool before=false){
  if(before&&!bloom.beforeFade)return;
  if(!bloom.ready||!bloom.composite||ctx->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE||!bloom.matches(ctx))return;
  std::lock_guard guard(xr::gate);
  if(bloom.generation!=xr::token||xr::state[16]<=0||!xr::enabled)return;
  c=ctx;original=ps;bloom.ready=false;
  if(!before){
   restoreTone=true;ctx->PSGetConstantBuffers(11,1,&oldTone);
   auto cb=bloom.hasTone?bloom.tone.Get():nullptr;ctx->PSSetConstantBuffers(11,1,&cb);
  }
  ctx->GenerateMips(bloom.input.Get());
  ctx->PSGetShaderResources(124,1,&oldLight);ctx->PSGetSamplers(15,1,&oldSampler);
  ctx->PSGetConstantBuffers(12,1,&oldBuffer);
  auto light=bloom.input.Get();auto sampler=mask_sampler.Get();auto buf=params.Get();
  ctx->PSSetShaderResources(124,1,&light);ctx->PSSetSamplers(15,1,&sampler);
  ctx->PSSetConstantBuffers(12,1,&buf);ctx->PSSetShader(before?bloom.beforeFade.Get():bloom.composite.Get(),nullptr,0);
 }
 ~BloomBinding(){
  if(!c)return;
  if(original){
   if(restoreTone){auto cb=oldTone.Get();c->PSSetConstantBuffers(11,1,&cb);}
   auto light=oldLight.Get();auto sampler=oldSampler.Get();auto buf=oldBuffer.Get();
   c->PSSetShaderResources(124,1,&light);c->PSSetSamplers(15,1,&sampler);
   c->PSSetConstantBuffers(12,1,&buf);c->PSSetShader(original.Get(),nullptr,0);
  }else{auto rt=main.Get();c->OMSetRenderTargets(1,&rt,depth.Get());}
 }
};
