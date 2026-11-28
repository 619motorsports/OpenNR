#include "rts_custom_region_startup.h"
#include "rts_native_crt_startup.h"

namespace nr::physics {

// RTS 1000AF00: 10 bytes.
void __cdecl rts_initializer_1000af00() {
    rts_construct_custom_regions_1000af10();
    rts_register_custom_regions_exit_1000af30();
}

// RTS 1000AF10: 28 bytes.
void __cdecl rts_construct_custom_regions_1000af10() {
    auto cursor = reinterpret_cast<std::uintptr_t>(rts_custom_regions_1003f010);
    for (std::uint32_t remaining = 256; remaining != 0; --remaining) {
        rts_custom_region_construct_1000b900(reinterpret_cast<RtsCustomRegion*>(cursor), nullptr);
        cursor += sizeof(RtsCustomRegion);
    }
}

// RTS 1000AF30: 12 bytes.
void __cdecl rts_register_custom_regions_exit_1000af30() {
    rts_register_exit_100167b9(rts_custom_regions_exit_1000af40);
}

// RTS 1000AF40: 21 bytes.
void __cdecl rts_custom_regions_exit_1000af40() {
    auto* guard = static_cast<volatile std::uint8_t*>(&rts_custom_region_exit_guard_1003f00e);
    const auto flags = *guard;
    if ((flags & 1u) == 0) *guard = static_cast<std::uint8_t>(flags | 1u);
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
