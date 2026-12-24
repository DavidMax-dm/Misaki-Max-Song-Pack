Texture2D scene : register(t0);
Texture2D light : register(t124);
SamplerState original : register(s0);
SamplerState linearClamp : register(s15);
cbuffer XHDRim : register(b12){float4 tint,direction,shape,weights,glow,core;};
float3 blur(float2 uv,float lod,float2 pixel){
 float2 offset=pixel*exp2(lod)*0.55;
 float3 sum=0;
 [unroll]for(int i=0;i<4;i++)
  sum+=light.SampleLevel(linearClamp,uv+float2((i&1)?1:-1,(i&2)?1:-1)*offset,lod).rgb;
 return sum*.25;
}
#ifdef BEFORE_FADE
cbuffer ToneMap : register(b1){float4 Exposure,Fade,ToneScale;};
#else
cbuffer ToneMap : register(b11){float4 Exposure,Fade,ToneScale;};
#endif
float4 main(float4 pos:SV_POSITION,float2 uv:TEXCOORD0):SV_Target0 {
 float4 color=scene.Sample(original,uv.xy);
 uint w,h; light.GetDimensions(w,h);
 float2 pixel=1.0/float2(w,h);
 float lod=clamp(log2(1+glow.y*glow.y*h/1080.0),0,7);
 float3 halo=lerp(blur(uv.xy,max(lod-1,0),pixel),blur(uv.xy,lod+.65,pixel),.3+.6*glow.w);
 float3 rim=1-exp2(-max(halo,0)*glow.x);
#ifdef BEFORE_FADE
 // Sekai scene fade, after post effects and before AA. Retain scene alpha.
 color.rgb+=rim;
 if(Fade.w>0){
  if(ToneScale.w==0)color.rgb=lerp(color.rgb,Fade.rgb,Fade.w);
  else if(ToneScale.w==2)color.rgb+=Fade.rgb;
  else color.rgb*=Fade.rgb;
 }
#else
 // Native path already faded the scene. Only transform the added contribution.
 if(Fade.w>0){
  if(ToneScale.w==0)rim*=saturate(1-Fade.w);
  else if(ToneScale.w!=2)rim*=Fade.rgb;
 }
 color.rgb+=rim;
#endif
 return color;
}
