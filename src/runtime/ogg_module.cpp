#include "ogg_native.h"
#ifdef _WIN32
#include <intrin.h>
#endif

namespace ogg_native {

const std::uint32_t bit_masks_10004010[33] = {
    0x00000000u, 0x00000001u, 0x00000003u, 0x00000007u,
    0x0000000fu, 0x0000001fu, 0x0000003fu, 0x0000007fu,
    0x000000ffu, 0x000001ffu, 0x000003ffu, 0x000007ffu,
    0x00000fffu, 0x00001fffu, 0x00003fffu, 0x00007fffu,
    0x0000ffffu, 0x0001ffffu, 0x0003ffffu, 0x0007ffffu,
    0x000fffffu, 0x001fffffu, 0x003fffffu, 0x007fffffu,
    0x00ffffffu, 0x01ffffffu, 0x03ffffffu, 0x07ffffffu,
    0x0fffffffu, 0x1fffffffu, 0x3fffffffu, 0x7fffffffu,
    0xffffffffu
};
const std::uint32_t capture_pattern_10004094 = 0x5367674fu;
volatile std::uint32_t crc_table_100040a0[256]{};
volatile std::uint32_t crc_state_100044a0{};

// ogg.dll 10001780..100017A1. Ghidra's void return guess omits EAX.
std::uint32_t NR_OGG_CDECL crc_entry_10001780(std::uint32_t value) {
    auto remainder = value << 24;
    for (unsigned bit = 0; bit < 8; ++bit)
        remainder = (remainder << 1) ^ ((remainder & 0x80000000u) ? 0x04c11db7u : 0u);
    return remainder;
}

// ogg.dll 10001740..10001775. The native guard stays zero.
void NR_OGG_CDECL initialize_crc_10001740() {
    if (crc_state_100044a0 == 0) {
        for (std::uint32_t index = 0; index < 256; ++index)
            crc_table_100040a0[index] = crc_entry_10001780(index);
        crc_state_100044a0 = 0;
    }
}

// ogg.dll 10001C00..10001C80. Lengths and input pointers are captured once.
void NR_OGG_CDECL checksum_page_10001c00(OggPage* argument) {
    auto& page = *static_cast<volatile OggPage*>(argument);
    std::uint32_t checksum = 0;
    const auto header_bytes = page.header_bytes;
    if (header_bytes > 0) {
        const auto* header = static_cast<const volatile std::uint8_t*>(page.header);
        for (std::int32_t index = 0; index < header_bytes; ++index)
            checksum = (checksum << 8) ^ crc_table_100040a0[header[index] ^ (checksum >> 24)];
    }
    const auto body_bytes = page.body_bytes;
    if (body_bytes > 0) {
        const auto* body = static_cast<const volatile std::uint8_t*>(page.body);
        for (std::int32_t index = 0; index < body_bytes; ++index)
            checksum = (checksum << 8) ^ crc_table_100040a0[body[index] ^ (checksum >> 24)];
    }
    static_cast<volatile std::uint8_t*>(page.header)[22] = static_cast<std::uint8_t>(checksum);
    static_cast<volatile std::uint8_t*>(page.header)[23] = static_cast<std::uint8_t>(checksum >> 8);
    static_cast<volatile std::uint8_t*>(page.header)[24] = static_cast<std::uint8_t>(checksum >> 16);
    static_cast<volatile std::uint8_t*>(page.header)[25] = static_cast<std::uint8_t>(checksum >> 24);
}

#ifdef _WIN32
using Initializer = void (__cdecl*)();
using DllCallback = std::int32_t (__stdcall*)(void*, std::uint32_t, void*);
Initializer initializers_10004000[2]{};
volatile std::uint32_t attach_count_100044a4{};
volatile std::uint32_t fdiv_state_100044a8{};
Initializer* volatile onexit_end_100044ac{};
Initializer* volatile onexit_begin_100044b0{};
DllCallback volatile raw_callback_100044b4{};

extern "C" {
__declspec(dllimport) volatile std::uint32_t _adjust_fdiv;
__declspec(dllimport) void __cdecl _initterm(Initializer*, Initializer*);
__declspec(dllimport) std::int32_t __stdcall DisableThreadLibraryCalls(void*);
}

// ogg.dll 100024A1..1000254B; genuine stdcall three-word boundary.
extern "C" std::int32_t __stdcall ogg_crt_init_100024a1(void*, std::uint32_t reason, void*) {
    if (reason == 0) {
        if (static_cast<std::int32_t>(attach_count_100044a4) <= 0) return 0;
        attach_count_100044a4 = attach_count_100044a4 - 1u;
    }
    fdiv_state_100044a8 = _adjust_fdiv;
    if (reason == 1) {
        auto* const memory = static_cast<Initializer*>(malloc(128));
        onexit_begin_100044b0 = memory;
        if (memory == nullptr) return 0;
        *reinterpret_cast<volatile std::uint32_t*>(memory) &= 0u;
        onexit_end_100044ac = onexit_begin_100044b0;
        _initterm(initializers_10004000, initializers_10004000 + 1);
        attach_count_100044a4 = attach_count_100044a4 + 1u;
    } else if (reason == 0) {
        auto begin = reinterpret_cast<std::uintptr_t>(onexit_begin_100044b0);
        if (begin != 0) {
            auto cursor = reinterpret_cast<std::uintptr_t>(onexit_end_100044ac) - 4u;
            while (cursor >= begin) {
                const auto callback = *reinterpret_cast<Initializer const volatile*>(cursor);
                if (callback != nullptr) {
                    callback();
                    begin = reinterpret_cast<std::uintptr_t>(onexit_begin_100044b0);
                }
                cursor -= 4u;
            }
            free(reinterpret_cast<void*>(begin));
            *reinterpret_cast<volatile std::uint32_t*>(&onexit_begin_100044b0) &= 0u;
        }
    }
    return 1;
}

// ogg.dll 100025F0..1000260F. The OS result does not change the return value.
extern "C" std::int32_t __stdcall ogg_dll_main_100025f0(void* module, std::uint32_t reason, void*) {
    if (reason == 1 && raw_callback_100044b4 == nullptr)
        DisableThreadLibraryCalls(module);
    return 1;
}

// ogg.dll 1000254C..100025E8. The reason home also holds the native result.
extern "C" std::int32_t __stdcall ogg_dll_entry_1000254c(void*, std::uint32_t, void*) {
    auto* const homes = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* const module = reinterpret_cast<void*>(homes[0]);
    const auto reason = homes[1];
    auto* const reserved = reinterpret_cast<void*>(homes[2]);
    if (reason == 0) {
        if (attach_count_100044a4 == 0) return 0;
    } else if (reason == 1 || reason == 2) {
        const auto before = raw_callback_100044b4;
        if (before != nullptr && before(module, reason, reserved) == 0) return 0;
        if (ogg_crt_init_100024a1(module, reason, reserved) == 0) return 0;
    }
    const auto result = ogg_dll_main_100025f0(module, reason, reserved);
    homes[1] = static_cast<std::uint32_t>(result);
    if (reason == 1) {
        if (result != 0) return static_cast<std::int32_t>(homes[1]);
        ogg_crt_init_100024a1(module, 0, reserved);
    }
    if (reason == 0 || reason == 3) {
        if (ogg_crt_init_100024a1(module, reason, reserved) == 0) homes[1] &= 0u;
        if (homes[1] != 0) {
            const auto after = raw_callback_100044b4;
            if (after != nullptr) homes[1] = static_cast<std::uint32_t>(after(module, reason, reserved));
        }
    }
    return static_cast<std::int32_t>(homes[1]);
}
#endif

}
