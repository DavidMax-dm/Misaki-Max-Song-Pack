// Sat Jul 18 22:24:13 2026

cbuffer Shader : register(b0)
{
  uint4 g_shader_flags : packoffset(c0);
}

cbuffer Scene : register(b1)
{
  float4 g_irradiance_r_transforms[4] : packoffset(c0);
  float4 g_irradiance_g_transforms[4] : packoffset(c4);
  float4 g_irradiance_b_transforms[4] : packoffset(c8);
  float4 g_light_env_stage_diffuse : packoffset(c12);
  float4 g_light_env_stage_specular : packoffset(c13);
  float4 g_light_env_chara_diffuse : packoffset(c14);
  float4 g_light_env_chara_ambient : packoffset(c15);
  float4 g_light_env_chara_specular : packoffset(c16);
  float4 g_light_env_reflect_diffuse : packoffset(c17);
  float4 g_light_env_reflect_ambient : packoffset(c18);
  float4 g_light_env_reflect_specular : packoffset(c19);
  float4 g_light_env_proj_diffuse : packoffset(c20);
  float4 g_light_env_proj_specular : packoffset(c21);
  float4 g_light_env_proj_position : packoffset(c22);
  float4 g_light_stage_dir : packoffset(c23);
  float4 g_light_stage_diff : packoffset(c24);
  float4 g_light_stage_spec : packoffset(c25);
  float4 g_light_chara_dir : packoffset(c26);
  float4 g_light_chara_spec : packoffset(c27);
  float4 g_light_chara_luce : packoffset(c28);
  float4 g_light_chara_back : packoffset(c29);
  float4 g_light_face_diff : packoffset(c30);
  float4 g_chara_color0 : packoffset(c31);
  float4 g_chara_color1 : packoffset(c32);
  float4 g_chara_f_dir : packoffset(c33);
  float4 g_chara_f_ambient : packoffset(c34);
  float4 g_chara_f_diffuse : packoffset(c35);
  float4 g_chara_tc_param : packoffset(c36);
  float4 g_fog_depth_color : packoffset(c37);
  float4 g_fog_height_params : packoffset(c38);
  float4 g_fog_height_color : packoffset(c39);
  float4 g_fog_bump_params : packoffset(c40);
  float4 g_fog_state_params : packoffset(c41);
  float4 g_normal_tangent_transforms[3] : packoffset(c42);
  float4 g_esm_param : packoffset(c45);
  float4 g_self_shadow_receivers[6] : packoffset(c46);
  float4 g_shadow_ambient : packoffset(c52);
  float4 g_shadow_ambient1 : packoffset(c53);
  float4 g_framebuffer_size : packoffset(c54);
  float4 g_light_reflect_dir : packoffset(c55);
  float4 g_clip_plane : packoffset(c56);
  float4 g_npr_cloth_spec_color : packoffset(c57);
  float4 g_view[3] : packoffset(c58);
  float4 g_view_inverse[3] : packoffset(c61);
  float4 g_projection_view[4] : packoffset(c64);
  float4 g_view_position : packoffset(c68);
  float4 g_light_projection[4] : packoffset(c69);
  float4 g_light_projection_depth[4] : packoffset(c73);
  float4 g_foward_z_projection_row2 : packoffset(c77);
}

cbuffer Batch : register(b2)
{
  float4 g_transforms[4] : packoffset(c0);
  float4 g_worlds[3] : packoffset(c4);
  float4 g_worlds_invtrans[3] : packoffset(c7);
  float4 g_worldview[3] : packoffset(c10);
  float4 g_worldview_inverse[3] : packoffset(c13);
  float4 g_joint[3] : packoffset(c16);
  float4 g_joint_inverse[3] : packoffset(c19);
  float4 g_texcoord_transforms[4] : packoffset(c22);
  float4 g_blend_color : packoffset(c26);
  float4 g_offset_color : packoffset(c27);
  float4 g_material_state_diffuse : packoffset(c28);
  float4 g_material_state_ambient : packoffset(c29);
  float4 g_material_state_emission : packoffset(c30);
  float4 g_material_state_shininess : packoffset(c31);
  float4 g_material_state_specular : packoffset(c32);
  float4 g_fresnel_coefficients : packoffset(c33);
  float4 g_texture_color_coefficients : packoffset(c34);
  float4 g_texture_color_offset : packoffset(c35);
  float4 g_texture_specular_coefficients : packoffset(c36);
  float4 g_texture_specular_offset : packoffset(c37);
  float4 g_shininess : packoffset(c38);
  float4 g_max_alpha : packoffset(c39);
  float4 g_morph_weight : packoffset(c40);
  float4 g_sss_param : packoffset(c41);
  float4 g_bump_depth : packoffset(c42);
  float4 g_intensity : packoffset(c43);
  float4 g_reflect_uv_scale : packoffset(c44);
  float4 g_shadow_position[2] : packoffset(c45);
  float4 g_shadow_direction[2] : packoffset(c47);
  float4 g_shadow_param : packoffset(c49);
  uint4 g_skip_flags : packoffset(c50);
}

SamplerState g_samplers_0__s : register(s0);
SamplerState g_samplers_1__s : register(s1);
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_samplers_4__s : register(s4);
SamplerState g_shadow_depth_sampler_s : register(s7);
SamplerState g_ibl_samplers_0__s : register(s9);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_1_ : register(t1);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
Texture2D<float4> g_textures_4_ : register(t4);
TextureCube<float4> g_ibl_textures_0_ : register(t9);
Texture2D<float4> g_shadow_depth_textures_0_ : register(t19);


//  declarations
#define cmp -


Texture2D<float> rim_mask_texture : register(t127);
Texture2D<float> rim_oral_texture : register(t126);
Texture2D<float4> rimCurve : register(t125);
SamplerState rim_mask_sampler : register(s15);
cbuffer XHDRim : register(b12){float4 tint;float4 direction;float4 shape;float4 weights;float4 glow;float4 core;};
void main(
  float4 v0 : SV_POSITION0,
  float3 v1 : NORMAL0,
  float3 v2 : TANGENT0,
  float3 v3 : BINORMAL0,
  float4 v4 : TEXCOORD0,
  float4 v5 : TEXCOORD1,
  float4 v6 : TEXCOORD2,
  float4 v7 : COLOR0,
  float4 v8 : COLOR1,
  float3 v9 : TANGENT1,
  out float4 o0 : SV_Target0, out float4 xrLight : SV_Target1)
{
  float4 r0,r1,r2,r3,r4,r5,r6,r7;
  uint4 bitmask, uiDest;
  float4 fDest;

  r0.xy = g_textures_2_.Sample(g_samplers_2__s, v4.xy).xy;
  r0.xy = r0.xy * float2(2,2) + float2(-1,-1);
  r0.w = r0.y * r0.y;
  r0.z = r0.w * r0.y;
  r0.xyz = float3(1.5,1.5,2) * r0.xyz;
  r0.xy = r0.xy + r0.zz;
  r0.yzw = v3.xyz * r0.yyy;
  r0.xyz = v2.xyz * r0.xxx + r0.yzw;
  r0.xyz = v1.xyz + r0.xyz;
  r0.w = dot(r0.xyz, r0.xyz);
  r0.w = rsqrt(max(r0.w, 1e-8));
  r0.xyz = r0.xyz * r0.www;
  r0.w = dot(v5.xyz, v5.xyz);
  r0.w = rsqrt(max(r0.w, 1e-8));
  r1.xyz = v5.xyz * r0.www;
  if (1 == 0) r2.x = 0; else if (1+9 < 32) {   r2.x = (uint)g_shader_flags.z << (32-(1 + 9)); r2.x = (uint)r2.x >> (32-1);  } else r2.x = (uint)g_shader_flags.z >> 9;
  if (1 == 0) r2.y = 0; else if (1+7 < 32) {   r2.y = (uint)g_shader_flags.w << (32-(1 + 7)); r2.y = (uint)r2.y >> (32-1);  } else r2.y = (uint)g_shader_flags.w >> 7;
  if (1 == 0) r2.z = 0; else if (1+14 < 32) {   r2.z = (uint)g_shader_flags.w << (32-(1 + 14)); r2.z = (uint)r2.z >> (32-1);  } else r2.z = (uint)g_shader_flags.w >> 14;
  if (1 == 0) r2.w = 0; else if (1+9 < 32) {   r2.w = (uint)g_shader_flags.w << (32-(1 + 9)); r2.w = (uint)r2.w >> (32-1);  } else r2.w = (uint)g_shader_flags.w >> 9;
  if (r2.x != 0) {
    r0.w = g_shadow_depth_textures_0_.Sample(g_shadow_depth_sampler_s, v6.xy).x;
    r0.w = -v6.z + r0.w;
    r0.w = g_esm_param.x * r0.w;
    r0.w = g_material_state_emission.w * r0.w;
    r0.w = exp2(r0.w);
    r0.w = min(1, r0.w);
    r1.w = dot(g_light_chara_dir.xyz, r0.xyz);
    r1.w = 1 + r1.w;
    r1.w = min(1, r1.w);
    r1.w = r1.w * r1.w;
    r1.w = r1.w * r1.w;
    r0.w = min(r1.w, r0.w);
    r1.w = r0.w;
  } else {
    r1.w = 1;
    r0.w = 1;
  }
  r2.x = dot(r0.xyz, r1.xyz);
  r2.x = r2.x * -r2.x + 1;
  r2.x = r2.x * r2.x;
  r2.x = r2.x * r2.x;
  r2.x = r2.x * r2.x;
  r2.x = v8.w * r2.x;
  r3.xyz = g_light_chara_luce.xyz * r2.xxx;
  r2.xyz = cmp((int3)r2.yzw == int3(1,1,1));
  if (r2.x != 0) {
    r4.xyz = g_textures_1_.Sample(g_samplers_1__s, v4.zw).xyz;
    r3.xyz = r4.xyz * r3.xyz;
  }
  r4.xyzw = g_textures_0_.Sample(g_samplers_0__s, v4.xy).xyzw;
  r2.x = dot(v9.xyz, v9.xyz);
  r2.x = rsqrt(max(r2.x, 1e-8));
  r5.xyz = v9.xyz * r2.xxx;
  r2.x = dot(r5.xyz, r0.xyz);
  r5.xyz = -r2.xxx * r0.xyz + r5.xyz;
  r2.x = dot(r5.xyz, r5.xyz);
  r2.x = rsqrt(max(r2.x, 1e-8));
  r5.xyz = r5.xyz * r2.xxx;
  r6.x = dot(r5.xyz, g_light_chara_dir.xyz);
  r6.y = dot(r5.xyz, r1.xyz);
  r6.z = -r6.x;
  r5.xyzw = r6.xyxz * r6.xyyy + float4(-1.00999999,-1.00999999,0,0);
  float2 aft_specular_domain = max(-r5.yx, float2(1e-8,1e-8));
  r1.xy = rsqrt(aft_specular_domain);
  r1.xy = aft_specular_domain * r1.xy;
  r6.y = r1.y * r1.y;
  r1.xy = saturate(r1.yy * r1.xx + -r5.zw);
  r1.xy = log2(max(r1.xy, float2(1e-8,1e-8)));
  r1.xy = g_shininess.xx * r1.xy;
  r1.xy = exp2(r1.xy);
  r1.z = dot(r0.xyz, g_light_chara_dir.xyz);
  r2.xw = saturate(r1.zz * float2(0.699999988,-0.699999988) + float2(0.300000012,0.300000012));
  r6.zw = r2.xw * r1.xy;
  r1.xyz = r6.yzw * float3(0.25,0.180000007,0.0500000007) + float3(0.75,0,0);
  r5.xyz = g_light_chara_spec.xyz * r1.yyy;
  r6.xyz = g_light_chara_back.xyz * r1.zzz;
  r5.xyz = r5.xyz * r0.www + r6.xyz;
  r5.xyz = g_texture_color_coefficients.www + r5.xyz;
  if (r2.y != 0) {
    r2.xyw = g_textures_3_.Sample(g_samplers_3__s, v4.xy).xyz;
    r5.xyz = r5.xyz * r2.xyw;
  }
  if (r2.z != 0) {
    r1.y = g_textures_4_.Sample(g_samplers_4__s, v4.zw).w;
    r2.w = max(g_max_alpha.w, r1.y);
  } else {
    r2.w = max(g_max_alpha.w, r4.w);
  }
  r1.y = cmp(g_max_alpha.z >= r2.w);
  r1.z = cmp(r2.w != 1.000000);
  r1.y = r1.z ? r1.y : 0;
  if (r1.y != 0) discard;
  r6.x = dot(g_normal_tangent_transforms[0].xyz, r0.xyz);
  r6.y = dot(g_normal_tangent_transforms[1].xyz, r0.xyz);
  r6.z = dot(g_normal_tangent_transforms[2].xyz, r0.xyz);
  r3.xyz = r3.xyz * r0.www;
  r7.xyz = g_ibl_textures_0_.SampleLevel(g_ibl_samplers_0__s, r6.xyz, 0).xyz;
  r6.xyz = g_ibl_textures_0_.SampleLevel(g_ibl_samplers_0__s, r6.xyz, 1).xyz;
  r7.xyz = r7.xyz + -r6.xyz;
  r1.yzw = r1.www * r7.xyz + r6.xyz;
  r4.xyz = g_texture_color_coefficients.xxx * r4.xyz;
  r1.yzw = r1.yzw * g_light_env_chara_diffuse.xyz + v7.www;
  r1.yzw = g_light_env_chara_ambient.xyz + r1.yzw;
  if (1 == 0) r6.x = 0; else if (1+12 < 32) {   r6.x = (uint)g_shader_flags.y << (32-(1 + 12)); r6.x = (uint)r6.x >> (32-1);  } else r6.x = (uint)g_shader_flags.y >> 12;
  if (1 == 0) r6.y = 0; else if (1+10 < 32) {   r6.y = (uint)g_shader_flags.x << (32-(1 + 10)); r6.y = (uint)r6.y >> (32-1);  } else r6.y = (uint)g_shader_flags.x >> 10;
  r6.xy = cmp((int2)r6.xy == int2(1,1));
  r0.x = dot(r0.xyz, g_chara_f_dir.xyz);
  r0.x = r0.x * 0.5 + 0.5;
  r0.x = -g_chara_tc_param.x + r0.x;
  r0.x = saturate(g_chara_tc_param.y * r0.x);
  r0.yzw = g_chara_f_diffuse.xyz + -g_chara_f_ambient.xyz;
  r0.xyz = r0.xxx * r0.yzw + g_chara_f_ambient.xyz;
  r0.xyz = r0.xyz * (g_chara_tc_param.zzz * (g_bump_depth.w==101 ? rim_mask_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : (g_bump_depth.w==102 ? rim_oral_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : 1.0))) + r1.yzw;
  r0.xyz = r6.xxx ? r0.xyz : r1.yzw;
  r0.xyz = r0.xyz * r4.xyz;
  r1.yzw = float3(0.5,0.5,0.5) * r3.xyz;
  r0.xyz = r0.xyz * r1.xxx + r1.yzw;
  r0.xyz = r5.xyz * g_material_state_specular.xyz + r0.xyz;
  r0.w = dot(r0.xyz, float3(0.298900008,0.586600006,0.114500001));
  r1.xyz = g_chara_color1.xyz + -g_chara_color0.xyz;
  r1.xyz = r0.www * r1.xyz + g_chara_color0.xyz;
  r1.xyz = r1.xyz + -r0.xyz;
  r1.xyz = g_chara_color1.www * r1.xyz + r0.xyz;
  r1.xyz = max(float3(0,0,0), r1.xyz);
  r3.xyz = v8.xyz + -r0.xyz;
  r0.xyz = v6.www * r3.xyz + r0.xyz;
  r2.xyz = r6.yyy ? r1.xyz : r0.xyz;
  o0.xyzw = r2.xyzw;
  
  float3 xn=normalize(v1.xyz);
  float3 xv=normalize(v5.xyz);
  float ndv=dot(xn,xv);
  float footprint=min(fwidth(ndv),0.65);
  float3 curve=0;
  [unroll] for(int tap=0;tap<4;tap++){
    float nv=ndv+((tap-1.5)*0.25)*footprint;
    float u=pow(saturate(1-saturate(nv)/max(shape.x,0.01)),shape.y);
    curve+=0.25*pow(abs(rimCurve.SampleLevel(rim_mask_sampler,float2(u,(shape.z+0.375)/3),0).rgb),2.2);
  }
  float facing=saturate(0.5+dot(xn,direction.xyz));
  float gain=lerp(1,facing,direction.w)*weights.x*(g_bump_depth.w==101?shape.w:1);
  float3 xrColor=curve*tint.rgb*tint.a*gain*(g_bump_depth.w==101 ? rim_mask_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : (g_bump_depth.w==102 ? rim_oral_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : 1.0));
  o0.xyz+=xrColor*core.x;
  float peak=max(xrColor.x,max(xrColor.y,xrColor.z));
  float knee=glow.w*glow.z+0.0001;
  float ramp=clamp(peak-glow.z+knee,0,2*knee);
  float keep=max(peak-glow.z,ramp*ramp/(4*knee))/max(peak,0.0001);
  xrLight=float4(xrColor*keep,v0.z);
float aft_height_fog_factor = v5.w;
  aft_height_fog_factor = (aft_height_fog_factor == aft_height_fog_factor) ? saturate(aft_height_fog_factor) : 0.0;
  o0.xyz = lerp(o0.xyz, g_fog_height_color.xyz, aft_height_fog_factor);
  bool aft_alpha_hair_rgb_valid = all(o0.xyz == o0.xyz) && all(abs(o0.xyz) < float3(65504.0,65504.0,65504.0));
  float3 aft_alpha_hair_fallback = lerp(max(float3(0,0,0), r4.xyz * g_texture_color_coefficients.xxx), g_fog_height_color.xyz, aft_height_fog_factor);
  o0.xyz = aft_alpha_hair_rgb_valid ? o0.xyz : aft_alpha_hair_fallback;
  return;
}