Texture2D<float4> light:register(t124);
Texture2D<float> transmission:register(t122);
Texture2D<float> sceneZ:register(t123);
SamplerState clampLinear:register(s15);
cbuffer Params:register(b12){float4 tint,direction,shape,weights,glow,core;};
cbuffer Tone:register(b1){float4 exposure,fade,scale;};
float4 visible(float4 p:SV_POSITION):SV_Target {
 int3 xy=int3(p.xy,0);
 float4 s=light.Load(xy);
 s.rgb*=sqrt(transmission.Load(xy));
 if(sceneZ.Load(xy)>s.a*1.002+1e-6)return 0;
 return float4(s.rgb,dot(s.rgb,float3(1,1,1))*s.a*64);
}
float4 taps(float2 uv,float lod,float2 pixel){
 float4 sum=0;
 [unroll]for(int i=0;i<4;i++)sum+=light.SampleLevel(clampLinear,uv+float2((i&1)?1:-1,(i&2)?1:-1)*pixel*exp2(lod)*.55,lod);
 return sum*.25;
}
float4 addHalo(float4 p:SV_POSITION):SV_Target {
 uint w,h;light.GetDimensions(w,h);
 float2 pixel=1./float2(w,h),uv=p.xy*pixel;
 float lod=clamp(log2(1+glow.y*glow.y*h/1080.),0,7);
 float4 s=lerp(taps(uv,max(lod-1,0),pixel),taps(uv,lod+.65,pixel),.3+.6*glow.w);
 float z=s.a/max(dot(s.rgb,float3(64,64,64)),1e-7);
 float3 rim=1-exp2(-max(s.rgb,0)*glow.x);
 rim*=1-smoothstep(z*1.04+1e-6,z*1.16+2e-6,sceneZ.Load(int3(p.xy,0)));
 if(fade.w>0){
  if(scale.w==0)rim*=saturate(1-fade.w);
  else if(scale.w!=2)rim*=fade.rgb;
 }
 return float4(rim*sqrt(transmission.Load(int3(p.xy,0))),0);
}

