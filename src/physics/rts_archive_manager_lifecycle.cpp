#include "rts_archive_manager.h"

namespace nr::physics {
using namespace archive_detail;

// rts.dll 10009FF0, 29 bytes. The first manager word is cleared on every native iteration.
void RtsArchiveManagerOpaque::reset_10009ff0() {
    for (std::uint32_t index = 0; index < 20; ++index) {
        auto* slot = add(this, index * 61u);
        field<std::uint8_t>(slot, 64) = 0;
        field<std::uint32_t>(slot, 8) = 0;
        field<std::uint32_t>(this) = 0;
        field<std::uint32_t>(slot, 20) = 0;
    }
}

// rts.dll 10009870, 63 bytes.
void* RtsArchiveManagerOpaque::initialize_10009870() {
    for (std::uint32_t index = 0; index < 20; ++index) {
        auto* slot = add(this, index * 61u);
        for (std::uint32_t offset = 28; offset <= 60; offset += 4) field<std::uint32_t>(slot, offset) = 0;
        field<void*>(slot, 52) = add(slot, 48);
    }
    reset_10009ff0();
    return this;
}

// rts.dll 1000A010, 27 bytes.
std::uint32_t RtsArchiveManagerOpaque::released_1000a010() {
    std::uint32_t result = 1;
    for (std::uint32_t index = 0; index < 20; ++index) if (field<std::uint8_t>(this, 64u + index * 61u) != 0) result = 0;
    return result;
}

// rts.dll 100098B0, 42 bytes. The scanned active bytes belong to the actual global manager, not the receiver.
void RtsArchiveManagerOpaque::release_all_100098b0() {
    for (std::uint32_t index = 0; index < 20; ++index) {
        auto* active = add(rts_archive_manager_1003ca10, 64u + index * 61u);
        if (field<std::uint8_t>(active) != 0) release_file_10009c60(field<void*>(active, 0xffffffd0u));
        field<std::uint8_t>(active) = 0;
    }
}

// RTS 100098E0, complete native frame and outgoing argument homes.
#pragma runtime_checks("", off)
__declspec(naked) void RtsArchiveManagerOpaque::destroy_100098e0() {
    __asm {
    native_100098e0:
        push	ebx
    native_100098e1:
        push	esi
    native_100098e2:
        push	edi
    native_100098e3:
        lea	esi, [ecx + 4fch]
    native_100098e9:
        mov	ebx, 14h
    native_100098ee:
        xor	edi, edi
    native_100098f0:
        mov	eax, dword ptr [esi - 3dh]
    native_100098f3:
        sub	esi, 3dh
    native_100098f6:
        cmp	eax, edi
    native_100098f8:
        je	native_10009905
    native_100098fa:
        push	eax
    native_100098fb:
        lea	ecx, [esi - 0ch]
    native_100098fe:
        call	RtsArchiveKeyOpaque::clear_subtree_1000a8f0
    native_10009903:
        mov	dword ptr [esi], edi
    native_10009905:
        mov	dword ptr [esi], edi
    native_10009907:
        mov	dword ptr [esi - 0ch], edi
    native_1000990a:
        mov	dword ptr [esi - 14h], edi
    native_1000990d:
        mov	eax, dword ptr [esi - 10h]
    native_10009910:
        cmp	eax, edi
    native_10009912:
        je	native_10009924
    native_10009914:
        mov	ecx, dword ptr [eax]
    native_10009916:
        dec	ecx
    native_10009917:
        mov	dword ptr [eax], ecx
    native_10009919:
        jne	native_10009924
    native_1000991b:
        push	eax
    native_1000991c:
        call	rts_memory_free_1000c5b0
    native_10009921:
        add	esp, 4h
    native_10009924:
        mov	dword ptr [esi - 10h], edi
    native_10009927:
        mov	dword ptr [esi - 1ch], edi
    native_1000992a:
        mov	eax, dword ptr [esi - 18h]
    native_1000992d:
        cmp	eax, edi
    native_1000992f:
        je	native_10009941
    native_10009931:
        mov	ecx, dword ptr [eax]
    native_10009933:
        dec	ecx
    native_10009934:
        mov	dword ptr [eax], ecx
    native_10009936:
        jne	native_10009941
    native_10009938:
        push	eax
    native_10009939:
        call	rts_memory_free_1000c5b0
    native_1000993e:
        add	esp, 4h
    native_10009941:
        dec	ebx
    native_10009942:
        mov	dword ptr [esi - 18h], edi
    native_10009945:
        jne	native_100098f0
    native_10009947:
        pop	edi
    native_10009948:
        pop	esi
    native_10009949:
        pop	ebx
    native_1000994a:
        ret
    }
}
#pragma runtime_checks("", restore)
}
