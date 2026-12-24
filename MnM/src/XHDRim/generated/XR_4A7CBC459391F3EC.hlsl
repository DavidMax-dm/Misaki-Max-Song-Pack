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
SamplerState g_samplers_4__s : register(s4);
SamplerState g_shadow_depth_sampler_s : register(s7);
SamplerState g_ibl_samplers_0__s : register(s9);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_2_ : register(t2);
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
  out float4 o0 : SV_Target0,
  out float4 o1 : SV_Target1)
{
  float4 r0,r1,r2,r3,r4,r5,r6,r7;
  uint4 bitmask, uiDest;
  float4 fDest;

  r0.xyzw = g_textures_0_.Sample(g_samplers_0__s, v4.xy).wxyz;
  if (1 == 0) r1.x = 0; else if (1+9 < 32) {   r1.x = (uint)g_shader_flags.w << (32-(1 + 9)); r1.x = (uint)r1.x >> (32-1);  } else r1.x = (uint)g_shader_flags.w >> 9;
  r1.x = cmp((int)r1.x == 1);
  if (r1.x != 0) {
    r0.x = g_textures_4_.Sample(g_samplers_4__s, v4.zw).w;
  }
  r1.x = min(0.5, g_max_alpha.z);
  r1.x = cmp(r0.x < r1.x);
  if (r1.x != 0) discard;
  r1.x = cmp(g_max_alpha.z < 0.5);
  r0.x = max(g_max_alpha.w, r0.x);
  r0.x = r1.x ? r0.x : 1;
  if (1 == 0) r1.x = 0; else if (1+8 < 32) {   r1.x = (uint)g_shader_flags.w << (32-(1 + 8)); r1.x = (uint)r1.x >> (32-1);  } else r1.x = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r1.y = 0; else if (1+9 < 32) {   r1.y = (uint)g_shader_flags.z << (32-(1 + 9)); r1.y = (uint)r1.y >> (32-1);  } else r1.y = (uint)g_shader_flags.z >> 9;
  r1.x = cmp((int)r1.x == 1);
  if (r1.x != 0) {
    r1.xz = g_textures_2_.Sample(g_samplers_2__s, v4.xy).xy;
    r1.xz = r1.xz * float2(2,2) + float2(-1,-1);
    r2.xyz = v2.xyz * r1.xxx + v1.xyz;
    r1.xzw = v3.xyz * r1.zzz + r2.xyz;
    r2.x = dot(r1.xzw, r1.xzw);
    r2.x = rsqrt(r2.x);
    r1.xzw = r2.xxx * r1.xzw;
  } else {
    r2.x = dot(v1.xyz, v1.xyz);
    r2.x = rsqrt(r2.x);
    r1.xzw = v1.xyz * r2.xxx;
  }
  if (r1.y != 0) {
    r1.y = g_shadow_depth_textures_0_.Sample(g_shadow_depth_sampler_s, v6.xy).x;
    r1.y = -v6.z + r1.y;
    r1.y = g_esm_param.x * r1.y;
    r1.y = g_material_state_emission.w * r1.y;
    r1.y = exp2(r1.y);
    r1.y = min(1, r1.y);
    r2.x = dot(g_light_chara_dir.xyz, r1.xzw);
    r2.x = 1 + r2.x;
    r2.x = min(1, r2.x);
    r2.x = r2.x * r2.x;
    r2.x = r2.x * r2.x;
    r1.y = min(r2.x, r1.y);
    r2.x = r1.y;
  } else {
    r2.x = 1;
    r1.y = 1;
  }
  r2.y = cmp(0 < g_npr_param[4].z);
  if (r2.y != 0) {
    r3.x = dot(g_normal_tangent_transforms[0].xyz, r1.xzw);
    r3.y = dot(g_normal_tangent_transforms[1].xyz, r1.xzw);
    r3.z = dot(g_normal_tangent_transforms[2].xyz, r1.xzw);
    r2.y = cmp(r2.x == 0.000000);
    if (r2.y != 0) {
      r2.yzw = g_ibl_textures_0_.SampleLevel(g_ibl_samplers_0__s, r3.xyz, 1).xyz;
    } else {
      r4.xyz = g_ibl_textures_0_.SampleLevel(g_ibl_samplers_0__s, r3.xyz, 0).xyz;
      r3.xyz = g_ibl_textures_0_.SampleLevel(g_ibl_samplers_0__s, r3.xyz, 1).xyz;
      r4.xyz = r4.xyz + -r3.xyz;
      r2.yzw = r2.xxx * r4.xyz + r3.xyz;
    }
    r3.x = cmp(0 < g_npr_param[5].w);
    r3.y = dot(r2.yzw, r2.yzw);
    r3.y = sqrt(r3.y);
    r3.y = r3.y / g_npr_param[6].z;
    r3.z = cmp(r3.y < g_npr_param[6].w);
    r3.w = cmp(1 < r3.y);
    r3.y = -g_npr_param[6].w + r3.y;
    r4.xy = float2(1,1) + -g_npr_param[6].wy;
    r3.y = r3.y / r4.x;
    r3.y = r3.y * r4.y + g_npr_param[6].y;
    r3.y = r3.w ? 1 : r3.y;
    r3.y = r3.z ? g_npr_param[6].y : r3.y;
    r3.yzw = g_npr_param[6].xxx * r3.yyy + -r2.yzw;
    r3.yzw = g_npr_param[5].www * r3.yzw + r2.yzw;
    r2.yzw = r3.xxx ? r3.yzw : r2.yzw;
    r2.yzw = float3(-1,-1,-1) + r2.yzw;
    r2.yzw = r2.yzw * g_npr_param[4].zzz + float3(1,1,1);
  } else {
    r2.yzw = float3(1,1,1);
  }
  r3.x = cmp(g_max_alpha.z >= r0.x);
  r3.y = cmp(r0.x != 1.000000);
  r3.x = r3.y ? r3.x : 0;
  if (r3.x != 0) discard;
  r0.yzw = g_texture_color_coefficients.xxx * r0.yzw;
  r3.x = dot(v5.xyz, v5.xyz);
  r3.x = rsqrt(r3.x);
  r3.y = dot(v1.xyz, v1.xyz);
  r3.y = rsqrt(r3.y);
  r3.yzw = v1.xyz * r3.yyy;
  r4.x = (uint)g_shader_flags.y >> 31;
  r4.x = cmp((int)r4.x == 1);
  r4.y = dot(g_view[0].xyz, r3.yzw);
  r4.z = dot(g_view[1].xyz, r3.yzw);
  r5.yz = float2(2,2) + r4.yz;
  r3.y = cmp(g_material_state_emission.w < 0.150000006);
  r5.x = r3.y ? 100 : r5.y;
  r4.yz = r4.xx ? r5.xz : 0;
  if (1 == 0) r3.y = 0; else if (1+10 < 32) {   r3.y = (uint)g_shader_flags.x << (32-(1 + 10)); r3.y = (uint)r3.y >> (32-1);  } else r3.y = (uint)g_shader_flags.x >> 10;
  if (1 == 0) r3.z = 0; else if (1+12 < 32) {   r3.z = (uint)g_shader_flags.y << (32-(1 + 12)); r3.z = (uint)r3.z >> (32-1);  } else r3.z = (uint)g_shader_flags.y >> 12;
  if (1 == 0) r3.w = 0; else if (1+14 < 32) {   r3.w = (uint)g_shader_flags.w << (32-(1 + 14)); r3.w = (uint)r3.w >> (32-1);  } else r3.w = (uint)g_shader_flags.w >> 14;
  r3.yz = cmp((int2)r3.yz == int2(1,1));
  r5.xyz = -g_chara_color1.xyz + g_chara_color0.xyz;
  r5.x = dot(r5.xyz, r5.xyz);
  r5.x = cmp(r5.x == 0.000000);
  r5.y = cmp(g_chara_color1.w >= 1);
  r5.z = r5.y ? r5.x : 0;
  r4.xw = float2(0,0);
  r6.xyzw = r5.zzzz ? float4(0,100,0,1) : r4.wyzw;
  r4.xyzw = r3.yyyy ? r6.xyzw : r4.xyzw;
  r5.x = r3.y ? r5.x : 0;
  r5.x = r5.y ? r5.x : 0;
  r5.y = (int)g_shader_flags.w & 1;
  r6.w = r5.y ? r4.w : 0.00999999978;
  r6.x = 0;
  r5.yz = r5.yy ? float2(1,1) : r6.xw;
  o1.xw = r5.xx ? r4.xw : r5.yz;
  r5.x = dot(r0.yzw, float3(0.5,-0.41834259,-0.0816574022));
  r5.z = dot(r0.yzw, float3(0.298900008,0.586600006,0.114500001));
  r5.y = dot(r0.yzw, float3(-0.168774694,-0.331225306,0.5));
  r0.y = dot(r5.xy, r5.xy);
  r0.y = 9.99999997e-07 + r0.y;
  r0.z = rsqrt(r0.y);
  r0.y = -r0.y * r0.z + 0.119999997;
  r0.y = max(0, r0.y);
  r5.w = r0.y * 0.5 + r5.y;
  r0.yzw = float3(1.20000005,0.800000012,0.800000012) * r5.xzw;
  r6.x = saturate(dot(r0.yz, float2(1.40219998,1)));
  r6.y = saturate(dot(r0.yzw, float3(-0.714486003,1,-0.345685989)));
  r6.z = saturate(dot(r0.zw, float2(1,1.77100003)));
  r0.yz = cmp(float2(0,0) < r5.xy);
  r4.xw = cmp(r5.xy < float2(0,0));
  r0.yz = (int2)-r0.yz + (int2)r4.xw;
  r0.yz = (int2)r0.yz;
  r4.xw = r5.xy + r5.xy;
  r4.xw = log2(abs(r4.xw));
  r4.xw = float2(0.850000024,0.850000024) * r4.xw;
  r4.xw = exp2(r4.xw);
  r0.yz = r4.xw * r0.yz;
  r7.xz = float2(0.5,0.5) * r0.yz;
  r0.y = 1 + -r5.z;
  r0.y = log2(abs(r0.y));
  r0.y = 1.5 * r0.y;
  r0.y = exp2(r0.y);
  r7.y = r0.y * -0.970000029 + 1;
  r5.x = saturate(dot(r7.xy, float2(1.40219998,1)));
  r5.y = saturate(dot(r7.xyz, float3(-0.714486003,1,-0.345685989)));
  r5.z = saturate(dot(r7.yz, float2(1,1.77100003)));
  r0.y = saturate(dot(r1.xzw, g_light_chara_dir.xyz));
  r0.y = log2(r0.y);
  r0.y = 0.300000012 * r0.y;
  r0.y = exp2(r0.y);
  r0.y = r0.y * r2.x;
  r5.xyz = r5.xyz + -r6.xyz;
  r0.yzw = r0.yyy * r5.xyz + r6.xyz;
  r2.xyz = g_light_env_chara_diffuse.xyz * r2.yzw;
  r2.xyz = r2.xyz * g_npr_param[0].www + v7.www;
  r2.w = dot(r1.xzw, g_chara_f_dir.xyz);
  r2.w = r2.w * 0.5 + 0.5;
  r2.w = -g_chara_tc_param.x + r2.w;
  r2.w = saturate(g_chara_tc_param.y * r2.w);
  r5.xyz = g_chara_f_diffuse.xyz + -g_chara_f_ambient.xyz;
  r5.xyz = r2.www * r5.xyz + g_chara_f_ambient.xyz;
  r5.xyz = r5.xyz * (g_chara_tc_param.zzz * (g_bump_depth.w==101 ? rim_mask_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : (g_bump_depth.w==102 ? rim_oral_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : 1.0))) + r2.xyz;
  r2.xyz = r3.zzz ? r5.xyz : r2.xyz;
  r0.yzw = r0.yzw * r2.xyz + g_light_env_chara_ambient.xyz;
  r2.xyz = g_npr_param[0].yyy * r0.yzw;
  r5.xyz = v5.xyz * r3.xxx + g_light_chara_dir.xyz;
  r2.w = dot(r5.xyz, r5.xyz);
  r2.w = rsqrt(r2.w);
  r5.xyz = r5.xyz * r2.www;
  r1.x = dot(r5.xyz, r1.xzw);
  r1.x = 0.0500000007 + abs(r1.x);
  r1.x = log2(r1.x);
  r1.x = 1000 * r1.x;
  r1.x = exp2(r1.x);
  r1.x = min(1, r1.x);
  r1.y = r1.y * 1.20000005 + -0.5;
  r1.y = max(0.0500000007, r1.y);
  r1.x = r1.x * r1.y;
  r1.x = g_npr_cloth_spec_color.w * r1.x;
  r0.yzw = -r0.yzw * g_npr_param[0].yyy + g_npr_cloth_spec_color.xyz;
  r0.yzw = r1.xxx * r0.yzw + r2.xyz;
  r0.yzw = r3.www ? r0.yzw : r2.xyz;
  r1.x = dot(r0.yzw, float3(0.298900008,0.586600006,0.114500001));
  r1.yzw = g_chara_color1.xyz + -g_chara_color0.xyz;
  r1.xyz = r1.xxx * r1.yzw + g_chara_color0.xyz;
  r1.xyz = r1.xyz + -r0.yzw;
  r1.xyz = g_chara_color1.www * r1.xyz + r0.yzw;
  r1.xyz = max(float3(0,0,0), r1.xyz);
  r2.xyz = v8.xyz + -r0.yzw;
  r0.yzw = v6.www * r2.xyz + r0.yzw;
  o0.xyz = r3.yyy ? r1.xyz : r0.yzw;
  o0.w = r0.x;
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
  float gain=lerp(1,facing,direction.w)*weights.z*(g_bump_depth.w==101?shape.w:1);
  float3 xrColor=curve*tint.rgb*tint.a*gain*(g_bump_depth.w==101 ? rim_mask_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : (g_bump_depth.w==102 ? rim_oral_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : 1.0));
  o0.xyz+=xrColor*core.x;
  
float aft_height_fog_factor = v5.w;
  aft_height_fog_factor = (aft_height_fog_factor == aft_height_fog_factor) ? saturate(aft_height_fog_factor) : 0.0;
  o0.xyz = lerp(o0.xyz, g_fog_height_color.xyz, aft_height_fog_factor);
  return;
}