#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>
namespace camera_adjust {
struct Key {
 int frame, a, refA, b, refB, ppm, duration;
};
struct Timeline {
 std::vector<Key> keys;
 float eye=1.4372f;
 void add(int tick,int opcode,const std::vector<int>& p){
  const bool ex=opcode==189||opcode==192;
  if(tick<0||p.size()!=(ex?6:3)||p.back()<0)return;
  keys.push_back({int((60LL*tick+50000)/100000),p[0],p[1],ex?p[2]:-1,
      ex?p[3]:0,ex?std::clamp(p[4],0,1000000):0,p.back()});
 }
 void sort(){
  std::stable_sort(keys.begin(),keys.end(),[](auto& a,auto& b){return a.frame<b.frame;});
 }
 // Reconstruct the active ramp and any overlapping predecessors without a playback cursor.
 template<class Scale> float evaluate(double f,Scale scale)const{
  auto it=std::upper_bound(keys.begin(),keys.end(),f,[](double frame,const Key& k){return frame<k.frame;});
  auto delta=[&](int slot,int ref){
   if(slot<0||slot>=6)return 0.f;
   float s=scale(slot);
   return std::isfinite(s)&&s>0?eye*s-.000883f*ref:0.f;
  };
  double sum=0,remaining=1;
  while(it!=keys.begin()){
   const auto& k=*--it;
   double t=k.duration?std::min(1.,(f-k.frame)/k.duration):1.;
   double w=k.ppm/1000000.;
   sum+=remaining*t*((1-w)*delta(k.a,k.refA)+w*delta(k.b,k.refB));
   if(t>=1)break;
   remaining*=1-t;f=k.frame;
  }
  return float(sum);
 }
};
}
