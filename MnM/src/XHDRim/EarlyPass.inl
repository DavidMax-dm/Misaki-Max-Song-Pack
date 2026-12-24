// Reuse the tone mapper's quad before Sekai applies its color grading.
template<class Draw> void afterTone(ID3D11DeviceContext* c,Draw draw,UINT start){
 auto& b=bloom;
 if(!b.ready||!b.visible||!b.addHalo||!b.plus||!active||!xr::enabled||
    c->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)return;
 ComPtr<ID3D11PixelShader> ps;c->PSGetShader(&ps,nullptr,nullptr);
 {std::lock_guard lock(mutex);if(!tonePasses.contains(ps.Get()))return;}
 selectToneInput(c);
 if(!b.ready||!b.sceneZ||!b.filtered)return;
 ComPtr<ID3D11RenderTargetView> rt;ComPtr<ID3D11DepthStencilView> ds;
 c->OMGetRenderTargets(1,&rt,&ds);if(!rt||ds)return;
 D3D11_VIEWPORT vp{};UINT count=1;c->RSGetViewports(&count,&vp);
 if(count!=1||vp.Width!=b.width||vp.Height!=b.height)return;
 ComPtr<ID3D11BlendState> blend;float factor[4];UINT mask;
 c->OMGetBlendState(&blend,factor,&mask);
 ComPtr<ID3D11ShaderResourceView> z,light;
 c->PSGetShaderResources(123,1,&z);c->PSGetShaderResources(124,1,&light);
 ComPtr<ID3D11Buffer> cb;c->PSGetConstantBuffers(12,1,&cb);
 ComPtr<ID3D11SamplerState> sm;c->PSGetSamplers(15,1,&sm);
 ComPtr<ID3D11ShaderResourceView> oldTrans;c->PSGetShaderResources(122,1,&oldTrans);
 c->PSSetShaderResources(122,1,b.transmission.GetAddressOf());
 b.ready=false;
 c->OMSetRenderTargets(1,b.filteredRT.GetAddressOf(),nullptr);
 c->OMSetBlendState(nullptr,nullptr,~0u);
 c->PSSetShaderResources(123,1,b.sceneZ.GetAddressOf());
 c->PSSetShaderResources(124,1,b.input.GetAddressOf());
 c->PSSetShader(b.visible.Get(),nullptr,0);
 draw(c,4,start);
 c->OMSetRenderTargets(1,rt.GetAddressOf(),nullptr);
 c->GenerateMips(b.filtered.Get());
 c->OMSetBlendState(b.plus.Get(),nullptr,~0u);
 c->PSSetConstantBuffers(12,1,params.GetAddressOf());
 c->PSSetSamplers(15,1,mask_sampler.GetAddressOf());
 c->PSSetShaderResources(124,1,b.filtered.GetAddressOf());
 c->PSSetShader(b.addHalo.Get(),nullptr,0);
 draw(c,4,start);
 c->PSSetShaderResources(122,1,oldTrans.GetAddressOf());
 c->PSSetShader(ps.Get(),nullptr,0);
 c->PSSetShaderResources(123,1,z.GetAddressOf());c->PSSetShaderResources(124,1,light.GetAddressOf());
 c->PSSetSamplers(15,1,sm.GetAddressOf());c->PSSetConstantBuffers(12,1,cb.GetAddressOf());
 c->OMSetBlendState(blend.Get(),factor,mask);
}

// Replay only alpha-blended, read-only-depth stage geometry. The same PS
// preserves texture alpha, discard, culling and the original depth test.
template<class Draw> void recordTransmission(ID3D11DeviceContext* c,Draw draw){
 if(!bloom.transBlend||(!bloom.ready&&!spareBloom.ready))return;
 ComPtr<ID3D11BlendState> blend;float factor[4];UINT mask;
 c->OMGetBlendState(&blend,factor,&mask);if(!blend)return;
 D3D11_BLEND_DESC desc{};blend->GetDesc(&desc);auto& t=desc.RenderTarget[0];
 if(!t.BlendEnable||t.SrcBlend!=D3D11_BLEND_SRC_ALPHA||t.DestBlend!=D3D11_BLEND_INV_SRC_ALPHA||t.BlendOp!=D3D11_BLEND_OP_ADD||!(t.RenderTargetWriteMask&7))return;
 ComPtr<ID3D11DepthStencilState> state;UINT ref;c->OMGetDepthStencilState(&state,&ref);if(!state)return;
 D3D11_DEPTH_STENCIL_DESC ds{};state->GetDesc(&ds);
 if(ds.StencilEnable||!ds.DepthEnable||ds.DepthWriteMask!=D3D11_DEPTH_WRITE_MASK_ZERO)return;
 ComPtr<ID3D11RenderTargetView> rt;ComPtr<ID3D11DepthStencilView> depth;
 c->OMGetRenderTargets(1,&rt,&depth);if(!rt||!depth)return;
 ComPtr<ID3D11Resource> src;rt->GetResource(&src);
 auto& b=bloom.sourceKey==src.Get()?bloom:spareBloom;
 if(!b.ready||b.sourceKey!=src.Get()||!b.transRT)return;
 c->OMSetRenderTargets(1,b.transRT.GetAddressOf(),depth.Get());
 c->OMSetBlendState(bloom.transBlend.Get(),factor,mask);
 draw();
 c->OMSetBlendState(blend.Get(),factor,mask);
 c->OMSetRenderTargets(1,rt.GetAddressOf(),depth.Get());
}
