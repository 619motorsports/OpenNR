#include "startup_audio.h"

namespace nr2003::menus {

std::int32_t sound_flags_00c01290[40]{};

__declspec(naked) void __cdecl initialize_sound_flags_00557400() {
    __asm {
        MOV EAX, offset sound_flags_00c01290 + 50h
        XOR EDX, EDX
        MOV ECX, 2
    next:
        MOV dword ptr [EAX - 50h], EDX
        MOV dword ptr [EAX], ECX
        ADD EAX, 4
        CMP EAX, offset sound_flags_00c01290 + 0a0h
        JL next
        MOV EDX, 3
        MOV EAX, 1
        MOV dword ptr [sound_flags_00c01290 + 34h], EDX
        MOV dword ptr [sound_flags_00c01290 + 3ch], EAX
        MOV dword ptr [sound_flags_00c01290 + 40h], EAX
        MOV dword ptr [sound_flags_00c01290 + 48h], EAX
        MOV dword ptr [sound_flags_00c01290 + 4ch], EAX
        MOV dword ptr [sound_flags_00c01290 + 2ch], ECX
        MOV dword ptr [sound_flags_00c01290 + 14h], ECX
        MOV dword ptr [sound_flags_00c01290 + 18h], ECX
        MOV dword ptr [sound_flags_00c01290 + 1ch], ECX
        MOV dword ptr [sound_flags_00c01290 + 20h], ECX
        MOV dword ptr [sound_flags_00c01290 + 38h], ECX
        MOV dword ptr [sound_flags_00c01290 + 30h], ECX
        MOV dword ptr [sound_flags_00c01290 + 24h], ECX
        MOV dword ptr [sound_flags_00c01290 + 84h], EDX
        MOV dword ptr [sound_flags_00c01290 + 74h], ECX
        RET
    }
}

}
