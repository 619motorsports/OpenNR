#include "game_server_track_model_update.h"

namespace nr2003::core {
// NR2003.exe 00533820, 15 bytes.
void __cdecl clear_track_response_00533820(void* model) {
    server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(model), 0x1B8D) = 0;
}

// NR2003.exe 00534640, 7 bytes.
void __cdecl track_response_limit_00534640() {
    __asm fld dword ptr [track_response_limit_00bdaf5c]
}

// NR2003.exe 00534650, 7 bytes.
void __cdecl track_response_value_00534650() {
    __asm fld dword ptr [track_response_value_00bdaf58]
}

// NR2003.exe 00534660, 25 bytes. Both destinations precede the first output store.
void __cdecl track_response_pair_00534660(void* first, void* second) {
    __asm {
        fld dword ptr [track_response_first_00bdaa4c]
        mov eax, first
        mov ecx, second
        fstp dword ptr [eax]
        fld dword ptr [track_response_second_00bdaa40]
        fstp dword ptr [ecx]
    }
}

// NR2003.exe 00533540, 28 bytes. The tail jump retains ECX and the actual incoming argument word.
__declspec(naked) void __thiscall SessionTrackFinishChild::dispatch_00533540(void*) {
    __asm {
        mov eax, dword ptr [ecx + 010h]
        test eax, eax
        jz empty
        lea edx, [eax + eax * 4]
        lea eax, [eax + edx * 2]
        mov edx, dword ptr [ecx + 014h]
        add eax, edx
        jmp dword ptr [track_child_dispatch_0074bdec + eax * 4]
    empty:
        ret 4
    }
}
}
