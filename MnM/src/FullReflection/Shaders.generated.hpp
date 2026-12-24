struct ShaderSource { unsigned long long hash; size_t size; bool vertex; const char* source; };
inline constexpr ShaderSource kShaders[]{
{0x0107512f1e455a85ULL,11520,false,R"RX(// Sun Nov 29 18:04:26 2026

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
SamplerState g_samplers_1__s : register(s1);
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_samplers_4__s : register(s4);
SamplerState g_shadow_sampler_s : register(s6);
SamplerState g_shadow_depth_sampler_s : register(s7);
SamplerState g_reflect_sampler_s : register(s15);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_1_ : register(t1);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
Texture2D<float4> g_textures_4_ : register(t4);
Texture2D<float4> g_shadow_textures_0_ : register(t6);
Texture2D<float4> g_shadow_textures_1_ : register(t7);
Texture2D<float4> g_reflect_texture : register(t15);
Texture2D<float4> g_shadow_depth_textures_1_ : register(t20);


//  declarations
#define cmp -



#ifndef RECEIVER_F0
#define RECEIVER_F0 0.04
#define RECEIVER_STRENGTH 1.0
#define RECEIVER_ROUGHNESS 1.0
#endif

#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

float ReceiverFresnel(float facing) {
    return saturate(g_fresnel_coefficients.y + g_fresnel_coefficients.x * pow(1.0 - saturate(abs(facing)), 5.0));
}
#ifndef RECEIVER_PROBE_RADIUS
#define RECEIVER_PROBE_RADIUS 0.0
#define RECEIVER_PROBE_X 0.0
#define RECEIVER_PROBE_Y 0.0
#define RECEIVER_PROBE_Z 0.0
#endif
float ReceiverEnvironmentFresnel(float facing) {
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float angle = roughness * (0.0175-1.5708);
    float phase = frac(abs(angle*0.1592+0.25));
    return saturate(ReceiverFresnel(facing)*(1.0-cos(6.2832*phase)));
}
float3 ReceiverProbeDirection(float3 position, float3 direction) {
    if (RECEIVER_PROBE_RADIUS <= 0.0) return direction;
    float3 ray = normalize(direction);
    float3 offset = position-float3(RECEIVER_PROBE_X,RECEIVER_PROBE_Y,RECEIVER_PROBE_Z);
    float projection = dot(offset,ray);
    float discriminant = projection*projection + RECEIVER_PROBE_RADIUS*RECEIVER_PROBE_RADIUS - dot(offset,offset);
    if (discriminant < 0.0) return direction;
    float distance = -projection+sqrt(discriminant);
    if (distance <= 0.0) return direction;
    float3 corrected = offset+distance*ray;
    return dot(corrected,corrected)>1e-12 ? normalize(corrected) : direction;
}
float3 ReceiverDirectSpecular(float3 normal, float3 view) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * g_material_state_specular.xyz * ReceiverFresnel(vh) * lobe;
}
float3 ReceiverMappedSpecular(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(nor)RX"
R"RX(mal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * saturate(specularReflectance * ReceiverFresnel(vh)) * lobe;
}
float3 ReceiverDiffuseLighting(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal), v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float3 halfVector = v+l;
    float halfLength2 = dot(halfVector,halfVector);
    float vh = halfLength2>1e-12 ? dot(v,halfVector*rsqrt(halfLength2)) : 0.0;
    float3 directEnergy = 1.0-saturate(specularReflectance*ReceiverFresnel(vh));
    float ambientEnergy = 1.0-ReceiverEnvironmentFresnel(dot(n,v));
    float4 q = float4(n,1.0);
    float3 irradiance;
    irradiance.r = dot(float4(dot(g_irradiance_r_transforms[0],q),dot(g_irradiance_r_transforms[1],q),dot(g_irradiance_r_transforms[2],q),dot(g_irradiance_r_transforms[3],q)),q);
    irradiance.g = dot(float4(dot(g_irradiance_g_transforms[0],q),dot(g_irradiance_g_transforms[1],q),dot(g_irradiance_g_transforms[2],q),dot(g_irradiance_g_transforms[3],q)),q);
    irradiance.b = dot(float4(dot(g_irradiance_b_transforms[0],q),dot(g_irradiance_b_transforms[1],q),dot(g_irradiance_b_transforms[2],q),dot(g_irradiance_b_transforms[3],q)),q);
    // Native SH coefficients already encode the diffuse convolution.
    float3 ambient = ReceiverColorDecode(max(irradiance*g_light_env_stage_diffuse.xyz,0.0))*ambientEnergy;
    // MM+ stage diffuse is authored as the Lambert-lit color coefficient.
    // Convert it to incident radiance before applying the normalized BRDF.
    float3 incidentRadiance = ReceiverColorDecode(g_light_stage_diff.xyz) * 3.141592653589793;
    float3 direct = incidentRadiance * max(dot(n,l),0.0)*directEnergy/3.141592653589793;
    return ambient+direct;
}
float4 ReceiverSample(float2 uv) {
    uint width,height,levels;
    g_reflect_texture.GetDimensions(0,width,height,levels);
    float roughness = saturate(1.0 - g_material_state_shininess.x);
    float lod = min(float(levels - 1), 6.0 * roughness * RECEIVER_ROUGHNESS);
    float4 result=g_reflect_texture.SampleLevel(g_reflect_sampler_s,uv,lod);
    // One-level native fallback has not passed through the decoded mip chain.
#if RECEIVER_LINEAR_WORKING
    if(levels==1)result.rgb=ReceiverColorDecode(result.rgb);
#endif
    return result;
}

void main(
  float4 v0 : SV_POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : TEXCOORD0,
  float4 v3 : TEXCOORD2,
  float4 v4 : TEXCOORD3,
  float4 v5 : COLOR0,
  float4 v6 : COLOR1,
  float4 v7 : COLOR2,
  float3 receiverView : TEXCOORD8,
  float3 receiverBaseColor : TEXCOORD9,
  out float4 o0 : SV_Target0,
  out float4 o1 : SV_Target1)
{
  float3 receiverNormal = normalize(v1);
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8;
  uint4 bitmask, uiDest;
  float4 fDest;

  if (2 == 0) r0.x = 0; else if (2+2 < 32) {   r0.x = (uint)g_shader_flags.w << (32-(2 + 2)); r0.x = (uint)r0.x >> (32-2);  } else r0.x = (uint)g_shader_flags.w >> 2;
  if (1 == 0) r0.y = 0; else if (1+8 < 32) {   r0.y = (uint)g_shader_flags.w << (32-(1 + 8)); r0.y = (uint)r0.y >> (32-1);  } else r0.y = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r0.z = 0; else if (1+13 < 32) {   r0.z = (uint)g_shader_flags.w << (32-(1 + 13)); r0.z = (uint)r0.z >> (32-1);  } else r0.z = (uint)g_shader_flags.w >> 13;
  r0.yzw = cmp((int3)r0.xyz == int3(1,1,1));
  if (r0.y != 0) {
    r1.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
    if (1 == 0) r0.y = 0; else if (1+9 < 32) {     r0.y = (uint)g_shader_flags.w << (32-(1 + 9)); r0.y = (uint)r0.y >> (32-1);    } else r0.y = (uint)g_shader_flags.w >> 9;
    r0.y = cmp((int)r0.y == 1);
    if (r0.y != 0) {
      r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
    }
  } else {
    r0.y = cmp((int)r0.x == 2);
    if (r0.y != 0) {
      r2.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
      r3.xyzw = ReceiverColorSample(g_textures_1_.Sample(g_samplers_1__s, v2.zw).xyzw);
      if (3 == 0) r4.x = 0; else if (3+5 < 32) {       r4.x = (uint)g_shader_flags.x << (32-(3 + 5)); r4.x = (uint)r4.x >> (32-3);      } else r4.x = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.y = 0; else if (3+5 < 32) {       r4.y = (uint)g_shader_flags.x << (32-(3 + 5)); r4.y = (uint)r4.y >> (32-3);      } else r4.y = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.z = 0; else if (3+5 < 32) {       r4.z = (uint)g_shader_flags.x << (32-(3 + 5)); r4.z = (uint)r4.z >> (32-3);      } else r4.z = (uint)g_shader_flags.x >> 5;
      if (1 == 0) r4.w = 0; else if (1+9 < 32) {       r4.w = (uint)g_shader_flags.w << (32-(1 + 9)); r4.w = (uint)r4.w >> (32-1);      } else r4.w = (uint)g_shader_flags.w >> 9;
      r0.y = 0.00400000019 + r3.w;
      r0.y = 1 / r0.y;
      r5.xyz = r3.xyz * r0.yyy;
      r5.xyz = r5.xyz * r2.xyz;
      r6.xyz = r3.xyz + -r2.xyz;
      r6.xyz = r3.www * r6.xyz + r2.xyz;
      r7.xyzw = r3.xyzw * r2.xyzw;
      r8.xyzw = cmp((int4)r4.xyzw == int4(3,1,2,1));
      r3.xyz = r3.xyz + r2.xyz;
      r3.w = r7.w;
      r3.xyzw = r8.zzzz ? r3.xyzw : r2.xyzw;
      r3.xyzw = r8.yyyy ? r7.xyzw : r3.xyzw;
      r6.w = r2.w;
      r2.xyzw = r4.zzzz ? r3.xyzw : r6.xyzw;
      r5.w = r6.w;
      r1.xyzw = r8.xxxx ? r5.xyzw : r2.xyzw;
      if (r8.w != 0) {
        r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
      }
    } else {
      r1.xyzw = r0.xxxx ? float4(1,0,0,1) : ReceiverColorSample(g_material_state_diffuse.xyzw);
    }
  }
  if (r0.z != 0) {
    r0.xy = g_textures_2_.Sample(g_samplers_2__s, v2.xy).xy;
    r0.xy = r0.xy * float2(2,2) + float2(-1,-1);
  } else {
    r0.xy = v1.xz;
  }
  r0.xy = g_bump_depth.yy * r0.xy;
  r0.xy = float2(1,-1) * r0.xy;
  r0.xy = v0.xy * g_framebuffer_size.zw + r0.xy;
  r0.xy = g_npr_param[7].xx * r0.xy;
  float4 receiverSample = ReceiverSample(r0.xy);
  r0.xyz = receiverSample.xyz;
  r2.xyzw = g_textures_3_.Sample(g_samplers_3__s, v2.xy).xyzw;
  float receiverWeight = saturate(g_material_state_specular.w * RECEIVER_STRENGTH * saturate(receiverSample.a) * ReceiverEnvironmentFresnel(dot(receiverNormal,normalize(receiverView))));
  float3 receiverPlanar = r0.xyz * receiverWeight;
  r0.xyz = 0.0;
  float3 receiverSpecular = saturate(g_material_state_specular.xyz * r2.xyz);
  r0.xyz = ReceiverMappedSpecular(receiverNormal, receiverView, receiverSpecular) + r0.xyz;
  if (r0.w != 0) {
    r0.w = cmp(0 < v7.w);
    if (r0.w != 0) {
      if (2 == 0) r0.w = 0; else if (2+1 < 32) {       r0.w = (uint)g_shader_flags.z << (32-(2 + 1)); r0.w = (uint)r0.w >> (32-2);      } else r0.w = (uint)g_shader_flags.z >> 1;
      if (r0.w == 0) {
        r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v3.xy).x;
        r2.x = -v3.z + r2.x;
        r2.x = g_esm_param.x * r2.x;
        r2.x = exp2(r2.x);
        r2.x = min(1, r2.x);
        r2.y = cmp(r2.x < 1);
        if (r2.y != 0) {
          r2.y = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
          r2.x = max(r2.y, r2.x);
        } else {
          r2.x = 1;
        }
        r0.xyz = r2.xxx * r0.xyz;
        r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r2.x);
        r1.xyz = r2.xyz * r1.xyz;
      } else {
        r0.w = cmp((int)r0.w == 1);
        if (r0.w != 0) {
          r0.w = g_shad)RX"
R"RX(ow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v3.xy).x;
          r0.w = -v3.z + r0.w;
          r0.w = g_esm_param.x * r0.w;
          r0.w = exp2(r0.w);
          r0.w = min(1, r0.w);
          r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v4.xy).x;
          r2.x = -v4.z + r2.x;
          r2.x = g_esm_param.x * r2.x;
          r2.x = exp2(r2.x);
          r2.x = min(1, r2.x);
          r0.w = min(r2.x, r0.w);
          r2.x = cmp(r0.w < 1);
          if (r2.x != 0) {
            r2.x = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
            r2.y = g_shadow_textures_1_.Sample(g_shadow_sampler_s, v4.xy).x;
            r2.x = min(r2.x, r2.y);
            r0.w = max(r2.x, r0.w);
          } else {
            r0.w = 1;
          }
          r0.xyz = r0.xyz * r0.www;
          r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r0.w);
          r1.xyz = r2.xyz * r1.xyz;
        }
      }
    }
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  } else {
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  }
  r0.xyz = (r0.xyz + receiverPlanar) * r2.www + r2.xyz;
  r0.w = cmp(0 < (uint)g_npr_flags.x);
  if (1 == 0) r2.x = 0; else if (1+7 < 32) {   r2.x = (uint)g_npr_flags.y << (32-(1 + 7)); r2.x = (uint)r2.x >> (32-1);  } else r2.x = (uint)g_npr_flags.y >> 7;
  r2.x = cmp((int)r2.x != 0);
  r0.w = r0.w ? r2.x : 0;
  r2.xyz = g_npr_param[0].zzz * r0.xyz;
  r0.xyz = r0.www ? r2.xyz : r0.xyz;
  r0.w = (int)g_shader_flags.y & 3;
  r2.xy = cmp((int2)r0.ww == int2(2,3));
  r0.w = (int)r2.y | (int)r2.x;
  r2.xyz = ReceiverColorDecode(g_fog_height_color.xyz) + -r0.xyz;
  r2.xyz = v3.www * r2.xyz + r0.xyz;
  r3.xyz = ReceiverColorDecode(g_fog_depth_color.xyz) + -r0.xyz;
  r0.xyz = v3.www * r3.xyz + r0.xyz;
  r1.xyz = r0.www ? r2.xyz : r0.xyz;
  o0.xyzw = float4(ReceiverColorEncode(r1.xyz),r1.w);
  o1.xyzw = float4(0,0,0,0);
  return;
})RX"},
{0x175c460aba86ba6cULL,11620,false,R"RX(// Sun Nov 29 18:04:26 2026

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
SamplerState g_samplers_1__s : register(s1);
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_samplers_4__s : register(s4);
SamplerState g_shadow_sampler_s : register(s6);
SamplerState g_shadow_depth_sampler_s : register(s7);
SamplerState g_reflect_sampler_s : register(s15);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_1_ : register(t1);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
Texture2D<float4> g_textures_4_ : register(t4);
Texture2D<float4> g_shadow_textures_0_ : register(t6);
Texture2D<float4> g_shadow_textures_1_ : register(t7);
Texture2D<float4> g_reflect_texture : register(t15);
Texture2D<float4> g_shadow_depth_textures_1_ : register(t20);


//  declarations
#define cmp -



#ifndef RECEIVER_F0
#define RECEIVER_F0 0.04
#define RECEIVER_STRENGTH 1.0
#define RECEIVER_ROUGHNESS 1.0
#endif

#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

float ReceiverFresnel(float facing) {
    return saturate(g_fresnel_coefficients.y + g_fresnel_coefficients.x * pow(1.0 - saturate(abs(facing)), 5.0));
}
#ifndef RECEIVER_PROBE_RADIUS
#define RECEIVER_PROBE_RADIUS 0.0
#define RECEIVER_PROBE_X 0.0
#define RECEIVER_PROBE_Y 0.0
#define RECEIVER_PROBE_Z 0.0
#endif
float ReceiverEnvironmentFresnel(float facing) {
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float angle = roughness * (0.0175-1.5708);
    float phase = frac(abs(angle*0.1592+0.25));
    return saturate(ReceiverFresnel(facing)*(1.0-cos(6.2832*phase)));
}
float3 ReceiverProbeDirection(float3 position, float3 direction) {
    if (RECEIVER_PROBE_RADIUS <= 0.0) return direction;
    float3 ray = normalize(direction);
    float3 offset = position-float3(RECEIVER_PROBE_X,RECEIVER_PROBE_Y,RECEIVER_PROBE_Z);
    float projection = dot(offset,ray);
    float discriminant = projection*projection + RECEIVER_PROBE_RADIUS*RECEIVER_PROBE_RADIUS - dot(offset,offset);
    if (discriminant < 0.0) return direction;
    float distance = -projection+sqrt(discriminant);
    if (distance <= 0.0) return direction;
    float3 corrected = offset+distance*ray;
    return dot(corrected,corrected)>1e-12 ? normalize(corrected) : direction;
}
float3 ReceiverDirectSpecular(float3 normal, float3 view) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * g_material_state_specular.xyz * ReceiverFresnel(vh) * lobe;
}
float3 ReceiverMappedSpecular(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(nor)RX"
R"RX(mal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * saturate(specularReflectance * ReceiverFresnel(vh)) * lobe;
}
float3 ReceiverDiffuseLighting(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal), v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float3 halfVector = v+l;
    float halfLength2 = dot(halfVector,halfVector);
    float vh = halfLength2>1e-12 ? dot(v,halfVector*rsqrt(halfLength2)) : 0.0;
    float3 directEnergy = 1.0-saturate(specularReflectance*ReceiverFresnel(vh));
    float ambientEnergy = 1.0-ReceiverEnvironmentFresnel(dot(n,v));
    float4 q = float4(n,1.0);
    float3 irradiance;
    irradiance.r = dot(float4(dot(g_irradiance_r_transforms[0],q),dot(g_irradiance_r_transforms[1],q),dot(g_irradiance_r_transforms[2],q),dot(g_irradiance_r_transforms[3],q)),q);
    irradiance.g = dot(float4(dot(g_irradiance_g_transforms[0],q),dot(g_irradiance_g_transforms[1],q),dot(g_irradiance_g_transforms[2],q),dot(g_irradiance_g_transforms[3],q)),q);
    irradiance.b = dot(float4(dot(g_irradiance_b_transforms[0],q),dot(g_irradiance_b_transforms[1],q),dot(g_irradiance_b_transforms[2],q),dot(g_irradiance_b_transforms[3],q)),q);
    // Native SH coefficients already encode the diffuse convolution.
    float3 ambient = ReceiverColorDecode(max(irradiance*g_light_env_stage_diffuse.xyz,0.0))*ambientEnergy;
    // MM+ stage diffuse is authored as the Lambert-lit color coefficient.
    // Convert it to incident radiance before applying the normalized BRDF.
    float3 incidentRadiance = ReceiverColorDecode(g_light_stage_diff.xyz) * 3.141592653589793;
    float3 direct = incidentRadiance * max(dot(n,l),0.0)*directEnergy/3.141592653589793;
    return ambient+direct;
}
float4 ReceiverSample(float2 uv) {
    uint width,height,levels;
    g_reflect_texture.GetDimensions(0,width,height,levels);
    float roughness = saturate(1.0 - g_material_state_shininess.x);
    float lod = min(float(levels - 1), 6.0 * roughness * RECEIVER_ROUGHNESS);
    float4 result=g_reflect_texture.SampleLevel(g_reflect_sampler_s,uv,lod);
    // One-level native fallback has not passed through the decoded mip chain.
#if RECEIVER_LINEAR_WORKING
    if(levels==1)result.rgb=ReceiverColorDecode(result.rgb);
#endif
    return result;
}

void main(
  float4 v0 : SV_POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : TEXCOORD0,
  float4 v3 : TEXCOORD2,
  float4 v4 : TEXCOORD3,
  float4 v5 : COLOR0,
  float4 v6 : COLOR1,
  float4 v7 : COLOR2,
  float3 receiverView : TEXCOORD8,
  float3 receiverBaseColor : TEXCOORD9,
  out float4 o0 : SV_Target0,
  out float4 o1 : SV_Target1)
{
  float3 receiverNormal = normalize(v1);
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8;
  uint4 bitmask, uiDest;
  float4 fDest;

  if (2 == 0) r0.x = 0; else if (2+2 < 32) {   r0.x = (uint)g_shader_flags.w << (32-(2 + 2)); r0.x = (uint)r0.x >> (32-2);  } else r0.x = (uint)g_shader_flags.w >> 2;
  if (1 == 0) r0.y = 0; else if (1+8 < 32) {   r0.y = (uint)g_shader_flags.w << (32-(1 + 8)); r0.y = (uint)r0.y >> (32-1);  } else r0.y = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r0.z = 0; else if (1+13 < 32) {   r0.z = (uint)g_shader_flags.w << (32-(1 + 13)); r0.z = (uint)r0.z >> (32-1);  } else r0.z = (uint)g_shader_flags.w >> 13;
  r0.yzw = cmp((int3)r0.xyz == int3(1,1,1));
  if (r0.y != 0) {
    r1.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
    if (1 == 0) r0.y = 0; else if (1+9 < 32) {     r0.y = (uint)g_shader_flags.w << (32-(1 + 9)); r0.y = (uint)r0.y >> (32-1);    } else r0.y = (uint)g_shader_flags.w >> 9;
    r0.y = cmp((int)r0.y == 1);
    if (r0.y != 0) {
      r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
    }
  } else {
    r0.y = cmp((int)r0.x == 2);
    if (r0.y != 0) {
      r2.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
      r3.xyzw = ReceiverColorSample(g_textures_1_.Sample(g_samplers_1__s, v2.zw).xyzw);
      if (3 == 0) r4.x = 0; else if (3+5 < 32) {       r4.x = (uint)g_shader_flags.x << (32-(3 + 5)); r4.x = (uint)r4.x >> (32-3);      } else r4.x = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.y = 0; else if (3+5 < 32) {       r4.y = (uint)g_shader_flags.x << (32-(3 + 5)); r4.y = (uint)r4.y >> (32-3);      } else r4.y = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.z = 0; else if (3+5 < 32) {       r4.z = (uint)g_shader_flags.x << (32-(3 + 5)); r4.z = (uint)r4.z >> (32-3);      } else r4.z = (uint)g_shader_flags.x >> 5;
      if (1 == 0) r4.w = 0; else if (1+9 < 32) {       r4.w = (uint)g_shader_flags.w << (32-(1 + 9)); r4.w = (uint)r4.w >> (32-1);      } else r4.w = (uint)g_shader_flags.w >> 9;
      r0.y = 0.00400000019 + r3.w;
      r0.y = 1 / r0.y;
      r5.xyz = r3.xyz * r0.yyy;
      r5.xyz = r5.xyz * r2.xyz;
      r6.xyz = r3.xyz + -r2.xyz;
      r6.xyz = r3.www * r6.xyz + r2.xyz;
      r7.xyzw = r3.xyzw * r2.xyzw;
      r8.xyzw = cmp((int4)r4.xyzw == int4(3,1,2,1));
      r3.xyz = r3.xyz + r2.xyz;
      r3.w = r7.w;
      r3.xyzw = r8.zzzz ? r3.xyzw : r2.xyzw;
      r3.xyzw = r8.yyyy ? r7.xyzw : r3.xyzw;
      r6.w = r2.w;
      r2.xyzw = r4.zzzz ? r3.xyzw : r6.xyzw;
      r5.w = r6.w;
      r1.xyzw = r8.xxxx ? r5.xyzw : r2.xyzw;
      if (r8.w != 0) {
        r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
      }
    } else {
      r1.xyzw = r0.xxxx ? float4(1,0,0,1) : ReceiverColorSample(g_material_state_diffuse.xyzw);
    }
  }
  if (r0.z != 0) {
    r0.xy = g_textures_2_.Sample(g_samplers_2__s, v2.xy).xy;
    r0.xy = r0.xy * float2(2,2) + float2(-1,-1);
  } else {
    r0.xy = v1.xz;
  }
  r0.xy = g_bump_depth.yy * r0.xy;
  r0.xy = float2(1,-1) * r0.xy;
  r0.xy = v0.xy * g_framebuffer_size.zw + r0.xy;
  r0.xy = g_npr_param[7].xx * r0.xy;
  float4 receiverSample = ReceiverSample(r0.xy);
  r0.xyz = receiverSample.xyz;
  r2.xyzw = g_textures_3_.Sample(g_samplers_3__s, v2.xy).xyzw;
  float receiverWeight = saturate(g_material_state_specular.w * RECEIVER_STRENGTH * saturate(receiverSample.a) * ReceiverEnvironmentFresnel(dot(receiverNormal,normalize(receiverView))));
  float3 receiverPlanar = r0.xyz * receiverWeight;
  r0.xyz = 0.0;
  float3 receiverSpecular = saturate(g_material_state_specular.xyz * r2.xyz);
  r0.xyz = ReceiverMappedSpecular(receiverNormal, receiverView, receiverSpecular) + r0.xyz;
  if (r0.w != 0) {
    r0.w = cmp(0 < v7.w);
    if (r0.w != 0) {
      if (2 == 0) r0.w = 0; else if (2+1 < 32) {       r0.w = (uint)g_shader_flags.z << (32-(2 + 1)); r0.w = (uint)r0.w >> (32-2);      } else r0.w = (uint)g_shader_flags.z >> 1;
      if (r0.w == 0) {
        r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v3.xy).x;
        r2.x = -v3.z + r2.x;
        r2.x = g_esm_param.x * r2.x;
        r2.x = exp2(r2.x);
        r2.x = min(1, r2.x);
        r2.y = cmp(r2.x < 1);
        if (r2.y != 0) {
          r2.y = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
          r2.x = max(r2.y, r2.x);
        } else {
          r2.x = 1;
        }
        r0.xyz = r2.xxx * r0.xyz;
        r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r2.x);
        r1.xyz = r2.xyz * r1.xyz;
      } else {
        r0.w = cmp((int)r0.w == 1);
        if (r0.w != 0) {
          r0.w = g_shad)RX"
R"RX(ow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v3.xy).x;
          r0.w = -v3.z + r0.w;
          r0.w = g_esm_param.x * r0.w;
          r0.w = exp2(r0.w);
          r0.w = min(1, r0.w);
          r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v4.xy).x;
          r2.x = -v4.z + r2.x;
          r2.x = g_esm_param.x * r2.x;
          r2.x = exp2(r2.x);
          r2.x = min(1, r2.x);
          r0.w = min(r2.x, r0.w);
          r2.x = cmp(r0.w < 1);
          if (r2.x != 0) {
            r2.x = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
            r2.y = g_shadow_textures_1_.Sample(g_shadow_sampler_s, v4.xy).x;
            r2.x = min(r2.x, r2.y);
            r0.w = max(r2.x, r0.w);
          } else {
            r0.w = 1;
          }
          r0.xyz = r0.xyz * r0.www;
          r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r0.w);
          r1.xyz = r2.xyz * r1.xyz;
        }
      }
    }
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  } else {
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  }
  r0.w = cmp(g_max_alpha.z >= r1.w);
  r3.x = cmp(r1.w != 1.000000);
  r0.w = r0.w ? r3.x : 0;
  if (r0.w != 0) discard;
  r0.xyz = (r0.xyz + receiverPlanar) * r2.www + r2.xyz;
  r0.w = cmp(0 < (uint)g_npr_flags.x);
  if (1 == 0) r2.x = 0; else if (1+7 < 32) {   r2.x = (uint)g_npr_flags.y << (32-(1 + 7)); r2.x = (uint)r2.x >> (32-1);  } else r2.x = (uint)g_npr_flags.y >> 7;
  r2.x = cmp((int)r2.x != 0);
  r0.w = r0.w ? r2.x : 0;
  r2.xyz = g_npr_param[0].zzz * r0.xyz;
  r0.xyz = r0.www ? r2.xyz : r0.xyz;
  r0.w = (int)g_shader_flags.y & 3;
  r2.xy = cmp((int2)r0.ww == int2(2,3));
  r0.w = (int)r2.y | (int)r2.x;
  r2.xyz = ReceiverColorDecode(g_fog_height_color.xyz) + -r0.xyz;
  r2.xyz = v3.www * r2.xyz + r0.xyz;
  r3.xyz = ReceiverColorDecode(g_fog_depth_color.xyz) + -r0.xyz;
  r0.xyz = v3.www * r3.xyz + r0.xyz;
  r1.xyz = r0.www ? r2.xyz : r0.xyz;
  o0.xyzw = float4(ReceiverColorEncode(r1.xyz),r1.w);
  o1.xyzw = float4(0,0,0,0);
  return;
})RX"},
{0x175c460aba86ba6cULL,11620,false,R"RX(// Sun Nov 29 18:04:26 2026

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
SamplerState g_samplers_1__s : register(s1);
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_samplers_4__s : register(s4);
SamplerState g_shadow_sampler_s : register(s6);
SamplerState g_shadow_depth_sampler_s : register(s7);
SamplerState g_reflect_sampler_s : register(s15);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_1_ : register(t1);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
Texture2D<float4> g_textures_4_ : register(t4);
Texture2D<float4> g_shadow_textures_0_ : register(t6);
Texture2D<float4> g_shadow_textures_1_ : register(t7);
Texture2D<float4> g_reflect_texture : register(t15);
Texture2D<float4> g_shadow_depth_textures_1_ : register(t20);


//  declarations
#define cmp -



#ifndef RECEIVER_F0
#define RECEIVER_F0 0.04
#define RECEIVER_STRENGTH 1.0
#define RECEIVER_ROUGHNESS 1.0
#endif

#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

float ReceiverFresnel(float facing) {
    return saturate(g_fresnel_coefficients.y + g_fresnel_coefficients.x * pow(1.0 - saturate(abs(facing)), 5.0));
}
#ifndef RECEIVER_PROBE_RADIUS
#define RECEIVER_PROBE_RADIUS 0.0
#define RECEIVER_PROBE_X 0.0
#define RECEIVER_PROBE_Y 0.0
#define RECEIVER_PROBE_Z 0.0
#endif
float ReceiverEnvironmentFresnel(float facing) {
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float angle = roughness * (0.0175-1.5708);
    float phase = frac(abs(angle*0.1592+0.25));
    return saturate(ReceiverFresnel(facing)*(1.0-cos(6.2832*phase)));
}
float3 ReceiverProbeDirection(float3 position, float3 direction) {
    if (RECEIVER_PROBE_RADIUS <= 0.0) return direction;
    float3 ray = normalize(direction);
    float3 offset = position-float3(RECEIVER_PROBE_X,RECEIVER_PROBE_Y,RECEIVER_PROBE_Z);
    float projection = dot(offset,ray);
    float discriminant = projection*projection + RECEIVER_PROBE_RADIUS*RECEIVER_PROBE_RADIUS - dot(offset,offset);
    if (discriminant < 0.0) return direction;
    float distance = -projection+sqrt(discriminant);
    if (distance <= 0.0) return direction;
    float3 corrected = offset+distance*ray;
    return dot(corrected,corrected)>1e-12 ? normalize(corrected) : direction;
}
float3 ReceiverDirectSpecular(float3 normal, float3 view) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * g_material_state_specular.xyz * ReceiverFresnel(vh) * lobe;
}
float3 ReceiverMappedSpecular(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(nor)RX"
R"RX(mal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * saturate(specularReflectance * ReceiverFresnel(vh)) * lobe;
}
float3 ReceiverDiffuseLighting(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal), v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float3 halfVector = v+l;
    float halfLength2 = dot(halfVector,halfVector);
    float vh = halfLength2>1e-12 ? dot(v,halfVector*rsqrt(halfLength2)) : 0.0;
    float3 directEnergy = 1.0-saturate(specularReflectance*ReceiverFresnel(vh));
    float ambientEnergy = 1.0-ReceiverEnvironmentFresnel(dot(n,v));
    float4 q = float4(n,1.0);
    float3 irradiance;
    irradiance.r = dot(float4(dot(g_irradiance_r_transforms[0],q),dot(g_irradiance_r_transforms[1],q),dot(g_irradiance_r_transforms[2],q),dot(g_irradiance_r_transforms[3],q)),q);
    irradiance.g = dot(float4(dot(g_irradiance_g_transforms[0],q),dot(g_irradiance_g_transforms[1],q),dot(g_irradiance_g_transforms[2],q),dot(g_irradiance_g_transforms[3],q)),q);
    irradiance.b = dot(float4(dot(g_irradiance_b_transforms[0],q),dot(g_irradiance_b_transforms[1],q),dot(g_irradiance_b_transforms[2],q),dot(g_irradiance_b_transforms[3],q)),q);
    // Native SH coefficients already encode the diffuse convolution.
    float3 ambient = ReceiverColorDecode(max(irradiance*g_light_env_stage_diffuse.xyz,0.0))*ambientEnergy;
    // MM+ stage diffuse is authored as the Lambert-lit color coefficient.
    // Convert it to incident radiance before applying the normalized BRDF.
    float3 incidentRadiance = ReceiverColorDecode(g_light_stage_diff.xyz) * 3.141592653589793;
    float3 direct = incidentRadiance * max(dot(n,l),0.0)*directEnergy/3.141592653589793;
    return ambient+direct;
}
float4 ReceiverSample(float2 uv) {
    uint width,height,levels;
    g_reflect_texture.GetDimensions(0,width,height,levels);
    float roughness = saturate(1.0 - g_material_state_shininess.x);
    float lod = min(float(levels - 1), 6.0 * roughness * RECEIVER_ROUGHNESS);
    float4 result=g_reflect_texture.SampleLevel(g_reflect_sampler_s,uv,lod);
    // One-level native fallback has not passed through the decoded mip chain.
#if RECEIVER_LINEAR_WORKING
    if(levels==1)result.rgb=ReceiverColorDecode(result.rgb);
#endif
    return result;
}

void main(
  float4 v0 : SV_POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : TEXCOORD0,
  float4 v3 : TEXCOORD2,
  float4 v4 : TEXCOORD3,
  float4 v5 : COLOR0,
  float4 v6 : COLOR1,
  float4 v7 : COLOR2,
  float3 receiverView : TEXCOORD8,
  float3 receiverBaseColor : TEXCOORD9,
  out float4 o0 : SV_Target0,
  out float4 o1 : SV_Target1)
{
  float3 receiverNormal = normalize(v1);
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8;
  uint4 bitmask, uiDest;
  float4 fDest;

  if (2 == 0) r0.x = 0; else if (2+2 < 32) {   r0.x = (uint)g_shader_flags.w << (32-(2 + 2)); r0.x = (uint)r0.x >> (32-2);  } else r0.x = (uint)g_shader_flags.w >> 2;
  if (1 == 0) r0.y = 0; else if (1+8 < 32) {   r0.y = (uint)g_shader_flags.w << (32-(1 + 8)); r0.y = (uint)r0.y >> (32-1);  } else r0.y = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r0.z = 0; else if (1+13 < 32) {   r0.z = (uint)g_shader_flags.w << (32-(1 + 13)); r0.z = (uint)r0.z >> (32-1);  } else r0.z = (uint)g_shader_flags.w >> 13;
  r0.yzw = cmp((int3)r0.xyz == int3(1,1,1));
  if (r0.y != 0) {
    r1.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
    if (1 == 0) r0.y = 0; else if (1+9 < 32) {     r0.y = (uint)g_shader_flags.w << (32-(1 + 9)); r0.y = (uint)r0.y >> (32-1);    } else r0.y = (uint)g_shader_flags.w >> 9;
    r0.y = cmp((int)r0.y == 1);
    if (r0.y != 0) {
      r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
    }
  } else {
    r0.y = cmp((int)r0.x == 2);
    if (r0.y != 0) {
      r2.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
      r3.xyzw = ReceiverColorSample(g_textures_1_.Sample(g_samplers_1__s, v2.zw).xyzw);
      if (3 == 0) r4.x = 0; else if (3+5 < 32) {       r4.x = (uint)g_shader_flags.x << (32-(3 + 5)); r4.x = (uint)r4.x >> (32-3);      } else r4.x = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.y = 0; else if (3+5 < 32) {       r4.y = (uint)g_shader_flags.x << (32-(3 + 5)); r4.y = (uint)r4.y >> (32-3);      } else r4.y = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.z = 0; else if (3+5 < 32) {       r4.z = (uint)g_shader_flags.x << (32-(3 + 5)); r4.z = (uint)r4.z >> (32-3);      } else r4.z = (uint)g_shader_flags.x >> 5;
      if (1 == 0) r4.w = 0; else if (1+9 < 32) {       r4.w = (uint)g_shader_flags.w << (32-(1 + 9)); r4.w = (uint)r4.w >> (32-1);      } else r4.w = (uint)g_shader_flags.w >> 9;
      r0.y = 0.00400000019 + r3.w;
      r0.y = 1 / r0.y;
      r5.xyz = r3.xyz * r0.yyy;
      r5.xyz = r5.xyz * r2.xyz;
      r6.xyz = r3.xyz + -r2.xyz;
      r6.xyz = r3.www * r6.xyz + r2.xyz;
      r7.xyzw = r3.xyzw * r2.xyzw;
      r8.xyzw = cmp((int4)r4.xyzw == int4(3,1,2,1));
      r3.xyz = r3.xyz + r2.xyz;
      r3.w = r7.w;
      r3.xyzw = r8.zzzz ? r3.xyzw : r2.xyzw;
      r3.xyzw = r8.yyyy ? r7.xyzw : r3.xyzw;
      r6.w = r2.w;
      r2.xyzw = r4.zzzz ? r3.xyzw : r6.xyzw;
      r5.w = r6.w;
      r1.xyzw = r8.xxxx ? r5.xyzw : r2.xyzw;
      if (r8.w != 0) {
        r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
      }
    } else {
      r1.xyzw = r0.xxxx ? float4(1,0,0,1) : ReceiverColorSample(g_material_state_diffuse.xyzw);
    }
  }
  if (r0.z != 0) {
    r0.xy = g_textures_2_.Sample(g_samplers_2__s, v2.xy).xy;
    r0.xy = r0.xy * float2(2,2) + float2(-1,-1);
  } else {
    r0.xy = v1.xz;
  }
  r0.xy = g_bump_depth.yy * r0.xy;
  r0.xy = float2(1,-1) * r0.xy;
  r0.xy = v0.xy * g_framebuffer_size.zw + r0.xy;
  r0.xy = g_npr_param[7].xx * r0.xy;
  float4 receiverSample = ReceiverSample(r0.xy);
  r0.xyz = receiverSample.xyz;
  r2.xyzw = g_textures_3_.Sample(g_samplers_3__s, v2.xy).xyzw;
  float receiverWeight = saturate(g_material_state_specular.w * RECEIVER_STRENGTH * saturate(receiverSample.a) * ReceiverEnvironmentFresnel(dot(receiverNormal,normalize(receiverView))));
  float3 receiverPlanar = r0.xyz * receiverWeight;
  r0.xyz = 0.0;
  float3 receiverSpecular = saturate(g_material_state_specular.xyz * r2.xyz);
  r0.xyz = ReceiverMappedSpecular(receiverNormal, receiverView, receiverSpecular) + r0.xyz;
  if (r0.w != 0) {
    r0.w = cmp(0 < v7.w);
    if (r0.w != 0) {
      if (2 == 0) r0.w = 0; else if (2+1 < 32) {       r0.w = (uint)g_shader_flags.z << (32-(2 + 1)); r0.w = (uint)r0.w >> (32-2);      } else r0.w = (uint)g_shader_flags.z >> 1;
      if (r0.w == 0) {
        r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v3.xy).x;
        r2.x = -v3.z + r2.x;
        r2.x = g_esm_param.x * r2.x;
        r2.x = exp2(r2.x);
        r2.x = min(1, r2.x);
        r2.y = cmp(r2.x < 1);
        if (r2.y != 0) {
          r2.y = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
          r2.x = max(r2.y, r2.x);
        } else {
          r2.x = 1;
        }
        r0.xyz = r2.xxx * r0.xyz;
        r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r2.x);
        r1.xyz = r2.xyz * r1.xyz;
      } else {
        r0.w = cmp((int)r0.w == 1);
        if (r0.w != 0) {
          r0.w = g_shad)RX"
R"RX(ow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v3.xy).x;
          r0.w = -v3.z + r0.w;
          r0.w = g_esm_param.x * r0.w;
          r0.w = exp2(r0.w);
          r0.w = min(1, r0.w);
          r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v4.xy).x;
          r2.x = -v4.z + r2.x;
          r2.x = g_esm_param.x * r2.x;
          r2.x = exp2(r2.x);
          r2.x = min(1, r2.x);
          r0.w = min(r2.x, r0.w);
          r2.x = cmp(r0.w < 1);
          if (r2.x != 0) {
            r2.x = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
            r2.y = g_shadow_textures_1_.Sample(g_shadow_sampler_s, v4.xy).x;
            r2.x = min(r2.x, r2.y);
            r0.w = max(r2.x, r0.w);
          } else {
            r0.w = 1;
          }
          r0.xyz = r0.xyz * r0.www;
          r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r0.w);
          r1.xyz = r2.xyz * r1.xyz;
        }
      }
    }
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  } else {
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  }
  r0.w = cmp(g_max_alpha.z >= r1.w);
  r3.x = cmp(r1.w != 1.000000);
  r0.w = r0.w ? r3.x : 0;
  if (r0.w != 0) discard;
  r0.xyz = (r0.xyz + receiverPlanar) * r2.www + r2.xyz;
  r0.w = cmp(0 < (uint)g_npr_flags.x);
  if (1 == 0) r2.x = 0; else if (1+7 < 32) {   r2.x = (uint)g_npr_flags.y << (32-(1 + 7)); r2.x = (uint)r2.x >> (32-1);  } else r2.x = (uint)g_npr_flags.y >> 7;
  r2.x = cmp((int)r2.x != 0);
  r0.w = r0.w ? r2.x : 0;
  r2.xyz = g_npr_param[0].zzz * r0.xyz;
  r0.xyz = r0.www ? r2.xyz : r0.xyz;
  r0.w = (int)g_shader_flags.y & 3;
  r2.xy = cmp((int2)r0.ww == int2(2,3));
  r0.w = (int)r2.y | (int)r2.x;
  r2.xyz = ReceiverColorDecode(g_fog_height_color.xyz) + -r0.xyz;
  r2.xyz = v3.www * r2.xyz + r0.xyz;
  r3.xyz = ReceiverColorDecode(g_fog_depth_color.xyz) + -r0.xyz;
  r0.xyz = v3.www * r3.xyz + r0.xyz;
  r1.xyz = r0.www ? r2.xyz : r0.xyz;
  o0.xyzw = float4(ReceiverColorEncode(r1.xyz),r1.w);
  o1.xyzw = float4(0,0,0,0);
  return;
})RX"},
{0x0107512f1e455a85ULL,11520,false,R"RX(// Sun Nov 29 18:04:26 2026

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
SamplerState g_samplers_1__s : register(s1);
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_samplers_4__s : register(s4);
SamplerState g_shadow_sampler_s : register(s6);
SamplerState g_shadow_depth_sampler_s : register(s7);
SamplerState g_reflect_sampler_s : register(s15);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_1_ : register(t1);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
Texture2D<float4> g_textures_4_ : register(t4);
Texture2D<float4> g_shadow_textures_0_ : register(t6);
Texture2D<float4> g_shadow_textures_1_ : register(t7);
Texture2D<float4> g_reflect_texture : register(t15);
Texture2D<float4> g_shadow_depth_textures_1_ : register(t20);


//  declarations
#define cmp -



#ifndef RECEIVER_F0
#define RECEIVER_F0 0.04
#define RECEIVER_STRENGTH 1.0
#define RECEIVER_ROUGHNESS 1.0
#endif

#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

float ReceiverFresnel(float facing) {
    return saturate(g_fresnel_coefficients.y + g_fresnel_coefficients.x * pow(1.0 - saturate(abs(facing)), 5.0));
}
#ifndef RECEIVER_PROBE_RADIUS
#define RECEIVER_PROBE_RADIUS 0.0
#define RECEIVER_PROBE_X 0.0
#define RECEIVER_PROBE_Y 0.0
#define RECEIVER_PROBE_Z 0.0
#endif
float ReceiverEnvironmentFresnel(float facing) {
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float angle = roughness * (0.0175-1.5708);
    float phase = frac(abs(angle*0.1592+0.25));
    return saturate(ReceiverFresnel(facing)*(1.0-cos(6.2832*phase)));
}
float3 ReceiverProbeDirection(float3 position, float3 direction) {
    if (RECEIVER_PROBE_RADIUS <= 0.0) return direction;
    float3 ray = normalize(direction);
    float3 offset = position-float3(RECEIVER_PROBE_X,RECEIVER_PROBE_Y,RECEIVER_PROBE_Z);
    float projection = dot(offset,ray);
    float discriminant = projection*projection + RECEIVER_PROBE_RADIUS*RECEIVER_PROBE_RADIUS - dot(offset,offset);
    if (discriminant < 0.0) return direction;
    float distance = -projection+sqrt(discriminant);
    if (distance <= 0.0) return direction;
    float3 corrected = offset+distance*ray;
    return dot(corrected,corrected)>1e-12 ? normalize(corrected) : direction;
}
float3 ReceiverDirectSpecular(float3 normal, float3 view) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * g_material_state_specular.xyz * ReceiverFresnel(vh) * lobe;
}
float3 ReceiverMappedSpecular(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(nor)RX"
R"RX(mal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * saturate(specularReflectance * ReceiverFresnel(vh)) * lobe;
}
float3 ReceiverDiffuseLighting(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal), v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float3 halfVector = v+l;
    float halfLength2 = dot(halfVector,halfVector);
    float vh = halfLength2>1e-12 ? dot(v,halfVector*rsqrt(halfLength2)) : 0.0;
    float3 directEnergy = 1.0-saturate(specularReflectance*ReceiverFresnel(vh));
    float ambientEnergy = 1.0-ReceiverEnvironmentFresnel(dot(n,v));
    float4 q = float4(n,1.0);
    float3 irradiance;
    irradiance.r = dot(float4(dot(g_irradiance_r_transforms[0],q),dot(g_irradiance_r_transforms[1],q),dot(g_irradiance_r_transforms[2],q),dot(g_irradiance_r_transforms[3],q)),q);
    irradiance.g = dot(float4(dot(g_irradiance_g_transforms[0],q),dot(g_irradiance_g_transforms[1],q),dot(g_irradiance_g_transforms[2],q),dot(g_irradiance_g_transforms[3],q)),q);
    irradiance.b = dot(float4(dot(g_irradiance_b_transforms[0],q),dot(g_irradiance_b_transforms[1],q),dot(g_irradiance_b_transforms[2],q),dot(g_irradiance_b_transforms[3],q)),q);
    // Native SH coefficients already encode the diffuse convolution.
    float3 ambient = ReceiverColorDecode(max(irradiance*g_light_env_stage_diffuse.xyz,0.0))*ambientEnergy;
    // MM+ stage diffuse is authored as the Lambert-lit color coefficient.
    // Convert it to incident radiance before applying the normalized BRDF.
    float3 incidentRadiance = ReceiverColorDecode(g_light_stage_diff.xyz) * 3.141592653589793;
    float3 direct = incidentRadiance * max(dot(n,l),0.0)*directEnergy/3.141592653589793;
    return ambient+direct;
}
float4 ReceiverSample(float2 uv) {
    uint width,height,levels;
    g_reflect_texture.GetDimensions(0,width,height,levels);
    float roughness = saturate(1.0 - g_material_state_shininess.x);
    float lod = min(float(levels - 1), 6.0 * roughness * RECEIVER_ROUGHNESS);
    float4 result=g_reflect_texture.SampleLevel(g_reflect_sampler_s,uv,lod);
    // One-level native fallback has not passed through the decoded mip chain.
#if RECEIVER_LINEAR_WORKING
    if(levels==1)result.rgb=ReceiverColorDecode(result.rgb);
#endif
    return result;
}

void main(
  float4 v0 : SV_POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : TEXCOORD0,
  float4 v3 : TEXCOORD2,
  float4 v4 : TEXCOORD3,
  float4 v5 : COLOR0,
  float4 v6 : COLOR1,
  float4 v7 : COLOR2,
  float3 receiverView : TEXCOORD8,
  float3 receiverBaseColor : TEXCOORD9,
  out float4 o0 : SV_Target0,
  out float4 o1 : SV_Target1)
{
  float3 receiverNormal = normalize(v1);
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8;
  uint4 bitmask, uiDest;
  float4 fDest;

  if (2 == 0) r0.x = 0; else if (2+2 < 32) {   r0.x = (uint)g_shader_flags.w << (32-(2 + 2)); r0.x = (uint)r0.x >> (32-2);  } else r0.x = (uint)g_shader_flags.w >> 2;
  if (1 == 0) r0.y = 0; else if (1+8 < 32) {   r0.y = (uint)g_shader_flags.w << (32-(1 + 8)); r0.y = (uint)r0.y >> (32-1);  } else r0.y = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r0.z = 0; else if (1+13 < 32) {   r0.z = (uint)g_shader_flags.w << (32-(1 + 13)); r0.z = (uint)r0.z >> (32-1);  } else r0.z = (uint)g_shader_flags.w >> 13;
  r0.yzw = cmp((int3)r0.xyz == int3(1,1,1));
  if (r0.y != 0) {
    r1.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
    if (1 == 0) r0.y = 0; else if (1+9 < 32) {     r0.y = (uint)g_shader_flags.w << (32-(1 + 9)); r0.y = (uint)r0.y >> (32-1);    } else r0.y = (uint)g_shader_flags.w >> 9;
    r0.y = cmp((int)r0.y == 1);
    if (r0.y != 0) {
      r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
    }
  } else {
    r0.y = cmp((int)r0.x == 2);
    if (r0.y != 0) {
      r2.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
      r3.xyzw = ReceiverColorSample(g_textures_1_.Sample(g_samplers_1__s, v2.zw).xyzw);
      if (3 == 0) r4.x = 0; else if (3+5 < 32) {       r4.x = (uint)g_shader_flags.x << (32-(3 + 5)); r4.x = (uint)r4.x >> (32-3);      } else r4.x = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.y = 0; else if (3+5 < 32) {       r4.y = (uint)g_shader_flags.x << (32-(3 + 5)); r4.y = (uint)r4.y >> (32-3);      } else r4.y = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.z = 0; else if (3+5 < 32) {       r4.z = (uint)g_shader_flags.x << (32-(3 + 5)); r4.z = (uint)r4.z >> (32-3);      } else r4.z = (uint)g_shader_flags.x >> 5;
      if (1 == 0) r4.w = 0; else if (1+9 < 32) {       r4.w = (uint)g_shader_flags.w << (32-(1 + 9)); r4.w = (uint)r4.w >> (32-1);      } else r4.w = (uint)g_shader_flags.w >> 9;
      r0.y = 0.00400000019 + r3.w;
      r0.y = 1 / r0.y;
      r5.xyz = r3.xyz * r0.yyy;
      r5.xyz = r5.xyz * r2.xyz;
      r6.xyz = r3.xyz + -r2.xyz;
      r6.xyz = r3.www * r6.xyz + r2.xyz;
      r7.xyzw = r3.xyzw * r2.xyzw;
      r8.xyzw = cmp((int4)r4.xyzw == int4(3,1,2,1));
      r3.xyz = r3.xyz + r2.xyz;
      r3.w = r7.w;
      r3.xyzw = r8.zzzz ? r3.xyzw : r2.xyzw;
      r3.xyzw = r8.yyyy ? r7.xyzw : r3.xyzw;
      r6.w = r2.w;
      r2.xyzw = r4.zzzz ? r3.xyzw : r6.xyzw;
      r5.w = r6.w;
      r1.xyzw = r8.xxxx ? r5.xyzw : r2.xyzw;
      if (r8.w != 0) {
        r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
      }
    } else {
      r1.xyzw = r0.xxxx ? float4(1,0,0,1) : ReceiverColorSample(g_material_state_diffuse.xyzw);
    }
  }
  if (r0.z != 0) {
    r0.xy = g_textures_2_.Sample(g_samplers_2__s, v2.xy).xy;
    r0.xy = r0.xy * float2(2,2) + float2(-1,-1);
  } else {
    r0.xy = v1.xz;
  }
  r0.xy = g_bump_depth.yy * r0.xy;
  r0.xy = float2(1,-1) * r0.xy;
  r0.xy = v0.xy * g_framebuffer_size.zw + r0.xy;
  r0.xy = g_npr_param[7].xx * r0.xy;
  float4 receiverSample = ReceiverSample(r0.xy);
  r0.xyz = receiverSample.xyz;
  r2.xyzw = g_textures_3_.Sample(g_samplers_3__s, v2.xy).xyzw;
  float receiverWeight = saturate(g_material_state_specular.w * RECEIVER_STRENGTH * saturate(receiverSample.a) * ReceiverEnvironmentFresnel(dot(receiverNormal,normalize(receiverView))));
  float3 receiverPlanar = r0.xyz * receiverWeight;
  r0.xyz = 0.0;
  float3 receiverSpecular = saturate(g_material_state_specular.xyz * r2.xyz);
  r0.xyz = ReceiverMappedSpecular(receiverNormal, receiverView, receiverSpecular) + r0.xyz;
  if (r0.w != 0) {
    r0.w = cmp(0 < v7.w);
    if (r0.w != 0) {
      if (2 == 0) r0.w = 0; else if (2+1 < 32) {       r0.w = (uint)g_shader_flags.z << (32-(2 + 1)); r0.w = (uint)r0.w >> (32-2);      } else r0.w = (uint)g_shader_flags.z >> 1;
      if (r0.w == 0) {
        r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v3.xy).x;
        r2.x = -v3.z + r2.x;
        r2.x = g_esm_param.x * r2.x;
        r2.x = exp2(r2.x);
        r2.x = min(1, r2.x);
        r2.y = cmp(r2.x < 1);
        if (r2.y != 0) {
          r2.y = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
          r2.x = max(r2.y, r2.x);
        } else {
          r2.x = 1;
        }
        r0.xyz = r2.xxx * r0.xyz;
        r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r2.x);
        r1.xyz = r2.xyz * r1.xyz;
      } else {
        r0.w = cmp((int)r0.w == 1);
        if (r0.w != 0) {
          r0.w = g_shad)RX"
R"RX(ow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v3.xy).x;
          r0.w = -v3.z + r0.w;
          r0.w = g_esm_param.x * r0.w;
          r0.w = exp2(r0.w);
          r0.w = min(1, r0.w);
          r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v4.xy).x;
          r2.x = -v4.z + r2.x;
          r2.x = g_esm_param.x * r2.x;
          r2.x = exp2(r2.x);
          r2.x = min(1, r2.x);
          r0.w = min(r2.x, r0.w);
          r2.x = cmp(r0.w < 1);
          if (r2.x != 0) {
            r2.x = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
            r2.y = g_shadow_textures_1_.Sample(g_shadow_sampler_s, v4.xy).x;
            r2.x = min(r2.x, r2.y);
            r0.w = max(r2.x, r0.w);
          } else {
            r0.w = 1;
          }
          r0.xyz = r0.xyz * r0.www;
          r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r0.w);
          r1.xyz = r2.xyz * r1.xyz;
        }
      }
    }
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  } else {
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  }
  r0.xyz = (r0.xyz + receiverPlanar) * r2.www + r2.xyz;
  r0.w = cmp(0 < (uint)g_npr_flags.x);
  if (1 == 0) r2.x = 0; else if (1+7 < 32) {   r2.x = (uint)g_npr_flags.y << (32-(1 + 7)); r2.x = (uint)r2.x >> (32-1);  } else r2.x = (uint)g_npr_flags.y >> 7;
  r2.x = cmp((int)r2.x != 0);
  r0.w = r0.w ? r2.x : 0;
  r2.xyz = g_npr_param[0].zzz * r0.xyz;
  r0.xyz = r0.www ? r2.xyz : r0.xyz;
  r0.w = (int)g_shader_flags.y & 3;
  r2.xy = cmp((int2)r0.ww == int2(2,3));
  r0.w = (int)r2.y | (int)r2.x;
  r2.xyz = ReceiverColorDecode(g_fog_height_color.xyz) + -r0.xyz;
  r2.xyz = v3.www * r2.xyz + r0.xyz;
  r3.xyz = ReceiverColorDecode(g_fog_depth_color.xyz) + -r0.xyz;
  r0.xyz = v3.www * r3.xyz + r0.xyz;
  r1.xyz = r0.www ? r2.xyz : r0.xyz;
  o0.xyzw = float4(ReceiverColorEncode(r1.xyz),r1.w);
  o1.xyzw = float4(0,0,0,0);
  return;
})RX"},
{0xca252b254c95c15dULL,11452,false,R"RX(// Sun Nov 29 18:04:26 2026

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
SamplerState g_samplers_1__s : register(s1);
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_samplers_4__s : register(s4);
SamplerState g_shadow_sampler_s : register(s6);
SamplerState g_shadow_depth_sampler_s : register(s7);
SamplerState g_reflect_sampler_s : register(s15);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_1_ : register(t1);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
Texture2D<float4> g_textures_4_ : register(t4);
Texture2D<float4> g_shadow_textures_0_ : register(t6);
Texture2D<float4> g_shadow_textures_1_ : register(t7);
Texture2D<float4> g_reflect_texture : register(t15);
Texture2D<float4> g_shadow_depth_textures_1_ : register(t20);


//  declarations
#define cmp -



#ifndef RECEIVER_F0
#define RECEIVER_F0 0.04
#define RECEIVER_STRENGTH 1.0
#define RECEIVER_ROUGHNESS 1.0
#endif

#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

float ReceiverFresnel(float facing) {
    return saturate(g_fresnel_coefficients.y + g_fresnel_coefficients.x * pow(1.0 - saturate(abs(facing)), 5.0));
}
#ifndef RECEIVER_PROBE_RADIUS
#define RECEIVER_PROBE_RADIUS 0.0
#define RECEIVER_PROBE_X 0.0
#define RECEIVER_PROBE_Y 0.0
#define RECEIVER_PROBE_Z 0.0
#endif
float ReceiverEnvironmentFresnel(float facing) {
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float angle = roughness * (0.0175-1.5708);
    float phase = frac(abs(angle*0.1592+0.25));
    return saturate(ReceiverFresnel(facing)*(1.0-cos(6.2832*phase)));
}
float3 ReceiverProbeDirection(float3 position, float3 direction) {
    if (RECEIVER_PROBE_RADIUS <= 0.0) return direction;
    float3 ray = normalize(direction);
    float3 offset = position-float3(RECEIVER_PROBE_X,RECEIVER_PROBE_Y,RECEIVER_PROBE_Z);
    float projection = dot(offset,ray);
    float discriminant = projection*projection + RECEIVER_PROBE_RADIUS*RECEIVER_PROBE_RADIUS - dot(offset,offset);
    if (discriminant < 0.0) return direction;
    float distance = -projection+sqrt(discriminant);
    if (distance <= 0.0) return direction;
    float3 corrected = offset+distance*ray;
    return dot(corrected,corrected)>1e-12 ? normalize(corrected) : direction;
}
float3 ReceiverDirectSpecular(float3 normal, float3 view) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * g_material_state_specular.xyz * ReceiverFresnel(vh) * lobe;
}
float3 ReceiverMappedSpecular(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(nor)RX"
R"RX(mal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * saturate(specularReflectance * ReceiverFresnel(vh)) * lobe;
}
float3 ReceiverDiffuseLighting(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal), v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float3 halfVector = v+l;
    float halfLength2 = dot(halfVector,halfVector);
    float vh = halfLength2>1e-12 ? dot(v,halfVector*rsqrt(halfLength2)) : 0.0;
    float3 directEnergy = 1.0-saturate(specularReflectance*ReceiverFresnel(vh));
    float ambientEnergy = 1.0-ReceiverEnvironmentFresnel(dot(n,v));
    float4 q = float4(n,1.0);
    float3 irradiance;
    irradiance.r = dot(float4(dot(g_irradiance_r_transforms[0],q),dot(g_irradiance_r_transforms[1],q),dot(g_irradiance_r_transforms[2],q),dot(g_irradiance_r_transforms[3],q)),q);
    irradiance.g = dot(float4(dot(g_irradiance_g_transforms[0],q),dot(g_irradiance_g_transforms[1],q),dot(g_irradiance_g_transforms[2],q),dot(g_irradiance_g_transforms[3],q)),q);
    irradiance.b = dot(float4(dot(g_irradiance_b_transforms[0],q),dot(g_irradiance_b_transforms[1],q),dot(g_irradiance_b_transforms[2],q),dot(g_irradiance_b_transforms[3],q)),q);
    // Native SH coefficients already encode the diffuse convolution.
    float3 ambient = ReceiverColorDecode(max(irradiance*g_light_env_stage_diffuse.xyz,0.0))*ambientEnergy;
    // MM+ stage diffuse is authored as the Lambert-lit color coefficient.
    // Convert it to incident radiance before applying the normalized BRDF.
    float3 incidentRadiance = ReceiverColorDecode(g_light_stage_diff.xyz) * 3.141592653589793;
    float3 direct = incidentRadiance * max(dot(n,l),0.0)*directEnergy/3.141592653589793;
    return ambient+direct;
}
float4 ReceiverSample(float2 uv) {
    uint width,height,levels;
    g_reflect_texture.GetDimensions(0,width,height,levels);
    float roughness = saturate(1.0 - g_material_state_shininess.x);
    float lod = min(float(levels - 1), 6.0 * roughness * RECEIVER_ROUGHNESS);
    float4 result=g_reflect_texture.SampleLevel(g_reflect_sampler_s,uv,lod);
    // One-level native fallback has not passed through the decoded mip chain.
#if RECEIVER_LINEAR_WORKING
    if(levels==1)result.rgb=ReceiverColorDecode(result.rgb);
#endif
    return result;
}

void main(
  float4 v0 : SV_POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : TEXCOORD0,
  float4 v3 : TEXCOORD2,
  float4 v4 : TEXCOORD3,
  float4 v5 : COLOR0,
  float4 v6 : COLOR1,
  float4 v7 : COLOR2,
  float3 receiverView : TEXCOORD8,
  float3 receiverBaseColor : TEXCOORD9,
  out float4 o0 : SV_Target0)
{
  float3 receiverNormal = normalize(v1);
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8;
  uint4 bitmask, uiDest;
  float4 fDest;

  if (2 == 0) r0.x = 0; else if (2+2 < 32) {   r0.x = (uint)g_shader_flags.w << (32-(2 + 2)); r0.x = (uint)r0.x >> (32-2);  } else r0.x = (uint)g_shader_flags.w >> 2;
  if (1 == 0) r0.y = 0; else if (1+8 < 32) {   r0.y = (uint)g_shader_flags.w << (32-(1 + 8)); r0.y = (uint)r0.y >> (32-1);  } else r0.y = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r0.z = 0; else if (1+13 < 32) {   r0.z = (uint)g_shader_flags.w << (32-(1 + 13)); r0.z = (uint)r0.z >> (32-1);  } else r0.z = (uint)g_shader_flags.w >> 13;
  r0.yzw = cmp((int3)r0.xyz == int3(1,1,1));
  if (r0.y != 0) {
    r1.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
    if (1 == 0) r0.y = 0; else if (1+9 < 32) {     r0.y = (uint)g_shader_flags.w << (32-(1 + 9)); r0.y = (uint)r0.y >> (32-1);    } else r0.y = (uint)g_shader_flags.w >> 9;
    r0.y = cmp((int)r0.y == 1);
    if (r0.y != 0) {
      r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
    }
  } else {
    r0.y = cmp((int)r0.x == 2);
    if (r0.y != 0) {
      r2.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
      r3.xyzw = ReceiverColorSample(g_textures_1_.Sample(g_samplers_1__s, v2.zw).xyzw);
      if (3 == 0) r4.x = 0; else if (3+5 < 32) {       r4.x = (uint)g_shader_flags.x << (32-(3 + 5)); r4.x = (uint)r4.x >> (32-3);      } else r4.x = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.y = 0; else if (3+5 < 32) {       r4.y = (uint)g_shader_flags.x << (32-(3 + 5)); r4.y = (uint)r4.y >> (32-3);      } else r4.y = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.z = 0; else if (3+5 < 32) {       r4.z = (uint)g_shader_flags.x << (32-(3 + 5)); r4.z = (uint)r4.z >> (32-3);      } else r4.z = (uint)g_shader_flags.x >> 5;
      if (1 == 0) r4.w = 0; else if (1+9 < 32) {       r4.w = (uint)g_shader_flags.w << (32-(1 + 9)); r4.w = (uint)r4.w >> (32-1);      } else r4.w = (uint)g_shader_flags.w >> 9;
      r0.y = 0.00400000019 + r3.w;
      r0.y = 1 / r0.y;
      r5.xyz = r3.xyz * r0.yyy;
      r5.xyz = r5.xyz * r2.xyz;
      r6.xyz = r3.xyz + -r2.xyz;
      r6.xyz = r3.www * r6.xyz + r2.xyz;
      r7.xyzw = r3.xyzw * r2.xyzw;
      r8.xyzw = cmp((int4)r4.xyzw == int4(3,1,2,1));
      r3.xyz = r3.xyz + r2.xyz;
      r3.w = r7.w;
      r3.xyzw = r8.zzzz ? r3.xyzw : r2.xyzw;
      r3.xyzw = r8.yyyy ? r7.xyzw : r3.xyzw;
      r6.w = r2.w;
      r2.xyzw = r4.zzzz ? r3.xyzw : r6.xyzw;
      r5.w = r6.w;
      r1.xyzw = r8.xxxx ? r5.xyzw : r2.xyzw;
      if (r8.w != 0) {
        r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
      }
    } else {
      r1.xyzw = r0.xxxx ? float4(1,0,0,1) : ReceiverColorSample(g_material_state_diffuse.xyzw);
    }
  }
  if (r0.z != 0) {
    r0.xy = g_textures_2_.Sample(g_samplers_2__s, v2.xy).xy;
    r0.xy = r0.xy * float2(2,2) + float2(-1,-1);
  } else {
    r0.xy = v1.xz;
  }
  r0.xy = g_bump_depth.yy * r0.xy;
  r0.xy = float2(1,-1) * r0.xy;
  r0.xy = v0.xy * g_framebuffer_size.zw + r0.xy;
  r0.xy = g_npr_param[7].xx * r0.xy;
  float4 receiverSample = ReceiverSample(r0.xy);
  r0.xyz = receiverSample.xyz;
  r2.xyzw = g_textures_3_.Sample(g_samplers_3__s, v2.xy).xyzw;
  float receiverWeight = saturate(g_material_state_specular.w * RECEIVER_STRENGTH * saturate(receiverSample.a) * ReceiverEnvironmentFresnel(dot(receiverNormal,normalize(receiverView))));
  float3 receiverPlanar = r0.xyz * receiverWeight;
  r0.xyz = 0.0;
  float3 receiverSpecular = saturate(g_material_state_specular.xyz * r2.xyz);
  r0.xyz = ReceiverMappedSpecular(receiverNormal, receiverView, receiverSpecular) + r0.xyz;
  if (r0.w != 0) {
    r0.w = cmp(0 < v7.w);
    if (r0.w != 0) {
      if (2 == 0) r0.w = 0; else if (2+1 < 32) {       r0.w = (uint)g_shader_flags.z << (32-(2 + 1)); r0.w = (uint)r0.w >> (32-2);      } else r0.w = (uint)g_shader_flags.z >> 1;
      if (r0.w == 0) {
        r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v3.xy).x;
        r2.x = -v3.z + r2.x;
        r2.x = g_esm_param.x * r2.x;
        r2.x = exp2(r2.x);
        r2.x = min(1, r2.x);
        r2.y = cmp(r2.x < 1);
        if (r2.y != 0) {
          r2.y = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
          r2.x = max(r2.y, r2.x);
        } else {
          r2.x = 1;
        }
        r0.xyz = r2.xxx * r0.xyz;
        r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r2.x);
        r1.xyz = r2.xyz * r1.xyz;
      } else {
        r0.w = cmp((int)r0.w == 1);
        if (r0.w != 0) {
          r0.w = g_shadow_depth_textures_1_.Sample(g_)RX"
R"RX(shadow_depth_sampler_s, v3.xy).x;
          r0.w = -v3.z + r0.w;
          r0.w = g_esm_param.x * r0.w;
          r0.w = exp2(r0.w);
          r0.w = min(1, r0.w);
          r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v4.xy).x;
          r2.x = -v4.z + r2.x;
          r2.x = g_esm_param.x * r2.x;
          r2.x = exp2(r2.x);
          r2.x = min(1, r2.x);
          r0.w = min(r2.x, r0.w);
          r2.x = cmp(r0.w < 1);
          if (r2.x != 0) {
            r2.x = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
            r2.y = g_shadow_textures_1_.Sample(g_shadow_sampler_s, v4.xy).x;
            r2.x = min(r2.x, r2.y);
            r0.w = max(r2.x, r0.w);
          } else {
            r0.w = 1;
          }
          r0.xyz = r0.xyz * r0.www;
          r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r0.w);
          r1.xyz = r2.xyz * r1.xyz;
        }
      }
    }
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  } else {
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  }
  r0.xyz = (r0.xyz + receiverPlanar) * r2.www + r2.xyz;
  r0.w = cmp(0 < (uint)g_npr_flags.x);
  if (1 == 0) r2.x = 0; else if (1+7 < 32) {   r2.x = (uint)g_npr_flags.y << (32-(1 + 7)); r2.x = (uint)r2.x >> (32-1);  } else r2.x = (uint)g_npr_flags.y >> 7;
  r2.x = cmp((int)r2.x != 0);
  r0.w = r0.w ? r2.x : 0;
  r2.xyz = g_npr_param[0].zzz * r0.xyz;
  r0.xyz = r0.www ? r2.xyz : r0.xyz;
  r0.w = (int)g_shader_flags.y & 3;
  r2.xy = cmp((int2)r0.ww == int2(2,3));
  r0.w = (int)r2.y | (int)r2.x;
  r2.xyz = ReceiverColorDecode(g_fog_height_color.xyz) + -r0.xyz;
  r2.xyz = v3.www * r2.xyz + r0.xyz;
  r3.xyz = ReceiverColorDecode(g_fog_depth_color.xyz) + -r0.xyz;
  r0.xyz = v3.www * r3.xyz + r0.xyz;
  r1.xyz = r0.www ? r2.xyz : r0.xyz;
  o0.xyzw = float4(ReceiverColorEncode(r1.xyz),r1.w);
  return;
})RX"},
{0x6d02a1f59af0f78bULL,11552,false,R"RX(// Sun Nov 29 18:04:26 2026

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
SamplerState g_samplers_1__s : register(s1);
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_samplers_4__s : register(s4);
SamplerState g_shadow_sampler_s : register(s6);
SamplerState g_shadow_depth_sampler_s : register(s7);
SamplerState g_reflect_sampler_s : register(s15);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_1_ : register(t1);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
Texture2D<float4> g_textures_4_ : register(t4);
Texture2D<float4> g_shadow_textures_0_ : register(t6);
Texture2D<float4> g_shadow_textures_1_ : register(t7);
Texture2D<float4> g_reflect_texture : register(t15);
Texture2D<float4> g_shadow_depth_textures_1_ : register(t20);


//  declarations
#define cmp -



#ifndef RECEIVER_F0
#define RECEIVER_F0 0.04
#define RECEIVER_STRENGTH 1.0
#define RECEIVER_ROUGHNESS 1.0
#endif

#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

float ReceiverFresnel(float facing) {
    return saturate(g_fresnel_coefficients.y + g_fresnel_coefficients.x * pow(1.0 - saturate(abs(facing)), 5.0));
}
#ifndef RECEIVER_PROBE_RADIUS
#define RECEIVER_PROBE_RADIUS 0.0
#define RECEIVER_PROBE_X 0.0
#define RECEIVER_PROBE_Y 0.0
#define RECEIVER_PROBE_Z 0.0
#endif
float ReceiverEnvironmentFresnel(float facing) {
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float angle = roughness * (0.0175-1.5708);
    float phase = frac(abs(angle*0.1592+0.25));
    return saturate(ReceiverFresnel(facing)*(1.0-cos(6.2832*phase)));
}
float3 ReceiverProbeDirection(float3 position, float3 direction) {
    if (RECEIVER_PROBE_RADIUS <= 0.0) return direction;
    float3 ray = normalize(direction);
    float3 offset = position-float3(RECEIVER_PROBE_X,RECEIVER_PROBE_Y,RECEIVER_PROBE_Z);
    float projection = dot(offset,ray);
    float discriminant = projection*projection + RECEIVER_PROBE_RADIUS*RECEIVER_PROBE_RADIUS - dot(offset,offset);
    if (discriminant < 0.0) return direction;
    float distance = -projection+sqrt(discriminant);
    if (distance <= 0.0) return direction;
    float3 corrected = offset+distance*ray;
    return dot(corrected,corrected)>1e-12 ? normalize(corrected) : direction;
}
float3 ReceiverDirectSpecular(float3 normal, float3 view) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * g_material_state_specular.xyz * ReceiverFresnel(vh) * lobe;
}
float3 ReceiverMappedSpecular(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(nor)RX"
R"RX(mal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * saturate(specularReflectance * ReceiverFresnel(vh)) * lobe;
}
float3 ReceiverDiffuseLighting(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal), v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float3 halfVector = v+l;
    float halfLength2 = dot(halfVector,halfVector);
    float vh = halfLength2>1e-12 ? dot(v,halfVector*rsqrt(halfLength2)) : 0.0;
    float3 directEnergy = 1.0-saturate(specularReflectance*ReceiverFresnel(vh));
    float ambientEnergy = 1.0-ReceiverEnvironmentFresnel(dot(n,v));
    float4 q = float4(n,1.0);
    float3 irradiance;
    irradiance.r = dot(float4(dot(g_irradiance_r_transforms[0],q),dot(g_irradiance_r_transforms[1],q),dot(g_irradiance_r_transforms[2],q),dot(g_irradiance_r_transforms[3],q)),q);
    irradiance.g = dot(float4(dot(g_irradiance_g_transforms[0],q),dot(g_irradiance_g_transforms[1],q),dot(g_irradiance_g_transforms[2],q),dot(g_irradiance_g_transforms[3],q)),q);
    irradiance.b = dot(float4(dot(g_irradiance_b_transforms[0],q),dot(g_irradiance_b_transforms[1],q),dot(g_irradiance_b_transforms[2],q),dot(g_irradiance_b_transforms[3],q)),q);
    // Native SH coefficients already encode the diffuse convolution.
    float3 ambient = ReceiverColorDecode(max(irradiance*g_light_env_stage_diffuse.xyz,0.0))*ambientEnergy;
    // MM+ stage diffuse is authored as the Lambert-lit color coefficient.
    // Convert it to incident radiance before applying the normalized BRDF.
    float3 incidentRadiance = ReceiverColorDecode(g_light_stage_diff.xyz) * 3.141592653589793;
    float3 direct = incidentRadiance * max(dot(n,l),0.0)*directEnergy/3.141592653589793;
    return ambient+direct;
}
float4 ReceiverSample(float2 uv) {
    uint width,height,levels;
    g_reflect_texture.GetDimensions(0,width,height,levels);
    float roughness = saturate(1.0 - g_material_state_shininess.x);
    float lod = min(float(levels - 1), 6.0 * roughness * RECEIVER_ROUGHNESS);
    float4 result=g_reflect_texture.SampleLevel(g_reflect_sampler_s,uv,lod);
    // One-level native fallback has not passed through the decoded mip chain.
#if RECEIVER_LINEAR_WORKING
    if(levels==1)result.rgb=ReceiverColorDecode(result.rgb);
#endif
    return result;
}

void main(
  float4 v0 : SV_POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : TEXCOORD0,
  float4 v3 : TEXCOORD2,
  float4 v4 : TEXCOORD3,
  float4 v5 : COLOR0,
  float4 v6 : COLOR1,
  float4 v7 : COLOR2,
  float3 receiverView : TEXCOORD8,
  float3 receiverBaseColor : TEXCOORD9,
  out float4 o0 : SV_Target0)
{
  float3 receiverNormal = normalize(v1);
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8;
  uint4 bitmask, uiDest;
  float4 fDest;

  if (2 == 0) r0.x = 0; else if (2+2 < 32) {   r0.x = (uint)g_shader_flags.w << (32-(2 + 2)); r0.x = (uint)r0.x >> (32-2);  } else r0.x = (uint)g_shader_flags.w >> 2;
  if (1 == 0) r0.y = 0; else if (1+8 < 32) {   r0.y = (uint)g_shader_flags.w << (32-(1 + 8)); r0.y = (uint)r0.y >> (32-1);  } else r0.y = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r0.z = 0; else if (1+13 < 32) {   r0.z = (uint)g_shader_flags.w << (32-(1 + 13)); r0.z = (uint)r0.z >> (32-1);  } else r0.z = (uint)g_shader_flags.w >> 13;
  r0.yzw = cmp((int3)r0.xyz == int3(1,1,1));
  if (r0.y != 0) {
    r1.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
    if (1 == 0) r0.y = 0; else if (1+9 < 32) {     r0.y = (uint)g_shader_flags.w << (32-(1 + 9)); r0.y = (uint)r0.y >> (32-1);    } else r0.y = (uint)g_shader_flags.w >> 9;
    r0.y = cmp((int)r0.y == 1);
    if (r0.y != 0) {
      r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
    }
  } else {
    r0.y = cmp((int)r0.x == 2);
    if (r0.y != 0) {
      r2.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
      r3.xyzw = ReceiverColorSample(g_textures_1_.Sample(g_samplers_1__s, v2.zw).xyzw);
      if (3 == 0) r4.x = 0; else if (3+5 < 32) {       r4.x = (uint)g_shader_flags.x << (32-(3 + 5)); r4.x = (uint)r4.x >> (32-3);      } else r4.x = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.y = 0; else if (3+5 < 32) {       r4.y = (uint)g_shader_flags.x << (32-(3 + 5)); r4.y = (uint)r4.y >> (32-3);      } else r4.y = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.z = 0; else if (3+5 < 32) {       r4.z = (uint)g_shader_flags.x << (32-(3 + 5)); r4.z = (uint)r4.z >> (32-3);      } else r4.z = (uint)g_shader_flags.x >> 5;
      if (1 == 0) r4.w = 0; else if (1+9 < 32) {       r4.w = (uint)g_shader_flags.w << (32-(1 + 9)); r4.w = (uint)r4.w >> (32-1);      } else r4.w = (uint)g_shader_flags.w >> 9;
      r0.y = 0.00400000019 + r3.w;
      r0.y = 1 / r0.y;
      r5.xyz = r3.xyz * r0.yyy;
      r5.xyz = r5.xyz * r2.xyz;
      r6.xyz = r3.xyz + -r2.xyz;
      r6.xyz = r3.www * r6.xyz + r2.xyz;
      r7.xyzw = r3.xyzw * r2.xyzw;
      r8.xyzw = cmp((int4)r4.xyzw == int4(3,1,2,1));
      r3.xyz = r3.xyz + r2.xyz;
      r3.w = r7.w;
      r3.xyzw = r8.zzzz ? r3.xyzw : r2.xyzw;
      r3.xyzw = r8.yyyy ? r7.xyzw : r3.xyzw;
      r6.w = r2.w;
      r2.xyzw = r4.zzzz ? r3.xyzw : r6.xyzw;
      r5.w = r6.w;
      r1.xyzw = r8.xxxx ? r5.xyzw : r2.xyzw;
      if (r8.w != 0) {
        r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
      }
    } else {
      r1.xyzw = r0.xxxx ? float4(1,0,0,1) : ReceiverColorSample(g_material_state_diffuse.xyzw);
    }
  }
  if (r0.z != 0) {
    r0.xy = g_textures_2_.Sample(g_samplers_2__s, v2.xy).xy;
    r0.xy = r0.xy * float2(2,2) + float2(-1,-1);
  } else {
    r0.xy = v1.xz;
  }
  r0.xy = g_bump_depth.yy * r0.xy;
  r0.xy = float2(1,-1) * r0.xy;
  r0.xy = v0.xy * g_framebuffer_size.zw + r0.xy;
  r0.xy = g_npr_param[7].xx * r0.xy;
  float4 receiverSample = ReceiverSample(r0.xy);
  r0.xyz = receiverSample.xyz;
  r2.xyzw = g_textures_3_.Sample(g_samplers_3__s, v2.xy).xyzw;
  float receiverWeight = saturate(g_material_state_specular.w * RECEIVER_STRENGTH * saturate(receiverSample.a) * ReceiverEnvironmentFresnel(dot(receiverNormal,normalize(receiverView))));
  float3 receiverPlanar = r0.xyz * receiverWeight;
  r0.xyz = 0.0;
  float3 receiverSpecular = saturate(g_material_state_specular.xyz * r2.xyz);
  r0.xyz = ReceiverMappedSpecular(receiverNormal, receiverView, receiverSpecular) + r0.xyz;
  if (r0.w != 0) {
    r0.w = cmp(0 < v7.w);
    if (r0.w != 0) {
      if (2 == 0) r0.w = 0; else if (2+1 < 32) {       r0.w = (uint)g_shader_flags.z << (32-(2 + 1)); r0.w = (uint)r0.w >> (32-2);      } else r0.w = (uint)g_shader_flags.z >> 1;
      if (r0.w == 0) {
        r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v3.xy).x;
        r2.x = -v3.z + r2.x;
        r2.x = g_esm_param.x * r2.x;
        r2.x = exp2(r2.x);
        r2.x = min(1, r2.x);
        r2.y = cmp(r2.x < 1);
        if (r2.y != 0) {
          r2.y = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
          r2.x = max(r2.y, r2.x);
        } else {
          r2.x = 1;
        }
        r0.xyz = r2.xxx * r0.xyz;
        r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r2.x);
        r1.xyz = r2.xyz * r1.xyz;
      } else {
        r0.w = cmp((int)r0.w == 1);
        if (r0.w != 0) {
          r0.w = g_shadow_depth_textures_1_.Sample(g_)RX"
R"RX(shadow_depth_sampler_s, v3.xy).x;
          r0.w = -v3.z + r0.w;
          r0.w = g_esm_param.x * r0.w;
          r0.w = exp2(r0.w);
          r0.w = min(1, r0.w);
          r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v4.xy).x;
          r2.x = -v4.z + r2.x;
          r2.x = g_esm_param.x * r2.x;
          r2.x = exp2(r2.x);
          r2.x = min(1, r2.x);
          r0.w = min(r2.x, r0.w);
          r2.x = cmp(r0.w < 1);
          if (r2.x != 0) {
            r2.x = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
            r2.y = g_shadow_textures_1_.Sample(g_shadow_sampler_s, v4.xy).x;
            r2.x = min(r2.x, r2.y);
            r0.w = max(r2.x, r0.w);
          } else {
            r0.w = 1;
          }
          r0.xyz = r0.xyz * r0.www;
          r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r0.w);
          r1.xyz = r2.xyz * r1.xyz;
        }
      }
    }
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  } else {
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  }
  r0.w = cmp(g_max_alpha.z >= r1.w);
  r3.x = cmp(r1.w != 1.000000);
  r0.w = r0.w ? r3.x : 0;
  if (r0.w != 0) discard;
  r0.xyz = (r0.xyz + receiverPlanar) * r2.www + r2.xyz;
  r0.w = cmp(0 < (uint)g_npr_flags.x);
  if (1 == 0) r2.x = 0; else if (1+7 < 32) {   r2.x = (uint)g_npr_flags.y << (32-(1 + 7)); r2.x = (uint)r2.x >> (32-1);  } else r2.x = (uint)g_npr_flags.y >> 7;
  r2.x = cmp((int)r2.x != 0);
  r0.w = r0.w ? r2.x : 0;
  r2.xyz = g_npr_param[0].zzz * r0.xyz;
  r0.xyz = r0.www ? r2.xyz : r0.xyz;
  r0.w = (int)g_shader_flags.y & 3;
  r2.xy = cmp((int2)r0.ww == int2(2,3));
  r0.w = (int)r2.y | (int)r2.x;
  r2.xyz = ReceiverColorDecode(g_fog_height_color.xyz) + -r0.xyz;
  r2.xyz = v3.www * r2.xyz + r0.xyz;
  r3.xyz = ReceiverColorDecode(g_fog_depth_color.xyz) + -r0.xyz;
  r0.xyz = v3.www * r3.xyz + r0.xyz;
  r1.xyz = r0.www ? r2.xyz : r0.xyz;
  o0.xyzw = float4(ReceiverColorEncode(r1.xyz),r1.w);
  return;
})RX"},
{0x6d02a1f59af0f78bULL,11552,false,R"RX(// Sun Nov 29 18:04:26 2026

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
SamplerState g_samplers_1__s : register(s1);
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_samplers_4__s : register(s4);
SamplerState g_shadow_sampler_s : register(s6);
SamplerState g_shadow_depth_sampler_s : register(s7);
SamplerState g_reflect_sampler_s : register(s15);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_1_ : register(t1);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
Texture2D<float4> g_textures_4_ : register(t4);
Texture2D<float4> g_shadow_textures_0_ : register(t6);
Texture2D<float4> g_shadow_textures_1_ : register(t7);
Texture2D<float4> g_reflect_texture : register(t15);
Texture2D<float4> g_shadow_depth_textures_1_ : register(t20);


//  declarations
#define cmp -



#ifndef RECEIVER_F0
#define RECEIVER_F0 0.04
#define RECEIVER_STRENGTH 1.0
#define RECEIVER_ROUGHNESS 1.0
#endif

#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

float ReceiverFresnel(float facing) {
    return saturate(g_fresnel_coefficients.y + g_fresnel_coefficients.x * pow(1.0 - saturate(abs(facing)), 5.0));
}
#ifndef RECEIVER_PROBE_RADIUS
#define RECEIVER_PROBE_RADIUS 0.0
#define RECEIVER_PROBE_X 0.0
#define RECEIVER_PROBE_Y 0.0
#define RECEIVER_PROBE_Z 0.0
#endif
float ReceiverEnvironmentFresnel(float facing) {
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float angle = roughness * (0.0175-1.5708);
    float phase = frac(abs(angle*0.1592+0.25));
    return saturate(ReceiverFresnel(facing)*(1.0-cos(6.2832*phase)));
}
float3 ReceiverProbeDirection(float3 position, float3 direction) {
    if (RECEIVER_PROBE_RADIUS <= 0.0) return direction;
    float3 ray = normalize(direction);
    float3 offset = position-float3(RECEIVER_PROBE_X,RECEIVER_PROBE_Y,RECEIVER_PROBE_Z);
    float projection = dot(offset,ray);
    float discriminant = projection*projection + RECEIVER_PROBE_RADIUS*RECEIVER_PROBE_RADIUS - dot(offset,offset);
    if (discriminant < 0.0) return direction;
    float distance = -projection+sqrt(discriminant);
    if (distance <= 0.0) return direction;
    float3 corrected = offset+distance*ray;
    return dot(corrected,corrected)>1e-12 ? normalize(corrected) : direction;
}
float3 ReceiverDirectSpecular(float3 normal, float3 view) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * g_material_state_specular.xyz * ReceiverFresnel(vh) * lobe;
}
float3 ReceiverMappedSpecular(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(nor)RX"
R"RX(mal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * saturate(specularReflectance * ReceiverFresnel(vh)) * lobe;
}
float3 ReceiverDiffuseLighting(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal), v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float3 halfVector = v+l;
    float halfLength2 = dot(halfVector,halfVector);
    float vh = halfLength2>1e-12 ? dot(v,halfVector*rsqrt(halfLength2)) : 0.0;
    float3 directEnergy = 1.0-saturate(specularReflectance*ReceiverFresnel(vh));
    float ambientEnergy = 1.0-ReceiverEnvironmentFresnel(dot(n,v));
    float4 q = float4(n,1.0);
    float3 irradiance;
    irradiance.r = dot(float4(dot(g_irradiance_r_transforms[0],q),dot(g_irradiance_r_transforms[1],q),dot(g_irradiance_r_transforms[2],q),dot(g_irradiance_r_transforms[3],q)),q);
    irradiance.g = dot(float4(dot(g_irradiance_g_transforms[0],q),dot(g_irradiance_g_transforms[1],q),dot(g_irradiance_g_transforms[2],q),dot(g_irradiance_g_transforms[3],q)),q);
    irradiance.b = dot(float4(dot(g_irradiance_b_transforms[0],q),dot(g_irradiance_b_transforms[1],q),dot(g_irradiance_b_transforms[2],q),dot(g_irradiance_b_transforms[3],q)),q);
    // Native SH coefficients already encode the diffuse convolution.
    float3 ambient = ReceiverColorDecode(max(irradiance*g_light_env_stage_diffuse.xyz,0.0))*ambientEnergy;
    // MM+ stage diffuse is authored as the Lambert-lit color coefficient.
    // Convert it to incident radiance before applying the normalized BRDF.
    float3 incidentRadiance = ReceiverColorDecode(g_light_stage_diff.xyz) * 3.141592653589793;
    float3 direct = incidentRadiance * max(dot(n,l),0.0)*directEnergy/3.141592653589793;
    return ambient+direct;
}
float4 ReceiverSample(float2 uv) {
    uint width,height,levels;
    g_reflect_texture.GetDimensions(0,width,height,levels);
    float roughness = saturate(1.0 - g_material_state_shininess.x);
    float lod = min(float(levels - 1), 6.0 * roughness * RECEIVER_ROUGHNESS);
    float4 result=g_reflect_texture.SampleLevel(g_reflect_sampler_s,uv,lod);
    // One-level native fallback has not passed through the decoded mip chain.
#if RECEIVER_LINEAR_WORKING
    if(levels==1)result.rgb=ReceiverColorDecode(result.rgb);
#endif
    return result;
}

void main(
  float4 v0 : SV_POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : TEXCOORD0,
  float4 v3 : TEXCOORD2,
  float4 v4 : TEXCOORD3,
  float4 v5 : COLOR0,
  float4 v6 : COLOR1,
  float4 v7 : COLOR2,
  float3 receiverView : TEXCOORD8,
  float3 receiverBaseColor : TEXCOORD9,
  out float4 o0 : SV_Target0)
{
  float3 receiverNormal = normalize(v1);
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8;
  uint4 bitmask, uiDest;
  float4 fDest;

  if (2 == 0) r0.x = 0; else if (2+2 < 32) {   r0.x = (uint)g_shader_flags.w << (32-(2 + 2)); r0.x = (uint)r0.x >> (32-2);  } else r0.x = (uint)g_shader_flags.w >> 2;
  if (1 == 0) r0.y = 0; else if (1+8 < 32) {   r0.y = (uint)g_shader_flags.w << (32-(1 + 8)); r0.y = (uint)r0.y >> (32-1);  } else r0.y = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r0.z = 0; else if (1+13 < 32) {   r0.z = (uint)g_shader_flags.w << (32-(1 + 13)); r0.z = (uint)r0.z >> (32-1);  } else r0.z = (uint)g_shader_flags.w >> 13;
  r0.yzw = cmp((int3)r0.xyz == int3(1,1,1));
  if (r0.y != 0) {
    r1.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
    if (1 == 0) r0.y = 0; else if (1+9 < 32) {     r0.y = (uint)g_shader_flags.w << (32-(1 + 9)); r0.y = (uint)r0.y >> (32-1);    } else r0.y = (uint)g_shader_flags.w >> 9;
    r0.y = cmp((int)r0.y == 1);
    if (r0.y != 0) {
      r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
    }
  } else {
    r0.y = cmp((int)r0.x == 2);
    if (r0.y != 0) {
      r2.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
      r3.xyzw = ReceiverColorSample(g_textures_1_.Sample(g_samplers_1__s, v2.zw).xyzw);
      if (3 == 0) r4.x = 0; else if (3+5 < 32) {       r4.x = (uint)g_shader_flags.x << (32-(3 + 5)); r4.x = (uint)r4.x >> (32-3);      } else r4.x = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.y = 0; else if (3+5 < 32) {       r4.y = (uint)g_shader_flags.x << (32-(3 + 5)); r4.y = (uint)r4.y >> (32-3);      } else r4.y = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.z = 0; else if (3+5 < 32) {       r4.z = (uint)g_shader_flags.x << (32-(3 + 5)); r4.z = (uint)r4.z >> (32-3);      } else r4.z = (uint)g_shader_flags.x >> 5;
      if (1 == 0) r4.w = 0; else if (1+9 < 32) {       r4.w = (uint)g_shader_flags.w << (32-(1 + 9)); r4.w = (uint)r4.w >> (32-1);      } else r4.w = (uint)g_shader_flags.w >> 9;
      r0.y = 0.00400000019 + r3.w;
      r0.y = 1 / r0.y;
      r5.xyz = r3.xyz * r0.yyy;
      r5.xyz = r5.xyz * r2.xyz;
      r6.xyz = r3.xyz + -r2.xyz;
      r6.xyz = r3.www * r6.xyz + r2.xyz;
      r7.xyzw = r3.xyzw * r2.xyzw;
      r8.xyzw = cmp((int4)r4.xyzw == int4(3,1,2,1));
      r3.xyz = r3.xyz + r2.xyz;
      r3.w = r7.w;
      r3.xyzw = r8.zzzz ? r3.xyzw : r2.xyzw;
      r3.xyzw = r8.yyyy ? r7.xyzw : r3.xyzw;
      r6.w = r2.w;
      r2.xyzw = r4.zzzz ? r3.xyzw : r6.xyzw;
      r5.w = r6.w;
      r1.xyzw = r8.xxxx ? r5.xyzw : r2.xyzw;
      if (r8.w != 0) {
        r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
      }
    } else {
      r1.xyzw = r0.xxxx ? float4(1,0,0,1) : ReceiverColorSample(g_material_state_diffuse.xyzw);
    }
  }
  if (r0.z != 0) {
    r0.xy = g_textures_2_.Sample(g_samplers_2__s, v2.xy).xy;
    r0.xy = r0.xy * float2(2,2) + float2(-1,-1);
  } else {
    r0.xy = v1.xz;
  }
  r0.xy = g_bump_depth.yy * r0.xy;
  r0.xy = float2(1,-1) * r0.xy;
  r0.xy = v0.xy * g_framebuffer_size.zw + r0.xy;
  r0.xy = g_npr_param[7].xx * r0.xy;
  float4 receiverSample = ReceiverSample(r0.xy);
  r0.xyz = receiverSample.xyz;
  r2.xyzw = g_textures_3_.Sample(g_samplers_3__s, v2.xy).xyzw;
  float receiverWeight = saturate(g_material_state_specular.w * RECEIVER_STRENGTH * saturate(receiverSample.a) * ReceiverEnvironmentFresnel(dot(receiverNormal,normalize(receiverView))));
  float3 receiverPlanar = r0.xyz * receiverWeight;
  r0.xyz = 0.0;
  float3 receiverSpecular = saturate(g_material_state_specular.xyz * r2.xyz);
  r0.xyz = ReceiverMappedSpecular(receiverNormal, receiverView, receiverSpecular) + r0.xyz;
  if (r0.w != 0) {
    r0.w = cmp(0 < v7.w);
    if (r0.w != 0) {
      if (2 == 0) r0.w = 0; else if (2+1 < 32) {       r0.w = (uint)g_shader_flags.z << (32-(2 + 1)); r0.w = (uint)r0.w >> (32-2);      } else r0.w = (uint)g_shader_flags.z >> 1;
      if (r0.w == 0) {
        r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v3.xy).x;
        r2.x = -v3.z + r2.x;
        r2.x = g_esm_param.x * r2.x;
        r2.x = exp2(r2.x);
        r2.x = min(1, r2.x);
        r2.y = cmp(r2.x < 1);
        if (r2.y != 0) {
          r2.y = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
          r2.x = max(r2.y, r2.x);
        } else {
          r2.x = 1;
        }
        r0.xyz = r2.xxx * r0.xyz;
        r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r2.x);
        r1.xyz = r2.xyz * r1.xyz;
      } else {
        r0.w = cmp((int)r0.w == 1);
        if (r0.w != 0) {
          r0.w = g_shadow_depth_textures_1_.Sample(g_)RX"
R"RX(shadow_depth_sampler_s, v3.xy).x;
          r0.w = -v3.z + r0.w;
          r0.w = g_esm_param.x * r0.w;
          r0.w = exp2(r0.w);
          r0.w = min(1, r0.w);
          r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v4.xy).x;
          r2.x = -v4.z + r2.x;
          r2.x = g_esm_param.x * r2.x;
          r2.x = exp2(r2.x);
          r2.x = min(1, r2.x);
          r0.w = min(r2.x, r0.w);
          r2.x = cmp(r0.w < 1);
          if (r2.x != 0) {
            r2.x = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
            r2.y = g_shadow_textures_1_.Sample(g_shadow_sampler_s, v4.xy).x;
            r2.x = min(r2.x, r2.y);
            r0.w = max(r2.x, r0.w);
          } else {
            r0.w = 1;
          }
          r0.xyz = r0.xyz * r0.www;
          r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r0.w);
          r1.xyz = r2.xyz * r1.xyz;
        }
      }
    }
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  } else {
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  }
  r0.w = cmp(g_max_alpha.z >= r1.w);
  r3.x = cmp(r1.w != 1.000000);
  r0.w = r0.w ? r3.x : 0;
  if (r0.w != 0) discard;
  r0.xyz = (r0.xyz + receiverPlanar) * r2.www + r2.xyz;
  r0.w = cmp(0 < (uint)g_npr_flags.x);
  if (1 == 0) r2.x = 0; else if (1+7 < 32) {   r2.x = (uint)g_npr_flags.y << (32-(1 + 7)); r2.x = (uint)r2.x >> (32-1);  } else r2.x = (uint)g_npr_flags.y >> 7;
  r2.x = cmp((int)r2.x != 0);
  r0.w = r0.w ? r2.x : 0;
  r2.xyz = g_npr_param[0].zzz * r0.xyz;
  r0.xyz = r0.www ? r2.xyz : r0.xyz;
  r0.w = (int)g_shader_flags.y & 3;
  r2.xy = cmp((int2)r0.ww == int2(2,3));
  r0.w = (int)r2.y | (int)r2.x;
  r2.xyz = ReceiverColorDecode(g_fog_height_color.xyz) + -r0.xyz;
  r2.xyz = v3.www * r2.xyz + r0.xyz;
  r3.xyz = ReceiverColorDecode(g_fog_depth_color.xyz) + -r0.xyz;
  r0.xyz = v3.www * r3.xyz + r0.xyz;
  r1.xyz = r0.www ? r2.xyz : r0.xyz;
  o0.xyzw = float4(ReceiverColorEncode(r1.xyz),r1.w);
  return;
})RX"},
{0xca252b254c95c15dULL,11452,false,R"RX(// Sun Nov 29 18:04:26 2026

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
SamplerState g_samplers_1__s : register(s1);
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_samplers_4__s : register(s4);
SamplerState g_shadow_sampler_s : register(s6);
SamplerState g_shadow_depth_sampler_s : register(s7);
SamplerState g_reflect_sampler_s : register(s15);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_1_ : register(t1);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
Texture2D<float4> g_textures_4_ : register(t4);
Texture2D<float4> g_shadow_textures_0_ : register(t6);
Texture2D<float4> g_shadow_textures_1_ : register(t7);
Texture2D<float4> g_reflect_texture : register(t15);
Texture2D<float4> g_shadow_depth_textures_1_ : register(t20);


//  declarations
#define cmp -



#ifndef RECEIVER_F0
#define RECEIVER_F0 0.04
#define RECEIVER_STRENGTH 1.0
#define RECEIVER_ROUGHNESS 1.0
#endif

#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

float ReceiverFresnel(float facing) {
    return saturate(g_fresnel_coefficients.y + g_fresnel_coefficients.x * pow(1.0 - saturate(abs(facing)), 5.0));
}
#ifndef RECEIVER_PROBE_RADIUS
#define RECEIVER_PROBE_RADIUS 0.0
#define RECEIVER_PROBE_X 0.0
#define RECEIVER_PROBE_Y 0.0
#define RECEIVER_PROBE_Z 0.0
#endif
float ReceiverEnvironmentFresnel(float facing) {
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float angle = roughness * (0.0175-1.5708);
    float phase = frac(abs(angle*0.1592+0.25));
    return saturate(ReceiverFresnel(facing)*(1.0-cos(6.2832*phase)));
}
float3 ReceiverProbeDirection(float3 position, float3 direction) {
    if (RECEIVER_PROBE_RADIUS <= 0.0) return direction;
    float3 ray = normalize(direction);
    float3 offset = position-float3(RECEIVER_PROBE_X,RECEIVER_PROBE_Y,RECEIVER_PROBE_Z);
    float projection = dot(offset,ray);
    float discriminant = projection*projection + RECEIVER_PROBE_RADIUS*RECEIVER_PROBE_RADIUS - dot(offset,offset);
    if (discriminant < 0.0) return direction;
    float distance = -projection+sqrt(discriminant);
    if (distance <= 0.0) return direction;
    float3 corrected = offset+distance*ray;
    return dot(corrected,corrected)>1e-12 ? normalize(corrected) : direction;
}
float3 ReceiverDirectSpecular(float3 normal, float3 view) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * g_material_state_specular.xyz * ReceiverFresnel(vh) * lobe;
}
float3 ReceiverMappedSpecular(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(nor)RX"
R"RX(mal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return ReceiverColorDecode(g_light_stage_spec.xyz) * saturate(specularReflectance * ReceiverFresnel(vh)) * lobe;
}
float3 ReceiverDiffuseLighting(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal), v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float3 halfVector = v+l;
    float halfLength2 = dot(halfVector,halfVector);
    float vh = halfLength2>1e-12 ? dot(v,halfVector*rsqrt(halfLength2)) : 0.0;
    float3 directEnergy = 1.0-saturate(specularReflectance*ReceiverFresnel(vh));
    float ambientEnergy = 1.0-ReceiverEnvironmentFresnel(dot(n,v));
    float4 q = float4(n,1.0);
    float3 irradiance;
    irradiance.r = dot(float4(dot(g_irradiance_r_transforms[0],q),dot(g_irradiance_r_transforms[1],q),dot(g_irradiance_r_transforms[2],q),dot(g_irradiance_r_transforms[3],q)),q);
    irradiance.g = dot(float4(dot(g_irradiance_g_transforms[0],q),dot(g_irradiance_g_transforms[1],q),dot(g_irradiance_g_transforms[2],q),dot(g_irradiance_g_transforms[3],q)),q);
    irradiance.b = dot(float4(dot(g_irradiance_b_transforms[0],q),dot(g_irradiance_b_transforms[1],q),dot(g_irradiance_b_transforms[2],q),dot(g_irradiance_b_transforms[3],q)),q);
    // Native SH coefficients already encode the diffuse convolution.
    float3 ambient = ReceiverColorDecode(max(irradiance*g_light_env_stage_diffuse.xyz,0.0))*ambientEnergy;
    // MM+ stage diffuse is authored as the Lambert-lit color coefficient.
    // Convert it to incident radiance before applying the normalized BRDF.
    float3 incidentRadiance = ReceiverColorDecode(g_light_stage_diff.xyz) * 3.141592653589793;
    float3 direct = incidentRadiance * max(dot(n,l),0.0)*directEnergy/3.141592653589793;
    return ambient+direct;
}
float4 ReceiverSample(float2 uv) {
    uint width,height,levels;
    g_reflect_texture.GetDimensions(0,width,height,levels);
    float roughness = saturate(1.0 - g_material_state_shininess.x);
    float lod = min(float(levels - 1), 6.0 * roughness * RECEIVER_ROUGHNESS);
    float4 result=g_reflect_texture.SampleLevel(g_reflect_sampler_s,uv,lod);
    // One-level native fallback has not passed through the decoded mip chain.
#if RECEIVER_LINEAR_WORKING
    if(levels==1)result.rgb=ReceiverColorDecode(result.rgb);
#endif
    return result;
}

void main(
  float4 v0 : SV_POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : TEXCOORD0,
  float4 v3 : TEXCOORD2,
  float4 v4 : TEXCOORD3,
  float4 v5 : COLOR0,
  float4 v6 : COLOR1,
  float4 v7 : COLOR2,
  float3 receiverView : TEXCOORD8,
  float3 receiverBaseColor : TEXCOORD9,
  out float4 o0 : SV_Target0)
{
  float3 receiverNormal = normalize(v1);
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8;
  uint4 bitmask, uiDest;
  float4 fDest;

  if (2 == 0) r0.x = 0; else if (2+2 < 32) {   r0.x = (uint)g_shader_flags.w << (32-(2 + 2)); r0.x = (uint)r0.x >> (32-2);  } else r0.x = (uint)g_shader_flags.w >> 2;
  if (1 == 0) r0.y = 0; else if (1+8 < 32) {   r0.y = (uint)g_shader_flags.w << (32-(1 + 8)); r0.y = (uint)r0.y >> (32-1);  } else r0.y = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r0.z = 0; else if (1+13 < 32) {   r0.z = (uint)g_shader_flags.w << (32-(1 + 13)); r0.z = (uint)r0.z >> (32-1);  } else r0.z = (uint)g_shader_flags.w >> 13;
  r0.yzw = cmp((int3)r0.xyz == int3(1,1,1));
  if (r0.y != 0) {
    r1.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
    if (1 == 0) r0.y = 0; else if (1+9 < 32) {     r0.y = (uint)g_shader_flags.w << (32-(1 + 9)); r0.y = (uint)r0.y >> (32-1);    } else r0.y = (uint)g_shader_flags.w >> 9;
    r0.y = cmp((int)r0.y == 1);
    if (r0.y != 0) {
      r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
    }
  } else {
    r0.y = cmp((int)r0.x == 2);
    if (r0.y != 0) {
      r2.xyzw = ReceiverColorSample(g_textures_0_.Sample(g_samplers_0__s, v2.xy).xyzw);
      r3.xyzw = ReceiverColorSample(g_textures_1_.Sample(g_samplers_1__s, v2.zw).xyzw);
      if (3 == 0) r4.x = 0; else if (3+5 < 32) {       r4.x = (uint)g_shader_flags.x << (32-(3 + 5)); r4.x = (uint)r4.x >> (32-3);      } else r4.x = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.y = 0; else if (3+5 < 32) {       r4.y = (uint)g_shader_flags.x << (32-(3 + 5)); r4.y = (uint)r4.y >> (32-3);      } else r4.y = (uint)g_shader_flags.x >> 5;
      if (3 == 0) r4.z = 0; else if (3+5 < 32) {       r4.z = (uint)g_shader_flags.x << (32-(3 + 5)); r4.z = (uint)r4.z >> (32-3);      } else r4.z = (uint)g_shader_flags.x >> 5;
      if (1 == 0) r4.w = 0; else if (1+9 < 32) {       r4.w = (uint)g_shader_flags.w << (32-(1 + 9)); r4.w = (uint)r4.w >> (32-1);      } else r4.w = (uint)g_shader_flags.w >> 9;
      r0.y = 0.00400000019 + r3.w;
      r0.y = 1 / r0.y;
      r5.xyz = r3.xyz * r0.yyy;
      r5.xyz = r5.xyz * r2.xyz;
      r6.xyz = r3.xyz + -r2.xyz;
      r6.xyz = r3.www * r6.xyz + r2.xyz;
      r7.xyzw = r3.xyzw * r2.xyzw;
      r8.xyzw = cmp((int4)r4.xyzw == int4(3,1,2,1));
      r3.xyz = r3.xyz + r2.xyz;
      r3.w = r7.w;
      r3.xyzw = r8.zzzz ? r3.xyzw : r2.xyzw;
      r3.xyzw = r8.yyyy ? r7.xyzw : r3.xyzw;
      r6.w = r2.w;
      r2.xyzw = r4.zzzz ? r3.xyzw : r6.xyzw;
      r5.w = r6.w;
      r1.xyzw = r8.xxxx ? r5.xyzw : r2.xyzw;
      if (r8.w != 0) {
        r1.w = g_textures_4_.Sample(g_samplers_4__s, v2.zw).w;
      }
    } else {
      r1.xyzw = r0.xxxx ? float4(1,0,0,1) : ReceiverColorSample(g_material_state_diffuse.xyzw);
    }
  }
  if (r0.z != 0) {
    r0.xy = g_textures_2_.Sample(g_samplers_2__s, v2.xy).xy;
    r0.xy = r0.xy * float2(2,2) + float2(-1,-1);
  } else {
    r0.xy = v1.xz;
  }
  r0.xy = g_bump_depth.yy * r0.xy;
  r0.xy = float2(1,-1) * r0.xy;
  r0.xy = v0.xy * g_framebuffer_size.zw + r0.xy;
  r0.xy = g_npr_param[7].xx * r0.xy;
  float4 receiverSample = ReceiverSample(r0.xy);
  r0.xyz = receiverSample.xyz;
  r2.xyzw = g_textures_3_.Sample(g_samplers_3__s, v2.xy).xyzw;
  float receiverWeight = saturate(g_material_state_specular.w * RECEIVER_STRENGTH * saturate(receiverSample.a) * ReceiverEnvironmentFresnel(dot(receiverNormal,normalize(receiverView))));
  float3 receiverPlanar = r0.xyz * receiverWeight;
  r0.xyz = 0.0;
  float3 receiverSpecular = saturate(g_material_state_specular.xyz * r2.xyz);
  r0.xyz = ReceiverMappedSpecular(receiverNormal, receiverView, receiverSpecular) + r0.xyz;
  if (r0.w != 0) {
    r0.w = cmp(0 < v7.w);
    if (r0.w != 0) {
      if (2 == 0) r0.w = 0; else if (2+1 < 32) {       r0.w = (uint)g_shader_flags.z << (32-(2 + 1)); r0.w = (uint)r0.w >> (32-2);      } else r0.w = (uint)g_shader_flags.z >> 1;
      if (r0.w == 0) {
        r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v3.xy).x;
        r2.x = -v3.z + r2.x;
        r2.x = g_esm_param.x * r2.x;
        r2.x = exp2(r2.x);
        r2.x = min(1, r2.x);
        r2.y = cmp(r2.x < 1);
        if (r2.y != 0) {
          r2.y = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
          r2.x = max(r2.y, r2.x);
        } else {
          r2.x = 1;
        }
        r0.xyz = r2.xxx * r0.xyz;
        r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r2.x);
        r1.xyz = r2.xyz * r1.xyz;
      } else {
        r0.w = cmp((int)r0.w == 1);
        if (r0.w != 0) {
          r0.w = g_shadow_depth_textures_1_.Sample(g_)RX"
R"RX(shadow_depth_sampler_s, v3.xy).x;
          r0.w = -v3.z + r0.w;
          r0.w = g_esm_param.x * r0.w;
          r0.w = exp2(r0.w);
          r0.w = min(1, r0.w);
          r2.x = g_shadow_depth_textures_1_.Sample(g_shadow_depth_sampler_s, v4.xy).x;
          r2.x = -v4.z + r2.x;
          r2.x = g_esm_param.x * r2.x;
          r2.x = exp2(r2.x);
          r2.x = min(1, r2.x);
          r0.w = min(r2.x, r0.w);
          r2.x = cmp(r0.w < 1);
          if (r2.x != 0) {
            r2.x = g_shadow_textures_0_.Sample(g_shadow_sampler_s, v3.xy).x;
            r2.y = g_shadow_textures_1_.Sample(g_shadow_sampler_s, v4.xy).x;
            r2.x = min(r2.x, r2.y);
            r0.w = max(r2.x, r0.w);
          } else {
            r0.w = 1;
          }
          r0.xyz = r0.xyz * r0.www;
          r2.xyz = lerp(ReceiverColorDecode(g_shadow_ambient.xyz),ReceiverColorDecode(g_shadow_ambient.xyz+g_shadow_ambient1.xyz),r0.w);
          r1.xyz = r2.xyz * r1.xyz;
        }
      }
    }
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  } else {
    r2.xyz = receiverBaseColor * ReceiverDiffuseLighting(receiverNormal,receiverView,receiverSpecular) * r1.xyz;
  }
  r0.xyz = (r0.xyz + receiverPlanar) * r2.www + r2.xyz;
  r0.w = cmp(0 < (uint)g_npr_flags.x);
  if (1 == 0) r2.x = 0; else if (1+7 < 32) {   r2.x = (uint)g_npr_flags.y << (32-(1 + 7)); r2.x = (uint)r2.x >> (32-1);  } else r2.x = (uint)g_npr_flags.y >> 7;
  r2.x = cmp((int)r2.x != 0);
  r0.w = r0.w ? r2.x : 0;
  r2.xyz = g_npr_param[0].zzz * r0.xyz;
  r0.xyz = r0.www ? r2.xyz : r0.xyz;
  r0.w = (int)g_shader_flags.y & 3;
  r2.xy = cmp((int2)r0.ww == int2(2,3));
  r0.w = (int)r2.y | (int)r2.x;
  r2.xyz = ReceiverColorDecode(g_fog_height_color.xyz) + -r0.xyz;
  r2.xyz = v3.www * r2.xyz + r0.xyz;
  r3.xyz = ReceiverColorDecode(g_fog_depth_color.xyz) + -r0.xyz;
  r0.xyz = v3.www * r3.xyz + r0.xyz;
  r1.xyz = r0.www ? r2.xyz : r0.xyz;
  o0.xyzw = float4(ReceiverColorEncode(r1.xyz),r1.w);
  return;
})RX"},
{0x81a3e994b9377d83ULL,11424,true,R"RX(// Sun Nov 29 18:04:26 2026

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

SamplerState g_effect_sampler_s : register(s14);
Texture2D<float4> g_effect_texture : register(t14);


//  declarations
#define cmp -



#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

void main(
  float4 v0 : POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : COLOR0,
  float4 v3 : TEXCOORD0,
  float4 v4 : TEXCOORD1,
  float4 v5 : TEXCOORD4,
  out float4 o0 : SV_POSITION0,
  out float3 o1 : NORMAL0,
  out float4 o2 : TEXCOORD0,
  out float4 o3 : TEXCOORD2,
  out float4 o4 : TEXCOORD3,
  out float4 o5 : COLOR0,
  out float4 o6 : COLOR1,
  out float4 o7 : COLOR2,
  out float3 receiverView : TEXCOORD8,
  out float3 receiverBaseColor : TEXCOORD9)
{
  float4 r0,r1,r2,r3,r4,r5,r6,r7;
  uint4 bitmask, uiDest;
  float4 fDest;

  o0.x = dot(g_transforms[0].xyzw, v0.xyzw);
  o0.y = dot(g_transforms[1].xyzw, v0.xyzw);
  o0.z = dot(g_transforms[2].xyzw, v0.xyzw);
  o0.w = dot(g_transforms[3].xyzw, v0.xyzw);
  r0.x = dot(g_worlds[0].xyz, v1.xyz);
  r0.y = dot(g_worlds[1].xyz, v1.xyz);
  r0.z = dot(g_worlds[2].xyz, v1.xyz);
  r1.xy = v3.xy;
  r1.zw = float2(1,1);
  o2.x = dot(g_texcoord_transforms[0].xyw, r1.xyz);
  o2.y = dot(g_texcoord_transforms[1].xyw, r1.xyz);
  r1.xy = v4.xy;
  r1.z = 1;
  o2.z = dot(g_texcoord_transforms[2].xyw, r1.xyz);
  o2.w = dot(g_texcoord_transforms[3].xyw, r1.xyz);
  r1.x = dot(g_worlds[0].xyzw, v0.xyzw);
  r1.y = dot(g_worlds[1].xyzw, v0.xyzw);
  r1.z = dot(g_worlds[2].xyzw, v0.xyzw);
  r2.xyz = g_view_position.xyz + -r1.xyz;
  receiverView = r2.xyz;
  r2.w = dot(r2.xyz, r2.xyz);
  r2.w = rsqrt(r2.w);
  r3.xyz = r2.xyz * r2.www;
  r3.x = dot(r0.xyz, r3.xyz);
  r3.x = saturate(1 + -r3.x);
  r3.y = r3.x * r3.x;
  r3.y = r3.y * r3.y;
  r3.x = r3.x * r3.y;
  r3.y = g_fresnel_coefficients.x * r3.x;
  r4.xyz = r3.xxx * g_fresnel_coefficients.xxx + g_fresnel_coefficients.yyy;
  r4.w = r3.y * 10 + 1;
  r3.xyzw = g_material_state_specular.xyzw * r4.xyzw;
  if (1 == 0) r4.x = 0; else if (1+13 < 32) {   r4.x = (uint)g_shader_flags.w << (32-(1 + 13)); r4.x = (uint)r4.x >> (32-1);  } else r4.x = (uint)g_shader_flags.w >> 13;
  r5.x = dot(g_self_shadow_receivers[0].xyzw, r1.xyzw);
  r5.y = dot(g_self_shadow_receivers[1].xyzw, r1.xyzw);
  r4.z = dot(g_self_shadow_receivers[2].xyzw, r1.xyzw);
  r6.x = dot(g_self_shadow_receivers[3].xyzw, r1.xyzw);
  r6.y = dot(g_self_shadow_receivers[4].xyzw, r1.xyzw);
  r4.w = dot(g_self_shadow_receivers[5].xyzw, r1.xyzw);
  r5.xy = g_shadow_param.yy * r5.xy;
  r6.xy = g_shadow_param.yy * r6.xy;
  if (1 == 0) r1.w = 0; else if (1+10 < 32) {   r1.w = (uint)g_npr_flags.y << (32-(1 + 10)); r1.w = (uint)r1.w >> (32-1);  } else r1.w = (uint)g_npr_flags.y >> 10;
  r7.xy = r4.zw * float2(0.5,0.5) + float2(0.5,0.5);
  r5.zw = r1.ww ? r7.xy : r4.zw;
  o3.xyz = r4.xxx ? r5.xyz : float3(0,0,0);
  r6.z = r5.w;
  o4.xyz = r4.xxx ? r6.xyz : float3(0,0,0);
  r0.w = 1;
  r4.x = dot(g_irradiance_r_transforms[0].xyzw, r0.xyzw);
  r4.y = dot(g_irradiance_r_transforms[1].xyzw, r0.xyzw);
  r4.z = dot(g_irradiance_r_transforms[2].xyzw, r0.xyzw);
  r4.w = dot(g_irradiance_r_transforms[3].xyzw, r0.xyzw);
  r4.x = dot(r4.xyzw, r0.xyzw);
  r5.x = dot(g_irradiance_g_transforms[0].xyzw, r0.xyzw);
  r5.y = dot(g_irradiance_g_transforms[1].xyzw, r0.xyzw);
  r5.z = dot(g_irradiance_g_transforms[2].xyzw, r0.xyzw);
  r5.w = dot(g_irradiance_g_transforms[3].xyzw, r0.xyzw))RX"
R"RX(;
  r4.y = dot(r5.xyzw, r0.xyzw);
  r5.x = dot(g_irradiance_b_transforms[0].xyzw, r0.xyzw);
  r5.y = dot(g_irradiance_b_transforms[1].xyzw, r0.xyzw);
  r5.z = dot(g_irradiance_b_transforms[2].xyzw, r0.xyzw);
  r5.w = dot(g_irradiance_b_transforms[3].xyzw, r0.xyzw);
  r4.z = dot(r5.xyzw, r0.xyzw);
  r2.xyz = r2.xyz * r2.www + g_light_stage_dir.xyz;
  r0.w = dot(r2.xyz, r2.xyz);
  r0.w = rsqrt(r0.w);
  r2.xyz = r2.xyz * r0.www;
  r0.w = saturate(dot(r0.xyz, g_light_stage_dir.xyz));
  r1.w = saturate(dot(r0.xyz, r2.xyz));
  r2.x = g_material_state_shininess.x * 112 + 16;
  r1.w = log2(r1.w);
  r1.w = r2.x * r1.w;
  r1.w = exp2(r1.w);
  r2.xyz = g_light_stage_diff.xyz * r0.www;
  r2.xyz = r4.xyz * g_light_env_stage_diffuse.xyz + r2.xyz;
  r4.xyz = g_light_stage_spec.xyz * r1.www;
  r4.w = 1;
  o6.xyzw = r4.xyzw * r3.xyzw;
  r2.w = 1;
  r2.xyzw = g_material_state_diffuse.xyzw * r2.xyzw;
  r2.xyzw = g_blend_color.xyzw * r2.xyzw;
  o5.xyzw = v2.xyzw * r2.xyzw;
  if (1 == 0) r0.w = 0; else if (1+13 < 32) {   r0.w = (uint)g_skip_flags.x << (32-(1 + 13)); r0.w = (uint)r0.w >> (32-1);  } else r0.w = (uint)g_skip_flags.x >> 13;
  r2.xyz = -g_shadow_position[0].xyz + r1.xyz;
  r1.w = dot(r2.xyz, g_shadow_direction[0].xyz);
  r2.x = dot(r2.xyz, r2.xyz);
  r1.w = -r1.w * r1.w + r2.x;
  r2.xyz = -g_shadow_position[1].xyz + r1.xyz;
  r2.w = dot(r2.xyz, g_shadow_direction[1].xyz);
  r2.x = dot(r2.xyz, r2.xyz);
  r2.x = -r2.w * r2.w + r2.x;
  r1.w = cmp(g_shadow_param.x < r1.w);
  r2.x = cmp(g_shadow_param.x < r2.x);
  r1.w = r1.w ? r2.x : 0;
  r1.w = r1.w ? 0 : 1;
  o7.w = r0.w ? 1 : r1.w;
  r2.x = dot(g_worldview[2].xyzw, v0.xyzw);
  r2.y = 1;
  r0.w = dot(g_foward_z_projection_row2.zw, r2.xy);
  r1.w = (int)g_shader_flags.y & 3;
  r2.x = cmp((int)r1.w == 1);
  if (r2.x != 0) {
    r2.x = -g_fog_state_params.y + r0.w;
    r2.x = saturate(g_fog_state_params.w * r2.x);
    o3.w = g_fog_state_params.x * r2.x;
  } else {
    r2.x = cmp((int)r1.w == 2);
    if (r2.x != 0) {
      r0.w = -g_fog_state_params.y + r0.w;
      r0.w = saturate(g_fog_state_params.w * r0.w);
      r0.w = g_fog_state_params.x * r0.w;
      r2.x = -g_fog_height_params.y + -r1.y;
      r2.x = saturate(g_fog_height_params.w * r2.x);
      r2.x = g_fog_height_params.x * r2.x;
      o3.w = max(r2.x, r0.w);
    } else {
      r0.w = cmp((int)r1.w == 3);
      if (r0.w != 0) {
        r1.xz = r1.xz * float2(0.0625,-0.0625) + float2(0.5,0.5);
        r0.w = g_effect_texture.SampleLevel(g_effect_sampler_s, r1.xz, 0).x;
        r1.x = -g_fog_height_params.y + -r1.y;
        r1.x = saturate(-r1.x * g_fog_height_params.w + 1);
        r0.w = r0.w * 3 + 1;
        r1.y = cmp(0 < r0.w);
        r1.x = log2(r1.x);
        r0.w = r1.x * r0.w;
        r0.w = exp2(r0.w);
        r0.w = 1 + -r0.w;
        r0.w = g_fog_height_params.x * r0.w;
        o3.w = r1.y ? r0.w : 0;
      } else {
        o3.w = 0;
      }
    }
  }
  o4.w = 0;
  o1.xyz = r0.xyz;
  receiverBaseColor = ReceiverColorDecode(v2.xyz) * ReceiverColorDecode(g_material_state_diffuse.xyz) * ReceiverColorDecode(g_blend_color.xyz);
  return;
})RX"},
{0x81a3e994b9377d83ULL,11424,true,R"RX(// Sun Nov 29 18:04:26 2026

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

SamplerState g_effect_sampler_s : register(s14);
Texture2D<float4> g_effect_texture : register(t14);


//  declarations
#define cmp -



#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

void main(
  float4 v0 : POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : COLOR0,
  float4 v3 : TEXCOORD0,
  float4 v4 : TEXCOORD1,
  float4 v5 : TEXCOORD4,
  out float4 o0 : SV_POSITION0,
  out float3 o1 : NORMAL0,
  out float4 o2 : TEXCOORD0,
  out float4 o3 : TEXCOORD2,
  out float4 o4 : TEXCOORD3,
  out float4 o5 : COLOR0,
  out float4 o6 : COLOR1,
  out float4 o7 : COLOR2,
  out float3 receiverView : TEXCOORD8,
  out float3 receiverBaseColor : TEXCOORD9)
{
  float4 r0,r1,r2,r3,r4,r5,r6,r7;
  uint4 bitmask, uiDest;
  float4 fDest;

  o0.x = dot(g_transforms[0].xyzw, v0.xyzw);
  o0.y = dot(g_transforms[1].xyzw, v0.xyzw);
  o0.z = dot(g_transforms[2].xyzw, v0.xyzw);
  o0.w = dot(g_transforms[3].xyzw, v0.xyzw);
  r0.x = dot(g_worlds[0].xyz, v1.xyz);
  r0.y = dot(g_worlds[1].xyz, v1.xyz);
  r0.z = dot(g_worlds[2].xyz, v1.xyz);
  r1.xy = v3.xy;
  r1.zw = float2(1,1);
  o2.x = dot(g_texcoord_transforms[0].xyw, r1.xyz);
  o2.y = dot(g_texcoord_transforms[1].xyw, r1.xyz);
  r1.xy = v4.xy;
  r1.z = 1;
  o2.z = dot(g_texcoord_transforms[2].xyw, r1.xyz);
  o2.w = dot(g_texcoord_transforms[3].xyw, r1.xyz);
  r1.x = dot(g_worlds[0].xyzw, v0.xyzw);
  r1.y = dot(g_worlds[1].xyzw, v0.xyzw);
  r1.z = dot(g_worlds[2].xyzw, v0.xyzw);
  r2.xyz = g_view_position.xyz + -r1.xyz;
  receiverView = r2.xyz;
  r2.w = dot(r2.xyz, r2.xyz);
  r2.w = rsqrt(r2.w);
  r3.xyz = r2.xyz * r2.www;
  r3.x = dot(r0.xyz, r3.xyz);
  r3.x = saturate(1 + -r3.x);
  r3.y = r3.x * r3.x;
  r3.y = r3.y * r3.y;
  r3.x = r3.x * r3.y;
  r3.y = g_fresnel_coefficients.x * r3.x;
  r4.xyz = r3.xxx * g_fresnel_coefficients.xxx + g_fresnel_coefficients.yyy;
  r4.w = r3.y * 10 + 1;
  r3.xyzw = g_material_state_specular.xyzw * r4.xyzw;
  if (1 == 0) r4.x = 0; else if (1+13 < 32) {   r4.x = (uint)g_shader_flags.w << (32-(1 + 13)); r4.x = (uint)r4.x >> (32-1);  } else r4.x = (uint)g_shader_flags.w >> 13;
  r5.x = dot(g_self_shadow_receivers[0].xyzw, r1.xyzw);
  r5.y = dot(g_self_shadow_receivers[1].xyzw, r1.xyzw);
  r4.z = dot(g_self_shadow_receivers[2].xyzw, r1.xyzw);
  r6.x = dot(g_self_shadow_receivers[3].xyzw, r1.xyzw);
  r6.y = dot(g_self_shadow_receivers[4].xyzw, r1.xyzw);
  r4.w = dot(g_self_shadow_receivers[5].xyzw, r1.xyzw);
  r5.xy = g_shadow_param.yy * r5.xy;
  r6.xy = g_shadow_param.yy * r6.xy;
  if (1 == 0) r1.w = 0; else if (1+10 < 32) {   r1.w = (uint)g_npr_flags.y << (32-(1 + 10)); r1.w = (uint)r1.w >> (32-1);  } else r1.w = (uint)g_npr_flags.y >> 10;
  r7.xy = r4.zw * float2(0.5,0.5) + float2(0.5,0.5);
  r5.zw = r1.ww ? r7.xy : r4.zw;
  o3.xyz = r4.xxx ? r5.xyz : float3(0,0,0);
  r6.z = r5.w;
  o4.xyz = r4.xxx ? r6.xyz : float3(0,0,0);
  r0.w = 1;
  r4.x = dot(g_irradiance_r_transforms[0].xyzw, r0.xyzw);
  r4.y = dot(g_irradiance_r_transforms[1].xyzw, r0.xyzw);
  r4.z = dot(g_irradiance_r_transforms[2].xyzw, r0.xyzw);
  r4.w = dot(g_irradiance_r_transforms[3].xyzw, r0.xyzw);
  r4.x = dot(r4.xyzw, r0.xyzw);
  r5.x = dot(g_irradiance_g_transforms[0].xyzw, r0.xyzw);
  r5.y = dot(g_irradiance_g_transforms[1].xyzw, r0.xyzw);
  r5.z = dot(g_irradiance_g_transforms[2].xyzw, r0.xyzw);
  r5.w = dot(g_irradiance_g_transforms[3].xyzw, r0.xyzw))RX"
R"RX(;
  r4.y = dot(r5.xyzw, r0.xyzw);
  r5.x = dot(g_irradiance_b_transforms[0].xyzw, r0.xyzw);
  r5.y = dot(g_irradiance_b_transforms[1].xyzw, r0.xyzw);
  r5.z = dot(g_irradiance_b_transforms[2].xyzw, r0.xyzw);
  r5.w = dot(g_irradiance_b_transforms[3].xyzw, r0.xyzw);
  r4.z = dot(r5.xyzw, r0.xyzw);
  r2.xyz = r2.xyz * r2.www + g_light_stage_dir.xyz;
  r0.w = dot(r2.xyz, r2.xyz);
  r0.w = rsqrt(r0.w);
  r2.xyz = r2.xyz * r0.www;
  r0.w = saturate(dot(r0.xyz, g_light_stage_dir.xyz));
  r1.w = saturate(dot(r0.xyz, r2.xyz));
  r2.x = g_material_state_shininess.x * 112 + 16;
  r1.w = log2(r1.w);
  r1.w = r2.x * r1.w;
  r1.w = exp2(r1.w);
  r2.xyz = g_light_stage_diff.xyz * r0.www;
  r2.xyz = r4.xyz * g_light_env_stage_diffuse.xyz + r2.xyz;
  r4.xyz = g_light_stage_spec.xyz * r1.www;
  r4.w = 1;
  o6.xyzw = r4.xyzw * r3.xyzw;
  r2.w = 1;
  r2.xyzw = g_material_state_diffuse.xyzw * r2.xyzw;
  r2.xyzw = g_blend_color.xyzw * r2.xyzw;
  o5.xyzw = v2.xyzw * r2.xyzw;
  if (1 == 0) r0.w = 0; else if (1+13 < 32) {   r0.w = (uint)g_skip_flags.x << (32-(1 + 13)); r0.w = (uint)r0.w >> (32-1);  } else r0.w = (uint)g_skip_flags.x >> 13;
  r2.xyz = -g_shadow_position[0].xyz + r1.xyz;
  r1.w = dot(r2.xyz, g_shadow_direction[0].xyz);
  r2.x = dot(r2.xyz, r2.xyz);
  r1.w = -r1.w * r1.w + r2.x;
  r2.xyz = -g_shadow_position[1].xyz + r1.xyz;
  r2.w = dot(r2.xyz, g_shadow_direction[1].xyz);
  r2.x = dot(r2.xyz, r2.xyz);
  r2.x = -r2.w * r2.w + r2.x;
  r1.w = cmp(g_shadow_param.x < r1.w);
  r2.x = cmp(g_shadow_param.x < r2.x);
  r1.w = r1.w ? r2.x : 0;
  r1.w = r1.w ? 0 : 1;
  o7.w = r0.w ? 1 : r1.w;
  r2.x = dot(g_worldview[2].xyzw, v0.xyzw);
  r2.y = 1;
  r0.w = dot(g_foward_z_projection_row2.zw, r2.xy);
  r1.w = (int)g_shader_flags.y & 3;
  r2.x = cmp((int)r1.w == 1);
  if (r2.x != 0) {
    r2.x = -g_fog_state_params.y + r0.w;
    r2.x = saturate(g_fog_state_params.w * r2.x);
    o3.w = g_fog_state_params.x * r2.x;
  } else {
    r2.x = cmp((int)r1.w == 2);
    if (r2.x != 0) {
      r0.w = -g_fog_state_params.y + r0.w;
      r0.w = saturate(g_fog_state_params.w * r0.w);
      r0.w = g_fog_state_params.x * r0.w;
      r2.x = -g_fog_height_params.y + -r1.y;
      r2.x = saturate(g_fog_height_params.w * r2.x);
      r2.x = g_fog_height_params.x * r2.x;
      o3.w = max(r2.x, r0.w);
    } else {
      r0.w = cmp((int)r1.w == 3);
      if (r0.w != 0) {
        r1.xz = r1.xz * float2(0.0625,-0.0625) + float2(0.5,0.5);
        r0.w = g_effect_texture.SampleLevel(g_effect_sampler_s, r1.xz, 0).x;
        r1.x = -g_fog_height_params.y + -r1.y;
        r1.x = saturate(-r1.x * g_fog_height_params.w + 1);
        r0.w = r0.w * 3 + 1;
        r1.y = cmp(0 < r0.w);
        r1.x = log2(r1.x);
        r0.w = r1.x * r0.w;
        r0.w = exp2(r0.w);
        r0.w = 1 + -r0.w;
        r0.w = g_fog_height_params.x * r0.w;
        o3.w = r1.y ? r0.w : 0;
      } else {
        o3.w = 0;
      }
    }
  }
  o4.w = 0;
  o1.xyz = r0.xyz;
  receiverBaseColor = ReceiverColorDecode(v2.xyz) * ReceiverColorDecode(g_material_state_diffuse.xyz) * ReceiverColorDecode(g_blend_color.xyz);
  return;
})RX"},
{0x00a00c9bbac56d27ULL,12036,true,R"RX(// Sun Nov 29 18:04:26 2026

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

SamplerState g_effect_sampler_s : register(s14);
Texture2D<float4> g_effect_texture : register(t14);


//  declarations
#define cmp -



#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

void main(
  float4 v0 : POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : COLOR0,
  float4 v3 : TEXCOORD0,
  float4 v4 : TEXCOORD1,
  float4 v5 : TEXCOORD4,
  float4 v6 : POSITION1,
  float4 v7 : NORMAL1,
  float4 v8 : COLOR1,
  float4 v9 : TEXCOORD2,
  float4 v10 : TEXCOORD3,
  float4 v11 : TEXCOORD5,
  out float4 o0 : SV_POSITION0,
  out float3 o1 : NORMAL0,
  out float4 o2 : TEXCOORD0,
  out float4 o3 : TEXCOORD2,
  out float4 o4 : TEXCOORD3,
  out float4 o5 : COLOR0,
  out float4 o6 : COLOR1,
  out float4 o7 : COLOR2,
  out float3 receiverView : TEXCOORD8,
  out float3 receiverBaseColor : TEXCOORD9)
{
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8;
  uint4 bitmask, uiDest;
  float4 fDest;

  r0.xyzw = v6.xyzw + -v0.xyzw;
  r0.xyzw = g_morph_weight.xxxx * r0.xyzw + v0.xyzw;
  r1.xyz = v7.xyz + -v1.xyz;
  r1.xyz = g_morph_weight.xxx * r1.xyz + v1.xyz;
  o0.x = dot(g_transforms[0].xyzw, r0.xyzw);
  o0.y = dot(g_transforms[1].xyzw, r0.xyzw);
  o0.z = dot(g_transforms[2].xyzw, r0.xyzw);
  o0.w = dot(g_transforms[3].xyzw, r0.xyzw);
  r2.x = dot(g_worlds[0].xyz, r1.xyz);
  r2.y = dot(g_worlds[1].xyz, r1.xyz);
  r2.z = dot(g_worlds[2].xyz, r1.xyz);
  r1.xy = v9.xy + -v3.xy;
  r1.xy = g_morph_weight.xx * r1.xy + v3.xy;
  r1.zw = float2(1,1);
  o2.x = dot(g_texcoord_transforms[0].xyw, r1.xyz);
  o2.y = dot(g_texcoord_transforms[1].xyw, r1.xyz);
  r1.xy = v10.xy + -v4.xy;
  r1.xy = g_morph_weight.xx * r1.xy + v4.xy;
  r1.z = 1;
  o2.z = dot(g_texcoord_transforms[2].xyw, r1.xyz);
  o2.w = dot(g_texcoord_transforms[3].xyw, r1.xyz);
  r1.x = dot(g_worlds[0].xyzw, r0.xyzw);
  r1.y = dot(g_worlds[1].xyzw, r0.xyzw);
  r1.z = dot(g_worlds[2].xyzw, r0.xyzw);
  r3.xyz = g_view_position.xyz + -r1.xyz;
  receiverView = r3.xyz;
  r3.w = dot(r3.xyz, r3.xyz);
  r3.w = rsqrt(r3.w);
  r4.xyz = r3.xyz * r3.www;
  r4.x = dot(r2.xyz, r4.xyz);
  r4.x = saturate(1 + -r4.x);
  r4.y = r4.x * r4.x;
  r4.y = r4.y * r4.y;
  r4.x = r4.x * r4.y;
  r4.y = g_fresnel_coefficients.x * r4.x;
  r5.xyz = r4.xxx * g_fresnel_coefficients.xxx + g_fresnel_coefficients.yyy;
  r5.w = r4.y * 10 + 1;
  r4.xyzw = g_material_state_specular.xyzw * r5.xyzw;
  if (1 == 0) r5.x = 0; else if (1+13 < 32) {   r5.x = (uint)g_shader_flags.w << (32-(1 + 13)); r5.x = (uint)r5.x >> (32-1);  } else r5.x = (uint)g_shader_flags.w >> 13;
  if (1 == 0) r5.y = 0; else if (1+24 < 32) {   r5.y = (uint)g_shader_flags.y << (32-(1 + 24)); r5.y = (uint)r5.y >> (32-1);  } else r5.y = (uint)g_shader_flags.y >> 24;
  r6.x = dot(g_self_shadow_receivers[0].xyzw, r1.xyzw);
  r6.y = dot(g_self_shadow_receivers[1].xyzw, r1.xyzw);
  r5.z = dot(g_self_shadow_receivers[2].xyzw, r1.xyzw);
  r7.x = dot(g_self_shadow_receivers[3].xyzw, r1.xyzw);
  r7.y = dot(g_self_shadow_receivers[4].xyzw, r1.xyzw);
  r5.w = dot(g_self_shadow_receivers[5].xyzw, r1.xyzw);
  r6.xy = g_shadow_param.yy * r6.xy;
  r7.xy = g_shadow_param.yy * r7.xy;
  if (1 == 0) r1.w = 0; else if (1+10 < 32) {   r1.w = (uint)g_npr_flags.y << (32-(1 + 10)); r1.w = (uint)r1.w >> (32-1);  } else r1.w = (uint)g_npr_flags.y >> 10;
  r8.xy = r5.zw * float2(0.5,0.5) + float2(0.5,0.5);
  r6.zw = r1.ww ? r8.xy : r5.zw;
  o3.xyz = r5.xxx)RX"
R"RX( ? r6.xyz : float3(0,0,0);
  r7.z = r6.w;
  o4.xyz = r5.xxx ? r7.xyz : float3(0,0,0);
  r2.w = 1;
  r6.x = dot(g_irradiance_r_transforms[0].xyzw, r2.xyzw);
  r6.y = dot(g_irradiance_r_transforms[1].xyzw, r2.xyzw);
  r6.z = dot(g_irradiance_r_transforms[2].xyzw, r2.xyzw);
  r6.w = dot(g_irradiance_r_transforms[3].xyzw, r2.xyzw);
  r6.x = dot(r6.xyzw, r2.xyzw);
  r7.x = dot(g_irradiance_g_transforms[0].xyzw, r2.xyzw);
  r7.y = dot(g_irradiance_g_transforms[1].xyzw, r2.xyzw);
  r7.z = dot(g_irradiance_g_transforms[2].xyzw, r2.xyzw);
  r7.w = dot(g_irradiance_g_transforms[3].xyzw, r2.xyzw);
  r6.y = dot(r7.xyzw, r2.xyzw);
  r7.x = dot(g_irradiance_b_transforms[0].xyzw, r2.xyzw);
  r7.y = dot(g_irradiance_b_transforms[1].xyzw, r2.xyzw);
  r7.z = dot(g_irradiance_b_transforms[2].xyzw, r2.xyzw);
  r7.w = dot(g_irradiance_b_transforms[3].xyzw, r2.xyzw);
  r6.z = dot(r7.xyzw, r2.xyzw);
  r3.xyz = r3.xyz * r3.www + g_light_stage_dir.xyz;
  r1.w = dot(r3.xyz, r3.xyz);
  r1.w = rsqrt(r1.w);
  r3.xyz = r3.xyz * r1.www;
  r1.w = saturate(dot(r2.xyz, g_light_stage_dir.xyz));
  r2.w = saturate(dot(r2.xyz, r3.xyz));
  r3.x = g_material_state_shininess.x * 112 + 16;
  r2.w = log2(r2.w);
  r2.w = r3.x * r2.w;
  r2.w = exp2(r2.w);
  r3.xyz = g_light_stage_diff.xyz * r1.www;
  r3.xyz = r6.xyz * g_light_env_stage_diffuse.xyz + r3.xyz;
  r6.xyz = g_light_stage_spec.xyz * r2.www;
  r6.w = 1;
  o6.xyzw = r6.xyzw * r4.xyzw;
  r3.w = 1;
  r3.xyzw = g_material_state_diffuse.xyzw * r3.xyzw;
  r3.xyzw = g_blend_color.xyzw * r3.xyzw;
  r4.xyzw = v8.xyzw + -v2.xyzw;
  r4.xyzw = g_morph_weight.xxxx * r4.xyzw + v2.xyzw;
  r4.xyzw = r4.xyzw * r3.xyzw;
  r3.xyzw = v2.xyzw * r3.xyzw;
  o5.xyzw = r5.yyyy ? r4.xyzw : r3.xyzw;
  if (1 == 0) r1.w = 0; else if (1+13 < 32) {   r1.w = (uint)g_skip_flags.x << (32-(1 + 13)); r1.w = (uint)r1.w >> (32-1);  } else r1.w = (uint)g_skip_flags.x >> 13;
  r3.xyz = -g_shadow_position[0].xyz + r1.xyz;
  r2.w = dot(r3.xyz, g_shadow_direction[0].xyz);
  r3.x = dot(r3.xyz, r3.xyz);
  r2.w = -r2.w * r2.w + r3.x;
  r3.xyz = -g_shadow_position[1].xyz + r1.xyz;
  r3.w = dot(r3.xyz, g_shadow_direction[1].xyz);
  r3.x = dot(r3.xyz, r3.xyz);
  r3.x = -r3.w * r3.w + r3.x;
  r2.w = cmp(g_shadow_param.x < r2.w);
  r3.x = cmp(g_shadow_param.x < r3.x);
  r2.w = r2.w ? r3.x : 0;
  r2.w = r2.w ? 0 : 1;
  o7.w = r1.w ? 1 : r2.w;
  r0.x = dot(g_worldview[2].xyzw, r0.xyzw);
  r0.y = 1;
  r0.x = dot(g_foward_z_projection_row2.zw, r0.xy);
  r0.y = (int)g_shader_flags.y & 3;
  r0.z = cmp((int)r0.y == 1);
  if (r0.z != 0) {
    r0.z = -g_fog_state_params.y + r0.x;
    r0.z = saturate(g_fog_state_params.w * r0.z);
    o3.w = g_fog_state_params.x * r0.z;
  } else {
    r0.z = cmp((int)r0.y == 2);
    if (r0.z != 0) {
      r0.x = -g_fog_state_params.y + r0.x;
      r0.x = saturate(g_fog_state_params.w * r0.x);
      r0.x = g_fog_state_params.x * r0.x;
      r0.z = -g_fog_height_params.y + -r1.y;
      r0.z = saturate(g_fog_height_params.w * r0.z);
      r0.z = g_fog_height_params.x * r0.z;
      o3.w = max(r0.x, r0.z);
    } else {
      r0.x = cmp((int)r0.y == 3);
      if (r0.x != 0) {
        r0.xy = r1.xz * float2(0.0625,-0.0625) + float2(0.5,0.5);
        r0.x = g_effect_texture.SampleLevel(g_effect_sampler_s, r0.xy, 0).x;
        r0.y = -g_fog_height_params.y + -r1.y;
        r0.y = saturate(-r0.y * g_fog_height_params.w + 1);
        r0.x = r0.x * 3 + 1;
        r0.z = cmp(0 < r0.x);
        r0.y = log2(r0.y);
        r0.x = r0.x * r0.y;
        r0.x = exp2(r0.x);
        r0.x = 1 + -r0.x;
        r0.x = g_fog_height_params.x * r0.x;
        o3.w = r0.z ? r0.x : 0;
      } else {
        o3.w = 0;
      }
    }
  }
  o4.w = 0;
  o1.xyz = r2.xyz;
  receiverBaseColor = ReceiverColorDecode(v2.xyz) * ReceiverColorDecode(g_material_state_diffuse.xyz) * ReceiverColorDecode(g_blend_color.xyz);
  return;
})RX"},
{0x00a00c9bbac56d27ULL,12036,true,R"RX(// Sun Nov 29 18:04:27 2026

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

SamplerState g_effect_sampler_s : register(s14);
Texture2D<float4> g_effect_texture : register(t14);


//  declarations
#define cmp -



#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

void main(
  float4 v0 : POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : COLOR0,
  float4 v3 : TEXCOORD0,
  float4 v4 : TEXCOORD1,
  float4 v5 : TEXCOORD4,
  float4 v6 : POSITION1,
  float4 v7 : NORMAL1,
  float4 v8 : COLOR1,
  float4 v9 : TEXCOORD2,
  float4 v10 : TEXCOORD3,
  float4 v11 : TEXCOORD5,
  out float4 o0 : SV_POSITION0,
  out float3 o1 : NORMAL0,
  out float4 o2 : TEXCOORD0,
  out float4 o3 : TEXCOORD2,
  out float4 o4 : TEXCOORD3,
  out float4 o5 : COLOR0,
  out float4 o6 : COLOR1,
  out float4 o7 : COLOR2,
  out float3 receiverView : TEXCOORD8,
  out float3 receiverBaseColor : TEXCOORD9)
{
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8;
  uint4 bitmask, uiDest;
  float4 fDest;

  r0.xyzw = v6.xyzw + -v0.xyzw;
  r0.xyzw = g_morph_weight.xxxx * r0.xyzw + v0.xyzw;
  r1.xyz = v7.xyz + -v1.xyz;
  r1.xyz = g_morph_weight.xxx * r1.xyz + v1.xyz;
  o0.x = dot(g_transforms[0].xyzw, r0.xyzw);
  o0.y = dot(g_transforms[1].xyzw, r0.xyzw);
  o0.z = dot(g_transforms[2].xyzw, r0.xyzw);
  o0.w = dot(g_transforms[3].xyzw, r0.xyzw);
  r2.x = dot(g_worlds[0].xyz, r1.xyz);
  r2.y = dot(g_worlds[1].xyz, r1.xyz);
  r2.z = dot(g_worlds[2].xyz, r1.xyz);
  r1.xy = v9.xy + -v3.xy;
  r1.xy = g_morph_weight.xx * r1.xy + v3.xy;
  r1.zw = float2(1,1);
  o2.x = dot(g_texcoord_transforms[0].xyw, r1.xyz);
  o2.y = dot(g_texcoord_transforms[1].xyw, r1.xyz);
  r1.xy = v10.xy + -v4.xy;
  r1.xy = g_morph_weight.xx * r1.xy + v4.xy;
  r1.z = 1;
  o2.z = dot(g_texcoord_transforms[2].xyw, r1.xyz);
  o2.w = dot(g_texcoord_transforms[3].xyw, r1.xyz);
  r1.x = dot(g_worlds[0].xyzw, r0.xyzw);
  r1.y = dot(g_worlds[1].xyzw, r0.xyzw);
  r1.z = dot(g_worlds[2].xyzw, r0.xyzw);
  r3.xyz = g_view_position.xyz + -r1.xyz;
  receiverView = r3.xyz;
  r3.w = dot(r3.xyz, r3.xyz);
  r3.w = rsqrt(r3.w);
  r4.xyz = r3.xyz * r3.www;
  r4.x = dot(r2.xyz, r4.xyz);
  r4.x = saturate(1 + -r4.x);
  r4.y = r4.x * r4.x;
  r4.y = r4.y * r4.y;
  r4.x = r4.x * r4.y;
  r4.y = g_fresnel_coefficients.x * r4.x;
  r5.xyz = r4.xxx * g_fresnel_coefficients.xxx + g_fresnel_coefficients.yyy;
  r5.w = r4.y * 10 + 1;
  r4.xyzw = g_material_state_specular.xyzw * r5.xyzw;
  if (1 == 0) r5.x = 0; else if (1+13 < 32) {   r5.x = (uint)g_shader_flags.w << (32-(1 + 13)); r5.x = (uint)r5.x >> (32-1);  } else r5.x = (uint)g_shader_flags.w >> 13;
  if (1 == 0) r5.y = 0; else if (1+24 < 32) {   r5.y = (uint)g_shader_flags.y << (32-(1 + 24)); r5.y = (uint)r5.y >> (32-1);  } else r5.y = (uint)g_shader_flags.y >> 24;
  r6.x = dot(g_self_shadow_receivers[0].xyzw, r1.xyzw);
  r6.y = dot(g_self_shadow_receivers[1].xyzw, r1.xyzw);
  r5.z = dot(g_self_shadow_receivers[2].xyzw, r1.xyzw);
  r7.x = dot(g_self_shadow_receivers[3].xyzw, r1.xyzw);
  r7.y = dot(g_self_shadow_receivers[4].xyzw, r1.xyzw);
  r5.w = dot(g_self_shadow_receivers[5].xyzw, r1.xyzw);
  r6.xy = g_shadow_param.yy * r6.xy;
  r7.xy = g_shadow_param.yy * r7.xy;
  if (1 == 0) r1.w = 0; else if (1+10 < 32) {   r1.w = (uint)g_npr_flags.y << (32-(1 + 10)); r1.w = (uint)r1.w >> (32-1);  } else r1.w = (uint)g_npr_flags.y >> 10;
  r8.xy = r5.zw * float2(0.5,0.5) + float2(0.5,0.5);
  r6.zw = r1.ww ? r8.xy : r5.zw;
  o3.xyz = r5.xxx)RX"
R"RX( ? r6.xyz : float3(0,0,0);
  r7.z = r6.w;
  o4.xyz = r5.xxx ? r7.xyz : float3(0,0,0);
  r2.w = 1;
  r6.x = dot(g_irradiance_r_transforms[0].xyzw, r2.xyzw);
  r6.y = dot(g_irradiance_r_transforms[1].xyzw, r2.xyzw);
  r6.z = dot(g_irradiance_r_transforms[2].xyzw, r2.xyzw);
  r6.w = dot(g_irradiance_r_transforms[3].xyzw, r2.xyzw);
  r6.x = dot(r6.xyzw, r2.xyzw);
  r7.x = dot(g_irradiance_g_transforms[0].xyzw, r2.xyzw);
  r7.y = dot(g_irradiance_g_transforms[1].xyzw, r2.xyzw);
  r7.z = dot(g_irradiance_g_transforms[2].xyzw, r2.xyzw);
  r7.w = dot(g_irradiance_g_transforms[3].xyzw, r2.xyzw);
  r6.y = dot(r7.xyzw, r2.xyzw);
  r7.x = dot(g_irradiance_b_transforms[0].xyzw, r2.xyzw);
  r7.y = dot(g_irradiance_b_transforms[1].xyzw, r2.xyzw);
  r7.z = dot(g_irradiance_b_transforms[2].xyzw, r2.xyzw);
  r7.w = dot(g_irradiance_b_transforms[3].xyzw, r2.xyzw);
  r6.z = dot(r7.xyzw, r2.xyzw);
  r3.xyz = r3.xyz * r3.www + g_light_stage_dir.xyz;
  r1.w = dot(r3.xyz, r3.xyz);
  r1.w = rsqrt(r1.w);
  r3.xyz = r3.xyz * r1.www;
  r1.w = saturate(dot(r2.xyz, g_light_stage_dir.xyz));
  r2.w = saturate(dot(r2.xyz, r3.xyz));
  r3.x = g_material_state_shininess.x * 112 + 16;
  r2.w = log2(r2.w);
  r2.w = r3.x * r2.w;
  r2.w = exp2(r2.w);
  r3.xyz = g_light_stage_diff.xyz * r1.www;
  r3.xyz = r6.xyz * g_light_env_stage_diffuse.xyz + r3.xyz;
  r6.xyz = g_light_stage_spec.xyz * r2.www;
  r6.w = 1;
  o6.xyzw = r6.xyzw * r4.xyzw;
  r3.w = 1;
  r3.xyzw = g_material_state_diffuse.xyzw * r3.xyzw;
  r3.xyzw = g_blend_color.xyzw * r3.xyzw;
  r4.xyzw = v8.xyzw + -v2.xyzw;
  r4.xyzw = g_morph_weight.xxxx * r4.xyzw + v2.xyzw;
  r4.xyzw = r4.xyzw * r3.xyzw;
  r3.xyzw = v2.xyzw * r3.xyzw;
  o5.xyzw = r5.yyyy ? r4.xyzw : r3.xyzw;
  if (1 == 0) r1.w = 0; else if (1+13 < 32) {   r1.w = (uint)g_skip_flags.x << (32-(1 + 13)); r1.w = (uint)r1.w >> (32-1);  } else r1.w = (uint)g_skip_flags.x >> 13;
  r3.xyz = -g_shadow_position[0].xyz + r1.xyz;
  r2.w = dot(r3.xyz, g_shadow_direction[0].xyz);
  r3.x = dot(r3.xyz, r3.xyz);
  r2.w = -r2.w * r2.w + r3.x;
  r3.xyz = -g_shadow_position[1].xyz + r1.xyz;
  r3.w = dot(r3.xyz, g_shadow_direction[1].xyz);
  r3.x = dot(r3.xyz, r3.xyz);
  r3.x = -r3.w * r3.w + r3.x;
  r2.w = cmp(g_shadow_param.x < r2.w);
  r3.x = cmp(g_shadow_param.x < r3.x);
  r2.w = r2.w ? r3.x : 0;
  r2.w = r2.w ? 0 : 1;
  o7.w = r1.w ? 1 : r2.w;
  r0.x = dot(g_worldview[2].xyzw, r0.xyzw);
  r0.y = 1;
  r0.x = dot(g_foward_z_projection_row2.zw, r0.xy);
  r0.y = (int)g_shader_flags.y & 3;
  r0.z = cmp((int)r0.y == 1);
  if (r0.z != 0) {
    r0.z = -g_fog_state_params.y + r0.x;
    r0.z = saturate(g_fog_state_params.w * r0.z);
    o3.w = g_fog_state_params.x * r0.z;
  } else {
    r0.z = cmp((int)r0.y == 2);
    if (r0.z != 0) {
      r0.x = -g_fog_state_params.y + r0.x;
      r0.x = saturate(g_fog_state_params.w * r0.x);
      r0.x = g_fog_state_params.x * r0.x;
      r0.z = -g_fog_height_params.y + -r1.y;
      r0.z = saturate(g_fog_height_params.w * r0.z);
      r0.z = g_fog_height_params.x * r0.z;
      o3.w = max(r0.x, r0.z);
    } else {
      r0.x = cmp((int)r0.y == 3);
      if (r0.x != 0) {
        r0.xy = r1.xz * float2(0.0625,-0.0625) + float2(0.5,0.5);
        r0.x = g_effect_texture.SampleLevel(g_effect_sampler_s, r0.xy, 0).x;
        r0.y = -g_fog_height_params.y + -r1.y;
        r0.y = saturate(-r0.y * g_fog_height_params.w + 1);
        r0.x = r0.x * 3 + 1;
        r0.z = cmp(0 < r0.x);
        r0.y = log2(r0.y);
        r0.x = r0.x * r0.y;
        r0.x = exp2(r0.x);
        r0.x = 1 + -r0.x;
        r0.x = g_fog_height_params.x * r0.x;
        o3.w = r0.z ? r0.x : 0;
      } else {
        o3.w = 0;
      }
    }
  }
  o4.w = 0;
  o1.xyz = r2.xyz;
  receiverBaseColor = ReceiverColorDecode(v2.xyz) * ReceiverColorDecode(g_material_state_diffuse.xyz) * ReceiverColorDecode(g_blend_color.xyz);
  return;
})RX"},
{0xbc914c5bc09631adULL,10900,true,R"RX(// Sun Nov 29 18:04:27 2026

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

SamplerState g_effect_sampler_s : register(s14);
Texture2D<float4> g_effect_texture : register(t14);


//  declarations
#define cmp -



#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

void main(
  float4 v0 : POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : COLOR0,
  float4 v3 : TEXCOORD0,
  float4 v4 : TEXCOORD1,
  float4 v5 : TEXCOORD4,
  out float4 o0 : SV_POSITION0,
  out float3 o1 : NORMAL0,
  out float4 o2 : TEXCOORD0,
  out float4 o3 : TEXCOORD2,
  out float4 o4 : TEXCOORD3,
  out float4 o5 : COLOR0,
  out float4 o6 : COLOR1,
  out float4 o7 : COLOR2,
  out float3 receiverView : TEXCOORD8,
  out float3 receiverBaseColor : TEXCOORD9)
{
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8;
  uint4 bitmask, uiDest;
  float4 fDest;

  o0.x = dot(g_transforms[0].xyzw, v0.xyzw);
  o0.y = dot(g_transforms[1].xyzw, v0.xyzw);
  o0.z = dot(g_transforms[2].xyzw, v0.xyzw);
  o0.w = dot(g_transforms[3].xyzw, v0.xyzw);
  r0.x = dot(g_worlds[0].xyz, v1.xyz);
  r0.y = dot(g_worlds[1].xyz, v1.xyz);
  r0.z = dot(g_worlds[2].xyz, v1.xyz);
  r1.xy = v3.xy;
  r1.zw = float2(1,1);
  o2.x = dot(g_texcoord_transforms[0].xyw, r1.xyz);
  o2.y = dot(g_texcoord_transforms[1].xyw, r1.xyz);
  r1.xy = v4.xy;
  r1.z = 1;
  o2.z = dot(g_texcoord_transforms[2].xyw, r1.xyz);
  o2.w = dot(g_texcoord_transforms[3].xyw, r1.xyz);
  r1.x = dot(g_worlds[0].xyzw, v0.xyzw);
  r1.y = dot(g_worlds[1].xyzw, v0.xyzw);
  r1.z = dot(g_worlds[2].xyzw, v0.xyzw);
  r2.xyz = g_view_position.xyz + -r1.xyz;
  receiverView = r2.xyz;
  r2.w = dot(r2.xyz, r2.xyz);
  r2.w = rsqrt(r2.w);
  r3.xyz = r2.xyz * r2.www;
  r3.x = dot(r0.xyz, r3.xyz);
  r3.x = saturate(1 + -r3.x);
  r3.y = r3.x * r3.x;
  r3.y = r3.y * r3.y;
  r3.x = r3.x * r3.y;
  r3.y = g_fresnel_coefficients.x * r3.x;
  r4.xyz = r3.xxx * g_fresnel_coefficients.xxx + g_fresnel_coefficients.yyy;
  r4.w = r3.y * 10 + 1;
  r3.xyzw = g_material_state_specular.xyzw * r4.xyzw;
  if (1 == 0) r4.x = 0; else if (1+13 < 32) {   r4.x = (uint)g_shader_flags.w << (32-(1 + 13)); r4.x = (uint)r4.x >> (32-1);  } else r4.x = (uint)g_shader_flags.w >> 13;
  r5.x = dot(g_self_shadow_receivers[0].xyzw, r1.xyzw);
  r5.y = dot(g_self_shadow_receivers[1].xyzw, r1.xyzw);
  r6.z = dot(g_self_shadow_receivers[2].xyzw, r1.xyzw);
  r7.x = dot(g_self_shadow_receivers[3].xyzw, r1.xyzw);
  r7.y = dot(g_self_shadow_receivers[4].xyzw, r1.xyzw);
  r8.z = dot(g_self_shadow_receivers[5].xyzw, r1.xyzw);
  r6.xy = g_shadow_param.yy * r5.xy;
  r8.xy = g_shadow_param.yy * r7.xy;
  o3.xyz = r4.xxx ? r6.xyz : float3(0,0,0);
  o4.xyz = r4.xxx ? r8.xyz : float3(0,0,0);
  r0.w = 1;
  r4.x = dot(g_irradiance_r_transforms[0].xyzw, r0.xyzw);
  r4.y = dot(g_irradiance_r_transforms[1].xyzw, r0.xyzw);
  r4.z = dot(g_irradiance_r_transforms[2].xyzw, r0.xyzw);
  r4.w = dot(g_irradiance_r_transforms[3].xyzw, r0.xyzw);
  r4.x = dot(r4.xyzw, r0.xyzw);
  r5.x = dot(g_irradiance_g_transforms[0].xyzw, r0.xyzw);
  r5.y = dot(g_irradiance_g_transforms[1].xyzw, r0.xyzw);
  r5.z = dot(g_irradiance_g_transforms[2].xyzw, r0.xyzw);
  r5.w = dot(g_irradiance_g_transforms[3].xyzw, r0.xyzw);
  r4.y = dot(r5.xyzw, r0.xyzw);
  r5.x = dot(g_irradiance_b_transforms[0].xyzw, r0.xyzw);
  r5.y = dot(g_irradiance_b_transforms[1].xyzw, r0.xyzw);
  r5.z = dot(g_irradiance_b_transforms[2].xyzw, r0.xyzw);
  r5.w = dot(g_irradiance_b_transforms[3].xyzw, r0.xyzw);
  r4.z = dot(r5.xyzw, r0.xyzw);
  r2.xyz = r2.xyz * r2.www + g_light_stage_dir.xyz;
  r0.w = dot(r2.xyz, r2.xyz);
  r0.w = rsqrt(r0.w);
  r2.xyz = r2.xyz * r0.www;
  r0.w = saturate(dot(r0.xyz, g_light_)RX"
R"RX(stage_dir.xyz));
  r1.w = saturate(dot(r0.xyz, r2.xyz));
  r2.x = g_material_state_shininess.x * 112 + 16;
  r1.w = log2(r1.w);
  r1.w = r2.x * r1.w;
  r1.w = exp2(r1.w);
  r2.xyz = g_light_stage_diff.xyz * r0.www;
  r2.xyz = r4.xyz * g_light_env_stage_diffuse.xyz + r2.xyz;
  r4.xyz = g_light_stage_spec.xyz * r1.www;
  r4.w = 1;
  o6.xyzw = r4.xyzw * r3.xyzw;
  r2.w = 1;
  r2.xyzw = g_material_state_diffuse.xyzw * r2.xyzw;
  r2.xyzw = g_blend_color.xyzw * r2.xyzw;
  o5.xyzw = v2.xyzw * r2.xyzw;
  if (1 == 0) r0.w = 0; else if (1+13 < 32) {   r0.w = (uint)g_skip_flags.x << (32-(1 + 13)); r0.w = (uint)r0.w >> (32-1);  } else r0.w = (uint)g_skip_flags.x >> 13;
  r2.xyz = -g_shadow_position[0].xyz + r1.xyz;
  r1.w = dot(r2.xyz, g_shadow_direction[0].xyz);
  r2.x = dot(r2.xyz, r2.xyz);
  r1.w = -r1.w * r1.w + r2.x;
  r2.xyz = -g_shadow_position[1].xyz + r1.xyz;
  r2.w = dot(r2.xyz, g_shadow_direction[1].xyz);
  r2.x = dot(r2.xyz, r2.xyz);
  r2.x = -r2.w * r2.w + r2.x;
  r1.w = cmp(g_shadow_param.x < r1.w);
  r2.x = cmp(g_shadow_param.x < r2.x);
  r1.w = r1.w ? r2.x : 0;
  r1.w = r1.w ? 0 : 1;
  o7.w = r0.w ? 1 : r1.w;
  r2.x = dot(g_worldview[2].xyzw, v0.xyzw);
  r2.y = 1;
  r0.w = dot(g_foward_z_projection_row2.zw, r2.xy);
  r1.w = (int)g_shader_flags.y & 3;
  r2.x = cmp((int)r1.w == 1);
  if (r2.x != 0) {
    r2.x = -g_fog_state_params.y + r0.w;
    r2.x = saturate(g_fog_state_params.w * r2.x);
    o3.w = g_fog_state_params.x * r2.x;
  } else {
    r2.x = cmp((int)r1.w == 2);
    if (r2.x != 0) {
      r0.w = -g_fog_state_params.y + r0.w;
      r0.w = saturate(g_fog_state_params.w * r0.w);
      r0.w = g_fog_state_params.x * r0.w;
      r2.x = -g_fog_height_params.y + -r1.y;
      r2.x = saturate(g_fog_height_params.w * r2.x);
      r2.x = g_fog_height_params.x * r2.x;
      o3.w = max(r2.x, r0.w);
    } else {
      r0.w = cmp((int)r1.w == 3);
      if (r0.w != 0) {
        r1.xz = r1.xz * float2(0.0625,-0.0625) + float2(0.5,0.5);
        r0.w = g_effect_texture.SampleLevel(g_effect_sampler_s, r1.xz, 0).x;
        r1.x = -g_fog_height_params.y + -r1.y;
        r1.x = saturate(-r1.x * g_fog_height_params.w + 1);
        r0.w = r0.w * 3 + 1;
        r1.y = cmp(0 < r0.w);
        r1.x = log2(r1.x);
        r0.w = r1.x * r0.w;
        r0.w = exp2(r0.w);
        r0.w = 1 + -r0.w;
        r0.w = g_fog_height_params.x * r0.w;
        o3.w = r1.y ? r0.w : 0;
      } else {
        o3.w = 0;
      }
    }
  }
  o4.w = 0;
  o1.xyz = r0.xyz;
  receiverBaseColor = ReceiverColorDecode(v2.xyz) * ReceiverColorDecode(g_material_state_diffuse.xyz) * ReceiverColorDecode(g_blend_color.xyz);
  return;
})RX"},
{0xbc914c5bc09631adULL,10900,true,R"RX(// Sun Nov 29 18:04:27 2026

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

SamplerState g_effect_sampler_s : register(s14);
Texture2D<float4> g_effect_texture : register(t14);


//  declarations
#define cmp -



#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

void main(
  float4 v0 : POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : COLOR0,
  float4 v3 : TEXCOORD0,
  float4 v4 : TEXCOORD1,
  float4 v5 : TEXCOORD4,
  out float4 o0 : SV_POSITION0,
  out float3 o1 : NORMAL0,
  out float4 o2 : TEXCOORD0,
  out float4 o3 : TEXCOORD2,
  out float4 o4 : TEXCOORD3,
  out float4 o5 : COLOR0,
  out float4 o6 : COLOR1,
  out float4 o7 : COLOR2,
  out float3 receiverView : TEXCOORD8,
  out float3 receiverBaseColor : TEXCOORD9)
{
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8;
  uint4 bitmask, uiDest;
  float4 fDest;

  o0.x = dot(g_transforms[0].xyzw, v0.xyzw);
  o0.y = dot(g_transforms[1].xyzw, v0.xyzw);
  o0.z = dot(g_transforms[2].xyzw, v0.xyzw);
  o0.w = dot(g_transforms[3].xyzw, v0.xyzw);
  r0.x = dot(g_worlds[0].xyz, v1.xyz);
  r0.y = dot(g_worlds[1].xyz, v1.xyz);
  r0.z = dot(g_worlds[2].xyz, v1.xyz);
  r1.xy = v3.xy;
  r1.zw = float2(1,1);
  o2.x = dot(g_texcoord_transforms[0].xyw, r1.xyz);
  o2.y = dot(g_texcoord_transforms[1].xyw, r1.xyz);
  r1.xy = v4.xy;
  r1.z = 1;
  o2.z = dot(g_texcoord_transforms[2].xyw, r1.xyz);
  o2.w = dot(g_texcoord_transforms[3].xyw, r1.xyz);
  r1.x = dot(g_worlds[0].xyzw, v0.xyzw);
  r1.y = dot(g_worlds[1].xyzw, v0.xyzw);
  r1.z = dot(g_worlds[2].xyzw, v0.xyzw);
  r2.xyz = g_view_position.xyz + -r1.xyz;
  receiverView = r2.xyz;
  r2.w = dot(r2.xyz, r2.xyz);
  r2.w = rsqrt(r2.w);
  r3.xyz = r2.xyz * r2.www;
  r3.x = dot(r0.xyz, r3.xyz);
  r3.x = saturate(1 + -r3.x);
  r3.y = r3.x * r3.x;
  r3.y = r3.y * r3.y;
  r3.x = r3.x * r3.y;
  r3.y = g_fresnel_coefficients.x * r3.x;
  r4.xyz = r3.xxx * g_fresnel_coefficients.xxx + g_fresnel_coefficients.yyy;
  r4.w = r3.y * 10 + 1;
  r3.xyzw = g_material_state_specular.xyzw * r4.xyzw;
  if (1 == 0) r4.x = 0; else if (1+13 < 32) {   r4.x = (uint)g_shader_flags.w << (32-(1 + 13)); r4.x = (uint)r4.x >> (32-1);  } else r4.x = (uint)g_shader_flags.w >> 13;
  r5.x = dot(g_self_shadow_receivers[0].xyzw, r1.xyzw);
  r5.y = dot(g_self_shadow_receivers[1].xyzw, r1.xyzw);
  r6.z = dot(g_self_shadow_receivers[2].xyzw, r1.xyzw);
  r7.x = dot(g_self_shadow_receivers[3].xyzw, r1.xyzw);
  r7.y = dot(g_self_shadow_receivers[4].xyzw, r1.xyzw);
  r8.z = dot(g_self_shadow_receivers[5].xyzw, r1.xyzw);
  r6.xy = g_shadow_param.yy * r5.xy;
  r8.xy = g_shadow_param.yy * r7.xy;
  o3.xyz = r4.xxx ? r6.xyz : float3(0,0,0);
  o4.xyz = r4.xxx ? r8.xyz : float3(0,0,0);
  r0.w = 1;
  r4.x = dot(g_irradiance_r_transforms[0].xyzw, r0.xyzw);
  r4.y = dot(g_irradiance_r_transforms[1].xyzw, r0.xyzw);
  r4.z = dot(g_irradiance_r_transforms[2].xyzw, r0.xyzw);
  r4.w = dot(g_irradiance_r_transforms[3].xyzw, r0.xyzw);
  r4.x = dot(r4.xyzw, r0.xyzw);
  r5.x = dot(g_irradiance_g_transforms[0].xyzw, r0.xyzw);
  r5.y = dot(g_irradiance_g_transforms[1].xyzw, r0.xyzw);
  r5.z = dot(g_irradiance_g_transforms[2].xyzw, r0.xyzw);
  r5.w = dot(g_irradiance_g_transforms[3].xyzw, r0.xyzw);
  r4.y = dot(r5.xyzw, r0.xyzw);
  r5.x = dot(g_irradiance_b_transforms[0].xyzw, r0.xyzw);
  r5.y = dot(g_irradiance_b_transforms[1].xyzw, r0.xyzw);
  r5.z = dot(g_irradiance_b_transforms[2].xyzw, r0.xyzw);
  r5.w = dot(g_irradiance_b_transforms[3].xyzw, r0.xyzw);
  r4.z = dot(r5.xyzw, r0.xyzw);
  r2.xyz = r2.xyz * r2.www + g_light_stage_dir.xyz;
  r0.w = dot(r2.xyz, r2.xyz);
  r0.w = rsqrt(r0.w);
  r2.xyz = r2.xyz * r0.www;
  r0.w = saturate(dot(r0.xyz, g_light_)RX"
R"RX(stage_dir.xyz));
  r1.w = saturate(dot(r0.xyz, r2.xyz));
  r2.x = g_material_state_shininess.x * 112 + 16;
  r1.w = log2(r1.w);
  r1.w = r2.x * r1.w;
  r1.w = exp2(r1.w);
  r2.xyz = g_light_stage_diff.xyz * r0.www;
  r2.xyz = r4.xyz * g_light_env_stage_diffuse.xyz + r2.xyz;
  r4.xyz = g_light_stage_spec.xyz * r1.www;
  r4.w = 1;
  o6.xyzw = r4.xyzw * r3.xyzw;
  r2.w = 1;
  r2.xyzw = g_material_state_diffuse.xyzw * r2.xyzw;
  r2.xyzw = g_blend_color.xyzw * r2.xyzw;
  o5.xyzw = v2.xyzw * r2.xyzw;
  if (1 == 0) r0.w = 0; else if (1+13 < 32) {   r0.w = (uint)g_skip_flags.x << (32-(1 + 13)); r0.w = (uint)r0.w >> (32-1);  } else r0.w = (uint)g_skip_flags.x >> 13;
  r2.xyz = -g_shadow_position[0].xyz + r1.xyz;
  r1.w = dot(r2.xyz, g_shadow_direction[0].xyz);
  r2.x = dot(r2.xyz, r2.xyz);
  r1.w = -r1.w * r1.w + r2.x;
  r2.xyz = -g_shadow_position[1].xyz + r1.xyz;
  r2.w = dot(r2.xyz, g_shadow_direction[1].xyz);
  r2.x = dot(r2.xyz, r2.xyz);
  r2.x = -r2.w * r2.w + r2.x;
  r1.w = cmp(g_shadow_param.x < r1.w);
  r2.x = cmp(g_shadow_param.x < r2.x);
  r1.w = r1.w ? r2.x : 0;
  r1.w = r1.w ? 0 : 1;
  o7.w = r0.w ? 1 : r1.w;
  r2.x = dot(g_worldview[2].xyzw, v0.xyzw);
  r2.y = 1;
  r0.w = dot(g_foward_z_projection_row2.zw, r2.xy);
  r1.w = (int)g_shader_flags.y & 3;
  r2.x = cmp((int)r1.w == 1);
  if (r2.x != 0) {
    r2.x = -g_fog_state_params.y + r0.w;
    r2.x = saturate(g_fog_state_params.w * r2.x);
    o3.w = g_fog_state_params.x * r2.x;
  } else {
    r2.x = cmp((int)r1.w == 2);
    if (r2.x != 0) {
      r0.w = -g_fog_state_params.y + r0.w;
      r0.w = saturate(g_fog_state_params.w * r0.w);
      r0.w = g_fog_state_params.x * r0.w;
      r2.x = -g_fog_height_params.y + -r1.y;
      r2.x = saturate(g_fog_height_params.w * r2.x);
      r2.x = g_fog_height_params.x * r2.x;
      o3.w = max(r2.x, r0.w);
    } else {
      r0.w = cmp((int)r1.w == 3);
      if (r0.w != 0) {
        r1.xz = r1.xz * float2(0.0625,-0.0625) + float2(0.5,0.5);
        r0.w = g_effect_texture.SampleLevel(g_effect_sampler_s, r1.xz, 0).x;
        r1.x = -g_fog_height_params.y + -r1.y;
        r1.x = saturate(-r1.x * g_fog_height_params.w + 1);
        r0.w = r0.w * 3 + 1;
        r1.y = cmp(0 < r0.w);
        r1.x = log2(r1.x);
        r0.w = r1.x * r0.w;
        r0.w = exp2(r0.w);
        r0.w = 1 + -r0.w;
        r0.w = g_fog_height_params.x * r0.w;
        o3.w = r1.y ? r0.w : 0;
      } else {
        o3.w = 0;
      }
    }
  }
  o4.w = 0;
  o1.xyz = r0.xyz;
  receiverBaseColor = ReceiverColorDecode(v2.xyz) * ReceiverColorDecode(g_material_state_diffuse.xyz) * ReceiverColorDecode(g_blend_color.xyz);
  return;
})RX"},
{0x6e6de865b689209cULL,11512,true,R"RX(// Sun Nov 29 18:04:27 2026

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

SamplerState g_effect_sampler_s : register(s14);
Texture2D<float4> g_effect_texture : register(t14);


//  declarations
#define cmp -



#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

void main(
  float4 v0 : POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : COLOR0,
  float4 v3 : TEXCOORD0,
  float4 v4 : TEXCOORD1,
  float4 v5 : TEXCOORD4,
  float4 v6 : POSITION1,
  float4 v7 : NORMAL1,
  float4 v8 : COLOR1,
  float4 v9 : TEXCOORD2,
  float4 v10 : TEXCOORD3,
  float4 v11 : TEXCOORD5,
  out float4 o0 : SV_POSITION0,
  out float3 o1 : NORMAL0,
  out float4 o2 : TEXCOORD0,
  out float4 o3 : TEXCOORD2,
  out float4 o4 : TEXCOORD3,
  out float4 o5 : COLOR0,
  out float4 o6 : COLOR1,
  out float4 o7 : COLOR2,
  out float3 receiverView : TEXCOORD8,
  out float3 receiverBaseColor : TEXCOORD9)
{
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8,r9;
  uint4 bitmask, uiDest;
  float4 fDest;

  r0.xyzw = v6.xyzw + -v0.xyzw;
  r0.xyzw = g_morph_weight.xxxx * r0.xyzw + v0.xyzw;
  r1.xyz = v7.xyz + -v1.xyz;
  r1.xyz = g_morph_weight.xxx * r1.xyz + v1.xyz;
  o0.x = dot(g_transforms[0].xyzw, r0.xyzw);
  o0.y = dot(g_transforms[1].xyzw, r0.xyzw);
  o0.z = dot(g_transforms[2].xyzw, r0.xyzw);
  o0.w = dot(g_transforms[3].xyzw, r0.xyzw);
  r2.x = dot(g_worlds[0].xyz, r1.xyz);
  r2.y = dot(g_worlds[1].xyz, r1.xyz);
  r2.z = dot(g_worlds[2].xyz, r1.xyz);
  r1.xy = v9.xy + -v3.xy;
  r1.xy = g_morph_weight.xx * r1.xy + v3.xy;
  r1.zw = float2(1,1);
  o2.x = dot(g_texcoord_transforms[0].xyw, r1.xyz);
  o2.y = dot(g_texcoord_transforms[1].xyw, r1.xyz);
  r1.xy = v10.xy + -v4.xy;
  r1.xy = g_morph_weight.xx * r1.xy + v4.xy;
  r1.z = 1;
  o2.z = dot(g_texcoord_transforms[2].xyw, r1.xyz);
  o2.w = dot(g_texcoord_transforms[3].xyw, r1.xyz);
  r1.x = dot(g_worlds[0].xyzw, r0.xyzw);
  r1.y = dot(g_worlds[1].xyzw, r0.xyzw);
  r1.z = dot(g_worlds[2].xyzw, r0.xyzw);
  r3.xyz = g_view_position.xyz + -r1.xyz;
  receiverView = r3.xyz;
  r3.w = dot(r3.xyz, r3.xyz);
  r3.w = rsqrt(r3.w);
  r4.xyz = r3.xyz * r3.www;
  r4.x = dot(r2.xyz, r4.xyz);
  r4.x = saturate(1 + -r4.x);
  r4.y = r4.x * r4.x;
  r4.y = r4.y * r4.y;
  r4.x = r4.x * r4.y;
  r4.y = g_fresnel_coefficients.x * r4.x;
  r5.xyz = r4.xxx * g_fresnel_coefficients.xxx + g_fresnel_coefficients.yyy;
  r5.w = r4.y * 10 + 1;
  r4.xyzw = g_material_state_specular.xyzw * r5.xyzw;
  if (1 == 0) r5.x = 0; else if (1+13 < 32) {   r5.x = (uint)g_shader_flags.w << (32-(1 + 13)); r5.x = (uint)r5.x >> (32-1);  } else r5.x = (uint)g_shader_flags.w >> 13;
  if (1 == 0) r5.y = 0; else if (1+24 < 32) {   r5.y = (uint)g_shader_flags.y << (32-(1 + 24)); r5.y = (uint)r5.y >> (32-1);  } else r5.y = (uint)g_shader_flags.y >> 24;
  r6.x = dot(g_self_shadow_receivers[0].xyzw, r1.xyzw);
  r6.y = dot(g_self_shadow_receivers[1].xyzw, r1.xyzw);
  r7.z = dot(g_self_shadow_receivers[2].xyzw, r1.xyzw);
  r8.x = dot(g_self_shadow_receivers[3].xyzw, r1.xyzw);
  r8.y = dot(g_self_shadow_receivers[4].xyzw, r1.xyzw);
  r9.z = dot(g_self_shadow_receivers[5].xyzw, r1.xyzw);
  r7.xy = g_shadow_param.yy * r6.xy;
  r9.xy = g_shadow_param.yy * r8.xy;
  o3.xyz = r5.xxx ? r7.xyz : float3(0,0,0);
  o4.xyz = r5.xxx ? r9.xyz : float3(0,0,0);
  r2.w = 1;
  r6.x = dot(g_irradiance_r_transforms[0].xyzw, r2.xyzw);
  r6.y = dot(g_irradiance_r_transforms[1].xyzw, r2.xyzw);
  r6.z = dot(g_irradiance_r_transforms[2].xyzw, r2.xyzw);
  r6.w = dot(g_irradiance_r_transforms[3].xyzw, r2.xyzw);
  r6.x = dot(r6.xyzw, r2.xyzw);
  r7.x = dot(g_irradiance_g_transforms[0].xyzw, r2.xyzw);
  r7.y = dot(g_irradiance_g_transforms[1].xyzw, )RX"
R"RX(r2.xyzw);
  r7.z = dot(g_irradiance_g_transforms[2].xyzw, r2.xyzw);
  r7.w = dot(g_irradiance_g_transforms[3].xyzw, r2.xyzw);
  r6.y = dot(r7.xyzw, r2.xyzw);
  r7.x = dot(g_irradiance_b_transforms[0].xyzw, r2.xyzw);
  r7.y = dot(g_irradiance_b_transforms[1].xyzw, r2.xyzw);
  r7.z = dot(g_irradiance_b_transforms[2].xyzw, r2.xyzw);
  r7.w = dot(g_irradiance_b_transforms[3].xyzw, r2.xyzw);
  r6.z = dot(r7.xyzw, r2.xyzw);
  r3.xyz = r3.xyz * r3.www + g_light_stage_dir.xyz;
  r1.w = dot(r3.xyz, r3.xyz);
  r1.w = rsqrt(r1.w);
  r3.xyz = r3.xyz * r1.www;
  r1.w = saturate(dot(r2.xyz, g_light_stage_dir.xyz));
  r2.w = saturate(dot(r2.xyz, r3.xyz));
  r3.x = g_material_state_shininess.x * 112 + 16;
  r2.w = log2(r2.w);
  r2.w = r3.x * r2.w;
  r2.w = exp2(r2.w);
  r3.xyz = g_light_stage_diff.xyz * r1.www;
  r3.xyz = r6.xyz * g_light_env_stage_diffuse.xyz + r3.xyz;
  r6.xyz = g_light_stage_spec.xyz * r2.www;
  r6.w = 1;
  o6.xyzw = r6.xyzw * r4.xyzw;
  r3.w = 1;
  r3.xyzw = g_material_state_diffuse.xyzw * r3.xyzw;
  r3.xyzw = g_blend_color.xyzw * r3.xyzw;
  r4.xyzw = v8.xyzw + -v2.xyzw;
  r4.xyzw = g_morph_weight.xxxx * r4.xyzw + v2.xyzw;
  r4.xyzw = r4.xyzw * r3.xyzw;
  r3.xyzw = v2.xyzw * r3.xyzw;
  o5.xyzw = r5.yyyy ? r4.xyzw : r3.xyzw;
  if (1 == 0) r1.w = 0; else if (1+13 < 32) {   r1.w = (uint)g_skip_flags.x << (32-(1 + 13)); r1.w = (uint)r1.w >> (32-1);  } else r1.w = (uint)g_skip_flags.x >> 13;
  r3.xyz = -g_shadow_position[0].xyz + r1.xyz;
  r2.w = dot(r3.xyz, g_shadow_direction[0].xyz);
  r3.x = dot(r3.xyz, r3.xyz);
  r2.w = -r2.w * r2.w + r3.x;
  r3.xyz = -g_shadow_position[1].xyz + r1.xyz;
  r3.w = dot(r3.xyz, g_shadow_direction[1].xyz);
  r3.x = dot(r3.xyz, r3.xyz);
  r3.x = -r3.w * r3.w + r3.x;
  r2.w = cmp(g_shadow_param.x < r2.w);
  r3.x = cmp(g_shadow_param.x < r3.x);
  r2.w = r2.w ? r3.x : 0;
  r2.w = r2.w ? 0 : 1;
  o7.w = r1.w ? 1 : r2.w;
  r0.x = dot(g_worldview[2].xyzw, r0.xyzw);
  r0.y = 1;
  r0.x = dot(g_foward_z_projection_row2.zw, r0.xy);
  r0.y = (int)g_shader_flags.y & 3;
  r0.z = cmp((int)r0.y == 1);
  if (r0.z != 0) {
    r0.z = -g_fog_state_params.y + r0.x;
    r0.z = saturate(g_fog_state_params.w * r0.z);
    o3.w = g_fog_state_params.x * r0.z;
  } else {
    r0.z = cmp((int)r0.y == 2);
    if (r0.z != 0) {
      r0.x = -g_fog_state_params.y + r0.x;
      r0.x = saturate(g_fog_state_params.w * r0.x);
      r0.x = g_fog_state_params.x * r0.x;
      r0.z = -g_fog_height_params.y + -r1.y;
      r0.z = saturate(g_fog_height_params.w * r0.z);
      r0.z = g_fog_height_params.x * r0.z;
      o3.w = max(r0.x, r0.z);
    } else {
      r0.x = cmp((int)r0.y == 3);
      if (r0.x != 0) {
        r0.xy = r1.xz * float2(0.0625,-0.0625) + float2(0.5,0.5);
        r0.x = g_effect_texture.SampleLevel(g_effect_sampler_s, r0.xy, 0).x;
        r0.y = -g_fog_height_params.y + -r1.y;
        r0.y = saturate(-r0.y * g_fog_height_params.w + 1);
        r0.x = r0.x * 3 + 1;
        r0.z = cmp(0 < r0.x);
        r0.y = log2(r0.y);
        r0.x = r0.x * r0.y;
        r0.x = exp2(r0.x);
        r0.x = 1 + -r0.x;
        r0.x = g_fog_height_params.x * r0.x;
        o3.w = r0.z ? r0.x : 0;
      } else {
        o3.w = 0;
      }
    }
  }
  o4.w = 0;
  o1.xyz = r2.xyz;
  receiverBaseColor = ReceiverColorDecode(v2.xyz) * ReceiverColorDecode(g_material_state_diffuse.xyz) * ReceiverColorDecode(g_blend_color.xyz);
  return;
})RX"},
{0x6e6de865b689209cULL,11512,true,R"RX(// Sun Nov 29 18:04:27 2026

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

SamplerState g_effect_sampler_s : register(s14);
Texture2D<float4> g_effect_texture : register(t14);


//  declarations
#define cmp -



#ifndef RECEIVER_LINEAR_WORKING
#define RECEIVER_LINEAR_WORKING 0
#endif
float3 ReceiverColorDecode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),2.2);
#else
    return color;
#endif
}
float3 ReceiverColorEncode(float3 color) {
#if RECEIVER_LINEAR_WORKING
    return pow(max(color,0.0),1.0/2.2);
#else
    return color;
#endif
}
float4 ReceiverColorSample(float4 value) {
    return float4(ReceiverColorDecode(value.rgb),value.a);
}

void main(
  float4 v0 : POSITION0,
  float3 v1 : NORMAL0,
  float4 v2 : COLOR0,
  float4 v3 : TEXCOORD0,
  float4 v4 : TEXCOORD1,
  float4 v5 : TEXCOORD4,
  float4 v6 : POSITION1,
  float4 v7 : NORMAL1,
  float4 v8 : COLOR1,
  float4 v9 : TEXCOORD2,
  float4 v10 : TEXCOORD3,
  float4 v11 : TEXCOORD5,
  out float4 o0 : SV_POSITION0,
  out float3 o1 : NORMAL0,
  out float4 o2 : TEXCOORD0,
  out float4 o3 : TEXCOORD2,
  out float4 o4 : TEXCOORD3,
  out float4 o5 : COLOR0,
  out float4 o6 : COLOR1,
  out float4 o7 : COLOR2,
  out float3 receiverView : TEXCOORD8,
  out float3 receiverBaseColor : TEXCOORD9)
{
  float4 r0,r1,r2,r3,r4,r5,r6,r7,r8,r9;
  uint4 bitmask, uiDest;
  float4 fDest;

  r0.xyzw = v6.xyzw + -v0.xyzw;
  r0.xyzw = g_morph_weight.xxxx * r0.xyzw + v0.xyzw;
  r1.xyz = v7.xyz + -v1.xyz;
  r1.xyz = g_morph_weight.xxx * r1.xyz + v1.xyz;
  o0.x = dot(g_transforms[0].xyzw, r0.xyzw);
  o0.y = dot(g_transforms[1].xyzw, r0.xyzw);
  o0.z = dot(g_transforms[2].xyzw, r0.xyzw);
  o0.w = dot(g_transforms[3].xyzw, r0.xyzw);
  r2.x = dot(g_worlds[0].xyz, r1.xyz);
  r2.y = dot(g_worlds[1].xyz, r1.xyz);
  r2.z = dot(g_worlds[2].xyz, r1.xyz);
  r1.xy = v9.xy + -v3.xy;
  r1.xy = g_morph_weight.xx * r1.xy + v3.xy;
  r1.zw = float2(1,1);
  o2.x = dot(g_texcoord_transforms[0].xyw, r1.xyz);
  o2.y = dot(g_texcoord_transforms[1].xyw, r1.xyz);
  r1.xy = v10.xy + -v4.xy;
  r1.xy = g_morph_weight.xx * r1.xy + v4.xy;
  r1.z = 1;
  o2.z = dot(g_texcoord_transforms[2].xyw, r1.xyz);
  o2.w = dot(g_texcoord_transforms[3].xyw, r1.xyz);
  r1.x = dot(g_worlds[0].xyzw, r0.xyzw);
  r1.y = dot(g_worlds[1].xyzw, r0.xyzw);
  r1.z = dot(g_worlds[2].xyzw, r0.xyzw);
  r3.xyz = g_view_position.xyz + -r1.xyz;
  receiverView = r3.xyz;
  r3.w = dot(r3.xyz, r3.xyz);
  r3.w = rsqrt(r3.w);
  r4.xyz = r3.xyz * r3.www;
  r4.x = dot(r2.xyz, r4.xyz);
  r4.x = saturate(1 + -r4.x);
  r4.y = r4.x * r4.x;
  r4.y = r4.y * r4.y;
  r4.x = r4.x * r4.y;
  r4.y = g_fresnel_coefficients.x * r4.x;
  r5.xyz = r4.xxx * g_fresnel_coefficients.xxx + g_fresnel_coefficients.yyy;
  r5.w = r4.y * 10 + 1;
  r4.xyzw = g_material_state_specular.xyzw * r5.xyzw;
  if (1 == 0) r5.x = 0; else if (1+13 < 32) {   r5.x = (uint)g_shader_flags.w << (32-(1 + 13)); r5.x = (uint)r5.x >> (32-1);  } else r5.x = (uint)g_shader_flags.w >> 13;
  if (1 == 0) r5.y = 0; else if (1+24 < 32) {   r5.y = (uint)g_shader_flags.y << (32-(1 + 24)); r5.y = (uint)r5.y >> (32-1);  } else r5.y = (uint)g_shader_flags.y >> 24;
  r6.x = dot(g_self_shadow_receivers[0].xyzw, r1.xyzw);
  r6.y = dot(g_self_shadow_receivers[1].xyzw, r1.xyzw);
  r7.z = dot(g_self_shadow_receivers[2].xyzw, r1.xyzw);
  r8.x = dot(g_self_shadow_receivers[3].xyzw, r1.xyzw);
  r8.y = dot(g_self_shadow_receivers[4].xyzw, r1.xyzw);
  r9.z = dot(g_self_shadow_receivers[5].xyzw, r1.xyzw);
  r7.xy = g_shadow_param.yy * r6.xy;
  r9.xy = g_shadow_param.yy * r8.xy;
  o3.xyz = r5.xxx ? r7.xyz : float3(0,0,0);
  o4.xyz = r5.xxx ? r9.xyz : float3(0,0,0);
  r2.w = 1;
  r6.x = dot(g_irradiance_r_transforms[0].xyzw, r2.xyzw);
  r6.y = dot(g_irradiance_r_transforms[1].xyzw, r2.xyzw);
  r6.z = dot(g_irradiance_r_transforms[2].xyzw, r2.xyzw);
  r6.w = dot(g_irradiance_r_transforms[3].xyzw, r2.xyzw);
  r6.x = dot(r6.xyzw, r2.xyzw);
  r7.x = dot(g_irradiance_g_transforms[0].xyzw, r2.xyzw);
  r7.y = dot(g_irradiance_g_transforms[1].xyzw, )RX"
R"RX(r2.xyzw);
  r7.z = dot(g_irradiance_g_transforms[2].xyzw, r2.xyzw);
  r7.w = dot(g_irradiance_g_transforms[3].xyzw, r2.xyzw);
  r6.y = dot(r7.xyzw, r2.xyzw);
  r7.x = dot(g_irradiance_b_transforms[0].xyzw, r2.xyzw);
  r7.y = dot(g_irradiance_b_transforms[1].xyzw, r2.xyzw);
  r7.z = dot(g_irradiance_b_transforms[2].xyzw, r2.xyzw);
  r7.w = dot(g_irradiance_b_transforms[3].xyzw, r2.xyzw);
  r6.z = dot(r7.xyzw, r2.xyzw);
  r3.xyz = r3.xyz * r3.www + g_light_stage_dir.xyz;
  r1.w = dot(r3.xyz, r3.xyz);
  r1.w = rsqrt(r1.w);
  r3.xyz = r3.xyz * r1.www;
  r1.w = saturate(dot(r2.xyz, g_light_stage_dir.xyz));
  r2.w = saturate(dot(r2.xyz, r3.xyz));
  r3.x = g_material_state_shininess.x * 112 + 16;
  r2.w = log2(r2.w);
  r2.w = r3.x * r2.w;
  r2.w = exp2(r2.w);
  r3.xyz = g_light_stage_diff.xyz * r1.www;
  r3.xyz = r6.xyz * g_light_env_stage_diffuse.xyz + r3.xyz;
  r6.xyz = g_light_stage_spec.xyz * r2.www;
  r6.w = 1;
  o6.xyzw = r6.xyzw * r4.xyzw;
  r3.w = 1;
  r3.xyzw = g_material_state_diffuse.xyzw * r3.xyzw;
  r3.xyzw = g_blend_color.xyzw * r3.xyzw;
  r4.xyzw = v8.xyzw + -v2.xyzw;
  r4.xyzw = g_morph_weight.xxxx * r4.xyzw + v2.xyzw;
  r4.xyzw = r4.xyzw * r3.xyzw;
  r3.xyzw = v2.xyzw * r3.xyzw;
  o5.xyzw = r5.yyyy ? r4.xyzw : r3.xyzw;
  if (1 == 0) r1.w = 0; else if (1+13 < 32) {   r1.w = (uint)g_skip_flags.x << (32-(1 + 13)); r1.w = (uint)r1.w >> (32-1);  } else r1.w = (uint)g_skip_flags.x >> 13;
  r3.xyz = -g_shadow_position[0].xyz + r1.xyz;
  r2.w = dot(r3.xyz, g_shadow_direction[0].xyz);
  r3.x = dot(r3.xyz, r3.xyz);
  r2.w = -r2.w * r2.w + r3.x;
  r3.xyz = -g_shadow_position[1].xyz + r1.xyz;
  r3.w = dot(r3.xyz, g_shadow_direction[1].xyz);
  r3.x = dot(r3.xyz, r3.xyz);
  r3.x = -r3.w * r3.w + r3.x;
  r2.w = cmp(g_shadow_param.x < r2.w);
  r3.x = cmp(g_shadow_param.x < r3.x);
  r2.w = r2.w ? r3.x : 0;
  r2.w = r2.w ? 0 : 1;
  o7.w = r1.w ? 1 : r2.w;
  r0.x = dot(g_worldview[2].xyzw, r0.xyzw);
  r0.y = 1;
  r0.x = dot(g_foward_z_projection_row2.zw, r0.xy);
  r0.y = (int)g_shader_flags.y & 3;
  r0.z = cmp((int)r0.y == 1);
  if (r0.z != 0) {
    r0.z = -g_fog_state_params.y + r0.x;
    r0.z = saturate(g_fog_state_params.w * r0.z);
    o3.w = g_fog_state_params.x * r0.z;
  } else {
    r0.z = cmp((int)r0.y == 2);
    if (r0.z != 0) {
      r0.x = -g_fog_state_params.y + r0.x;
      r0.x = saturate(g_fog_state_params.w * r0.x);
      r0.x = g_fog_state_params.x * r0.x;
      r0.z = -g_fog_height_params.y + -r1.y;
      r0.z = saturate(g_fog_height_params.w * r0.z);
      r0.z = g_fog_height_params.x * r0.z;
      o3.w = max(r0.x, r0.z);
    } else {
      r0.x = cmp((int)r0.y == 3);
      if (r0.x != 0) {
        r0.xy = r1.xz * float2(0.0625,-0.0625) + float2(0.5,0.5);
        r0.x = g_effect_texture.SampleLevel(g_effect_sampler_s, r0.xy, 0).x;
        r0.y = -g_fog_height_params.y + -r1.y;
        r0.y = saturate(-r0.y * g_fog_height_params.w + 1);
        r0.x = r0.x * 3 + 1;
        r0.z = cmp(0 < r0.x);
        r0.y = log2(r0.y);
        r0.x = r0.x * r0.y;
        r0.x = exp2(r0.x);
        r0.x = 1 + -r0.x;
        r0.x = g_fog_height_params.x * r0.x;
        o3.w = r0.z ? r0.x : 0;
      } else {
        o3.w = 0;
      }
    }
  }
  o4.w = 0;
  o1.xyz = r2.xyz;
  receiverBaseColor = ReceiverColorDecode(v2.xyz) * ReceiverColorDecode(g_material_state_diffuse.xyz) * ReceiverColorDecode(g_blend_color.xyz);
  return;
})RX"},
{0xdd662c6fdd8234f2ULL,10188,false,R"RX(// Sun Nov 29 18:04:27 2026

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
SamplerState g_samplers_1__s : register(s1);
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_envmap_sampler_s : register(s5);
SamplerState g_reflect_sampler_s : register(s15);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_1_ : register(t1);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
TextureCube<float4> g_envmap_texture : register(t5);
Texture2D<float4> g_reflect_texture : register(t15);


//  declarations
#define cmp -



#ifndef RECEIVER_F0
#define RECEIVER_F0 0.04
#define RECEIVER_STRENGTH 1.0
#define RECEIVER_ROUGHNESS 1.0
#endif
float ReceiverFresnel(float facing) {
    return saturate(g_fresnel_coefficients.y + g_fresnel_coefficients.x * pow(1.0 - saturate(abs(facing)), 5.0));
}
#ifndef RECEIVER_PROBE_RADIUS
#define RECEIVER_PROBE_RADIUS 0.0
#define RECEIVER_PROBE_X 0.0
#define RECEIVER_PROBE_Y 0.0
#define RECEIVER_PROBE_Z 0.0
#endif
float ReceiverEnvironmentFresnel(float facing) {
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float angle = roughness * (0.0175-1.5708);
    float phase = frac(abs(angle*0.1592+0.25));
    return saturate(ReceiverFresnel(facing)*(1.0-cos(6.2832*phase)));
}
float3 ReceiverProbeDirection(float3 position, float3 direction) {
    if (RECEIVER_PROBE_RADIUS <= 0.0) return direction;
    float3 ray = normalize(direction);
    float3 offset = position-float3(RECEIVER_PROBE_X,RECEIVER_PROBE_Y,RECEIVER_PROBE_Z);
    float projection = dot(offset,ray);
    float discriminant = projection*projection + RECEIVER_PROBE_RADIUS*RECEIVER_PROBE_RADIUS - dot(offset,offset);
    if (discriminant < 0.0) return direction;
    float distance = -projection+sqrt(discriminant);
    if (distance <= 0.0) return direction;
    float3 corrected = offset+distance*ray;
    return dot(corrected,corrected)>1e-12 ? normalize(corrected) : direction;
}
float3 ReceiverDirectSpecular(float3 normal, float3 view) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return g_light_stage_spec.xyz * g_material_state_specular.xyz * ReceiverFresnel(vh) * lobe;
}
float3 ReceiverMappedSpecular(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return g_light_stage_spec.xyz * saturate(sp)RX"
R"RX(ecularReflectance * ReceiverFresnel(vh)) * lobe;
}
float3 ReceiverDiffuseLighting(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal), v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float3 halfVector = v+l;
    float halfLength2 = dot(halfVector,halfVector);
    float vh = halfLength2>1e-12 ? dot(v,halfVector*rsqrt(halfLength2)) : 0.0;
    float3 directEnergy = 1.0-saturate(specularReflectance*ReceiverFresnel(vh));
    float ambientEnergy = 1.0-ReceiverEnvironmentFresnel(dot(n,v));
    float4 q = float4(n,1.0);
    float3 irradiance;
    irradiance.r = dot(float4(dot(g_irradiance_r_transforms[0],q),dot(g_irradiance_r_transforms[1],q),dot(g_irradiance_r_transforms[2],q),dot(g_irradiance_r_transforms[3],q)),q);
    irradiance.g = dot(float4(dot(g_irradiance_g_transforms[0],q),dot(g_irradiance_g_transforms[1],q),dot(g_irradiance_g_transforms[2],q),dot(g_irradiance_g_transforms[3],q)),q);
    irradiance.b = dot(float4(dot(g_irradiance_b_transforms[0],q),dot(g_irradiance_b_transforms[1],q),dot(g_irradiance_b_transforms[2],q),dot(g_irradiance_b_transforms[3],q)),q);
    // Native SH coefficients already encode the diffuse convolution.
    float3 ambient = max(irradiance*g_light_env_stage_diffuse.xyz,0.0)*ambientEnergy;
    // MM+ stage diffuse is authored as the Lambert-lit color coefficient.
    // Convert it to incident radiance before applying the normalized BRDF.
    float3 incidentRadiance = g_light_stage_diff.xyz * 3.141592653589793;
    float3 direct = incidentRadiance * max(dot(n,l),0.0)*directEnergy/3.141592653589793;
    return ambient+direct;
}
float4 ReceiverSample(float2 uv) {
    uint width,height,levels;
    g_reflect_texture.GetDimensions(0,width,height,levels);
    float roughness = saturate(1.0 - g_material_state_shininess.x);
    float lod = min(float(levels - 1), 6.0 * roughness * RECEIVER_ROUGHNESS);
    return g_reflect_texture.SampleLevel(g_reflect_sampler_s,uv,lod);
}


float3 ReceiverEnvironmentDecoded(float3 direction) {
    uint w,h,levels;
    g_envmap_texture.GetDimensions(0,w,h,levels);
    float lod = min(float(levels-1),6.0*saturate(1.0-g_material_state_shininess.x)*RECEIVER_ROUGHNESS);
    float lower = floor(lod), upper = min(lower+1.0,float(levels-1));
    float4 a = g_envmap_texture.SampleLevel(g_envmap_sampler_s,direction,lower);
    float3 decoded = a.rgb*a.a;
    if (upper>lower) {
        float4 b = g_envmap_texture.SampleLevel(g_envmap_sampler_s,direction,upper);
        decoded = lerp(decoded,b.rgb*b.a,lod-lower);
    }
    return decoded;
}

void main(
  float4 v0 : SV_POSITION0,
  float3 v1 : NORMAL0,
  float w1 : TEXCOORD2,
  float3 v2 : TANGENT0,
  float3 v3 : BINORMAL0,
  float4 v4 : TEXCOORD0,
  float3 v5 : TEXCOORD1,
  float4 v6 : COLOR0,
  float4 v7 : COLOR1,
  out float4 o0 : SV_Target0,
  out float4 o1 : SV_Target1)
{
  float4 r0,r1,r2,r3,r4;
  float receiverCoverage = 0.0;
  float3 receiverSpecMask = 1.0;
  uint4 bitmask, uiDest;
  float4 fDest;

  if (2 == 0) r0.x = 0; else if (2+2 < 32) {   r0.x = (uint)g_shader_flags.w << (32-(2 + 2)); r0.x = (uint)r0.x >> (32-2);  } else r0.x = (uint)g_shader_flags.w >> 2;
  if (1 == 0) r0.y = 0; else if (1+8 < 32) {   r0.y = (uint)g_shader_flags.w << (32-(1 + 8)); r0.y = (uint)r0.y >> (32-1);  } else r0.y = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r0.z = 0; else if (1+10 < 32) {   r0.z = (uint)g_shader_flags.w << (32-(1 + 10)); r0.z = (uint)r0.z >> (32-1);  } else r0.z = (uint)g_shader_flags.w >> 10;
  if (1 == 0) r0.w = 0; else if (1+4 < 32) {   r0.w = (uint)g_shader_flags.w << (32-(1 + 4)); r0.w = (uint)r0.w >> (32-1);  } else r0.w = (uint)g_shader_flags.w >> 4;
  r0.yzw = cmp((int3)r0.yzw == int3(1,1,1));
  if (r0.x == 0) {
    r1.xyz = v6.xyz;
    o0.w = v6.w;
  } else {
    r2.x = cmp((int)r0.x == 1);
    if (r2.x != 0) {
      r2.xyzw = g_textures_0_.Sample(g_samplers_0__s, v4.xy).xyzw;
      r1.xyzw = v6.xyzw * r2.xyzw;
      o0.w = r1.w;
    } else {
      r0.x = cmp((int)r0.x == 2);
      if (r0.x != 0) {
        r2.xyzw = g_textures_0_.Sample(g_samplers_0__s, v4.xy).xyzw;
        r3.xyzw = g_textures_1_.Sample(g_samplers_1__s, v4.zw).xyzw;
        r3.xyz = r3.xyz + -r2.xyz;
        r2.xyz = r3.www * r3.xyz + r2.xyz;
        r1.xyzw = v6.xyzw * r2.xyzw;
        o0.w = r1.w;
      } else {
        r1.xyz = float3(0,0,0);
        o0.w = 0;
      }
    }
  }
  if (r0.y != 0) {
    r0.xy = g_textures_2_.Sample(g_samplers_2__s, v4.xy).xy;
    r2.xy = r0.xy * float2(2,2) + float2(-1,-1);
    r2.z = 0.150000006 * v7.w;
    r0.x = dot(r2.xyz, r2.xyz);
    r0.x = rsqrt(r0.x);
    r0.xy = r2.xy * r0.xx;
    r2.xyz = v2.xyz * r0.xxx + v1.xyz;
    r2.xyz = v3.xyz * r0.yyy + r2.xyz;
    r1.w = dot(r2.xyz, r2.xyz);
    r1.w = rsqrt(r1.w);
    r2.xyz = r2.xyz * r1.www;
  } else {
    r1.w = dot(v1.xyz, v1.xyz);
    r1.w = rsqrt(r1.w);
    r2.xyz = v1.xyz * r1.www;
    r0.xy = float2(0,0);
  }
  if (r0.z != 0) {
    r0.xy = g_reflect_uv_scale.xy * r0.xy;
    r0.xy = float2(1,-1) * r0.xy;
    r0.xy = v0.xy * g_framebuffer_size.zw + r0.xy;
    r0.xy = g_npr_param[7].xx * r0.xy;
    float4 receiverSample = ReceiverSample(r0.xy);
    receiverCoverage = saturate(receiverSample.a);
    r0.xyz = receiverSample.xyz * receiverCoverage;
  } else {
    r0.xyz = float3(0,0,0);
  }
  r1.w = dot(v5.xyz, v5.xyz);
  r1.w = rsqrt(r1.w);
  r3.xyz = v5.xyz * r1.www;
  if (r0.w != 0) {
    r0.w = dot(r3.xyz, r2.xyz);
    r0.w = r0.w + r0.w;
    r4.xyz = r2.xyz * -r0.www + r3.xyz;
    r4.xyz = -r4.xyz;
    r4.xyz = ReceiverProbeDirection(g_view_position.xyz-v5.xyz, r4.xyz);
    r4.xyzw = float4(ReceiverEnvironmentDecoded(r4.xyz),1.0);
    r0.w = g_intensity.x * r4.w;
    r0.w = 25.5 * r0.w;
    r0.xyz = r4.xyz * r0.www * (1.0 - receiverCoverage) + r0.xyz;
  }
  if (1 == 0) r0.w = 0; else if (1+14 < 32) {   r0.w = (uint)g_shader_flags.w << (32-(1 + 14)); r0.w = (uint)r0.w >> (32-1);  } else r0.w = (uint)g_shader_flags.w >> 14;
  r0.w = cmp((int)r0.w == 1);
  if (r0.w != 0) {
    r4.xyz = g_textures_3_.Sample(g_samplers_3__s, v4.xy).xyz;
    receiverSpecMask = r4.xyz;
    r0.xyz = r4.xyz * r0.xyz;
  }
  r0.xyz = g_material_state_specular.xyz * r0.xyz;
  r0.w = dot(r2.xyz, r3.xyz);
  r0.w = saturate(1 + -r0.w);
  r1.w = r0.w * r0.w;
  r1.w = r1.w * r1.w;
  r0.w = r1.w * r0.w;
  r0.w = ReceiverEnvironmentFresnel(dot(r2.xyz,r3.xyz));
  r0.w = saturate(g_material_state_specular.w * RECEIVER_STRENGTH * r0.w);
  r1.w = (int)g_shader_flags.y & 3;
  r1.w = cmp((int)r1.w == 1);
  r0.xyz = r0.xyz * r0.www + r1.xyz * (1.0 - r0.w) + ReceiverDirectSpecular(r2.xyz, r3.xyz) * receiverSpecMask;
  r1.xyz = g_fog_depth_color.xyz + -r0.xyz;
  r1.xyz = w1.xxx * r1.xyz + r0.xyz;
  o0.xyz = r1.www ? r1.xyz : r0.xyz;
  o1.xyzw = float4(0,0,0,0);
  return;
})RX"},
{0xdd662c6fdd8234f2ULL,10188,false,R"RX(// Sun Nov 29 18:04:27 2026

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
SamplerState g_samplers_1__s : register(s1);
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_envmap_sampler_s : register(s5);
SamplerState g_reflect_sampler_s : register(s15);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_1_ : register(t1);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
TextureCube<float4> g_envmap_texture : register(t5);
Texture2D<float4> g_reflect_texture : register(t15);


//  declarations
#define cmp -



#ifndef RECEIVER_F0
#define RECEIVER_F0 0.04
#define RECEIVER_STRENGTH 1.0
#define RECEIVER_ROUGHNESS 1.0
#endif
float ReceiverFresnel(float facing) {
    return saturate(g_fresnel_coefficients.y + g_fresnel_coefficients.x * pow(1.0 - saturate(abs(facing)), 5.0));
}
#ifndef RECEIVER_PROBE_RADIUS
#define RECEIVER_PROBE_RADIUS 0.0
#define RECEIVER_PROBE_X 0.0
#define RECEIVER_PROBE_Y 0.0
#define RECEIVER_PROBE_Z 0.0
#endif
float ReceiverEnvironmentFresnel(float facing) {
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float angle = roughness * (0.0175-1.5708);
    float phase = frac(abs(angle*0.1592+0.25));
    return saturate(ReceiverFresnel(facing)*(1.0-cos(6.2832*phase)));
}
float3 ReceiverProbeDirection(float3 position, float3 direction) {
    if (RECEIVER_PROBE_RADIUS <= 0.0) return direction;
    float3 ray = normalize(direction);
    float3 offset = position-float3(RECEIVER_PROBE_X,RECEIVER_PROBE_Y,RECEIVER_PROBE_Z);
    float projection = dot(offset,ray);
    float discriminant = projection*projection + RECEIVER_PROBE_RADIUS*RECEIVER_PROBE_RADIUS - dot(offset,offset);
    if (discriminant < 0.0) return direction;
    float distance = -projection+sqrt(discriminant);
    if (distance <= 0.0) return direction;
    float3 corrected = offset+distance*ray;
    return dot(corrected,corrected)>1e-12 ? normalize(corrected) : direction;
}
float3 ReceiverDirectSpecular(float3 normal, float3 view) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return g_light_stage_spec.xyz * g_material_state_specular.xyz * ReceiverFresnel(vh) * lobe;
}
float3 ReceiverMappedSpecular(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return g_light_stage_spec.xyz * saturate(sp)RX"
R"RX(ecularReflectance * ReceiverFresnel(vh)) * lobe;
}
float3 ReceiverDiffuseLighting(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal), v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float3 halfVector = v+l;
    float halfLength2 = dot(halfVector,halfVector);
    float vh = halfLength2>1e-12 ? dot(v,halfVector*rsqrt(halfLength2)) : 0.0;
    float3 directEnergy = 1.0-saturate(specularReflectance*ReceiverFresnel(vh));
    float ambientEnergy = 1.0-ReceiverEnvironmentFresnel(dot(n,v));
    float4 q = float4(n,1.0);
    float3 irradiance;
    irradiance.r = dot(float4(dot(g_irradiance_r_transforms[0],q),dot(g_irradiance_r_transforms[1],q),dot(g_irradiance_r_transforms[2],q),dot(g_irradiance_r_transforms[3],q)),q);
    irradiance.g = dot(float4(dot(g_irradiance_g_transforms[0],q),dot(g_irradiance_g_transforms[1],q),dot(g_irradiance_g_transforms[2],q),dot(g_irradiance_g_transforms[3],q)),q);
    irradiance.b = dot(float4(dot(g_irradiance_b_transforms[0],q),dot(g_irradiance_b_transforms[1],q),dot(g_irradiance_b_transforms[2],q),dot(g_irradiance_b_transforms[3],q)),q);
    // Native SH coefficients already encode the diffuse convolution.
    float3 ambient = max(irradiance*g_light_env_stage_diffuse.xyz,0.0)*ambientEnergy;
    // MM+ stage diffuse is authored as the Lambert-lit color coefficient.
    // Convert it to incident radiance before applying the normalized BRDF.
    float3 incidentRadiance = g_light_stage_diff.xyz * 3.141592653589793;
    float3 direct = incidentRadiance * max(dot(n,l),0.0)*directEnergy/3.141592653589793;
    return ambient+direct;
}
float4 ReceiverSample(float2 uv) {
    uint width,height,levels;
    g_reflect_texture.GetDimensions(0,width,height,levels);
    float roughness = saturate(1.0 - g_material_state_shininess.x);
    float lod = min(float(levels - 1), 6.0 * roughness * RECEIVER_ROUGHNESS);
    return g_reflect_texture.SampleLevel(g_reflect_sampler_s,uv,lod);
}


float3 ReceiverEnvironmentDecoded(float3 direction) {
    uint w,h,levels;
    g_envmap_texture.GetDimensions(0,w,h,levels);
    float lod = min(float(levels-1),6.0*saturate(1.0-g_material_state_shininess.x)*RECEIVER_ROUGHNESS);
    float lower = floor(lod), upper = min(lower+1.0,float(levels-1));
    float4 a = g_envmap_texture.SampleLevel(g_envmap_sampler_s,direction,lower);
    float3 decoded = a.rgb*a.a;
    if (upper>lower) {
        float4 b = g_envmap_texture.SampleLevel(g_envmap_sampler_s,direction,upper);
        decoded = lerp(decoded,b.rgb*b.a,lod-lower);
    }
    return decoded;
}

void main(
  float4 v0 : SV_POSITION0,
  float3 v1 : NORMAL0,
  float w1 : TEXCOORD2,
  float3 v2 : TANGENT0,
  float3 v3 : BINORMAL0,
  float4 v4 : TEXCOORD0,
  float3 v5 : TEXCOORD1,
  float4 v6 : COLOR0,
  float4 v7 : COLOR1,
  out float4 o0 : SV_Target0,
  out float4 o1 : SV_Target1)
{
  float4 r0,r1,r2,r3,r4;
  float receiverCoverage = 0.0;
  float3 receiverSpecMask = 1.0;
  uint4 bitmask, uiDest;
  float4 fDest;

  if (2 == 0) r0.x = 0; else if (2+2 < 32) {   r0.x = (uint)g_shader_flags.w << (32-(2 + 2)); r0.x = (uint)r0.x >> (32-2);  } else r0.x = (uint)g_shader_flags.w >> 2;
  if (1 == 0) r0.y = 0; else if (1+8 < 32) {   r0.y = (uint)g_shader_flags.w << (32-(1 + 8)); r0.y = (uint)r0.y >> (32-1);  } else r0.y = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r0.z = 0; else if (1+10 < 32) {   r0.z = (uint)g_shader_flags.w << (32-(1 + 10)); r0.z = (uint)r0.z >> (32-1);  } else r0.z = (uint)g_shader_flags.w >> 10;
  if (1 == 0) r0.w = 0; else if (1+4 < 32) {   r0.w = (uint)g_shader_flags.w << (32-(1 + 4)); r0.w = (uint)r0.w >> (32-1);  } else r0.w = (uint)g_shader_flags.w >> 4;
  r0.yzw = cmp((int3)r0.yzw == int3(1,1,1));
  if (r0.x == 0) {
    r1.xyz = v6.xyz;
    o0.w = v6.w;
  } else {
    r2.x = cmp((int)r0.x == 1);
    if (r2.x != 0) {
      r2.xyzw = g_textures_0_.Sample(g_samplers_0__s, v4.xy).xyzw;
      r1.xyzw = v6.xyzw * r2.xyzw;
      o0.w = r1.w;
    } else {
      r0.x = cmp((int)r0.x == 2);
      if (r0.x != 0) {
        r2.xyzw = g_textures_0_.Sample(g_samplers_0__s, v4.xy).xyzw;
        r3.xyzw = g_textures_1_.Sample(g_samplers_1__s, v4.zw).xyzw;
        r3.xyz = r3.xyz + -r2.xyz;
        r2.xyz = r3.www * r3.xyz + r2.xyz;
        r1.xyzw = v6.xyzw * r2.xyzw;
        o0.w = r1.w;
      } else {
        r1.xyz = float3(0,0,0);
        o0.w = 0;
      }
    }
  }
  if (r0.y != 0) {
    r0.xy = g_textures_2_.Sample(g_samplers_2__s, v4.xy).xy;
    r2.xy = r0.xy * float2(2,2) + float2(-1,-1);
    r2.z = 0.150000006 * v7.w;
    r0.x = dot(r2.xyz, r2.xyz);
    r0.x = rsqrt(r0.x);
    r0.xy = r2.xy * r0.xx;
    r2.xyz = v2.xyz * r0.xxx + v1.xyz;
    r2.xyz = v3.xyz * r0.yyy + r2.xyz;
    r1.w = dot(r2.xyz, r2.xyz);
    r1.w = rsqrt(r1.w);
    r2.xyz = r2.xyz * r1.www;
  } else {
    r1.w = dot(v1.xyz, v1.xyz);
    r1.w = rsqrt(r1.w);
    r2.xyz = v1.xyz * r1.www;
    r0.xy = float2(0,0);
  }
  if (r0.z != 0) {
    r0.xy = g_reflect_uv_scale.xy * r0.xy;
    r0.xy = float2(1,-1) * r0.xy;
    r0.xy = v0.xy * g_framebuffer_size.zw + r0.xy;
    r0.xy = g_npr_param[7].xx * r0.xy;
    float4 receiverSample = ReceiverSample(r0.xy);
    receiverCoverage = saturate(receiverSample.a);
    r0.xyz = receiverSample.xyz * receiverCoverage;
  } else {
    r0.xyz = float3(0,0,0);
  }
  r1.w = dot(v5.xyz, v5.xyz);
  r1.w = rsqrt(r1.w);
  r3.xyz = v5.xyz * r1.www;
  if (r0.w != 0) {
    r0.w = dot(r3.xyz, r2.xyz);
    r0.w = r0.w + r0.w;
    r4.xyz = r2.xyz * -r0.www + r3.xyz;
    r4.xyz = -r4.xyz;
    r4.xyz = ReceiverProbeDirection(g_view_position.xyz-v5.xyz, r4.xyz);
    r4.xyzw = float4(ReceiverEnvironmentDecoded(r4.xyz),1.0);
    r0.w = g_intensity.x * r4.w;
    r0.w = 25.5 * r0.w;
    r0.xyz = r4.xyz * r0.www * (1.0 - receiverCoverage) + r0.xyz;
  }
  if (1 == 0) r0.w = 0; else if (1+14 < 32) {   r0.w = (uint)g_shader_flags.w << (32-(1 + 14)); r0.w = (uint)r0.w >> (32-1);  } else r0.w = (uint)g_shader_flags.w >> 14;
  r0.w = cmp((int)r0.w == 1);
  if (r0.w != 0) {
    r4.xyz = g_textures_3_.Sample(g_samplers_3__s, v4.xy).xyz;
    receiverSpecMask = r4.xyz;
    r0.xyz = r4.xyz * r0.xyz;
  }
  r0.xyz = g_material_state_specular.xyz * r0.xyz;
  r0.w = dot(r2.xyz, r3.xyz);
  r0.w = saturate(1 + -r0.w);
  r1.w = r0.w * r0.w;
  r1.w = r1.w * r1.w;
  r0.w = r1.w * r0.w;
  r0.w = ReceiverEnvironmentFresnel(dot(r2.xyz,r3.xyz));
  r0.w = saturate(g_material_state_specular.w * RECEIVER_STRENGTH * r0.w);
  r1.w = (int)g_shader_flags.y & 3;
  r1.w = cmp((int)r1.w == 1);
  r0.xyz = r0.xyz * r0.www + r1.xyz * (1.0 - r0.w) + ReceiverDirectSpecular(r2.xyz, r3.xyz) * receiverSpecMask;
  r1.xyz = g_fog_depth_color.xyz + -r0.xyz;
  r1.xyz = w1.xxx * r1.xyz + r0.xyz;
  o0.xyz = r1.www ? r1.xyz : r0.xyz;
  o1.xyzw = float4(0,0,0,0);
  return;
})RX"},
{0x1028c2ed7a8c2f00ULL,10120,false,R"RX(// Sun Nov 29 18:04:27 2026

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
SamplerState g_samplers_1__s : register(s1);
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_envmap_sampler_s : register(s5);
SamplerState g_reflect_sampler_s : register(s15);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_1_ : register(t1);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
TextureCube<float4> g_envmap_texture : register(t5);
Texture2D<float4> g_reflect_texture : register(t15);


//  declarations
#define cmp -



#ifndef RECEIVER_F0
#define RECEIVER_F0 0.04
#define RECEIVER_STRENGTH 1.0
#define RECEIVER_ROUGHNESS 1.0
#endif
float ReceiverFresnel(float facing) {
    return saturate(g_fresnel_coefficients.y + g_fresnel_coefficients.x * pow(1.0 - saturate(abs(facing)), 5.0));
}
#ifndef RECEIVER_PROBE_RADIUS
#define RECEIVER_PROBE_RADIUS 0.0
#define RECEIVER_PROBE_X 0.0
#define RECEIVER_PROBE_Y 0.0
#define RECEIVER_PROBE_Z 0.0
#endif
float ReceiverEnvironmentFresnel(float facing) {
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float angle = roughness * (0.0175-1.5708);
    float phase = frac(abs(angle*0.1592+0.25));
    return saturate(ReceiverFresnel(facing)*(1.0-cos(6.2832*phase)));
}
float3 ReceiverProbeDirection(float3 position, float3 direction) {
    if (RECEIVER_PROBE_RADIUS <= 0.0) return direction;
    float3 ray = normalize(direction);
    float3 offset = position-float3(RECEIVER_PROBE_X,RECEIVER_PROBE_Y,RECEIVER_PROBE_Z);
    float projection = dot(offset,ray);
    float discriminant = projection*projection + RECEIVER_PROBE_RADIUS*RECEIVER_PROBE_RADIUS - dot(offset,offset);
    if (discriminant < 0.0) return direction;
    float distance = -projection+sqrt(discriminant);
    if (distance <= 0.0) return direction;
    float3 corrected = offset+distance*ray;
    return dot(corrected,corrected)>1e-12 ? normalize(corrected) : direction;
}
float3 ReceiverDirectSpecular(float3 normal, float3 view) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return g_light_stage_spec.xyz * g_material_state_specular.xyz * ReceiverFresnel(vh) * lobe;
}
float3 ReceiverMappedSpecular(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return g_light_stage_spec.xyz * saturate(sp)RX"
R"RX(ecularReflectance * ReceiverFresnel(vh)) * lobe;
}
float3 ReceiverDiffuseLighting(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal), v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float3 halfVector = v+l;
    float halfLength2 = dot(halfVector,halfVector);
    float vh = halfLength2>1e-12 ? dot(v,halfVector*rsqrt(halfLength2)) : 0.0;
    float3 directEnergy = 1.0-saturate(specularReflectance*ReceiverFresnel(vh));
    float ambientEnergy = 1.0-ReceiverEnvironmentFresnel(dot(n,v));
    float4 q = float4(n,1.0);
    float3 irradiance;
    irradiance.r = dot(float4(dot(g_irradiance_r_transforms[0],q),dot(g_irradiance_r_transforms[1],q),dot(g_irradiance_r_transforms[2],q),dot(g_irradiance_r_transforms[3],q)),q);
    irradiance.g = dot(float4(dot(g_irradiance_g_transforms[0],q),dot(g_irradiance_g_transforms[1],q),dot(g_irradiance_g_transforms[2],q),dot(g_irradiance_g_transforms[3],q)),q);
    irradiance.b = dot(float4(dot(g_irradiance_b_transforms[0],q),dot(g_irradiance_b_transforms[1],q),dot(g_irradiance_b_transforms[2],q),dot(g_irradiance_b_transforms[3],q)),q);
    // Native SH coefficients already encode the diffuse convolution.
    float3 ambient = max(irradiance*g_light_env_stage_diffuse.xyz,0.0)*ambientEnergy;
    // MM+ stage diffuse is authored as the Lambert-lit color coefficient.
    // Convert it to incident radiance before applying the normalized BRDF.
    float3 incidentRadiance = g_light_stage_diff.xyz * 3.141592653589793;
    float3 direct = incidentRadiance * max(dot(n,l),0.0)*directEnergy/3.141592653589793;
    return ambient+direct;
}
float4 ReceiverSample(float2 uv) {
    uint width,height,levels;
    g_reflect_texture.GetDimensions(0,width,height,levels);
    float roughness = saturate(1.0 - g_material_state_shininess.x);
    float lod = min(float(levels - 1), 6.0 * roughness * RECEIVER_ROUGHNESS);
    return g_reflect_texture.SampleLevel(g_reflect_sampler_s,uv,lod);
}


float3 ReceiverEnvironmentDecoded(float3 direction) {
    uint w,h,levels;
    g_envmap_texture.GetDimensions(0,w,h,levels);
    float lod = min(float(levels-1),6.0*saturate(1.0-g_material_state_shininess.x)*RECEIVER_ROUGHNESS);
    float lower = floor(lod), upper = min(lower+1.0,float(levels-1));
    float4 a = g_envmap_texture.SampleLevel(g_envmap_sampler_s,direction,lower);
    float3 decoded = a.rgb*a.a;
    if (upper>lower) {
        float4 b = g_envmap_texture.SampleLevel(g_envmap_sampler_s,direction,upper);
        decoded = lerp(decoded,b.rgb*b.a,lod-lower);
    }
    return decoded;
}

void main(
  float4 v0 : SV_POSITION0,
  float3 v1 : NORMAL0,
  float w1 : TEXCOORD2,
  float3 v2 : TANGENT0,
  float3 v3 : BINORMAL0,
  float4 v4 : TEXCOORD0,
  float3 v5 : TEXCOORD1,
  float4 v6 : COLOR0,
  float4 v7 : COLOR1,
  out float4 o0 : SV_Target0)
{
  float4 r0,r1,r2,r3,r4;
  float receiverCoverage = 0.0;
  float3 receiverSpecMask = 1.0;
  uint4 bitmask, uiDest;
  float4 fDest;

  if (2 == 0) r0.x = 0; else if (2+2 < 32) {   r0.x = (uint)g_shader_flags.w << (32-(2 + 2)); r0.x = (uint)r0.x >> (32-2);  } else r0.x = (uint)g_shader_flags.w >> 2;
  if (1 == 0) r0.y = 0; else if (1+8 < 32) {   r0.y = (uint)g_shader_flags.w << (32-(1 + 8)); r0.y = (uint)r0.y >> (32-1);  } else r0.y = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r0.z = 0; else if (1+10 < 32) {   r0.z = (uint)g_shader_flags.w << (32-(1 + 10)); r0.z = (uint)r0.z >> (32-1);  } else r0.z = (uint)g_shader_flags.w >> 10;
  if (1 == 0) r0.w = 0; else if (1+4 < 32) {   r0.w = (uint)g_shader_flags.w << (32-(1 + 4)); r0.w = (uint)r0.w >> (32-1);  } else r0.w = (uint)g_shader_flags.w >> 4;
  r0.yzw = cmp((int3)r0.yzw == int3(1,1,1));
  if (r0.x == 0) {
    r1.xyz = v6.xyz;
    o0.w = v6.w;
  } else {
    r2.x = cmp((int)r0.x == 1);
    if (r2.x != 0) {
      r2.xyzw = g_textures_0_.Sample(g_samplers_0__s, v4.xy).xyzw;
      r1.xyzw = v6.xyzw * r2.xyzw;
      o0.w = r1.w;
    } else {
      r0.x = cmp((int)r0.x == 2);
      if (r0.x != 0) {
        r2.xyzw = g_textures_0_.Sample(g_samplers_0__s, v4.xy).xyzw;
        r3.xyzw = g_textures_1_.Sample(g_samplers_1__s, v4.zw).xyzw;
        r3.xyz = r3.xyz + -r2.xyz;
        r2.xyz = r3.www * r3.xyz + r2.xyz;
        r1.xyzw = v6.xyzw * r2.xyzw;
        o0.w = r1.w;
      } else {
        r1.xyz = float3(0,0,0);
        o0.w = 0;
      }
    }
  }
  if (r0.y != 0) {
    r0.xy = g_textures_2_.Sample(g_samplers_2__s, v4.xy).xy;
    r2.xy = r0.xy * float2(2,2) + float2(-1,-1);
    r2.z = 0.150000006 * v7.w;
    r0.x = dot(r2.xyz, r2.xyz);
    r0.x = rsqrt(r0.x);
    r0.xy = r2.xy * r0.xx;
    r2.xyz = v2.xyz * r0.xxx + v1.xyz;
    r2.xyz = v3.xyz * r0.yyy + r2.xyz;
    r1.w = dot(r2.xyz, r2.xyz);
    r1.w = rsqrt(r1.w);
    r2.xyz = r2.xyz * r1.www;
  } else {
    r1.w = dot(v1.xyz, v1.xyz);
    r1.w = rsqrt(r1.w);
    r2.xyz = v1.xyz * r1.www;
    r0.xy = float2(0,0);
  }
  if (r0.z != 0) {
    r0.xy = g_reflect_uv_scale.xy * r0.xy;
    r0.xy = float2(1,-1) * r0.xy;
    r0.xy = v0.xy * g_framebuffer_size.zw + r0.xy;
    r0.xy = g_npr_param[7].xx * r0.xy;
    float4 receiverSample = ReceiverSample(r0.xy);
    receiverCoverage = saturate(receiverSample.a);
    r0.xyz = receiverSample.xyz * receiverCoverage;
  } else {
    r0.xyz = float3(0,0,0);
  }
  r1.w = dot(v5.xyz, v5.xyz);
  r1.w = rsqrt(r1.w);
  r3.xyz = v5.xyz * r1.www;
  if (r0.w != 0) {
    r0.w = dot(r3.xyz, r2.xyz);
    r0.w = r0.w + r0.w;
    r4.xyz = r2.xyz * -r0.www + r3.xyz;
    r4.xyz = -r4.xyz;
    r4.xyz = ReceiverProbeDirection(g_view_position.xyz-v5.xyz, r4.xyz);
    r4.xyzw = float4(ReceiverEnvironmentDecoded(r4.xyz),1.0);
    r0.w = g_intensity.x * r4.w;
    r0.w = 25.5 * r0.w;
    r0.xyz = r4.xyz * r0.www * (1.0 - receiverCoverage) + r0.xyz;
  }
  if (1 == 0) r0.w = 0; else if (1+14 < 32) {   r0.w = (uint)g_shader_flags.w << (32-(1 + 14)); r0.w = (uint)r0.w >> (32-1);  } else r0.w = (uint)g_shader_flags.w >> 14;
  r0.w = cmp((int)r0.w == 1);
  if (r0.w != 0) {
    r4.xyz = g_textures_3_.Sample(g_samplers_3__s, v4.xy).xyz;
    receiverSpecMask = r4.xyz;
    r0.xyz = r4.xyz * r0.xyz;
  }
  r0.xyz = g_material_state_specular.xyz * r0.xyz;
  r0.w = dot(r2.xyz, r3.xyz);
  r0.w = saturate(1 + -r0.w);
  r1.w = r0.w * r0.w;
  r1.w = r1.w * r1.w;
  r0.w = r1.w * r0.w;
  r0.w = ReceiverEnvironmentFresnel(dot(r2.xyz,r3.xyz));
  r0.w = saturate(g_material_state_specular.w * RECEIVER_STRENGTH * r0.w);
  r1.w = (int)g_shader_flags.y & 3;
  r1.w = cmp((int)r1.w == 1);
  r0.xyz = r0.xyz * r0.www + r1.xyz * (1.0 - r0.w) + ReceiverDirectSpecular(r2.xyz, r3.xyz) * receiverSpecMask;
  r1.xyz = g_fog_depth_color.xyz + -r0.xyz;
  r1.xyz = w1.xxx * r1.xyz + r0.xyz;
  o0.xyz = r1.www ? r1.xyz : r0.xyz;
  return;
})RX"},
{0x1028c2ed7a8c2f00ULL,10120,false,R"RX(// Sun Nov 29 18:04:27 2026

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
SamplerState g_samplers_1__s : register(s1);
SamplerState g_samplers_2__s : register(s2);
SamplerState g_samplers_3__s : register(s3);
SamplerState g_envmap_sampler_s : register(s5);
SamplerState g_reflect_sampler_s : register(s15);
Texture2D<float4> g_textures_0_ : register(t0);
Texture2D<float4> g_textures_1_ : register(t1);
Texture2D<float4> g_textures_2_ : register(t2);
Texture2D<float4> g_textures_3_ : register(t3);
TextureCube<float4> g_envmap_texture : register(t5);
Texture2D<float4> g_reflect_texture : register(t15);


//  declarations
#define cmp -



#ifndef RECEIVER_F0
#define RECEIVER_F0 0.04
#define RECEIVER_STRENGTH 1.0
#define RECEIVER_ROUGHNESS 1.0
#endif
float ReceiverFresnel(float facing) {
    return saturate(g_fresnel_coefficients.y + g_fresnel_coefficients.x * pow(1.0 - saturate(abs(facing)), 5.0));
}
#ifndef RECEIVER_PROBE_RADIUS
#define RECEIVER_PROBE_RADIUS 0.0
#define RECEIVER_PROBE_X 0.0
#define RECEIVER_PROBE_Y 0.0
#define RECEIVER_PROBE_Z 0.0
#endif
float ReceiverEnvironmentFresnel(float facing) {
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float angle = roughness * (0.0175-1.5708);
    float phase = frac(abs(angle*0.1592+0.25));
    return saturate(ReceiverFresnel(facing)*(1.0-cos(6.2832*phase)));
}
float3 ReceiverProbeDirection(float3 position, float3 direction) {
    if (RECEIVER_PROBE_RADIUS <= 0.0) return direction;
    float3 ray = normalize(direction);
    float3 offset = position-float3(RECEIVER_PROBE_X,RECEIVER_PROBE_Y,RECEIVER_PROBE_Z);
    float projection = dot(offset,ray);
    float discriminant = projection*projection + RECEIVER_PROBE_RADIUS*RECEIVER_PROBE_RADIUS - dot(offset,offset);
    if (discriminant < 0.0) return direction;
    float distance = -projection+sqrt(discriminant);
    if (distance <= 0.0) return direction;
    float3 corrected = offset+distance*ray;
    return dot(corrected,corrected)>1e-12 ? normalize(corrected) : direction;
}
float3 ReceiverDirectSpecular(float3 normal, float3 view) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return g_light_stage_spec.xyz * g_material_state_specular.xyz * ReceiverFresnel(vh) * lobe;
}
float3 ReceiverMappedSpecular(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal);
    float3 v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float nv = dot(n,v), nl = dot(n,l);
    if (nv <= 0.0 || nl <= 0.0) return 0.0;
    float3 h = normalize(v+l);
    float nh = dot(n,h), vh = dot(v,h);
    float roughness = saturate(1.0-g_material_state_shininess.x);
    float alpha2 = (roughness+0.001)*(roughness+0.001);
    float denom = 1.0 + (alpha2-1.0)*nh*nh;
    float distribution = alpha2/(3.141592653589793*denom*denom);
    float k = (roughness+1.0)*(roughness+1.0)*0.125;
    float geometryV = nv/(nv*(1.0-k)+k);
    float geometryL = nl/(nl*(1.0-k)+k);
    float lobe = distribution*geometryV*geometryL/(4.0*nv);
    if (!isfinite(lobe)) lobe=0.0;
    return g_light_stage_spec.xyz * saturate(sp)RX"
R"RX(ecularReflectance * ReceiverFresnel(vh)) * lobe;
}
float3 ReceiverDiffuseLighting(float3 normal, float3 view, float3 specularReflectance) {
    float3 n = normalize(normal), v = normalize(view);
    float3 l = normalize(g_light_stage_dir.xyz);
    float3 halfVector = v+l;
    float halfLength2 = dot(halfVector,halfVector);
    float vh = halfLength2>1e-12 ? dot(v,halfVector*rsqrt(halfLength2)) : 0.0;
    float3 directEnergy = 1.0-saturate(specularReflectance*ReceiverFresnel(vh));
    float ambientEnergy = 1.0-ReceiverEnvironmentFresnel(dot(n,v));
    float4 q = float4(n,1.0);
    float3 irradiance;
    irradiance.r = dot(float4(dot(g_irradiance_r_transforms[0],q),dot(g_irradiance_r_transforms[1],q),dot(g_irradiance_r_transforms[2],q),dot(g_irradiance_r_transforms[3],q)),q);
    irradiance.g = dot(float4(dot(g_irradiance_g_transforms[0],q),dot(g_irradiance_g_transforms[1],q),dot(g_irradiance_g_transforms[2],q),dot(g_irradiance_g_transforms[3],q)),q);
    irradiance.b = dot(float4(dot(g_irradiance_b_transforms[0],q),dot(g_irradiance_b_transforms[1],q),dot(g_irradiance_b_transforms[2],q),dot(g_irradiance_b_transforms[3],q)),q);
    // Native SH coefficients already encode the diffuse convolution.
    float3 ambient = max(irradiance*g_light_env_stage_diffuse.xyz,0.0)*ambientEnergy;
    // MM+ stage diffuse is authored as the Lambert-lit color coefficient.
    // Convert it to incident radiance before applying the normalized BRDF.
    float3 incidentRadiance = g_light_stage_diff.xyz * 3.141592653589793;
    float3 direct = incidentRadiance * max(dot(n,l),0.0)*directEnergy/3.141592653589793;
    return ambient+direct;
}
float4 ReceiverSample(float2 uv) {
    uint width,height,levels;
    g_reflect_texture.GetDimensions(0,width,height,levels);
    float roughness = saturate(1.0 - g_material_state_shininess.x);
    float lod = min(float(levels - 1), 6.0 * roughness * RECEIVER_ROUGHNESS);
    return g_reflect_texture.SampleLevel(g_reflect_sampler_s,uv,lod);
}


float3 ReceiverEnvironmentDecoded(float3 direction) {
    uint w,h,levels;
    g_envmap_texture.GetDimensions(0,w,h,levels);
    float lod = min(float(levels-1),6.0*saturate(1.0-g_material_state_shininess.x)*RECEIVER_ROUGHNESS);
    float lower = floor(lod), upper = min(lower+1.0,float(levels-1));
    float4 a = g_envmap_texture.SampleLevel(g_envmap_sampler_s,direction,lower);
    float3 decoded = a.rgb*a.a;
    if (upper>lower) {
        float4 b = g_envmap_texture.SampleLevel(g_envmap_sampler_s,direction,upper);
        decoded = lerp(decoded,b.rgb*b.a,lod-lower);
    }
    return decoded;
}

void main(
  float4 v0 : SV_POSITION0,
  float3 v1 : NORMAL0,
  float w1 : TEXCOORD2,
  float3 v2 : TANGENT0,
  float3 v3 : BINORMAL0,
  float4 v4 : TEXCOORD0,
  float3 v5 : TEXCOORD1,
  float4 v6 : COLOR0,
  float4 v7 : COLOR1,
  out float4 o0 : SV_Target0)
{
  float4 r0,r1,r2,r3,r4;
  float receiverCoverage = 0.0;
  float3 receiverSpecMask = 1.0;
  uint4 bitmask, uiDest;
  float4 fDest;

  if (2 == 0) r0.x = 0; else if (2+2 < 32) {   r0.x = (uint)g_shader_flags.w << (32-(2 + 2)); r0.x = (uint)r0.x >> (32-2);  } else r0.x = (uint)g_shader_flags.w >> 2;
  if (1 == 0) r0.y = 0; else if (1+8 < 32) {   r0.y = (uint)g_shader_flags.w << (32-(1 + 8)); r0.y = (uint)r0.y >> (32-1);  } else r0.y = (uint)g_shader_flags.w >> 8;
  if (1 == 0) r0.z = 0; else if (1+10 < 32) {   r0.z = (uint)g_shader_flags.w << (32-(1 + 10)); r0.z = (uint)r0.z >> (32-1);  } else r0.z = (uint)g_shader_flags.w >> 10;
  if (1 == 0) r0.w = 0; else if (1+4 < 32) {   r0.w = (uint)g_shader_flags.w << (32-(1 + 4)); r0.w = (uint)r0.w >> (32-1);  } else r0.w = (uint)g_shader_flags.w >> 4;
  r0.yzw = cmp((int3)r0.yzw == int3(1,1,1));
  if (r0.x == 0) {
    r1.xyz = v6.xyz;
    o0.w = v6.w;
  } else {
    r2.x = cmp((int)r0.x == 1);
    if (r2.x != 0) {
      r2.xyzw = g_textures_0_.Sample(g_samplers_0__s, v4.xy).xyzw;
      r1.xyzw = v6.xyzw * r2.xyzw;
      o0.w = r1.w;
    } else {
      r0.x = cmp((int)r0.x == 2);
      if (r0.x != 0) {
        r2.xyzw = g_textures_0_.Sample(g_samplers_0__s, v4.xy).xyzw;
        r3.xyzw = g_textures_1_.Sample(g_samplers_1__s, v4.zw).xyzw;
        r3.xyz = r3.xyz + -r2.xyz;
        r2.xyz = r3.www * r3.xyz + r2.xyz;
        r1.xyzw = v6.xyzw * r2.xyzw;
        o0.w = r1.w;
      } else {
        r1.xyz = float3(0,0,0);
        o0.w = 0;
      }
    }
  }
  if (r0.y != 0) {
    r0.xy = g_textures_2_.Sample(g_samplers_2__s, v4.xy).xy;
    r2.xy = r0.xy * float2(2,2) + float2(-1,-1);
    r2.z = 0.150000006 * v7.w;
    r0.x = dot(r2.xyz, r2.xyz);
    r0.x = rsqrt(r0.x);
    r0.xy = r2.xy * r0.xx;
    r2.xyz = v2.xyz * r0.xxx + v1.xyz;
    r2.xyz = v3.xyz * r0.yyy + r2.xyz;
    r1.w = dot(r2.xyz, r2.xyz);
    r1.w = rsqrt(r1.w);
    r2.xyz = r2.xyz * r1.www;
  } else {
    r1.w = dot(v1.xyz, v1.xyz);
    r1.w = rsqrt(r1.w);
    r2.xyz = v1.xyz * r1.www;
    r0.xy = float2(0,0);
  }
  if (r0.z != 0) {
    r0.xy = g_reflect_uv_scale.xy * r0.xy;
    r0.xy = float2(1,-1) * r0.xy;
    r0.xy = v0.xy * g_framebuffer_size.zw + r0.xy;
    r0.xy = g_npr_param[7].xx * r0.xy;
    float4 receiverSample = ReceiverSample(r0.xy);
    receiverCoverage = saturate(receiverSample.a);
    r0.xyz = receiverSample.xyz * receiverCoverage;
  } else {
    r0.xyz = float3(0,0,0);
  }
  r1.w = dot(v5.xyz, v5.xyz);
  r1.w = rsqrt(r1.w);
  r3.xyz = v5.xyz * r1.www;
  if (r0.w != 0) {
    r0.w = dot(r3.xyz, r2.xyz);
    r0.w = r0.w + r0.w;
    r4.xyz = r2.xyz * -r0.www + r3.xyz;
    r4.xyz = -r4.xyz;
    r4.xyz = ReceiverProbeDirection(g_view_position.xyz-v5.xyz, r4.xyz);
    r4.xyzw = float4(ReceiverEnvironmentDecoded(r4.xyz),1.0);
    r0.w = g_intensity.x * r4.w;
    r0.w = 25.5 * r0.w;
    r0.xyz = r4.xyz * r0.www * (1.0 - receiverCoverage) + r0.xyz;
  }
  if (1 == 0) r0.w = 0; else if (1+14 < 32) {   r0.w = (uint)g_shader_flags.w << (32-(1 + 14)); r0.w = (uint)r0.w >> (32-1);  } else r0.w = (uint)g_shader_flags.w >> 14;
  r0.w = cmp((int)r0.w == 1);
  if (r0.w != 0) {
    r4.xyz = g_textures_3_.Sample(g_samplers_3__s, v4.xy).xyz;
    receiverSpecMask = r4.xyz;
    r0.xyz = r4.xyz * r0.xyz;
  }
  r0.xyz = g_material_state_specular.xyz * r0.xyz;
  r0.w = dot(r2.xyz, r3.xyz);
  r0.w = saturate(1 + -r0.w);
  r1.w = r0.w * r0.w;
  r1.w = r1.w * r1.w;
  r0.w = r1.w * r0.w;
  r0.w = ReceiverEnvironmentFresnel(dot(r2.xyz,r3.xyz));
  r0.w = saturate(g_material_state_specular.w * RECEIVER_STRENGTH * r0.w);
  r1.w = (int)g_shader_flags.y & 3;
  r1.w = cmp((int)r1.w == 1);
  r0.xyz = r0.xyz * r0.www + r1.xyz * (1.0 - r0.w) + ReceiverDirectSpecular(r2.xyz, r3.xyz) * receiverSpecMask;
  r1.xyz = g_fog_depth_color.xyz + -r0.xyz;
  r1.xyz = w1.xxx * r1.xyz + r0.xyz;
  o0.xyz = r1.www ? r1.xyz : r0.xyz;
  return;
})RX"},
};
