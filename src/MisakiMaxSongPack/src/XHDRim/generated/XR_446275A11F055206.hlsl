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
SamplerState g_shadow_depth_sampler_s : register(s7);
SamplerState g_ibl_samplers_0__s : register(s9);
SamplerState g_ibl_samplers_1__s : register(s10);
SamplerState g_sss_sampler_s : register(s12);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
TextureCube<float4> g_ibl_textures_0_ : register(t9);
TextureCube<float4> g_ibl_textures_1_ : register(t10);
TextureCube<float4> g_ibl_textures_2_ : register(t11);
TextureCube<float4> g_ibl_textures_3_ : register(t12);
TextureCube<float4> g_ibl_textures_4_ : register(t13);
Texture2D<float4> g_sss_texture : register(t16);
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
  out float4 o0 : SV_Target0, out float4 xrLight : SV_Target1)
{
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8,r9;
  uint4 bitmask, uiDest;
  float4 fDest;

  r0.xyzw = g_textures_0_.Sample(g_samplers_0__s, v4.xy).xyzw;
  r0.xyz = r0.xyz * g_texture_color_coefficients.xyz + g_texture_color_offset.xyz;
  o0.w = max(g_max_alpha.w, r0.w);
  if (1 == 0) r1.x = 0; else if (1+8 < 32) {   r1.x = (uint)g_shader_flags.w << (32-(1 + 8)); r1.x = (uint)r1.x >> (32-1);  } else r1.x = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r1.y = 0; else if (1+9 < 32) {   r1.y = (uint)g_shader_flags.z << (32-(1 + 9)); r1.y = (uint)r1.y >> (32-1);  } else r1.y = (uint)g_shader_flags.z >> 9;
  if (1 == 0) r1.z = 0; else if (1+10 < 32) {   r1.z = (uint)g_shader_flags.x << (32-(1 + 10)); r1.z = (uint)r1.z >> (32-1);  } else r1.z = (uint)g_shader_flags.x >> 10;
  r1.xz = cmp((int2)r1.xz == int2(1,1));
  if (r1.x != 0) {
    r1.xw = g_textures_2_.Sample(g_samplers_2__s, v4.xy).xy;
    r2.xy = r1.xw * float2(2,2) + float2(-1,-1);
    r0.w = r2.y * r2.y;
    r2.z = r0.w * r2.y;
    r2.xyz = float3(1.5,1.5,2) * r2.xyz;
    r1.xw = r2.xy + r2.zz;
    r2.xyz = v3.xyz * r1.www;
    r2.xyz = v2.xyz * r1.xxx + r2.xyz;
    r2.xyz = v1.xyz + r2.xyz;
    r0.w = dot(r2.xyz, r2.xyz);
    r0.w = rsqrt(r0.w);
    r2.xyz = r2.xyz * r0.www;
  } else {
    r0.w = dot(v1.xyz, v1.xyz);
    r0.w = rsqrt(r0.w);
    r2.xyz = v1.xyz * r0.www;
  }
  r0.w = dot(v5.xyz, v5.xyz);
  r0.w = rsqrt(r0.w);
  r3.xyz = v5.xyz * r0.www;
  r4.x = dot(g_normal_tangent_transforms[0].xyz, r2.xyz);
  r4.y = dot(g_normal_tangent_transforms[1].xyz, r2.xyz);
  r4.z = dot(g_normal_tangent_transforms[2].xyz, r2.xyz);
  r5.x = dot(g_normal_tangent_transforms[0].xyz, r3.xyz);
  r5.y = dot(g_normal_tangent_transforms[1].xyz, r3.xyz);
  r5.z = dot(g_normal_tangent_transforms[2].xyz, r3.xyz);
  r0.w = dot(r3.xyz, r2.xyz);
  r0.w = r0.w + r0.w;
  r3.xyz = r2.xyz * -r0.www + r3.xyz;
  r6.x = dot(g_normal_tangent_transforms[0].xyz, -r3.xyz);
  r6.y = dot(g_normal_tangent_transforms[1].xyz, -r3.xyz);
  r6.z = dot(g_normal_tangent_transforms[2].xyz, -r3.xyz);
  r3.xyz = -r5.xyz + r4.xyz;
  r3.xyz = r3.xyz * float3(1.25,1.25,1.25) + r5.xyz;
  r0.w = dot(r3.xyz, r3.xyz);
  r0.w = rsqrt(r0.w);
  r3.xyz = r3.xyz * r0.www;
  r0.w = dot(r3.xyz, r5.xyz);
  r0.w = saturate(1 + -r0.w);
  r1.x = r0.w * r0.w;
  r1.x = r1.x * r1.x;
  r0.w = r1.x * r0.w;
  r1.x = (int)g_shader_flags.z & 1;
  r1.x = cmp((int)r1.x == 1);
  r3.xy = r0.ww * float2(0.300000012,0.200000003) + float2(0.0329999998,0.0219999999);
  r0.w = r1.x ? r3.x : r3.y;
  if (r1.y != 0) {
    r1.y = g_shadow_depth_textures_0_.Sample(g_shadow_depth_sampler_s, v6.xy).x;
    r1.y = -v6.z + r1.y;
    r1.y = g_esm_param.x * r1.y;
    r1.y = g_material_state_emission.w * r1.y;
    r1.y = exp2(r1.y);
    r1.y = min(1, r1.y);
    r1.w = dot(g_light_chara_dir.xyz, r2.xyz);
    r1.w = 1 + r1.w;
    r1.w = min(1, r1.w);
    r1.w = r1.w * r1.w;
    r1.w = r1.w * r1.w;
    r1.yw = min(r1.yy, r1.ww);
  } else {
    r1.yw = float2(1,1);
  }
  r2.w = g_textures_3_.Sample(g_samplers_3__s, v4.xy).w;
  r1.w = r2.w * r1.w;
  r3.xy = g_framebuffer_size.xy * v0.xy;
  r3.xyz = g_sss_texture.Sample(g_sss_sampler_s, r3.xy).xyz;
  if (r1.x != 0) {
    r3.xyz = saturate(r3.xyz);
    r7.xyz = float3(0.899999976,0.769999981,0.879999995) * r3.xyz;
    r3.w = r1.y * 0.800000012 + 0.200000003;
    r8.xyz = -r3.xyz * float3(0.899999976,0.769999981,0.879999995) + float3(1.03999996,1.03999996,1.03999996);
    r7.xyz = r3.www * r8.xyz + r7.xyz;
    r3.w = cmp(0 < g_npr_param[4].x);
    if (r3.w != 0) {
      r8.xyz = g_ibl_textures_0_.SampleLevel(g_ibl_samplers_0__s, r4.xyz, 0).xyz;
      r9.xyz = g_ibl_textures_0_.SampleLevel(g_ibl_samplers_0__s, r4.xyz, 1).xyz;
      r8.xyz = -r9.xyz + r8.xyz;
      r8.xyz = r1.yyy * r8.xyz + r9.xyz;
      r3.w = cmp(0 < g_npr_param[5].w);
      r4.w = dot(r8.xyz, r8.xyz);
      r4.w = sqrt(r4.w);
      r4.w = r4.w / g_npr_param[6].z;
      r5.w = cmp(r4.w < g_npr_param[6].w);
      r6.w = cmp(1 < r4.w);
      r4.w = -g_npr_param[6].w + r4.w;
      r9.xy = float2(1,1) + -g_npr_param[6].wy;
      r4.w = r4.w / r9.x;
      r4.w = r4.w * r9.y + g_npr_param[6].y;
      r4.w = r6.w ? 1 : r4.w;
      r4.w = r5.w ? g_npr_param[6].y : r4.w;
      r9.xyz = g_npr_param[6].xxx * r4.www + -r8.xyz;
      r9.xyz = g_npr_param[5].www * r9.xyz + r8.xyz;
      r8.xyz = r3.www ? r9.xyz : r8.xyz;
      r8.xyz = float3(-1,-1,-1) + r8.xyz;
      r8.xyz = r8.xyz * g_npr_param[4].xxx + float3(1,1,1);
    } else {
      r8.xyz = float3(1,1,1);
    }
    r8.xyz = g_light_env_chara_diffuse.xyz * r8.xyz;
    r8.xyz = r8.xyz * g_npr_param[0].www + v7.www;
    r7.xyz = r8.xyz * r7.xyz + g_light_env_chara_ambient.xyz;
    r7.xyz = g_npr_param[0].yyy * r7.xyz;
    r8.xy = cmp(g_npr_dbg_param[1].xz < v4.xy);
    r8.zw = cmp(v4.xy < g_npr_dbg_param[1].yw);
    r8.xy = r8.zw ? r8.xy : 0;
    r3.w = r8.y ? r8.x : 0;
    r4.w = dot(r2.xyz, g_light_chara_dir.xyz);
    r8.xy = g_npr_dbg_param[1].xz + g_npr_dbg_param[1].yw;
    r8.xy = r8.xy * float2(0.5,0.5) + -v4.xy;
    r8.zw = g_npr_dbg_param[1].yw + -g_npr_dbg_param[1].xz;
    r8.zw = float2(0.5,0.5) * r8.zw;
    r8.xy = abs(r8.xy) / r8.zw;
    r8.xy = float2(1,1) + -r8.xy;
    r5.w = 1 + -g_npr_dbg_param[0].y;
    r6.w = cmp(g_npr_dbg_param[0].x < r4.w);
    r7.w = g_npr_dbg_param[0].x + -g_npr_dbg_param[0].z;
    r7.w = cmp(r7.w < r4.w);
    r4.w = g_npr_dbg_param[0].x + -r4.w;
    r4.w = r4.w / g_npr_dbg_param[0].z;
    r4.w = r4.w * r5.w;
    r4.w = r7.w ? r4.w : r5.w;
    r4.w = r6.w ? 0 : r4.w;
    r4.w = r4.w * r8.x;
    r4.w = -r4.w * r8.y + 1;
    r8.xyz = r7.xyz * r4.www;
    r7.xyz = r3.www ? r8.xyz : r7.xyz;
  } else {
    r3.w = saturate(dot(r4.xyz, r5.xyz));
    r3.w = rsqrt(r3.w);
    r3.w = 1 / r3.w;
    r3.w = r3.w * 0.75 + 0.25;
    r5.xyz = g_ibl_textures_0_.SampleLevel(g_ibl_samplers_0__s, r4.xyz, 0).xyz;
    r4.xyz = g_ibl_textures_0_.SampleLevel(g_ibl_samplers_0__s, r4.xyz, 1).xyz;
    r5.xyz = r5.xyz + -r4.xyz;
    r4.xyz = r1.yyy * r5.xyz + r4.xyz;
    r4.xyz = r4.xyz * g_light_env_chara_diffuse.xyz + v7.www;
    r4.xyz = g_light_env_chara_ambient.xyz + r4.xyz;
    if (1 == 0) r1.y = 0; else if (1+12 < 32) {     r1.y = (uint)g_shader_flags.y << (32-(1 + 12)); r1.y = (uint)r1.y >> (32-1);    } else r1.y = (uint)g_shader_flags.y >> 12;
    r1.y = cmp((int)r1.y == 1);
    r2.x = dot(r2.xyz, g_chara_f_dir.xyz);
    r2.x = r2.x * 0.5 + 0.5;
    r2.x = -g_chara_tc_param.x + r2.x;
    r2.x = saturate(g_chara_tc_param.y * r2.x);
    r5.xyz = g_chara_f_diffuse.xyz + -g_chara_f_ambient.xyz;
    r2.xyz = r2.xxx * r5.xyz + g_chara_f_ambient.xyz;
    r2.xyz = (g_chara_tc_param.zzz * (g_bump_depth.w==101 ? rim_mask_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : (g_bump_depth.w==102 ? rim_oral_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : 1.0))) * r2.xyz;
    r2.xyz = r1.yyy ? r2.xyz : 0;
    r1.y = cmp(0.99000001 < r2.w);
    r1.y = r1.y ? 1.000000 : 0;
    r2.xyz = r2.xyz * r1.yyy + r4.xyz;
    r1.y = g_sss_param.x * r3.w;
    r3.xyz = r3.xyz + -r2.xyz;
    r7.xyz = r1.yyy * r3.xyz + r2.xyz;
  }
  r0.xyz = r7.xyz * r0.xyz;
  r1.y = g_texture_color_coefficients.w * 15 + 0.100000001;
  r2.xyz = g_ibl_textures_1_.SampleLevel(g_ibl_samplers_1__s, r6.xyz, 0).xyz;
  r3.xyz = g_ibl_textures_2_.SampleLevel(g_ibl_samplers_1__s, r6.xyz, 1).xyz;
  r2.xyz = -r3.xyz + r2.xyz;
  r2.xyz = r1.yyy * r2.xyz + r3.xyz;
  r3.xyz = g_ibl_textures_3_.SampleLevel(g_ibl_samplers_1__s, r6.xyz, 0).xyz;
  r4.xyz = g_ibl_textures_4_.SampleLevel(g_ibl_samplers_1__s, r6.xyz, 1).xyz;
  r3.xyz = -r4.xyz + r3.xyz;
  r3.xyz = r1.yyy * r3.xyz + r4.xyz;
  r2.xyz = -r3.xyz + r2.xyz;
  r2.xyz = r1.www * r2.xyz + r3.xyz;
  r2.xyz = g_light_env_chara_specular.xyz * r2.xyz;
  r1.y = r1.w * 0.699999988 + 0.300000012;
  r2.xyz = r2.xyz * r1.yyy;
  r0.w = g_texture_color_coefficients.w + r0.w;
  r3.xyz = r0.www * g_texture_specular_coefficients.xyz + g_texture_specular_offset.xyz;
  r4.xyz = g_npr_param[1].xxx * r3.xyz;
  r1.xyw = r1.xxx ? r4.xyz : r3.xyz;
  r1.xyw = r2.xyz * r1.xyw;
  r0.xyz = r0.xyz * float3(0.980000019,0.980000019,0.980000019) + r1.xyw;
  r0.w = dot(r0.xyz, float3(0.298900008,0.586600006,0.114500001));
  r1.xyw = g_chara_color1.xyz + -g_chara_color0.xyz;
  r1.xyw = r0.www * r1.xyw + g_chara_color0.xyz;
  r1.xyw = r1.xyw + -r0.xyz;
  r1.xyw = g_chara_color1.www * r1.xyw + r0.xyz;
  r1.xyw = max(float3(0,0,0), r1.xyw);
  r2.xyz = v8.xyz + -r0.xyz;
  r0.xyz = v6.www * r2.xyz + r0.xyz;
  o0.xyz = r1.zzz ? r1.xyw : r0.xyz;
  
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
  float gain=lerp(1,facing,direction.w)*weights.y*(g_bump_depth.w==101?shape.w:1);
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
  return;
}