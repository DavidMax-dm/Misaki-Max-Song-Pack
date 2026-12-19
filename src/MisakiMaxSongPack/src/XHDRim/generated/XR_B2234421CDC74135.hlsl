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

cbuffer NPRParam : register(b4)
{
  uint4 g_npr_flags : packoffset(c0);
  float4 g_npr_param[8] : packoffset(c1);
  uint4 g_npr_dbg_flags : packoffset(c9);
  float4 g_npr_dbg_param[4] : packoffset(c10);
}

SamplerState g_samplers_0__s : register(s0);
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_envmap_sampler_s : register(s5);
SamplerState g_shadow_depth_sampler_s : register(s7);
SamplerState g_ibl_samplers_0__s : register(s9);
SamplerState g_ibl_samplers_1__s : register(s10);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
TextureCube<float4> g_envmap_texture : register(t5);
TextureCube<float4> g_ibl_textures_0_ : register(t9);
TextureCube<float4> g_ibl_textures_1_ : register(t10);
TextureCube<float4> g_ibl_textures_2_ : register(t11);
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

  if (2 == 0) r0.x = 0; else if (2+2 < 32) {   r0.x = (uint)g_shader_flags.w << (32-(2 + 2)); r0.x = (uint)r0.x >> (32-2);  } else r0.x = (uint)g_shader_flags.w >> 2;
  if (1 == 0) r0.y = 0; else if (1+8 < 32) {   r0.y = (uint)g_shader_flags.w << (32-(1 + 8)); r0.y = (uint)r0.y >> (32-1);  } else r0.y = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r0.z = 0; else if (1+10 < 32) {   r0.z = (uint)g_shader_flags.x << (32-(1 + 10)); r0.z = (uint)r0.z >> (32-1);  } else r0.z = (uint)g_shader_flags.x >> 10;
  if (1 == 0) r0.w = 0; else if (1+9 < 32) {   r0.w = (uint)g_shader_flags.z << (32-(1 + 9)); r0.w = (uint)r0.w >> (32-1);  } else r0.w = (uint)g_shader_flags.z >> 9;
  r0.yz = cmp((int2)r0.yz == int2(1,1));
  if (r0.x == 0) {
    r1.xyzw = g_material_state_diffuse.xyzw;
  } else {
    r1.xyzw = g_textures_0_.Sample(g_samplers_0__s, v4.xy).xyzw;
  }
  o0.w = max(g_max_alpha.w, r1.w);
  if (r0.y != 0) {
    r0.xy = g_textures_2_.Sample(g_samplers_2__s, v4.xy).xy;
    r2.xy = r0.xy * float2(2,2) + float2(-1,-1);
    r0.x = r2.y * r2.y;
    r2.z = r0.x * r2.y;
    r2.xyz = float3(1.5,1.5,2) * r2.xyz;
    r0.xy = r2.xy + r2.zz;
    r2.xyz = v3.xyz * r0.yyy;
    r2.xyz = v2.xyz * r0.xxx + r2.xyz;
    r2.xyz = v1.xyz + r2.xyz;
    r0.x = dot(r2.xyz, r2.xyz);
    r0.x = rsqrt(r0.x);
    r2.xyz = r2.xyz * r0.xxx;
  } else {
    r0.x = dot(v1.xyz, v1.xyz);
    r0.x = rsqrt(r0.x);
    r2.xyz = v1.xyz * r0.xxx;
  }
  r0.x = dot(v5.xyz, v5.xyz);
  r0.x = rsqrt(r0.x);
  r3.xyz = v5.xyz * r0.xxx;
  r0.x = dot(v1.xyz, v1.xyz);
  r0.x = rsqrt(r0.x);
  r4.xyz = v1.xyz * r0.xxx;
  r0.x = (uint)g_shader_flags.y >> 31;
  r0.x = cmp((int)r0.x == 1);
  r5.y = dot(g_view[0].xyz, r4.xyz);
  r5.z = dot(g_view[1].xyz, r4.xyz);
  r4.yz = float2(2,2) + r5.yz;
  r0.y = cmp(g_material_state_emission.w < 0.150000006);
  r4.x = r0.y ? 100 : r4.y;
  r4.yz = r0.xx ? r4.xz : 0;
  r5.xyz = -g_chara_color1.xyz + g_chara_color0.xyz;
  r0.x = dot(r5.xyz, r5.xyz);
  r0.x = cmp(r0.x == 0.000000);
  r0.y = cmp(g_chara_color1.w >= 1);
  r1.w = r0.y ? r0.x : 0;
  r4.xw = float2(0,0);
  r5.xyzw = r1.wwww ? float4(0,100,0,1) : r4.wyzw;
  r4.xyzw = r0.zzzz ? r5.xyzw : r4.xyzw;
  r0.x = r0.x ? r0.z : 0;
  r0.x = r0.y ? r0.x : 0;
  r5.xy = (int2)g_shader_flags.wz & int2(1,1);
  r6.w = r5.x ? r4.w : 0.00999999978;
  r6.x = 0;
  r5.xz = r5.xx ? float2(1,1) : r6.xw;
  o1.xw = r0.xx ? r4.xw : r5.xz;
  r6.x = dot(g_normal_tangent_transforms[0].xyz, r2.xyz);
  r6.y = dot(g_normal_tangent_transforms[1].xyz, r2.xyz);
  r6.z = dot(g_normal_tangent_transforms[2].xyz, r2.xyz);
  r7.x = dot(g_normal_tangent_transforms[0].xyz, r3.xyz);
  r7.y = dot(g_normal_tangent_transforms[1].xyz, r3.xyz);
  r7.z = dot(g_normal_tangent_transforms[2].xyz, r3.xyz);
  r0.x = dot(r3.xyz, r2.xyz);
  r0.x = r0.x + r0.x;
  r3.xyz = r2.xyz * -r0.xxx + r3.xyz;
  r8.x = dot(g_normal_tangent_transforms[0].xyz, -r3.xyz);
  r8.y = dot(g_normal_tangent_transforms[1].xyz, -r3.xyz);
  r8.z = dot(g_normal_tangent_transforms[2].xyz, -r3.xyz);
  if (r0.w != 0) {
    r0.x = g_shadow_depth_textures_0_.Sample(g_shadow_depth_sampler_s, v6.xy).x;
    r0.x = -v6.z + r0.x;
    r0.x = g_esm_param.x * r0.x;
    r0.x = g_material_state_emission.w * r0.x;
    r0.x = exp2(r0.x);
    r0.x = min(1, r0.x);
    r0.y = dot(g_light_chara_dir.xyz, r2.xyz);
    r0.y = 1 + r0.y;
    r0.y = min(1, r0.y);
    r0.y = r0.y * r0.y;
    r0.y = r0.y * r0.y;
    r0.x = min(r0.x, r0.y);
    r0.y = r0.x;
  } else {
    r0.xy = float2(1,1);
  }
  r0.w = saturate(dot(r6.xyz, r7.xyz));
  r0.w = 1 + -r0.w;
  r1.w = r0.w * r0.w;
  r1.w = r1.w * r1.w;
  r0.w = r1.w * r0.w;
  r3.xy = r0.xx * float2(0.699999988,0.5) + float2(0.300000012,0.5);
  r0.w = r3.x * r0.w;
  r1.w = g_fresnel_coefficients.x * r0.w;
  r7.xyz = r0.www * g_fresnel_coefficients.xxx + g_fresnel_coefficients.yyy;
  r7.w = r1.w * 10 + 1;
  r7.xyzw = g_material_state_specular.xyzw * r7.xyzw;
  if (1 == 0) r3.x = 0; else if (1+4 < 32) {   r3.x = (uint)g_shader_flags.w << (32-(1 + 4)); r3.x = (uint)r3.x >> (32-1);  } else r3.x = (uint)g_shader_flags.w >> 4;
  if (1 == 0) r3.z = 0; else if (1+12 < 32) {   r3.z = (uint)g_shader_flags.y << (32-(1 + 12)); r3.z = (uint)r3.z >> (32-1);  } else r3.z = (uint)g_shader_flags.y >> 12;
  if (2 == 0) r3.w = 0; else if (2+22 < 32) {   r3.w = (uint)g_shader_flags.z << (32-(2 + 22)); r3.w = (uint)r3.w >> (32-2);  } else r3.w = (uint)g_shader_flags.z >> 22;
  if (r3.x != 0) {
    r5.xzw = g_envmap_texture.Sample(g_envmap_sampler_s, r8.xyz).xyz;
  } else {
    r5.xzw = float3(0,0,0);
  }
  r0.w = cmp((int)r5.y == 1);
  if (r0.w != 0) {
    if (1 == 0) r1.w = 0; else if (1+15 < 32) {     r1.w = (uint)g_skip_flags.x << (32-(1 + 15)); r1.w = (uint)r1.w >> (32-1);    } else r1.w = (uint)g_skip_flags.x >> 15;
    r1.w = r1.w ? g_npr_param[4].z : g_npr_param[4].w;
    r2.w = cmp(0 < r1.w);
    if (r2.w != 0) {
      r9.xyz = g_ibl_textures_0_.SampleLevel(g_ibl_samplers_0__s, r6.xyz, 0).xyz;
      r6.xyz = g_ibl_textures_0_.SampleLevel(g_ibl_samplers_0__s, r6.xyz, 1).xyz;
      r9.xyz = r9.xyz + -r6.xyz;
      r6.xyz = r0.yyy * r9.xyz + r6.xyz;
      r0.y = cmp(0 < g_npr_param[5].w);
      r2.w = dot(r6.xyz, r6.xyz);
      r2.w = sqrt(r2.w);
      r2.w = r2.w / g_npr_param[6].z;
      r4.x = cmp(r2.w < g_npr_param[6].w);
      r4.w = cmp(1 < r2.w);
      r2.w = -g_npr_param[6].w + r2.w;
      r9.xy = float2(1,1) + -g_npr_param[6].wy;
      r2.w = r2.w / r9.x;
      r2.w = r2.w * r9.y + g_npr_param[6].y;
      r2.w = r4.w ? 1 : r2.w;
      r2.w = r4.x ? g_npr_param[6].y : r2.w;
      r9.xyz = g_npr_param[6].xxx * r2.www + -r6.xyz;
      r9.xyz = g_npr_param[5].www * r9.xyz + r6.xyz;
      r6.xyz = r0.yyy ? r9.xyz : r6.xyz;
      r6.xyz = float3(-1,-1,-1) + r6.xyz;
      r6.xyz = r1.www * r6.xyz + float3(1,1,1);
    } else {
      r6.xyz = float3(1,1,1);
    }
  } else {
    r6.xyz = float3(1,1,1);
  }
  r9.xyz = g_light_env_chara_diffuse.xyz * r6.xyz;
  r9.xyz = r9.xyz * g_npr_param[0].www + v7.www;
  r6.xyz = r6.xyz * g_light_env_chara_diffuse.xyz + v7.www;
  r6.xyz = r0.www ? r9.xyz : r6.xyz;
  r6.xyz = g_light_env_chara_ambient.xyz + r6.xyz;
  r9.xyz = g_npr_param[0].yyy * r6.xyz;
  r6.xyz = r0.www ? r9.xyz : r6.xyz;
  r6.xyz = g_material_state_emission.xyz + r6.xyz;
  r0.y = cmp((int)r3.z == 1);
  r0.w = dot(r2.xyz, g_chara_f_dir.xyz);
  r0.w = r0.w * 0.5 + 0.5;
  r0.w = -g_chara_tc_param.x + r0.w;
  r0.w = saturate(g_chara_tc_param.y * r0.w);
  r2.xyz = g_chara_f_diffuse.xyz + -g_chara_f_ambient.xyz;
  r2.xyz = r0.www * r2.xyz + g_chara_f_ambient.xyz;
  r2.xyz = r2.xyz * (g_chara_tc_param.zzz * (g_bump_depth.w==101 ? rim_mask_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : (g_bump_depth.w==102 ? rim_oral_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : 1.0))) + r6.xyz;
  r2.xyz = r0.yyy ? r2.xyz : r6.xyz;
  r1.xyz = r2.xyz * r1.xyz;
  r1.xyz = float3(0.959999979,0.959999979,0.959999979) * r1.xyz;
  if (r3.w != 0) {
    r2.xyz = g_ibl_textures_2_.Sample(g_ibl_samplers_1__s, r8.xyz).xyz;
    r6.xyz = g_ibl_textures_1_.Sample(g_ibl_samplers_1__s, r8.xyz).xyz;
    r6.xyz = r6.xyz + -r2.xyz;
    r2.xyz = g_material_state_shininess.xxx * r6.xyz + r2.xyz;
    r6.xyz = min(float3(3,3,3), r2.xyz);
    r2.xyz = -r6.xyz + r2.xyz;
    r0.xyw = r0.xxx * r2.xyz + r6.xyz;
    r0.xyw = g_light_env_chara_specular.xyz * r0.xyw;
    if (1 == 0) r1.w = 0; else if (1+14 < 32) {     r1.w = (uint)g_shader_flags.w << (32-(1 + 14)); r1.w = (uint)r1.w >> (32-1);    } else r1.w = (uint)g_shader_flags.w >> 14;
    r1.w = cmp((int)r1.w == 1);
    if (r1.w != 0) {
      r2.xyzw = g_textures_3_.Sample(g_samplers_3__s, v4.xy).xyzw;
      r7.xyzw = r7.xyzw * r2.xyzw;
    }
    r1.xyz = r0.xyw * r7.xyz + r1.xyz;
  }
  r0.x = g_light_env_chara_specular.w * r3.y;
  r0.xyw = r5.xzw * r0.xxx;
  r0.xyw = r0.xyw * r7.www + r1.xyz;
  r0.xyw = r3.xxx ? r0.xyw : r1.xyz;
  r1.x = dot(r0.xyw, float3(0.298900008,0.586600006,0.114500001));
  r1.yzw = g_chara_color1.xyz + -g_chara_color0.xyz;
  r1.xyz = r1.xxx * r1.yzw + g_chara_color0.xyz;
  r1.xyz = r1.xyz + -r0.xyw;
  r1.xyz = g_chara_color1.www * r1.xyz + r0.xyw;
  r1.xyz = max(float3(0,0,0), r1.xyz);
  r2.xyz = v8.xyz + -r0.xyw;
  r0.xyw = v6.www * r2.xyz + r0.xyw;
  o0.xyz = r0.zzz ? r1.xyz : r0.xyw;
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