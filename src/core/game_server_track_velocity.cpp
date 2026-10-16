#include "game_server_track_initialize.h"
#include "../physics/track_frame.h"

namespace nr2003::core {
using nr::physics::calculate_track_frame_005f5960;

// NR2003.exe 005F5A40, 29 bytes. Keep the original argument-word writes and canonical tail.
__declspec(naked) void __cdecl set_track_pose_005f5a40(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        mov eax, [esp + 010h]
        mov ecx, [esp + 0ch]
        mov edx, [esp + 8]
        mov [esp + 010h], eax
        mov [esp + 0ch], ecx
        mov [esp + 8], edx
        jmp calculate_track_frame_005f5960
    }
}

// NR2003.exe 005F59F0, 60 bytes. The rotated pair retains native x87 precision and store order.
__declspec(noinline) void* __cdecl write_track_velocity_005f59f0(void*, const void*) {
    struct Capture { volatile std::uint32_t* output; const volatile std::uint32_t* source; } volatile saved;
    __asm {
        mov eax, [ebp + 8]
        mov saved.output, eax
        mov ecx, [ebp + 0ch]
        mov saved.source, ecx
    }
    saved.output[3] = saved.source[0];
    saved.output[4] = saved.source[1];
    saved.output[5] = saved.source[2];
    __asm {
        mov eax, saved.output
        fld dword ptr [eax + 010h]
        fmul dword ptr [eax + 038h]
        fld dword ptr [eax + 034h]
        fmul dword ptr [eax + 0ch]
        faddp st(1), st(0)
        fstp dword ptr [eax + 044h]
        fld dword ptr [eax + 010h]
        fmul dword ptr [eax + 034h]
        fld dword ptr [eax + 038h]
        fmul dword ptr [eax + 0ch]
        fsubp st(1), st(0)
        fstp dword ptr [eax + 048h]
    }
    return const_cast<std::uint32_t*>(saved.output);
}

// NR2003.exe 005F5AC0, 51 bytes. Read the second vector pointer only after the first writer returns.
__declspec(noinline) std::uint32_t __cdecl set_track_velocity_005f5ac0(std::uint32_t, const void*, const void*) {
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    auto* volatile destination = reinterpret_cast<std::uint8_t*>(incoming[0]);
    write_track_velocity_005f59f0(destination, reinterpret_cast<const void*>(incoming[1]));
    auto* source = reinterpret_cast<const volatile std::uint32_t*>(incoming[2]);
    *reinterpret_cast<volatile std::uint32_t*>(destination + 0x8C) = source[0];
    *reinterpret_cast<volatile std::uint32_t*>(destination + 0x90) = source[1];
    const auto result = source[2];
    *reinterpret_cast<volatile std::uint32_t*>(destination + 0x94) = result;
    return result;
}
}
