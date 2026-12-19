// check-arrival.py 가 쓴다: 모드가 실제로 깔 도착 코드를 16진수로 찍는다.
#include "../../src/mods/S8.Pungun.Travel/arrival_stub.h"
#include <cstdio>
int main(){for(auto b:arrival_stub(0,0x5300000))std::printf("%02x",b);}
