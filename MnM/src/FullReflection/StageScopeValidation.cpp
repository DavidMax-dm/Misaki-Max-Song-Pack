#include <Windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include "StageScope.hpp"
#include "ReflectionMipFilter.hpp"
using Microsoft::WRL::ComPtr;
void check(bool v){if(!v)throw std::runtime_error("stage scope validation failed");}
ComPtr<ID3DBlob> compile(const char* source,const char* profile){ComPtr<ID3DBlob> b;check(SUCCEEDED(D3DCompile(source,strlen(source),nullptr,nullptr,nullptr,"main",profile,0,0,&b,nullptr)));return b;}
int main(int argc,char** argv){try{
 check(argc==2 || argc==3);std::ifstream file(argv[1],std::ios::binary);std::vector<unsigned char> b{std::istreambuf_iterator<char>(file),{}};
 auto names=stage_scope::parse_ft_database(b);check(names.size()==(argc==3 ? std::stoul(argv[2]) : 49)&&names.contains("STGPV901"));
 auto bad=b;bad.resize(80);check(stage_scope::parse_ft_database(bad).empty());
 bad=b;memset(bad.data()+32,0xff,4);check(stage_scope::parse_ft_database(bad).empty());
 bad=b;memset(bad.data(),0xff,4);check(stage_scope::parse_ft_database(bad).empty());
 ComPtr<ID3D11Device> d;ComPtr<ID3D11DeviceContext> c;check(SUCCEEDED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&d,nullptr,&c)));
 auto vsCode=compile("float4 main(uint id:SV_VertexID):SV_Position{return float4(0,0,0,1);}","vs_5_0");
 auto psCode=compile("float4 main():SV_Target{return float4(1,0,0,1);}","ps_5_0");
 auto psCode2=compile("float4 main():SV_Target{return float4(0,1,0,1);}","ps_5_0");
 auto vsCode2=compile("float4 main(uint id:SV_VertexID):SV_Position{return float4(1,1,0,1);}","vs_5_0");
 ComPtr<ID3D11VertexShader> vn,vp;ComPtr<ID3D11PixelShader> pn,pp;
 check(SUCCEEDED(d->CreateVertexShader(vsCode->GetBufferPointer(),vsCode->GetBufferSize(),nullptr,&vn)));
 check(SUCCEEDED(d->CreateVertexShader(vsCode2->GetBufferPointer(),vsCode2->GetBufferSize(),nullptr,&vp)));
 check(SUCCEEDED(d->CreatePixelShader(psCode->GetBufferPointer(),psCode->GetBufferSize(),nullptr,&pn)));
 check(SUCCEEDED(d->CreatePixelShader(psCode2->GetBufferPointer(),psCode2->GetBufferSize(),nullptr,&pp)));
 stage_scope::register_shader(vn.Get(),vp.Get(),true);stage_scope::register_shader(pn.Get(),pp.Get(),false);
 ReflectionFilterInit(d.Get());ReflectionFilterTrack(pp.Get());stage_scope::hook_context(d.Get());check(stage_scope::replacement_available());
 stage_scope::set_validation_stages(std::move(names),{"STGPV902","X_ONLY"});
 auto bound=[&](bool enhanced){ComPtr<ID3D11VertexShader> v;ComPtr<ID3D11PixelShader> p;c->VSGetShader(&v,nullptr,nullptr);c->PSGetShader(&p,nullptr,nullptr);check(v.Get()==(enhanced?vp.Get():vn.Get())&&p.Get()==(enhanced?pp.Get():pn.Get()));};
 c->VSSetShader(vp.Get(),nullptr,0);c->PSSetShader(pp.Get(),nullptr,0);bound(false);
 stage_scope::set_validation_stage("STGPV901");check(stage_scope::material_enabled()&&stage_scope::character_enabled());c->Draw(0,0);bound(true);
 stage_scope::set_validation_stage("OUTSIDE");check(!stage_scope::material_enabled()&&stage_scope::character_enabled());c->Draw(0,0);bound(false);
 stage_scope::set_validation_stage("STGPV902");check(!stage_scope::material_enabled()&&!stage_scope::character_enabled());c->VSSetShader(vp.Get(),nullptr,0);c->PSSetShader(pp.Get(),nullptr,0);bound(false);
 stage_scope::set_validation_stage("STGPV901");c->DrawInstanced(0,0,0,0);bound(true);
 stage_scope::set_validation_stage(nullptr);c->DrawIndexed(0,0,0);bound(false);
 auto reads=stage_scope::database_read_count();auto start=std::chrono::steady_clock::now();unsigned yes=0;
 for(unsigned i=0;i<1000000;++i)yes+=stage_scope::material_enabled();
 auto elapsed=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
 for(unsigned i=0;i<10000;++i)stage_scope::set_validation_stage(i%2?"STGPV901":"OUTSIDE");
 check(stage_scope::database_read_count()==reads);printf("PASS: stage database, malformed DB rejection, native/patched VS+PS switching, external precedence, cached-bind refresh; 1M queries %.3f ms, no DB reads during 10K changes (%u).\n",elapsed,yes);
 return 0;
 }catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}}
