#pragma once
#include <array>
#include <cstdint>
#include <cstring>

// 원본 입성 확인창 호출(0x182719F)을 대신한다. 지도에서 이미 물은 도착이면 창 없이 이동 처리 0x181B030 으로 간다.
// 그 사이의 0x18271BF 에는 통합치트 「방문 가능 도시」가 끼어드는데, 원본 목적지 목록을 열 때 모은 도시만
// 통과시키므로 3D 지도의 도착을 거절하고 외출을 다시 연다(이슈 56). 돌아올 주소를 0x18271CC 로 바꿔 지나친다.
inline std::array<unsigned char,64> arrival_stub(std::uintptr_t base,std::uintptr_t arriving){
    std::array<unsigned char,64> code{
        0x48,0xb8,0,0,0,0,0,0,0,0,  // mov rax,&arriving
        0x80,0x38,0x00,             // cmp byte [rax],0
        0x74,0x25,                  // je 원본 확인창
        0xc6,0x00,0x00,             // mov byte [rax],0
        0x48,0x8b,0x53,0x48,        // mov rdx,[rbx+48h] 목적 도시
        0x48,0x8b,0x4b,0x40,        // mov rcx,[rbx+40h] 주인공
        0x48,0xb8,0,0,0,0,0,0,0,0,  // mov rax,이동 처리 다음 자리
        0x48,0x89,0x04,0x24,        // mov [rsp],rax
        0x48,0xb8,0,0,0,0,0,0,0,0,  // mov rax,이동 처리
        0xff,0xe0,                  // jmp rax
        0x48,0xb8,0,0,0,0,0,0,0,0,  // mov rax,원본 확인창
        0xff,0xe0};                 // jmp rax

    const auto put=[&](int at,std::uintptr_t value){std::memcpy(code.data()+at,&value,8);};
    put(2,arriving);
    put(28,base+0x18271cc);
    put(42,base+0x181b030);
    put(54,base+0x16710);

    return code;
}