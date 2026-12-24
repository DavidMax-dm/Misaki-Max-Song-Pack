namespace cam_deco {
HMODULE host{};
void install(){
 host=GetModuleHandleW(L"Misaki&MaxSongPack.dll");
 if(!host){OutputDebugStringA("[Sekai] MNM not loaded, decoration bridge disabled.");return;}
 for (const char* symbol : {"MnMStartV1","MnMReset","MnMRevision","MnMConfigure","MnMGpu","MnMMarker","MnMPrepare","MnMRestore"}) {
    if (!GetProcAddress(host,symbol)) {
        OutputDebugStringA("[Sekai] Incompatible MNM bridge, missing ");
        OutputDebugStringA(symbol);
        host=nullptr;
        return;
    }
 }
 auto start=(void(*)(const wchar_t*,SekaiPvSession*,std::atomic<int>*,std::atomic<int64_t>*))GetProcAddress(host,"MnMStartV1");
 if(!start){host=nullptr;return;}
 start(mod_directory.c_str(),&mm_pv_session,&current_pv,&current_time_ns);
}
#define HOST_CALL(symbol,signature,arguments) if(host){static auto fn=(signature)GetProcAddress(host,#symbol);if(fn)return fn arguments;}
void reset_session(){HOST_CALL(MnMReset,void(*)(),())}
unsigned long long session_revision(){HOST_CALL(MnMRevision,unsigned long long(*)(),())return 0;}
void configure(int id){HOST_CALL(MnMConfigure,void(*)(int),(id))}
void gpu_install(ID3D11DeviceContext*c){HOST_CALL(MnMGpu,void(*)(ID3D11DeviceContext*),(c))}
void capture_marker(ID3D11DeviceContext*c){HOST_CALL(MnMMarker,void(*)(ID3D11DeviceContext*),(c))}
bool prepare(ID3D11DeviceContext*c,ID3D11Resource*r,ID3D11Texture2D*t,unsigned w,unsigned h,UINT n,UINT i){
 HOST_CALL(MnMPrepare,bool(*)(ID3D11DeviceContext*,ID3D11Resource*,ID3D11Texture2D*,unsigned,unsigned,UINT,UINT),(c,r,t,w,h,n,i))return false;
}
void restore(ID3D11DeviceContext*c,ID3D11RenderTargetView*t){
 HOST_CALL(MnMRestore,void(*)(ID3D11DeviceContext*,ID3D11RenderTargetView*,ID3D11VertexShader*,ID3D11DepthStencilState*),(c,t,vertex_shader,depth_state))
}
#undef HOST_CALL
}
