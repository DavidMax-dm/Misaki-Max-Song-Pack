from pathlib import Path
import re,subprocess,shutil
from PIL import Image
w=Path(__file__).resolve().parent;g=w/'generated'
p=Path('effect/tools')
src=p/'chara_actual_ps_work_v21'
def fnv(b):
 h=0xcbf29ce484222325
 for x in b:h=(h^x)*0x100000001b3&0xffffffffffffffff
 return '%016X'%h
for n in [1470,1498,1519]:
 f=w/'resources'/('%d.png'%n)
 if not f.exists():shutil.copy2(w.parent/'x13'/f.name,f)
(g/'curve.bin').write_bytes(b''.join(Image.open(w/'resources'/('%d.png'%n)).convert('RGBA').tobytes() for n in [1470,1498,1519]))
rc=['CURVE RCDATA "curve.bin"','MASK_FACE RCDATA "../resources/face_rim.png"','MASK_ORAL RCDATA "../resources/oral_rim.png"']
names={fnv(f.read_bytes()):f.name for f in Path('DIVAShader/MMP shader/cso').glob('*ps.cso')}
for f in sorted(src.glob('ps_*.hlsl')):
 key=f.stem[3:19];name=names[key]
 inp=(p/'chara_actual_ps_output_v21' if 'patched' in f.stem else src)/('ps_'+key+'.cso')
 h=fnv(inp.read_bytes());assert (g/('PS_'+h+'.cso')).exists()
 rc.append('PS_'+h+' RCDATA "PS_'+h+'.cso"')
 if 'glass_eye' in name: continue
 s=f.read_text(encoding='utf-8-sig')
 assert 'v5 : TEXCOORD1' in s
 mask='(g_bump_depth.w==101 ? rim_mask_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : (g_bump_depth.w==102 ? rim_oral_texture.SampleLevel(rim_mask_sampler,v4.xy,0) : 1.0))'
 s=s.replace('g_chara_tc_param.zzz','(g_chara_tc_param.zzz * '+mask+')')
 s=s.replace('void main(','''Texture2D<float> rim_mask_texture : register(t127);
Texture2D<float> rim_oral_texture : register(t126);
Texture2D<float4> rimCurve : register(t125);
SamplerState rim_mask_sampler : register(s15);
cbuffer XHDRim : register(b12){float4 tint;float4 direction;float4 shape;float4 weights;float4 glow;float4 core;};
void main(''')
 single='SV_Target1' not in s
 if single:s=s.replace('out float4 o0 : SV_Target0)','out float4 o0 : SV_Target0, out float4 xrLight : SV_Target1)')
 k='x' if 'hair' in name else 'y' if 'skin' in name else 'z' if 'cloth' in name else 'w'
 code='''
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
  float gain=lerp(1,facing,direction.w)*weights.K*(g_bump_depth.w==101?shape.w:1);
  float3 xrColor=curve*tint.rgb*tint.a*gain*MASK;
  o0.xyz+=xrColor*core.x;
  XR_OUTPUT
'''.replace('weights.K','weights.'+k).replace('MASK',mask)
 code=code.replace('XR_OUTPUT','''float peak=max(xrColor.x,max(xrColor.y,xrColor.z));
  float knee=glow.w*glow.z+0.0001;
  float ramp=clamp(peak-glow.z+knee,0,2*knee);
  float keep=max(peak-glow.z,ramp*ramp/(4*knee))/max(peak,0.0001);
  xrLight=float4(xrColor*keep,v0.z);''' if single else '')
 idx=s.rfind('float aft_height_fog_factor') if 'float aft_height_fog_factor' in s else s.rfind('return;')
 assert idx>0
 s=s[:idx]+code+s[idx:]
 out=g/('XR_'+h+'.hlsl');out.write_text(s)
 a=subprocess.run([r'C:/Program Files (x86)/Windows Kits/10/bin/10.0.26100.0/x64/fxc.exe','/nologo','/T','ps_5_0','/O3','/Fo',out.with_suffix('.cso'),out],capture_output=True)
 if a.returncode:raise Exception(a.stderr[:500])
 rc.append('XR_'+h+' RCDATA "XR_'+h+'.cso"')
 print(name,h)
assert len(rc)==71
subprocess.run([r'C:/Program Files (x86)/Windows Kits/10/bin/10.0.26100.0/x64/fxc.exe','/nologo','/T','ps_5_0','/O3','/Fo',g/'bloom.cso',w/'bloom.hlsl'],check=True)
rc.append('XR_COMPOSE RCDATA "bloom.cso"')
subprocess.run([r'C:/Program Files (x86)/Windows Kits/10/bin/10.0.26100.0/x64/fxc.exe','/nologo','/T','ps_5_0','/O3','/D','BEFORE_FADE=1','/Fo',g/'fade.cso',w/'bloom.hlsl'],check=True)
rc.append('XR_COMPOSE_FADE RCDATA "fade.cso"')
for entry in ['visible','addHalo']:
 subprocess.run([r'C:/Program Files (x86)/Windows Kits/10/bin/10.0.26100.0/x64/fxc.exe','/nologo','/T','ps_5_0','/E',entry,'/O3','/Fo',g/(entry+'.cso'),w/'early.hlsl'],check=True)
 rc.append('XR_COMPOSE_'+entry.upper()+' RCDATA "'+entry+'.cso"')
(g/'shaders.rc').write_text('\n'.join(('RIM_'+line if line.startswith(('PS_','XR_')) and not line.startswith('XR_COMPOSE') else line) for line in rc)+'\n')

