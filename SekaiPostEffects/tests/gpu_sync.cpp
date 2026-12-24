#include "../src/plugin.cpp"
#include <iostream>
#include <stdexcept>
void require(bool b,const char* m){if(!b)throw std::runtime_error(m);}
int main(int argc,char** argv) {
    try {
        if (argc > 1 && std::string(argv[1]) == "--lifecycle-only") {
            std::vector<std::uint64_t> memory(0x30000 / 8);
            const auto owner = reinterpret_cast<std::uintptr_t>(memory.data());
            const auto controller = owner + 0xc8;
            mm_original_dispatch = [](std::uintptr_t c,std::uintptr_t,std::int64_t,
                float*,std::uint8_t*,std::uint8_t)->std::int64_t {
                *reinterpret_cast<std::uint8_t*>(c + 8) = 0;
                return 7;
            };
            mm_original_finish = [](std::uintptr_t,std::uint8_t mode,std::uint8_t retry) {
                require(mode == 1 && retry == 0, "PV_END arguments preserved");
            };
            mm_original_unload = [](std::uintptr_t) {};
            for (int opcode : {0, 32}) {
                mm_pv_session.loaded(owner,controller,941,true);
                current_pv.store(941);current_time_ns.store(123456789);
                mm_mesh_active.store(true);mm_dof_active.store(true);
                *reinterpret_cast<int*>(controller + 0x2bf2c) = 0;
                *reinterpret_cast<int*>(controller + 0xc) = opcode;
                float delta{};std::uint8_t status{};
                require(mm_dispatch_hook(controller,0,123456789,&delta,&status,1) == 7,
                    "native dispatcher result preserved");
                require(mm_pv_session.ending(941), "END/PV_END starts held effects");
                SekaiPostEffectsUpdateTime(-1,0,false);
                require(current_pv.load() == 941 && current_time_ns.load() == 123456789
                    && mm_mesh_active.load() && mm_dof_active.load(), "stop notification retains fade state");
                mm_finish_hook(owner,1,0);
                require(mm_pv_session.ending(941), "PV_END mode 1 retains fade state");
                *reinterpret_cast<int*>(owner + 0x10) = 941;
                *reinterpret_cast<int*>(controller + 0xc) = 1;
                *reinterpret_cast<std::uint8_t*>(controller + 8) = 1;
                *reinterpret_cast<std::uint8_t*>(owner + 0x2d17d) = 1;
                mm_dispatch_hook(controller,0,100,&delta,&status,1);
                require(mm_pv_session.ending(941), "fade commands retain final state");
                *reinterpret_cast<std::uint8_t*>(controller + 8) = 1;
                *reinterpret_cast<std::uint8_t*>(owner + 0x2d17d) = 0;
                mm_dispatch_hook(controller,0,100,&delta,&status,1);
                require(!mm_pv_session.ending(941) && mm_pv_session.allows(941)
                    && current_pv.load() == 941 && current_time_ns.load() == 100,
                    "replay without unload restarts effects at new script time");
                mm_unload_hook(owner);
                require(!mm_pv_session.allows(941) && current_pv.load() == -1
                    && !mm_dof_active.load() && !mm_mesh_active.load(), "native unload clears effects");
            }
            mm_pv_session.loaded(owner,controller,941,true);
            require(!mm_pv_session.ending(941), "replay resets held state");
            std::cout << "PASS END/PV_END, stop notification, finish mode 1, unload and replay\n";
            return 0;
        }
        mm_pv_session.loaded(0x1000,0x10c8,941,true);
        ID3D11Device* device{};ID3D11DeviceContext* context{};D3D_FEATURE_LEVEL level{};
        require(SUCCEEDED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,&level,&context)),"WARP device");
        ID3DBlob *blob{},*error{};HRESULT compile=D3DCompile(shader_source,sizeof(shader_source)-1,nullptr,nullptr,nullptr,"PS","ps_5_0",0,0,&blob,&error);
        if(FAILED(compile)){if(error)std::cerr<<static_cast<const char*>(error->GetBufferPointer());throw std::runtime_error("HLSL compile");}drop(blob);drop(error);
        require(ensure_shaders(device),"shader resources");
        D3D11_TEXTURE2D_DESC td{};td.Width=64;td.Height=36;td.MipLevels=td.ArraySize=1;td.Format=DXGI_FORMAT_R32G32B32A32_FLOAT;
        td.SampleDesc.Count=1;td.BindFlags=D3D11_BIND_RENDER_TARGET;ID3D11Texture2D* texture{};ID3D11RenderTargetView* target{};
        require(SUCCEEDED(device->CreateTexture2D(&td,nullptr,&texture))&&SUCCEEDED(device->CreateRenderTargetView(texture,nullptr,&target)),"render target");
        td.BindFlags=0;td.Usage=D3D11_USAGE_STAGING;td.CPUAccessFlags=D3D11_CPU_ACCESS_READ;ID3D11Texture2D* staging{};
        require(SUCCEEDED(device->CreateTexture2D(&td,nullptr,&staging)),"staging");
        auto read=[&](int x,int y){context->CopyResource(staging,texture);D3D11_MAPPED_SUBRESOURCE map{};require(SUCCEEDED(context->Map(staging,0,D3D11_MAP_READ,0,&map)),"readback");std::array<float,4> rgba{};std::memcpy(rgba.data(),static_cast<unsigned char*>(map.pData)+y*map.RowPitch+x*16,16);context->Unmap(staging,0);return rgba;};
        const float base[4]={.2f,.4f,.6f,1};Params neutral{};neutral.saturation[0]=1;
        context->ClearRenderTargetView(target,base);composite(context,target,neutral);require(std::abs(read(32,18)[0]-.2f)<.001f,"neutral output");
        {
            Params full=neutral;full.flags[0]=2;
            full.bright[0]=full.dark[0]=.8f;
            full.bright[1]=full.dark[1]=.3f;
            full.bright[2]=full.dark[2]=.5f;
            context->ClearRenderTargetView(target,base);composite(context,target,full);
            auto color=read(32,18);
            require(std::abs(color[0]-.32f)<.001f
                && std::abs(color[1]-.24f)<.001f
                && std::abs(color[2]-.6f)<.001f,"full Light Overlay original piecewise formula");
            full.flags[0]=1;
            context->ClearRenderTargetView(target,base);composite(context,target,full);
            color=read(32,18);
            require(std::abs(color[0]-.2f)<.001f,"legacy overlay preserves scene scope");
        }
        for(float amount:{.033f,.5f,1.f}) {
            Params solar=neutral;solar.solarization[0]=amount;
            const float input[]{-.2f,.4f,1.3f,.7f};context->ClearRenderTargetView(target,input);composite(context,target,solar);
            auto output=read(32,18);
            for(int i=0;i<3;++i){float value=std::clamp(input[i],0.f,1.f);require(std::abs(output[i]-(value*(1-amount)+(1-value)*amount))<.001f,"original Solarisation clamp and inverse blend");}
        }
        auto dir=std::filesystem::temp_directory_path()/L"SekaiMMGpuSync";std::filesystem::create_directories(dir);
        auto cube=[&](const wchar_t* name,bool back){auto p=dir/name;std::ofstream out(p,std::ios::binary);out.write("PJSKLUT1",8);unsigned n=2,f=8;out.write(reinterpret_cast<char*>(&n),4);out.write(reinterpret_cast<char*>(&f),4);for(int b=0;b<2;++b)for(int g=0;g<2;++g)for(int r=0;r<2;++r){unsigned char data[4]={static_cast<unsigned char>((back?1-r:b)*255),static_cast<unsigned char>((back?1-g:1-r)*255),static_cast<unsigned char>((back?1-b:g)*255),255};out.write(reinterpret_cast<char*>(data),4);}return p;};
        lut_paths={cube(L"front.lut",false),cube(L"back.lut",true),dir/L"missing.lut"};
        Params lut=neutral;for(int i=0;i<2;++i){lut.lut_options[i][0]=float(i);lut.lut_vector[i][0]=lut.lut_vector[i][1]=-1;lut.lut_vector[i][3]=.5f;lut.lut_nonpoint[i][0]=lut.lut_nonpoint[i][1]=3;}
        lut.lut_options[0][1]=1;context->ClearRenderTargetView(target,base);composite(context,target,lut);auto pixel=read(32,18);
        // D3D11 linear-filter fractions can be quantized to 8 bits.
        require(std::abs(pixel[0]-.6f)<.004f&&std::abs(pixel[1]-.8f)<.004f&&std::abs(pixel[2]-.4f)<.004f,"3D LUT RGB axes/half texel");
        lut.lut_options[0][1]=.5f;lut.lut_options[1][1]=.25f;context->ClearRenderTargetView(target,base);composite(context,target,lut);pixel=read(32,18);
        require(std::abs(pixel[0]-.5f)<.004f&&std::abs(pixel[2]-.475f)<.004f,"dual LUT original-input sequential blend");
        lut.lut_options[1][1]=0;lut.lut_options[0][1]=1;lut.lut_vector[0][0]=2;lut.lut_vector[0][1]=0;lut.lut_vector[0][3]=.25f;lut.lut_nonpoint[0][0]=-1;lut.lut_nonpoint[0][1]=0;
        context->ClearRenderTargetView(target,base);composite(context,target,lut);float coverage=((32.5f/64*2-1)*(64.f/36)+1)/2;
        require(std::abs(read(32,18)[0]-(.2f+.4f*coverage))<.004f,"LUT gradient aspect-correct coordinates");
        lut.lut_options[1][1]=0;lut.lut_options[0][0]=2;context->ClearRenderTargetView(target,base);composite(context,target,lut);require(std::abs(read(32,18)[0]-.2f)<.001f,"missing LUT bypass");
        // FP16 source LUT retains precision and values above 1 without RGBA8 quantization.
        {
            auto halfPath=dir/L"half.lut";std::ofstream out(halfPath,std::ios::binary);out.write("PJSKLUT1",8);unsigned n=2,format=48;out.write(reinterpret_cast<char*>(&n),4);out.write(reinterpret_cast<char*>(&format),4);
            const unsigned short rgba[]{0x3c01,0x3555,0x3001,0x3c00};for(int i=0;i<8;++i)out.write(reinterpret_cast<const char*>(rgba),8);out.close();
            lut_paths.push_back(halfPath);Params half=neutral;half.lut_options[0][0]=3;half.lut_options[0][1]=1;half.lut_vector[0][0]=half.lut_vector[0][1]=-1;half.lut_vector[0][3]=.5f;half.lut_nonpoint[0][0]=half.lut_nonpoint[0][1]=3;
            context->ClearRenderTargetView(target,base);composite(context,target,half);auto hp=read(32,18);
            require(std::abs(hp[0]-1.0009765625f)<.00001f&&std::abs(hp[1]-.333251953125f)<.00001f&&std::abs(hp[2]-.1251220703125f)<.00001f,"original FP16 LUT precision/HDR preservation");
        }
        std::vector<float> gradient(64*36*4);for(int y=0;y<36;++y)for(int x=0;x<64;++x){size_t at=(y*64+x)*4;gradient[at]=float(x)/63;gradient[at+3]=1;}
        auto reset_gradient=[&](){context->UpdateSubresource(texture,0,nullptr,gradient.data(),64*16,0);};
        Params distortion=neutral;distortion.distortion[0]=.06f;distortion.distortion[1]=7.2f;distortion.distortion[2]=.37f;
        reset_gradient();composite(context,target,distortion);
        for(int y:{3,11,28}){double gy=1-(y+.5)/36,frequency=((std::sin(gy*2)*.5+.5)*3+1)*7.2;double wave=std::sin(frequency*gy*1.10000002+frequency*.37+.300000012)+.5*std::sin(frequency*gy*2.29999995+frequency*.37+.200000003)+.25*std::sin(frequency*gy*4.0999999+frequency*.37+.100000001);double expected=std::clamp((24+wave*.06*64)/63.,0.,1.);require(std::abs(read(24,y)[0]-expected)<.002,"original sine and D3D Y orientation");}
        for(int mode:{0,1}){Params chroma=neutral;chroma.chroma[0][0]=.017f;chroma.chroma[0][2]=.5f;chroma.chroma[0][3]=float(mode);reset_gradient();composite(context,target,chroma);for(int y:{3,11,28}){double nx=24.5/64*2-1,ny=(1-(y+.5)/36)*2-1;double displacement=-.017+nx*(nx*nx+ny*ny)*(-.0333333351)*mode*.5;require(std::abs(read(24,y)[0]-(24+displacement*64)/63.)<.002,"original chromatic offset/cubic radial");}}
        // MultiplyAdd transparent source is neutral, even inside the mesh.
        unsigned char rgba[4]={255,255,255,0};D3D11_TEXTURE2D_DESC tex{};tex.Width=tex.Height=tex.MipLevels=tex.ArraySize=1;tex.Format=DXGI_FORMAT_R8G8B8A8_UNORM;tex.SampleDesc.Count=1;tex.Usage=D3D11_USAGE_IMMUTABLE;tex.BindFlags=D3D11_BIND_SHADER_RESOURCE;D3D11_SUBRESOURCE_DATA data{};data.pSysMem=rgba;data.SysMemPitch=4;ID3D11Texture2D* flare{};
        require(SUCCEEDED(device->CreateTexture2D(&tex,&data,&flare))&&SUCCEEDED(device->CreateShaderResourceView(flare,nullptr,&flare_source[0])),"flare fixture");flare_paths.resize(1);
        noise_views[0]=flare_source[0];noise_views[0]->AddRef();distortion.distortion[3]=1;distortion.dist_options[0]=0;
        reset_gradient();composite(context,target,distortion);require(std::abs(read(24,11)[0]-(24+.006f*64)/63)<.002f,"original noise displacement");
        distortion.dist_options[0]=1;reset_gradient();composite(context,target,distortion);require(std::abs(read(24,11)[0]-24.f/63)<.002f,"missing noise texture bypass");
        Params mesh=neutral;mesh.flare_options[0][0]=1;mesh.flare_options[0][1]=5;mesh.flare_options[0][3]=1;mesh.flare_shape[0][0]=mesh.flare_shape[0][1]=25;mesh.flare_shape[0][3]=1;mesh.flare_color[0][0]=.25;mesh.flare_position[0][0]=mesh.flare_position[0][1]=50;
        context->ClearRenderTargetView(target,base);composite(context,target,mesh);require(std::abs(read(32,18)[0]-.2f)<.001f&&std::abs(read(1,1)[0]-.2f)<.001f,"MultiplyAdd transparent footprint");
        for(int i=0;i<9;++i){ID3DBlob *b{},*e{};auto hr=D3DCompile(kMmDofShaders[i],strlen(kMmDofShaders[i]),nullptr,nullptr,nullptr,"PS","ps_5_0",0,0,&b,&e);if(FAILED(hr)){std::cerr<<"DoF pass "<<i<<" "<<(e?static_cast<const char*>(e->GetBufferPointer()):"unknown");}drop(b);drop(e);require(SUCCEEDED(hr),"DoF HLSL compile");}
        require(mm_dof_init(device),"original nine DoF HLSL passes");
        D3D11_TEXTURE2D_DESC sourceDesc{};texture->GetDesc(&sourceDesc);sourceDesc.BindFlags=D3D11_BIND_SHADER_RESOURCE;
        ID3D11Texture2D* dofSource{};ID3D11ShaderResourceView* dofSourceView{};
        require(SUCCEEDED(device->CreateTexture2D(&sourceDesc,nullptr,&dofSource))&&SUCCEEDED(device->CreateShaderResourceView(dofSource,nullptr,&dofSourceView)),"DoF source");
        sourceDesc.Format=DXGI_FORMAT_R32_FLOAT;ID3D11Texture2D* dofDepth{};ID3D11ShaderResourceView* dofDepthView{};
        require(SUCCEEDED(device->CreateTexture2D(&sourceDesc,nullptr,&dofDepth))&&SUCCEEDED(device->CreateShaderResourceView(dofDepth,nullptr,&dofDepthView)),"hardware depth fixture");
        // Original spatial quad with reversed scene depth and exact blend table.
        {
            ID3D11ShaderResourceView* originalFlare=flare_source[0];flare_source[0]=nullptr;
            unsigned char opaque[4]{255,255,255,255};D3D11_SUBRESOURCE_DATA opaqueData{};opaqueData.pSysMem=opaque;opaqueData.SysMemPitch=4;
            ID3D11Texture2D* opaqueTexture{};require(SUCCEEDED(device->CreateTexture2D(&tex,&opaqueData,&opaqueTexture))&&SUCCEEDED(device->CreateShaderResourceView(opaqueTexture,nullptr,&flare_source[0])),"opaque spatial fixture");drop(opaqueTexture);
            using namespace DirectX;
            XMFLOAT4X4 identity,projection;XMStoreFloat4x4(&identity,XMMatrixIdentity());
            // CPU native matrices are row-major, column-vector transforms.
            XMStoreFloat4x4(&projection,XMMatrixTranspose(XMMatrixPerspectiveFovRH(1.04719755f,64.f/36,.1f,100.f)));
            projection._33=.1f/(100-.1f);projection._34=.1f*100/(100-.1f);
            XMFLOAT4X4 frontView=identity;frontView._11=-1;frontView._33=-1;frontView._34=-4;
            XMFLOAT4X4 frontVp;XMStoreFloat4x4(&frontVp,XMMatrixMultiply(XMLoadFloat4x4(&projection),XMLoadFloat4x4(&frontView)));
            memcpy(mm_mesh_camera.view,&frontView,64);memcpy(mm_mesh_camera.vp,&frontVp,64);mm_mesh_camera.fov=1.04719755f;mm_mesh_camera.valid=true;
            Params spatial=neutral;spatial.flare_native[0]=3;spatial.flare_options[0][0]=1;spatial.flare_options[0][1]=2;spatial.flare_options[0][3]=1;
            spatial.flare_shape[0][0]=spatial.flare_shape[0][1]=100;spatial.flare_shape[0][3]=1;spatial.flare_position[0][2]=-2;
            spatial.flare_color[0][0]=.4f;spatial.flare_color[0][1]=.2f;spatial.flare_color[0][2]=.1f;
            auto depthAt=[&](float distance){std::vector<float> depth(64*36,(1/distance-1/100.f)/(1/.1f-1/100.f));context->UpdateSubresource(dofDepth,0,nullptr,depth.data(),64*4,0);};
            mm_native_depth=dofDepthView;mm_native_depth->AddRef();mm_depth_uv[0]=mm_depth_uv[1]=1;
            depthAt(1);context->ClearRenderTargetView(target,base);
            require(mm_draw_native_flare(context,target,spatial,64,36),"original spatial shader draw");
            require(std::abs(read(32,18)[0]-.2f)<.001f,"flare hidden behind scene depth");
            depthAt(3);context->ClearRenderTargetView(target,base);mm_draw_native_flare(context,target,spatial,64,36);
            require(std::abs(read(32,18)[0]-.6f)<.001f,"flare in front of scene depth");
            for(int mode=0;mode<6;++mode){
                spatial.flare_options[0][1]=float(mode);context->ClearRenderTargetView(target,base);mm_draw_native_flare(context,target,spatial,64,36);
                float expected=mode==0?.4f:mode<=2?.6f:mode==3?.4f:mode==4?.08f:.12f;
                require(std::abs(read(32,18)[0]-expected)<.001f,"original six mesh blend factors");
            }
            for(int alpha:{0,128,255}) {
                drop(flare_source[0]);opaque[3]=static_cast<unsigned char>(alpha);
                require(SUCCEEDED(device->CreateTexture2D(&tex,&opaqueData,&opaqueTexture))&&SUCCEEDED(device->CreateShaderResourceView(opaqueTexture,nullptr,&flare_source[0])),"source alpha fixture");drop(opaqueTexture);
                float a=alpha/255.f;
                for(int mode=0;mode<6;++mode){
                    spatial.flare_options[0][1]=float(mode);context->ClearRenderTargetView(target,base);mm_draw_native_flare(context,target,spatial,64,36);
                    float expected=mode==0?.4f:mode==1?.6f:mode==2?.2f+.4f*a:mode==3?.2f*(1-a)+.4f*a:mode==4?.2f*(1+(.4f-1)*a):.12f;
                    require(std::abs(read(32,18)[0]-expected)<.001f,"original transparent blend and multiply keyword only on mode4");
                }
            }
            {
                // Independent per-channel oracle for Unity DstColor/DstColor.
                // Distinct source/destination colors detect a mistaken SrcColor
                // destination factor even where grayscale values coincide.
                spatial.flare_options[0][1]=5;
                context->ClearRenderTargetView(target,base);mm_draw_native_flare(context,target,spatial,64,36);
                auto output=read(32,18);
                for(int channel=0;channel<3;++channel){
                    float expected=spatial.flare_color[0][channel]*base[channel]+base[channel]*base[channel];
                    require(std::abs(output[channel]-expected)<.001f,"MultiplyAdd original DstColor/DstColor per channel");
                }
            }
            {
                Params ordered=spatial;ordered.flare_options[0][1]=0;ordered.flare_native[2]=ordered.flare_native[0];
                memcpy(ordered.flare_options[2],ordered.flare_options[0],16);memcpy(ordered.flare_position[2],ordered.flare_position[0],16);memcpy(ordered.flare_shape[2],ordered.flare_shape[0],16);memcpy(ordered.flare_color[2],ordered.flare_color[0],16);ordered.flare_color[2][0]=.8f;
                flare_source[2]=flare_source[0];flare_source[2]->AddRef();context->ClearRenderTargetView(target,base);mm_draw_native_flare(context,target,ordered,64,36);
                require(std::abs(read(32,18)[0]-.4f)<.001f,"original render queues3001 then3003");drop(flare_source[2]);
            }
            spatial.flare_options[0][1]=2;spatial.flare_position[0][0]=.8f;context->ClearRenderTargetView(target,base);mm_draw_native_flare(context,target,spatial,64,36);
            require(read(44,18)[0]>.3f&&read(19,18)[0]<.201f,"world coordinate handedness preserves original camera image");
            spatial.flare_position[0][0]=0;spatial.flare_position[0][2]=-2;depthAt(6);context->ClearRenderTargetView(target,base);mm_draw_native_flare(context,target,spatial,64,36);
            require(read(39,18)[0]>.3f,"near spatial flare footprint");spatial.flare_position[0][2]=0;context->ClearRenderTargetView(target,base);mm_draw_native_flare(context,target,spatial,64,36);
            require(read(39,18)[0]<.201f,"world flare shrinks with perspective distance");
            spatial.flare_native[0]=1;spatial.flare_position[0][0]=spatial.flare_position[0][1]=50;spatial.flare_shape[0][0]=spatial.flare_shape[0][1]=1;
            auto c=mm_mesh_constants(spatial,0,64,36);require(std::abs(c.objectToWorld[3])<.001f&&std::abs(c.objectToWorld[11]+3.9f)<.001f,"original screen unprojection at distance .1");
            require(std::abs(c.objectToWorld[0]+.011547f)<.00001f,"IL2CPP original radius weight .1");
            memcpy(mm_mesh_camera.view,&identity,64);mm_mesh_camera.view[3]=-3;mm_mesh_camera.view[7]=-4;mm_mesh_camera.view[11]=-5;
            auto translated=mm_mesh_constants(spatial,0,64,36);require(std::abs(translated.objectToWorld[3]-3)<.001f&&std::abs(translated.objectToWorld[7]-4)<.001f&&std::abs(translated.objectToWorld[11]-4.9f)<.001f,"column-vector view inverse follows camera translation");
            memcpy(mm_mesh_camera.view,&identity,64);

            {
                memcpy(mm_mesh_camera.view,&identity,64);memcpy(mm_mesh_camera.vp,&projection,64);
                Params back=spatial;back.flare_native[0]=3;back.flare_position[0][0]=back.flare_position[0][1]=0;back.flare_position[0][2]=-2;back.flare_shape[0][0]=back.flare_shape[0][1]=100;back.flare_options[0][1]=2;
                depthAt(3);context->ClearRenderTargetView(target,base);mm_draw_native_flare(context,target,back,64,36);require(std::abs(read(32,18)[0]-.6f)<.001f,"camera-parent rotation keeps quad facing camera after reversal");
                memcpy(mm_mesh_camera.view,&frontView,64);memcpy(mm_mesh_camera.vp,&frontVp,64);
            }
            // Reproduce the reported half-screen bug: steep downward camera,
            // large screen flare .1m from the eye, old world-XY rotation.
            {
                float a=85*.017453292519943295f,cs=std::cos(a),sn=std::sin(a);
                XMFLOAT4X4 tilt=identity;tilt._11=0;tilt._12=-cs;tilt._13=-sn;tilt._21=-1;tilt._22=tilt._23=0;tilt._31=0;tilt._32=sn;tilt._33=-cs;
                XMFLOAT4X4 tiltVp;XMStoreFloat4x4(&tiltVp,XMMatrixMultiply(XMLoadFloat4x4(&projection),XMLoadFloat4x4(&tilt)));
                memcpy(mm_mesh_camera.view,&tilt,64);memcpy(mm_mesh_camera.vp,&tiltVp,64);
                Params tilted=spatial;tilted.flare_native[0]=1;tilted.flare_position[0][0]=tilted.flare_position[0][1]=50;tilted.flare_shape[0][0]=tilted.flare_shape[0][1]=1000;tilted.flare_shape[0][2]=0;tilted.flare_options[0][1]=2;
                context->ClearRenderTargetView(target,base);require(mm_draw_native_flare(context,target,tilted,64,36),"steep camera screen flare");
                for(int x:{1,5,31,58,62})for(int y:{1,18,34})require(std::abs(read(x,y)[0]-.6f)<.001f,"camera-parent sprite covers both halves and corners");
                auto wrong=mm_mesh_constants(tilted,0,64,36);float scale=.02f*std::tan(mm_mesh_camera.fov*.5f)*1000;
                for(int row=0;row<3;++row)for(int col=0;col<3;++col)wrong.objectToWorld[row*4+col]=0;
                wrong.objectToWorld[0]=-scale;wrong.objectToWorld[5]=scale;wrong.objectToWorld[10]=1;
                {
                    MmDofState saved(context);ID3D11Buffer* oldVsCb{};context->VSGetConstantBuffers(0,1,&oldVsCb);
                    context->ClearRenderTargetView(target,base);context->OMSetRenderTargets(1,&target,nullptr);context->OMSetDepthStencilState(depth_state,0);context->RSSetState(mm_mesh_raster);D3D11_VIEWPORT vp{0,0,64,36,0,1};context->RSSetViewports(1,&vp);
                    context->VSSetShader(mm_mesh_vs,nullptr,0);context->PSSetShader(mm_mesh_ps,nullptr,0);context->GSSetShader(nullptr,nullptr,0);context->HSSetShader(nullptr,nullptr,0);context->DSSetShader(nullptr,nullptr,0);context->IASetInputLayout(nullptr);context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
                    context->VSSetConstantBuffers(0,1,&mm_mesh_cb);context->PSSetConstantBuffers(0,1,&mm_mesh_cb);context->PSSetSamplers(0,1,&noise_sampler);ID3D11ShaderResourceView* views[]{flare_source[0],mm_native_depth};context->PSSetShaderResources(0,2,views);context->OMSetBlendState(mm_mesh_blends[2],nullptr,0xffffffff);context->UpdateSubresource(mm_mesh_cb,0,nullptr,&wrong,0,0);context->Draw(6,0);
                    context->VSSetConstantBuffers(0,1,&oldVsCb);drop(oldVsCb);
                }
                float left=read(5,18)[0],right=read(58,18)[0];
                require(std::abs(left-right)>.3f,"previous world-XY code reproduces half-screen edge");
                std::cout<<"Half-screen reproduction old L/R="<<left<<"/"<<right<<", corrected=.6/.6\n";
                // World-position/ZTest sprites inherit the SAME parent orientation.
                tilted.flare_native[0]=3;tilted.flare_position[0][0]=0;tilted.flare_position[0][1]=-2*sn;tilted.flare_position[0][2]=2*cs;depthAt(3);context->ClearRenderTargetView(target,base);mm_draw_native_flare(context,target,tilted,64,36);
                require(std::abs(read(5,18)[0]-.6f)<.001f&&std::abs(read(58,18)[0]-.6f)<.001f,"world-position flare inherits tilted camera rotation");
                depthAt(1);context->ClearRenderTargetView(target,base);mm_draw_native_flare(context,target,tilted,64,36);require(std::abs(read(32,18)[0]-.2f)<.001f,"tilted world flare still obeys depth");
                memcpy(mm_mesh_camera.view,&frontView,64);memcpy(mm_mesh_camera.vp,&frontVp,64);
            }
            // Actual bridge: select matching HDR -> LDR tone map, reject UI inputs.
            spatial.flare_native[0]=3;spatial.flare_position[0][0]=spatial.flare_position[0][1]=0;spatial.flare_position[0][2]=-2;
            spatial.flare_shape[0][0]=spatial.flare_shape[0][1]=100;spatial.flare_options[0][1]=1;
            // Direct original ScreenToWorldPoint contract: near + DISTANCE.
            // Scale still uses DISTANCE, so the projected quad gets smaller.
            {
                float savedNear=mm_near;mm_near=.05f;
                Params screen=spatial;screen.flare_native[0]=1;screen.flare_position[0][0]=screen.flare_position[0][1]=50;screen.flare_shape[0][0]=screen.flare_shape[0][1]=10;
                auto constants=mm_mesh_constants(screen,0,64,36);
                float pos[]{constants.objectToWorld[3],constants.objectToWorld[7],constants.objectToWorld[11]};
                float cameraZ=frontView._31*pos[0]+frontView._32*pos[1]+frontView._33*pos[2]+frontView._34;
                require(std::abs(cameraZ+.15f)<.00001f,"original unprojection adds camera near to fixed distance");
                float projectedHalfHeight=std::abs(constants.objectToWorld[5]*projection._22/cameraZ)*.5f;
                require(std::abs(projectedHalfHeight-2.f/3)<.00001f,"original radius at near+.1 reduces projected coverage");
                screen.pjsk_near[0]=.1f;constants=mm_mesh_constants(screen,0,64,36);
                pos[0]=constants.objectToWorld[3];pos[1]=constants.objectToWorld[7];pos[2]=constants.objectToWorld[11];
                cameraZ=frontView._31*pos[0]+frontView._32*pos[1]+frontView._33*pos[2]+frontView._34;
                require(std::abs(cameraZ+.2f)<.00001f,"PJSK_NEAR drives source projection distance");
                require(std::abs(mm_near-.05f)<.000001f,"PJSK_NEAR leaves native depth near unchanged");
                int savedPv=loaded_pv;auto savedEvents=events;loaded_pv=941;
                Event on{};on.opcode=185;on.values[0]=1000;Event off=on;off.tick=100000;off.values[0]=0;events={on,off};
                require(std::abs(evaluate_params(941,0,true).pjsk_near[0]-.1f)<.00001f,"near DSC scale10000");
                require(evaluate_params(941,1000000000,true).pjsk_near[0]==0,"zero returns to native projection near");
                require(std::abs(evaluate_params(941,500000000,false).pjsk_near[0]-.1f)<.00001f,"backward seek evaluates near in both partitions");
                loaded_pv=savedPv;events=std::move(savedEvents);mm_near=savedNear;
            }
            // Native tone-map fixture: original PS/VS retained by the bridge.
            // Dark HDR input .01 becomes .2 at gain2; old HDR injection .4
            // would become 2*sqrt(.41)>1 instead of the authored .2+.4=.6.
            std::vector<float> hdrPixels(64*36*4);for(int i=0;i<64*36;++i){hdrPixels[i*4]=.01f;hdrPixels[i*4+1]=.04f;hdrPixels[i*4+2]=.09f;hdrPixels[i*4+3]=.7f;}
            context->UpdateSubresource(dofSource,0,nullptr,hdrPixels.data(),64*16,0);
            const char* nativeTone=R"HLSL(
cbuffer ToneMap:register(b1){float4 exposure;float4 fade;float4 scale;float4 offset;float4 texcoords[3];};
Texture2D Scene:register(t0);SamplerState Linear:register(s0);
struct V{float4 position:SV_Position;float2 uv:TEXCOORD0;};
V VS(uint id:SV_VertexID){V v;v.uv=float2(id&1,id>>1);v.position=float4(v.uv*float2(2,-2)+float2(-1,1),0,1);return v;}
float4 PS(V i):SV_Target{float4 v=Scene.Sample(Linear,i.uv);v.rgb=exposure.x*sqrt(max(v.rgb,0));
 if(fade.w>0){if(scale.w==0)v.rgb=lerp(v.rgb,fade.rgb,fade.w);else if(scale.w==2)v.rgb+=fade.rgb;else v.rgb*=fade.rgb;}return v;}
)HLSL";
            ID3D11VertexShader* toneVs{};ID3D11PixelShader* tonePs{};ID3DBlob* toneCode{};
            require(SUCCEEDED(D3DCompile(nativeTone,strlen(nativeTone),nullptr,nullptr,nullptr,"VS","vs_5_0",0,0,&toneCode,nullptr)),"native tone VS compile");device->CreateVertexShader(toneCode->GetBufferPointer(),toneCode->GetBufferSize(),nullptr,&toneVs);drop(toneCode);
            require(SUCCEEDED(D3DCompile(nativeTone,strlen(nativeTone),nullptr,nullptr,nullptr,"PS","ps_5_0",0,0,&toneCode,nullptr)),"native tone PS compile");device->CreatePixelShader(toneCode->GetBufferPointer(),toneCode->GetBufferSize(),nullptr,&tonePs);drop(toneCode);
            D3D11_BUFFER_DESC toneDesc{};toneDesc.ByteWidth=128;toneDesc.BindFlags=D3D11_BIND_CONSTANT_BUFFER;ID3D11Buffer* toneCb{};require(SUCCEEDED(device->CreateBuffer(&toneDesc,nullptr,&toneCb)),"native tone constants");
            auto ldrDesc=sourceDesc;ldrDesc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;ldrDesc.BindFlags=D3D11_BIND_RENDER_TARGET;
            ID3D11Texture2D *ldr{},*ldrRead{};ID3D11RenderTargetView* ldrTarget{};
            require(SUCCEEDED(device->CreateTexture2D(&ldrDesc,nullptr,&ldr))&&SUCCEEDED(device->CreateRenderTargetView(ldr,nullptr,&ldrTarget)),"tone map target fixture");
            ldrDesc.BindFlags=0;ldrDesc.Usage=D3D11_USAGE_STAGING;ldrDesc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;device->CreateTexture2D(&ldrDesc,nullptr,&ldrRead);
            auto readLdr=[&](){context->CopyResource(ldrRead,ldr);D3D11_MAPPED_SUBRESOURCE map{};require(SUCCEEDED(context->Map(ldrRead,0,D3D11_MAP_READ,0,&map)),"LDR read");auto bytes=static_cast<unsigned char*>(map.pData)+18*map.RowPitch+32*4;std::array<float,4> value{};for(int i=0;i<4;++i)value[i]=bytes[i]/255.f;context->Unmap(ldrRead,0);return value;};
            mm_native_hdr=dofSourceView;mm_native_hdr->AddRef();loaded_pv=941;events.clear();Event nativeEvent{};nativeEvent.opcode=184;
            const int values[]{0,1,0,2,4000,2000,1000,0,0,-20000,1000000,1000000,0,10000,10000,1};std::copy(std::begin(values),std::end(values),nativeEvent.values.begin());events.push_back(nativeEvent);
            depthAt(3);D3D11_VIEWPORT vp{0,0,64,36,0,1};context->RSSetViewports(1,&vp);
            float toneData[32]{};toneData[0]=2;toneData[4]=.1f;toneData[5]=.2f;toneData[6]=.3f;
            for(float gain:{1.f,2.f})for(int fadeMode:{0,1,2})for(float fadeAmount:{0.f,.5f,1.f}){
                toneData[0]=gain;
                toneData[7]=fadeAmount;toneData[11]=float(fadeMode);context->UpdateSubresource(toneCb,0,nullptr,toneData,0,0);
                context->OMSetRenderTargets(1,&ldrTarget,nullptr);context->PSSetShaderResources(0,1,&dofSourceView);context->PSSetSamplers(0,1,&sampler);context->PSSetConstantBuffers(1,1,&toneCb);
                context->VSSetShader(toneVs,nullptr,0);context->PSSetShader(tonePs,nullptr,0);context->IASetInputLayout(nullptr);context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);context->RSSetState(raster_state);context->OMSetBlendState(blend_state,nullptr,~0u);context->OMSetDepthStencilState(depth_state,0);
                require(SekaiPostEffectsRenderToneMapped(context,941,0,4,0),"native tone-map source identified");auto output=readLdr();
                current_pv=941;current_time_ns=0;
                require(mm_pv_session.begin_ending(0x1000),"successful end holds native fade scene");
                SekaiPostEffectsUpdateTime(-1,0,false);
                require(mm_pv_session.ending(941)&&current_pv==941,"ended clock cannot clear native fade effects");
                require(SekaiPostEffectsRenderToneMapped(context,-1,999999999,4,0),"fade tail renders held PV state despite cleared caller id");
                // Same valid HDR/ToneMap inputs and stale PV id must not draw in a menu.
                mm_dof_active.store(true);mm_mesh_active.store(true);
                require(mm_pv_session.finished(0x1000),"native finish notification");mm_disable_session_render();
                SekaiPostEffectsUpdateTime(941,0,true);
                require(!mm_dof_active.load()&&!mm_mesh_active.load(),"stale clock cannot re-arm DoF/mesh after finish");
                require(!SekaiPostEffectsRenderToneMapped(context,941,0,4,0),"menu rejects stale PV with a valid tone-map source");
                require(mm_pv_session.loaded(0x1000,0x10c8,941,true),"new native PV load re-arms session");
                // This test supplies DSC and textures in memory; mark that fixture as loaded
                // for the new session. Real file reload is covered by SekaiCamDecoTest.
                loaded_session_revision=cam_deco::session_revision();
                require(SekaiPostEffectsRenderToneMapped(context,941,0,4,0),"same-PV replay renders after native load");

                for(int i=0;i<3;++i){float scene[]{.1f,.2f,.3f};float flare[]{.4f,.2f,.1f};float expected=scene[i]*gain+flare[i];if(fadeAmount>0)expected=fadeMode==0?expected*(1-fadeAmount)+toneData[4+i]*fadeAmount:fadeMode==2?expected+toneData[4+i]:expected*toneData[4+i];require(std::abs(output[i]-expected)<.006f,"gamma-authored flare AFTER exposure BEFORE all native fade modes");}
                require(std::abs(output[3]-.7f)<.006f,"scene alpha preserved");
                ID3D11PixelShader* restoredPs{};ID3D11Buffer* restoredCb{};context->PSGetShader(&restoredPs,nullptr,nullptr);context->PSGetConstantBuffers(1,1,&restoredCb);require(restoredPs==tonePs&&restoredCb==toneCb,"original native shader/constants restored");drop(restoredPs);drop(restoredCb);
            }
            // Non-mesh effects must use the same pre-fade path, including
            // when no mesh is enabled. A full black fade covers every result.
            // Reproduce 70221's color-only path: no Mesh/DoF capture is available.
            // Identify the real native ToneMap by its actual t2 table instead.
            drop(mm_native_hdr);drop(mm_native_depth);mm_mesh_camera.valid=false;
            D3D11_TEXTURE2D_DESC tableDesc{};tableDesc.Width=512;tableDesc.Height=1;tableDesc.MipLevels=tableDesc.ArraySize=tableDesc.SampleDesc.Count=1;tableDesc.Format=DXGI_FORMAT_R16G16_FLOAT;tableDesc.BindFlags=D3D11_BIND_SHADER_RESOURCE;
            ID3D11Texture2D* tableTexture{};ID3D11ShaderResourceView* tableView{};
            require(SUCCEEDED(device->CreateTexture2D(&tableDesc,nullptr,&tableTexture))&&SUCCEEDED(device->CreateShaderResourceView(tableTexture,nullptr,&tableView)),"native 70221 tone-table fixture");
            context->PSSetShaderResources(2,1,&tableView);
            std::vector<Event> effectsToCheck;
            auto addEffect=[&](int op,std::initializer_list<int> values){Event e{};e.opcode=op;std::copy(values.begin(),values.end(),e.values.begin());effectsToCheck.push_back(e);};
            addEffect(183,{10000});addEffect(171,{10000,8000,6000,10000,10000,10000,5000,5000,5000,5000});
            addEffect(172,{0,10000,5000,2000,5000,5000,10000});addEffect(173,{100,450000});
            addEffect(174,{200,5000,5000});addEffect(175,{20000,200});addEffect(177,{1,0,0,0,5000,5000,5000,5000,0});
            addEffect(178,{10000,1000,10000,0,0,1000,1000,0,0,0});
            for(const auto& effect:effectsToCheck){
                events={effect};toneData[0]=2;toneData[4]=toneData[5]=toneData[6]=0;toneData[7]=1;toneData[11]=0;
                context->UpdateSubresource(toneCb,0,nullptr,toneData,0,0);context->OMSetRenderTargets(1,&ldrTarget,nullptr);context->PSSetShaderResources(0,1,&dofSourceView);context->PSSetSamplers(0,1,&sampler);context->PSSetConstantBuffers(1,1,&toneCb);
                context->VSSetShader(toneVs,nullptr,0);context->PSSetShader(tonePs,nullptr,0);context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
                if(effect.opcode==172||effect.opcode==183){
                    toneData[7]=0;context->UpdateSubresource(toneCb,0,nullptr,toneData,0,0);
                    require(SekaiPostEffectsRenderToneMapped(context,941,0,4,0),"color effect works WITHOUT native HDR/depth/camera capture");auto lit=readLdr();
                    require(lit[0]>(effect.opcode==172?.3f:.79f),"incident light and Solarisation visibly render on color-only PV");
                    toneData[7]=1;context->UpdateSubresource(toneCb,0,nullptr,toneData,0,0);
                }
                require(SekaiPostEffectsRenderToneMapped(context,941,0,4,0),"non-mesh effect uses pre-fade bridge");auto black=readLdr();require(black[0]==0&&black[1]==0&&black[2]==0,"native black scene fade covers ALL Sekai effects");
                SekaiPostEffectsRender(context,ldrTarget,941,0);auto after=readLdr();require(after[0]==0&&after[1]==0&&after[2]==0,"no post-fade Sekai repaint");
                require(SekaiPostEffectsPrepareFlare(context,941,0)==nullptr,"old post-fade prepare path disabled");
            }
            context->PSSetShaderResources(0,1,&flare_source[0]);require(!SekaiPostEffectsRenderToneMapped(context,941,0,4,0),"unrelated UI texture rejected");
            require(SekaiPostEffectsPrepareHdr(context,941,0)==nullptr,"old HDR injection disabled");
            context->PSSetShaderResources(0,1,&dofSourceView);context->PSSetShaderResources(2,1,&flare_source[0]);
            require(!SekaiPostEffectsRenderToneMapped(context,941,0,4,0),"unrelated HDR pass without native tone table rejected");
            ID3D11ShaderResourceView* noTable{};context->PSSetShaderResources(2,1,&noTable);drop(tableView);drop(tableTexture);
            drop(toneVs);drop(tonePs);drop(toneCb);drop(ldrRead);drop(mm_native_hdr);drop(ldrTarget);drop(ldr);events.clear();loaded_pv=-1;
            drop(mm_native_depth);drop(flare_source[0]);flare_source[0]=originalFlare;
        }
        constexpr float nearPlane=.1f,farPlane=100.f;
        auto setDepth=[&](float distance){float z=(1/distance-1/farPlane)/(1/nearPlane-1/farPlane);std::vector<float> pixels(64*36,z);context->UpdateSubresource(dofDepth,0,nullptr,pixels.data(),64*4,0);};
        auto sourcePattern=[&](){std::vector<float> pixels(64*36*4);for(int y=0;y<36;++y)for(int x=0;x<64;++x){auto i=(y*64+x)*4;pixels[i]=pixels[i+1]=pixels[i+2]=(x%2)?1.f:0.f;pixels[i+3]=1.f;}context->UpdateSubresource(dofSource,0,nullptr,pixels.data(),64*16,0);};
        sourcePattern();Params dof=neutral;dof.dof[0]=1;dof.dof[1]=5;dof.dof[2]=1.4f;dof.dof[3]=100;dof.dof_extra[1]=1;
        setDepth(5);require(mm_apply_dof(context,dofSourceView,dofDepthView,target,64,36,nearPlane,farPlane,dof),"focused DoF");
        require(read(32,18)[0]<.015f&&read(33,18)[0]>.985f,"in-focus detail is preserved");
        setDepth(20);require(mm_apply_dof(context,dofSourceView,dofDepthView,target,64,36,nearPlane,farPlane,dof),"background DoF");
        require(read(32,18)[0]>.015f,"background gets blurred");
        // MM+ dynamic render resolution occupies only a subrectangle of the
        // allocated depth texture. The untouched region must never be sampled.
        {
            std::vector<float> croppedDepth(64*36,0.f);
            const float z=(1/5.f-1/farPlane)/(1/nearPlane-1/farPlane);
            for(int y=0;y<18;++y)for(int x=0;x<32;++x)croppedDepth[y*64+x]=z;
            context->UpdateSubresource(dofDepth,0,nullptr,croppedDepth.data(),64*4,0);
            require(mm_apply_dof(context,dofSourceView,dofDepthView,target,64,36,nearPlane,farPlane,dof,.5f,.5f),"cropped depth viewport");
            require(read(32,18)[0]<.015f&&read(61,31)[0]>.985f,"focus survives 50 percent render scale");
            require(mm_apply_dof(context,dofSourceView,dofDepthView,target,64,36,nearPlane,farPlane,dof),"old full depth sampling repro");
            require(read(32,18)[0]>.03f,"old full-texture mapping demonstrably loses focus");
            // A different current camera must use its own clipping planes.
            const float n=.35f,f=350.f;float depthZ=(1/5.f-1/f)/(1/n-1/f);
            std::fill(croppedDepth.begin(),croppedDepth.end(),depthZ);
            context->UpdateSubresource(dofDepth,0,nullptr,croppedDepth.data(),64*4,0);
            require(mm_apply_dof(context,dofSourceView,dofDepthView,target,64,36,n,f,dof),"current camera clip planes");
            require(read(32,18)[0]<.015f,"current camera focal plane");
        }
        // Actual RenderDoc EID5882: reversed depth, near=.05, far~6026.
        // The former regular-Z reconstruction saturated every CoC to -1.
        {
            const float n=.05f,f=6026.f,focus=3.6369f;
            Params captureDof=dof;captureDof.dof[1]=focus;
            std::vector<float> pixels(64*36,(1/focus-1/f)/(1/n-1/f));
            context->UpdateSubresource(dofDepth,0,nullptr,pixels.data(),64*4,0);
            require(mm_apply_dof(context,dofSourceView,dofDepthView,target,64,36,n,f,captureDof),"captured reverse-Z focus");
            require(read(32,18)[0]<.015f&&read(33,18)[0]>.985f,"captured clip range preserves focal detail");
            const float backgroundZ=.0021010274f;
            require(std::abs(1/(1/f+backgroundZ*(1/n-1/f))-23.7f)<.2f,"captured background reverse-Z distance");
            const float formerCoc=(1-focus*(1/n+backgroundZ*(1/f-1/n)))*.6148344f;
            require(formerCoc<-1,"captured old mapping saturates foreground CoC");
        }
        setDepth(.5f);dof.dof_extra[0]=1;require(mm_apply_dof(context,dofSourceView,dofDepthView,target,64,36,nearPlane,farPlane,dof),"foreground disabled");
        require(read(32,18)[0]<.015f,"foreground switch preserves foreground detail");
        dof.dof_extra[0]=0;require(mm_apply_dof(context,dofSourceView,dofDepthView,target,64,36,nearPlane,farPlane,dof),"foreground enabled");require(read(32,18)[0]>.03f,"foreground gets blurred");
        dof.dof[2]=0;require(!mm_apply_dof(context,dofSourceView,dofDepthView,target,64,36,nearPlane,farPlane,dof),"invalid lens bypass");
        require(mm_bg.h==256,"small preview quality allocation");
        // Fixed HQ allocation at game resolution, and full render-state restore.
        sourceDesc.Width=1920;sourceDesc.Height=1080;sourceDesc.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;
        sourceDesc.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET;
        ID3D11Texture2D* large{};ID3D11ShaderResourceView* largeView{};ID3D11RenderTargetView* largeTarget{};
        require(SUCCEEDED(device->CreateTexture2D(&sourceDesc,nullptr,&large))&&SUCCEEDED(device->CreateShaderResourceView(large,nullptr,&largeView))&&SUCCEEDED(device->CreateRenderTargetView(large,nullptr,&largeTarget)),"HD fixture");
        context->ClearRenderTargetView(largeTarget,base);context->OMSetRenderTargets(1,&target,nullptr);
        dof.dof[2]=1.4f;setDepth(5);require(mm_apply_dof(context,largeView,dofDepthView,largeTarget,1920,1080,nearPlane,farPlane,dof),"HD DoF");
        require(mm_bg.h==1024&&mm_bg.w==1820&&mm_bg_low.h==512,"fixed HQ dimensions");
        ID3D11RenderTargetView* restored{};context->OMGetRenderTargets(1,&restored,nullptr);require(restored==target,"native render target restored");drop(restored);
        drop(largeView);drop(largeTarget);drop(large);
        drop(dofSourceView);drop(dofSource);drop(dofDepthView);drop(dofDepth);
        {
            auto originalMipPath=std::filesystem::path("sekai_post_effects/cat_loving/release_mesh_solar_start500/rom/script_effect/pv_941/common_texture_alpha.png.pjskmips");
            auto view=mm_load_original_mips(device,originalMipPath);require(view!=nullptr,"original ASTC-decoded mip chain loads");
            ID3D11Resource* resource{};view->GetResource(&resource);ID3D11Texture2D* mipTexture{};resource->QueryInterface(__uuidof(ID3D11Texture2D),reinterpret_cast<void**>(&mipTexture));D3D11_TEXTURE2D_DESC desc{};mipTexture->GetDesc(&desc);require(desc.Width==256&&desc.Height==256&&desc.MipLevels==9,"all nine authored mip levels preserved");drop(mipTexture);drop(resource);drop(view);
        }
        {
            loaded_pv=941;loaded_session_revision=cam_deco::session_revision();
            events={{0,181,{1,20000,30000,500000,0,10000}},{10,191,{0}},{12,181,{1,25000,30000,500000,0,10000}},{20,191,{1}}};
            for(int tick:{0,10,12,20,15,0}){
                auto v=evaluate_params(941,tick*10000LL,false);
                require(mm_dof_enabled(v)&&allow_camera_dof(v,true),"main DoF preserved");
                require(allow_camera_dof(v,false)==(tick<10||tick>=20),"SUB_DOF default, disable, restore, seek");
            }
        }
        load_events_for_pv(942);require(evaluate_params(942,0,true).pjsk_near[0]==0,"PV change resets near state");
        if(argc>1){mod_directory=std::filesystem::path(argv[1]);int pv=argc>2?std::stoi(argv[2]):70225;loaded_pv=-1;load_events_for_pv(pv);require(!events.empty(),"MM DB and real effect DSC");
            if(pv==70239){
                std::map<std::filesystem::path,std::string> buffers;
                auto queueFile=[&](std::filesystem::path path){
                    std::ifstream in(path,std::ios::binary);
                    require(bool(in),"queue fixture file");
                    auto fake=path;fake+=L".memory_only";
                    auto& bytes=buffers[fake];bytes.assign(std::istreambuf_iterator<char>(in),{});
                    queuedBytes[fake]=bytes;
                    return fake;
                };
                for(auto& path:lut_paths)path=queueFile(path);
                for(auto& path:flare_paths){
                    auto mips=path;mips+=L".pjskmips";path=queueFile(path);
                    if(std::filesystem::exists(mips)){
                        auto key=path;key+=L".pjskmips";queuedBytes[key]=queuedBytes.at(queueFile(mips));
                    }
                }
                OnResize(nullptr);
                warm_assets(device);
                require(meshAssets.size()==2&&meshAssets.at(0)&&meshAssets.at(1)&&noise_views.at(2),"preloaded native and noise textures");
                require(lut_views.size()==11&&mm_dof_cb&&mm_mesh_ps&&overlay_scope::ps,"preloaded LUTs and shaders");
                for(auto& [i,l]:lut_views)require(l.view!=nullptr,"valid LUT");
                queuedBytes.clear();buffers.clear();
                auto savedNoise=noise_views.at(2);
                auto savedMesh=meshAssets.at(1);
                load_events_for_pv(pv);warm_assets(device);
                require(noise_views.at(2)==savedNoise&&meshAssets.at(1)==savedMesh,"reused textures");
                {
            loaded_pv=941;loaded_session_revision=cam_deco::session_revision();
            events={{0,181,{1,20000,30000,500000,0,10000}},{10,191,{0}},{12,181,{1,25000,30000,500000,0,10000}},{20,191,{1}}};
            for(int tick:{0,10,12,20,15,0}){
                auto v=evaluate_params(941,tick*10000LL,false);
                require(mm_dof_enabled(v)&&allow_camera_dof(v,true),"main DoF preserved");
                require(allow_camera_dof(v,false)==(tick<10||tick>=20),"SUB_DOF default, disable, restore, seek");
            }
        }
        load_events_for_pv(942);
                require(noise_views.empty()&&meshAssets.empty()&&lut_views.empty(),"released on switch");
                load_events_for_pv(pv);
                std::cout<<"PASS 70239 prewarm, reuse and switch\n";
            }
            std::vector<Event> complete;require(read_dsc(pv,complete),"complete actual DSC parse, including native commands");
            require(std::none_of(complete.begin(),complete.end(),[](const Event& e){return e.opcode==52;}),"native Fade remains with the game");
            auto nearEvent=std::find_if(events.begin(),events.end(),[](const Event& e){return e.opcode==185;});
            if(nearEvent!=events.end())require(std::abs(evaluate_params(pv,std::int64_t(nearEvent->tick)*10000,true).pjsk_near[0]-std::max(0.f,nearEvent->values[0]/10000.f))<.000001f,"real binary near record reaches effect evaluation");
            std::cout<<"DSC events="<<events.size()<<"\n";}
        std::cout<<"PASS D3D11 WARP: native Mesh Flare six blend modes/alpha/depth/world, native tone-map/fade bridge, Solarisation, original nine mip levels, DoF regression and shared DSC\n";
        return 0;
    }catch(const std::exception& e){std::cerr<<"FAIL "<<e.what()<<"\n";return 1;}
}
