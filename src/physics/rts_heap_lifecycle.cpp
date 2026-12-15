#include "../platform/msvc_alias.h"
#include "rts_custom_memory.h"

namespace nr::physics {


// rts.dll 1000BF10, 43 bytes. The original mode byte is not normalized.
std::int32_t __cdecl rts_memory_initialize_direct_1000bf10(std::uint32_t argument) {
#ifndef _WIN32
    (void)argument;
    *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_heap_enabled_10045111) = 1;
    *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_global_mode_10045110) = 1;
    if (rts_memory_change_directory_10007ee0(rts_memory_start_directory_10008040()) != 0) {
        rts_memory_load_profiles_10010b50(0, rts_memory_core_profile_1002b5d4);
    }
    return 1;
#else
    const auto mode = *reinterpret_cast<volatile std::uint8_t*>(&argument);
    *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_heap_enabled_10045111) = 1;
    *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_global_mode_10045110) = mode;
    if (mode != 0) return 1;
    const auto result = rts_custom_start_heap_1000b1f0();
    rts_memory_initialize_touch_1000c8f0();
    return result;
#endif
}

// rts.dll 1000BF40, 36 bytes. Touch shutdown precedes native heap cleanup.
void __cdecl rts_memory_shutdown_direct_1000bf40() {
    const auto mode = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_global_mode_10045110);
    if (mode == 0) {
        rts_memory_stop_touch_1000c930();
        rts_custom_stop_heap_1000b290();
    }
    *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_heap_enabled_10045111) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_global_mode_10045110) = 0;
}

// rts.dll 1000B1F0, 159 bytes. Only native region endpoints receive startup stores.
std::int32_t __cdecl rts_custom_start_heap_1000b1f0() {
    if (rts_memory_change_directory_10007ee0(rts_memory_start_directory_10008040()) == 0) return 0;
    rts_memory_load_profiles_10010b50(0, rts_memory_core_profile_1002b5d4);
    auto& reserved = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_reserved_bytes_10045114);
    reserved = reserved << 10;
    for (auto& region : rts_custom_regions_1003f010) {
        region.begin = nullptr;
        region.end = nullptr;
    }
    *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_allocated_bytes_10045124) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_peak_bytes_10045128) = 0;
    *reinterpret_cast<std::uint32_t* volatile*>(&rts_custom_large_head_1004511c) = nullptr;
    MEMORYSTATUS status;
    NR_ASSERT_LAYOUT_32((sizeof(status) == 32), "");
    status.dwLength = 32;
    ::GlobalMemoryStatus(&status);
    const auto bytes = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_region_bytes_1002b49c);
    const auto physical = *reinterpret_cast<volatile std::uint32_t*>(&status.dwTotalPhys);
    *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_physical_bytes_10045118) = physical;
    return rts_custom_create_region_1000b2b0(nullptr, bytes, 0, 0) != 0;
}

// rts.dll 1000B290, 24 bytes.
void __cdecl rts_custom_stop_heap_1000b290() {
    if (*reinterpret_cast<volatile std::uint8_t*>(rts_memory_report_peak_10045120) != 0)
        rts_memory_write_peak_report_1000b8c0();
    rts_custom_release_regions_1000b430();
    rts_custom_release_large_list_1000b460();
}

// rts.dll 1000B430, 35 bytes.
void __cdecl rts_custom_release_regions_1000b430() {
    for (auto& region : rts_custom_regions_1003f010) {
        if (region.begin != nullptr) rts_custom_release_region_1000b410(&region);
    }
}

// rts.dll 1000B460, 28 bytes. Reload the canonical head after each real release.
void __cdecl rts_custom_release_large_list_1000b460() {
    auto* block = *reinterpret_cast<std::uint32_t* volatile*>(&rts_custom_large_head_1004511c);
    while (block != nullptr) {
        rts_custom_free_large_1000b500(block);
        block = *reinterpret_cast<std::uint32_t* volatile*>(&rts_custom_large_head_1004511c);
    }
}

}
