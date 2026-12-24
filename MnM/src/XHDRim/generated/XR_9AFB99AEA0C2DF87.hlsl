// Sat Jul 18 22:24:14 2026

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
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_samplers_4__s : register(s4);
SamplerState g_envmap_sampler_s : register(s5);
SamplerState g_shadow_depth_sampler_s : register(s7);
SamplerState g_ibl_samplers_0__s : register(s9);
SamplerState g_ibl_samplers_1__s : register(s10);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
Texture2D<float4> g_textures_4_ : register(t4);
TextureCube<float4> g_envmap_texture : register(t5);
TextureCube<float4> g_ibl_textures_0_ : register(t9);
TextureCube<float4> g_ibl_textures_1_ : register(t10);
TextureCube<float4> g_ibl_textures_2_ : register(t11);
TextureCube<float4> g_ibl_textures_3_ : register(t12);
TextureCube<float4> g_ibl_textures_4_ : register(t13);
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
  out float4 o0 : SV_Target0,
  out float4 o1 : SV_Target1)
{
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8,r9;
  uint4 bitmask, uiDest;
  float4 fDest;

  r0.xyzw = g_textures_0_.Sample(g_samplers_0__s, v4.xy).xyzw;
  r0.xyz = g_texture_color_coefficients.xxx * r0.xyz;
  r1.x = g_material_state_ambient.w * 2 + 0.00999999978;
  r1.y = g_textures_4_.Sample(g_samplers_4__s, v4.zw).w;
  r1.y = -r1.y * v7.x + v7.x;
  r1.y = 1 + -r1.y;
  r1.x = r1.x * r1.y;
  r1.y = r1.y * 0.5 + 0.5;
  r1.y = r1.y * r0.w;
  o0.w = max(g_max_alpha.w, r0.w);
  r1.zw = g_textures_2_.Sample(g_samplers_2__s, v4.xy).xy;
  r2.xy = r1.zw * float2(2,2) + float2(-1,-1);
  r0.w = r2.y * r2.y;
  r2.z = r0.w * r2.y;
  r2.xyz = float3(1.5,1.5,2) * r2.xyz;
  r1.zw = r2.xy + r2.zz;
  r2.xyz = v3.xyz * r1.www;
  r2.xyz = v2.xyz * r1.zzz + r2.xyz;
  r2.xyz = v1.xyz + r2.xyz;
  r0.w = dot(r2.xyz, r2.xyz);
  r0.w = rsqrt(r0.w);
  r2.xyz = r2.xyz * r0.www;
  r0.w = dot(v5.xyz, v5.xyz);
  r0.w = rsqrt(r0.w);
  r3.xyz = v5.xyz * r0.www;
  r0.w = dot(v1.xyz, v1.xyz);
  r0.w = rsqrt(r0.w);
  r4.xyz = v1.xyz * r0.www;
  r0.w = (uint)g_shader_flags.y >> 31;
  r0.w = cmp((int)r0.w == 1);
  r5.y = dot(g_view[0].xyz, r4.xyz);
  r5.z = dot(g_view[1].xyz, r4.xyz);
  r4.yz = float2(2,2) + r5.yz;
  r1.z = cmp(g_material_state_emission.w < 0.150000006);
  r4.x = r1.z ? 100 : r4.y;
  r4.yz = r0.ww ? r4.xz : 0;
  if (1 == 0) r5.x = 0; else if (1+10 < 32) {   r5.x = (uint)g_shader_flags.x << (32-(1 + 10)); r5.x = (uint)r5.x >> (32-1);  } else r5.x = (uint)g_shader_flags.x >> 10;
  if (1 == 0) r5.y = 0; else if (1+9 < 32) {   r5.y = (uint)g_shader_flags.z << (32-(1 + 9)); r5.y = (uint)r5.y >> (32-1);  } else r5.y = (uint)g_shader_flags.z >> 9;
  if (1 == 0) r5.z = 0; else if (1+4 < 32) {   r5.z = (uint)g_shader_flags.w << (32-(1 + 4)); r5.z = (uint)r5.z >> (32-1);  } else r5.z = (uint)g_shader_flags.w >> 4;
  if (1 == 0) r5.w = 0; else if (1+12 < 32) {   r5.w = (uint)g_shader_flags.y << (32-(1 + 12)); r5.w = (uint)r5.w >> (32-1);  } else r5.w = (uint)g_shader_flags.y >> 12;
  r1.zw = cmp((int2)r5.xw == int2(1,1));
  r6.xyz = -g_chara_color1.xyz + g_chara_color0.xyz;
  r0.w = dot(r6.xyz, r6.xyz);
  r0.w = cmp(r0.w == 0.000000);
  r2.w = cmp(g_chara_color1.w >= 1);
  r3.w = r0.w ? r2.w : 0;
  r4.xw = float2(0,0);
  r6.xyzw = r3.wwww ? float4(0,100,0,1) : r4.wyzw;
  r4.xyzw = r1.zzzz ? r6.xyzw : r4.xyzw;
  r0.w = r0.w ? r1.z : 0;
  r0.w = r2.w ? r0.w : 0;
  r2.w = (int)g_shader_flags.w & 1;
  r5.w = r2.w ? r4.w : 0.00999999978;
  r5.x = 0;
  r5.xw = r2.ww ? float2(1,1) : r5.xw;
  o1.xw = r0.ww ? r4.xw : r5.xw;
  r6.x = dot(g_normal_tangent_transforms[0].xyz, r2.xyz);
  r6.y = dot(g_normal_tangent_transforms[1].xyz, r2.xyz);
  r6.z = dot(g_normal_tangent_transforms[2].xyz, r2.xyz);
  r7.x = dot(g_normal_tangent_transforms[0].xyz, r3.xyz);
  r7.y = dot(g_normal_tangent_transforms[1].xyz, r3.xyz);
  r7.z = dot(g_normal_tangent_transforms[2].xyz, r3.xyz);
  r0.w = dot(r3.xyz, r2.xyz);
  r0.w = r0.w + r0.w;
  r3.xyz = r2.xyz * -r0.www + r3.xyz;
  r8.x = dot(g_normal_tangent_transforms[0].xyz, -r3.xyz);
  r8.y = dot(g_normal_tangent_transforms[1].xyz, -r3.xyz);
  r8.z = dot(g_normal_tangent_transforms[2].xyz, -r3.xyz);
  if (r5.y != 0) {
    r0.w = g_shadow_depth_textures_0_.Sample(g_shadow_depth_sampler_s, v6.xy).x;
    r0.w = -v6.z + r0.w;
    r0.w = g_esm_param.x * r0.w;
    r0.w = g_material_state_emission.w * r0.w;
    r0.w = exp2(r0.w);
    r0.w = min(1, r0.w);
    r2.w = dot(g_light_chara_dir.xyz, r2.xyz);
    r2.w = 1 + r2.w;
    r2.w = min(1, r2.w);
    r2.w = r2.w * r2.w;
    r2.w = r2.w * r2.w;
    r3.xy = min(r2.ww, r0.ww);
  } else {
    r3.xy = float2(1,1);
  }
  r0.w = saturate(dot(r6.xyz, r7.xyz));
  r3.zw = r0.ww * -r0.ww + float2(1,1.00001001);
  r2.w = r3.z * r3.z;
  r2.w = r2.w * r2.w;
  r2.w = r2.w * r2.w;
  r2.w = v8.w * r2.w;
  r5.xyw = g_light_chara_luce.xyz * r2.www;
  r5.xyw = r5.xyw * r3.yyy;
  r2.w = 1 + -r0.w;
  r3.z = r2.w * r2.w;
  r3.z = r3.z * r3.z;
  r2.w = r3.z * r2.w;
  r7.xyz = r3.yxy * float3(0.699999988,0.649999976,0.5) + float3(0.300000012,0.349999994,0.5);
  r2.w = r7.x * r2.w;
  r9.xyz = r2.www * g_fresnel_coefficients.xxx + g_fresnel_coefficients.yyy;
  r9.w = 1;
  r9.xyzw = g_material_state_specular.xyzw * r9.xyzw;
  r2.w = rsqrt(r3.w);
  r0.w = r2.w * r0.w + 9.99999997e-07;
  r0.w = rcp(r0.w);
  r0.w = saturate(r1.x * r0.w);
  r1.x = 1 + -r0.w;
  r0.w = r1.y * r1.x + r0.w;
  if (r5.z != 0) {
    r3.xzw = g_envmap_texture.Sample(g_envmap_sampler_s, r8.xyz).xyz;
  } else {
    r3.xzw = float3(0,0,0);
  }
  r6.xyz = g_ibl_textures_0_.SampleLevel(g_ibl_samplers_0__s, r6.xyz, 0).xyz;
  r6.xyz = r6.xyz * r7.yyy;
  r6.xyz = r6.xyz * g_light_env_chara_diffuse.xyz + v7.www;
  r6.xyz = g_light_env_chara_ambient.xyz + r6.xyz;
  r1.x = dot(r2.xyz, g_chara_f_dir.xyz);
  r1.x = r1.x * 0.5 + 0.5;
  r1.x = -g_chara_tc_param.x + r1.x;
  r1.x = saturate(g_chara_tc_param.y * r1.x);
  r2.xyz = g_chara_f_diffuse.xyz + -g_chara_f_ambient.xyz;
  r2.xyz = r1.xxx * r2.xyz + g_chara_f_ambient.xyz;
  r2.xyz = r2.xyz * (g_chara_tc_param.zzz * (g_bump_depth.w==101 ? rim_mask_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : (g_bump_depth.w==102 ? rim_oral_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : 1.0))) + r6.xyz;
  r1.xyw = r1.www ? r2.xyz : r6.xyz;
  r2.xyz = float3(0.970000029,0.839999974,0.779999971) * r1.xyw;
  r0.xyz = r1.xyw * r0.xyz + -r2.xyz;
  r0.xyz = r0.www * r0.xyz + r2.xyz;
  r1.xyw = g_ibl_textures_2_.Sample(g_ibl_samplers_1__s, r8.xyz).xyz;
  r2.xyz = g_ibl_textures_1_.Sample(g_ibl_samplers_1__s, r8.xyz).xyz;
  r2.xyz = r2.xyz + -r1.xyw;
  r1.xyw = g_material_state_shininess.xxx * r2.xyz + r1.xyw;
  r2.xyz = g_ibl_textures_4_.Sample(g_ibl_samplers_1__s, r8.xyz).xyz;
  r6.xyz = g_ibl_textures_3_.Sample(g_ibl_samplers_1__s, r8.xyz).xyz;
  r6.xyz = r6.xyz + -r2.xyz;
  r2.xyz = g_material_state_shininess.xxx * r6.xyz + r2.xyz;
  r1.xyw = -r2.xyz + r1.xyw;
  r1.xyw = r3.yyy * r1.xyw + r2.xyz;
  r1.xyw = g_light_env_chara_specular.xyz * r1.xyw;
  r1.xyw = r1.xyw * r0.www;
  if (1 == 0) r0.w = 0; else if (1+14 < 32) {   r0.w = (uint)g_shader_flags.w << (32-(1 + 14)); r0.w = (uint)r0.w >> (32-1);  } else r0.w = (uint)g_shader_flags.w >> 14;
  r0.w = cmp((int)r0.w == 1);
  if (r0.w != 0) {
    r2.xyzw = g_textures_3_.Sample(g_samplers_3__s, v4.xy).xyzw;
    r9.xyzw = r9.xyzw * r2.xyzw;
  }
  r2.xyz = g_texture_color_coefficients.www + r9.xyz;
  r1.xyw = r2.xyz * r1.xyw;
  r0.xyz = r0.xyz * float3(0.959999979,0.959999979,0.959999979) + r1.xyw;
  r0.w = g_light_env_chara_specular.w * r7.z;
  r1.xyw = r3.xzw * r0.www;
  r1.xyw = r1.xyw * r9.www + r0.xyz;
  r0.xyz = r5.zzz ? r1.xyw : r0.xyz;
  r0.xyz = r5.xyw * float3(0.5,0.5,0.5) + r0.xyz;
  r0.w = dot(r0.xyz, float3(0.298900008,0.586600006,0.114500001));
  r1.xyw = g_chara_color1.xyz + -g_chara_color0.xyz;
  r1.xyw = r0.www * r1.xyw + g_chara_color0.xyz;
  r1.xyw = r1.xyw + -r0.xyz;
  r1.xyw = g_chara_color1.www * r1.xyw + r0.xyz;
  r1.xyw = max(float3(0,0,0), r1.xyw);
  r2.xyz = v8.xyz + -r0.xyz;
  r0.xyz = v6.www * r2.xyz + r0.xyz;
  o0.xyz = r1.zzz ? r1.xyw : r0.xyz;
  o1.yz = r4.yz;
  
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
  float gain=lerp(1,facing,direction.w)*weights.w*(g_bump_depth.w==101?shape.w:1);
  float3 xrColor=curve*tint.rgb*tint.a*gain*(g_bump_depth.w==101 ? rim_mask_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : (g_bump_depth.w==102 ? rim_oral_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : 1.0));
  o0.xyz+=xrColor*core.x;
  
float aft_height_fog_factor = v5.w;
  aft_height_fog_factor = (aft_height_fog_factor == aft_height_fog_factor) ? saturate(aft_height_fog_factor) : 0.0;
  o0.xyz = lerp(o0.xyz, g_fog_height_color.xyz, aft_height_fog_factor);
  return;
}