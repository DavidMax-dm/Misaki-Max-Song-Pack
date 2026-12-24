#pragma once
#include <windows.h>
#include <bcrypt.h>
#include <filesystem>
#include <fstream>
#include <vector>
#include <cstring>
namespace expr::mmplus {
inline bool exact_exe() {
 wchar_t path[MAX_PATH]{};GetModuleFileNameW(nullptr,path,MAX_PATH);
 std::ifstream f(std::filesystem::path(path),std::ios::binary);if(!f)return false;
 BCRYPT_ALG_HANDLE alg=nullptr;BCRYPT_HASH_HANDLE hash=nullptr;unsigned char digest[32]{};
 if(BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,nullptr,0)<0)return false;
 bool ok=BCryptCreateHash(alg,&hash,nullptr,0,nullptr,0,0)>=0;
 std::vector<unsigned char> buffer(1024*1024);
 while(ok&&f){f.read(reinterpret_cast<char*>(buffer.data()),buffer.size());auto n=f.gcount();if(n)ok=BCryptHashData(hash,buffer.data(),static_cast<ULONG>(n),0)>=0;}
 ok=ok&&!f.bad()&&BCryptFinishHash(hash,digest,sizeof(digest),0)>=0;
 if(hash)BCryptDestroyHash(hash);BCryptCloseAlgorithmProvider(alg,0);
 constexpr unsigned char expected[]={0x6f,0x4d,0xf7,0x14,0xc2,0x85,0x15,0xc9,0x3b,0x30,0x23,0xe7,0xd6,0xda,0xfa,0x90,0x95,0xdd,0x88,0x35,0xf7,0x62,0xd5,0x4d,0xb1,0x72,0x6f,0xb8,0xbc,0x04,0x50,0x4d};
 return ok&&!std::memcmp(expected,digest,32);
}
}
