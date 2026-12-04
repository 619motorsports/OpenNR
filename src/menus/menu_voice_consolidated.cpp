#include "menu_voice_lifecycle.h"
#include <cstring>
#include <intrin.h>
#include "../physics/track_coordinates.h"
#include "../core/crt_startup.h"
#include "audio_tick.h"

// === src/menus/menu_voice_lifetime.cpp ===
namespace nr2003::menus {
using pump_detail::field;
using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;

// Main 004F0790: clamp [0, 1], preserving raw bits for NaN / in-range values.
std::uint32_t __fastcall set_menu_voice_gain_004f0790(void* voice, void*, std::uint32_t raw) {
    float value = 0.0f;
    std::memcpy(&value, &raw, sizeof(value));
    auto* slot = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(voice) + 0x20);
    if (value < track_zero_006ea454) {
        *slot = 0u;
    } else if (value > track_one_006e97d8) {
        *slot = 0x3f800000u;
    } else {
        *slot = raw;
    }
    return raw;
}

// Main 004F06F0..004F070D captures the child before publishing the derived table.
__declspec(noinline) void __fastcall dispose_menu_voice_004f06f0(void* voice, void*) {
    void* const child = _InterlockedExchangePointer(
        reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(voice) + 8), nullptr);
    *reinterpret_cast<void* const* volatile*>(voice) = menu_voice_table_006f3a30;
    if (child != nullptr) {
        const auto table = *reinterpret_cast<const volatile std::uint32_t*>(child);
        const auto destroy = *reinterpret_cast<const volatile std::uint32_t*>(table);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(destroy)(child, 1);
    }
    *reinterpret_cast<void* const* volatile*>(voice) = menu_voice_base_table_006f3a34;
}

#pragma runtime_checks("", off)
// Main 004F0AB0..004F0AD2 reads the caller's delete byte after disposal.
__declspec(noinline) void* __fastcall delete_menu_voice_004f0ab0(void* voice, void*, std::uint32_t) {
    dispose_menu_voice_004f06f0(voice, nullptr);
    const auto* flags = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flags & 1u) != 0) recycle_menu_voice_004f0730(voice, 347);
    return voice;
}
// Main 004F0AE0..004F0AFF captures the delete byte before publishing the base table.
__declspec(noinline) void* __fastcall delete_menu_voice_base_004f0ae0(void* voice, void*, std::uint32_t) {
    const auto* flags = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    const auto captured = *flags;
    *reinterpret_cast<void* const* volatile*>(voice) = menu_voice_base_table_006f3a34;
    if ((captured & 1u) != 0) mem_free_005cfccc(voice);
    return voice;
}
#pragma runtime_checks("", restore)
}
#pragma runtime_checks("", restore)

// === src/menus/menu_voice_startup.cpp ===
namespace nr2003::menus {
// Main 004F05C0: the native exit callback is a single RET.
void __cdecl finalize_menu_voice_pool_004f05c0() {}
std::int32_t __cdecl register_menu_voice_pool_exit_004f05b0() {
    return core::register_exit_006c4f40(finalize_menu_voice_pool_004f05c0);
}
std::int32_t __cdecl start_menu_voice_pool_004f0550() {
    initialize_menu_voice_pool_004f0560();
    return register_menu_voice_pool_exit_004f05b0();
}
void __cdecl publish_menu_voice_pool_004f05d0() {
    network::publish_session_reference_pool_004f05e0();
}
}

// === src/menus/menu_voice_data.cpp ===
namespace nr2003::menus {
extern const std::uint8_t audio_voice_duration_sentinel_006f3a2c[4] = {0, 0, 0x80, 0xbf};
void* const menu_voice_table_006f3a30[1] = {reinterpret_cast<void*>(delete_menu_voice_004f0ab0)};
void* const menu_voice_base_table_006f3a34[1] = {reinterpret_cast<void*>(delete_menu_voice_base_004f0ae0)};
}
