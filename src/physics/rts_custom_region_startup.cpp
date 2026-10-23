#include "rts_custom_region_startup.h"
#include "rts_native_crt_startup.h"

namespace nr::physics {

// RTS 1000AF00: 10 bytes.
__declspec(naked) void __cdecl rts_initializer_1000af00() {
    __asm {
        call rts_construct_custom_regions_1000af10
        jmp rts_register_custom_regions_exit_1000af30
    }
}

// RTS 1000AF10: 28 bytes.
__declspec(naked) void __cdecl rts_construct_custom_regions_1000af10() {
    __asm {
        push esi
        push edi
        mov esi, offset rts_custom_regions_1003f010
        mov edi, 100h
    next_region:
        mov ecx, esi
        call rts_custom_region_construct_1000b900
        add esi, 61h
        dec edi
        jne next_region
        pop edi
        pop esi
        _emit 0c3h
    }
}

// RTS 1000AF30: 12 bytes.
__declspec(naked) void __cdecl rts_register_custom_regions_exit_1000af30() {
    __asm {
        push offset rts_custom_regions_exit_1000af40
        call rts_register_exit_100167b9
        pop ecx
        _emit 0c3h
    }
}

// RTS 1000AF40: 21 bytes.
__declspec(naked) void __cdecl rts_custom_regions_exit_1000af40() {
    __asm {
        mov cl, byte ptr [rts_custom_region_exit_guard_1003f00e]
        mov al, 1
        _emit 084h
        _emit 0c8h
        jne done
        or cl, al
        mov byte ptr [rts_custom_region_exit_guard_1003f00e], cl
    done:
        _emit 0c3h
    }
}

// RTS 1000B900: 44 bytes; its sole caller discards volatile registers and flags.
RtsCustomRegion* __fastcall rts_custom_region_construct_1000b900(
    RtsCustomRegion* region, void*) {
    auto* bytes = reinterpret_cast<volatile std::uint8_t*>(region);
    auto flags = bytes[4];
    region->allocated_blocks = 0;
    flags &= 0xfc;
    region->first_free = nullptr;
    bytes[4] = flags;
    auto& packed = *reinterpret_cast<volatile std::uint32_t*>(bytes + 5);
    const auto high_bits = packed & 0xc0000000u;
    region->last_free = nullptr;
    packed = high_bits;
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 13) = 0;
    region->begin = nullptr;
    region->end = nullptr;
    return region;
}
}
