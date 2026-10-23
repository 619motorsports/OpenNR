#include "rts_pdevice.h"
#include "../physics/rts_directory_find.h"
#include "../physics/rts_profile.h"
#include <Windows.h>

#pragma runtime_checks("", off)
namespace nr2003::network {
using nr::physics::RtsFindHandle;
using nr::physics::rts_memory_allocate_1000c530;
using nr::physics::rts_memory_free_1000c5b0;

// rts.dll 1000CF60, 52 bytes. The allocator publishes the original S-4 output word.
__declspec(naked) RtsPDevice* RtsPDevice::construct_1000cf60() {
    __asm {
        push ecx
        push esi
        lea eax, [esp+4]
        push 8
        push eax
        mov esi, ecx
        call rts_memory_allocate_1000c530
        add esp, 8
        test eax, eax
        jz failed
        mov ecx, [esp+4]
        test ecx, ecx
        jz failed
        call RtsDeviceHandle::construct_10014c00
        mov [esi], eax
        mov eax, esi
        pop esi
        pop ecx
        ret
    failed:
        xor eax, eax
        mov [esi], eax
        mov eax, esi
        pop esi
        pop ecx
        ret
    }
}

// rts.dll 1000CFA0, 25 bytes. The release callback receives the original S-8 argument home.
__declspec(naked) void RtsPDevice::destroy_1000cfa0() {
    __asm {
        push esi
        mov esi, [ecx]
        test esi, esi
        jz finished
        mov ecx, esi
        call RtsFindHandle::destroy_access_10014d60
        push esi
        call rts_memory_free_1000c5b0
        add esp, 4
    finished:
        pop esi
        ret
    }
}

// rts.dll 1000CFC0, 13 bytes. Only AL is normalized; upper EAX retains the OS result.
__declspec(naked) std::uint32_t RtsPDevice::close_1000cfc0() {
    __asm {
        mov ecx, [ecx]
        call RtsDeviceHandle::close_10014e00
        test eax, eax
        setne al
        ret
    }
}

// rts.dll 1000CFD0, 94 bytes. Keep the 264-byte copy and original nested argument homes.
__declspec(naked) std::uint32_t RtsPDevice::open_1000cfd0(const char*) {
    __asm {
        mov eax, [esp+4]
        sub esp, 108h
        push esi
        lea esi, [esp+4]
        sub esi, eax
    copy_byte:
        mov dl, [eax]
        mov [esi+eax], dl
        inc eax
        test dl, dl
        jne copy_byte
        mov ecx, [ecx]
        push 04000080h
        push 0
        lea eax, [esp+0ch]
        push 0c0000000h
        push eax
        call RtsDeviceHandle::open_10014c10
        mov esi, eax
        test esi, esi
        jne converted
        call dword ptr [GetLastError]
        cmp eax, 32h
        jne finished
        lea ecx, [esp+4]
        push ecx
        call dword ptr [DeleteFileA]
    finished:
        test esi, esi
    converted:
        setne al
        pop esi
        add esp, 108h
        ret 4
    }
}

// rts.dll 1000D030, 47 bytes. Argument reads interleave with the seven pending words.
__declspec(naked) std::uint32_t RtsPDevice::control_1000d030(std::uint32_t, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t*) {
    __asm {
        mov eax, [esp+18h]
        mov edx, [esp+14h]
        push 0
        mov ecx, [ecx]
        push eax
        mov eax, [esp+18h]
        push edx
        mov edx, [esp+18h]
        push eax
        mov eax, [esp+18h]
        push edx
        mov edx, [esp+18h]
        push eax
        push edx
        call RtsDeviceHandle::control_10014c60
        test eax, eax
        setne al
        ret 18h
    }
}
}
#pragma runtime_checks("", restore)


