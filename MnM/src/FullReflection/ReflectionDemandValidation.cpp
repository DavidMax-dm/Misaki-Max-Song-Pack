#include <array>
#include <cstdio>
#include <stdexcept>
#include "ReflectionDemand.hpp"
using namespace reflection_demand;
void require(bool v){if(!v)throw std::runtime_error("reflection demand regression");}
void reset(){reflectionEpochReady=true;reflectionMainSeen=false;reflectionReceiverPossible=false;}
int main(){try{
 alignas(16) std::array<char,0x140> mesh{};
 alignas(16) std::array<char,0x30> material{};
 alignas(16) std::array<char,0x80> record{};
 field<void*>(mesh.data(),0x10)=material.data();field<void*>(record.data(),0x48)=mesh.data();
 field<unsigned>(material.data(),8)=4;
 reset();observeReflectionDemand(10,record.data());require(!reflectionMainSeen);
 observeReflectionDemand(0,record.data());require(reflectionMainSeen&&!reflectionReceiverPossible);
 // A receiver/unknown submitted later in the SAME frame immediately vetoes skipping.
 field<unsigned>(material.data(),8)=0x22;observeReflectionDemand(0,record.data());require(reflectionReceiverPossible);
 reset();observeReflectionDemand(0,record.data());require(reflectionReceiverPossible);
 // Cut back to a known nonreceiver does not inherit previous-frame demand.
 reset();field<unsigned>(material.data(),8)=4;observeReflectionDemand(0,record.data());require(!reflectionReceiverPossible);
 field<void*>(mesh.data(),0x100)=mesh.data();observeReflectionDemand(0,record.data());require(reflectionReceiverPossible);
 reset();field<unsigned>(record.data(),0)=2;observeReflectionDemand(33,record.data());require(reflectionReceiverPossible);
 reset();observeReflectionDemand(0,nullptr);require(reflectionReceiverPossible);
 puts("PASS: same-frame receiver veto, cuts both ways, reflection queue exclusion, unknown/custom/null fallback");return 0;
 }catch(const std::exception& e){puts(e.what());return 1;}}
