#include "rts_profile_file_operations.h"

namespace nr::physics {
namespace {

void* method(void* file, std::uint32_t offset) {
    auto* table = *reinterpret_cast<void* volatile*>(file);
    return *reinterpret_cast<void* volatile*>(reinterpret_cast<std::uintptr_t>(table) + offset);
}

}

// RTS 10005640, 32 bytes. The deleting flag remains at the original pending word.
__declspec(naked) std::uint32_t __cdecl rts_profile_close_direct_10005640(void*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 08h]
        push edi
        mov ecx, esi
        mov eax, dword ptr [esi]
        call dword ptr [eax + 04h]
        mov edi, eax
        cmp edi, 01h
        jne L1000565b
        mov edx, dword ptr [esi]
        push eax
        mov ecx, esi
        call dword ptr [edx]
    L1000565b:
        mov eax, edi
        pop edi
        pop esi
        ret
    }
}

#pragma runtime_checks("", off)
// rts.dll 10005AB0, 20 bytes. The virtual read receives the original two pending words.
__declspec(naked) std::uint32_t __cdecl rts_profile_read_direct_10005ab0(void*, void*, std::uint32_t) {
    __asm {
        mov	edx, dword ptr [esp + 0ch]
        mov	ecx, dword ptr [esp + 04h]
        push	edx
        mov	edx, dword ptr [esp + 0ch]
        mov	eax, dword ptr [ecx]
        push	edx
        call	dword ptr [eax + 08h]
        ret
    }
}
#pragma runtime_checks("", restore)

// rts.dll 10005B20, 9 bytes. The actual size callback occupies virtual slot 0x24.
std::uint32_t __cdecl rts_profile_size_direct_10005b20(void* file) {
    using Size = std::uint32_t (__thiscall*)(void*);
    auto* input = *reinterpret_cast<void* volatile*>(&file);
    return reinterpret_cast<Size>(method(input, 36))(input);
}

}
