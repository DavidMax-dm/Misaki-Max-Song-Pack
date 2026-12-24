// Overlay only the change introduced by coverage layers, preserving base pixels.
namespace overlay_scope {
MmDofTarget base,output;ID3D11Device* owner{};ID3D11PixelShader* ps{};ID3D11Buffer* cb{};
const char* hlsl=R"(
Texture2D Base:register(t0);Texture2D Covered:register(t1);
cbuffer Overlay:register(b0){float4 Bright,Dark,BPos,DPos,Options;};
float4 PS(float4 pos:SV_Position):SV_Target{
 int3 xy=int3(pos.xy,0);float4 b=Base.Load(xy),c=Covered.Load(xy);
 float2 uv=pos.xy/Options.xy;float2 screen=float2((uv.x*2-1)*Options.z,1-uv.y*2);
 float2 axis=BPos.xy-DPos.xy;float f=saturate(dot(screen-DPos.xy,axis)/max(dot(axis,axis),.0001));
 float3 l=lerp(Dark.rgb,Bright.rgb,f);
 // Color-only gain: neutral .5 is identity, no channel can amplify coverage.
 float peak=max(.5,max(l.r,max(l.g,l.b)));
 float3 gain=saturate(l/peak);
 return float4(b.rgb+(c.rgb-b.rgb)*gain,c.a);
})";
void clear(){base.clear();output.clear();drop(ps);drop(cb);drop(owner);}
bool prepare(ID3D11Device*d){
 if(owner!=d){clear();owner=d;d->AddRef();}
 if(!ps){ID3DBlob*b{},*e{};auto hr=D3DCompile(hlsl,strlen(hlsl),nullptr,nullptr,nullptr,"PS","ps_5_0",0,0,&b,&e);if(SUCCEEDED(hr))hr=d->CreatePixelShader(b->GetBufferPointer(),b->GetBufferSize(),nullptr,&ps);drop(b);drop(e);if(FAILED(hr))return false;}
 if(!cb){D3D11_BUFFER_DESC desc{};desc.ByteWidth=80;desc.Usage=D3D11_USAGE_DEFAULT;desc.BindFlags=D3D11_BIND_CONSTANT_BUFFER;if(FAILED(d->CreateBuffer(&desc,nullptr,&cb)))return false;}
 return true;
}
bool begin(ID3D11Device*d,ID3D11DeviceContext*c,ID3D11Texture2D*scene,unsigned w,unsigned h){
 if(!prepare(d))return false;
 if(!mm_dof_target(d,base,w,h)||!mm_dof_target(d,output,w,h))return false;
 c->CopyResource(base.texture,scene);return true;
}
void resolve(ID3D11DeviceContext*c,MmDofTarget&scene,const Params&p,unsigned w,unsigned h){
 MmDofState saved(c);float constants[20]{};memcpy(constants,p.bright,16);memcpy(constants+4,p.dark,16);memcpy(constants+8,p.bpos,16);memcpy(constants+12,p.dpos,16);constants[16]=float(w);constants[17]=float(h);constants[18]=float(w)/h;c->UpdateSubresource(cb,0,nullptr,constants,0,0);
 c->OMSetRenderTargets(1,&output.rtv,nullptr);c->IASetInputLayout(nullptr);c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);c->VSSetShader(vertex_shader,nullptr,0);c->PSSetShader(ps,nullptr,0);c->GSSetShader(nullptr,nullptr,0);c->HSSetShader(nullptr,nullptr,0);c->DSSetShader(nullptr,nullptr,0);c->RSSetState(raster_state);c->OMSetDepthStencilState(depth_state,0);c->OMSetBlendState(blend_state,nullptr,~0u);c->PSSetConstantBuffers(0,1,&cb);ID3D11ShaderResourceView* views[]{base.srv,scene.srv};c->PSSetShaderResources(0,2,views);c->Draw(3,0);std::swap(scene,output);
}
}
