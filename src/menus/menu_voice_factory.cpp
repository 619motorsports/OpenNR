#include "menu_voice_lifecycle.h"
#include "audio_device_lifetime.h"
#include "audio_buffer_layout.h"
#include <cstring>
#include <intrin.h>

namespace nr2003::menus {
using pump_detail::field;

// Main 004F05F0..004F06DE reuses the seventh argument for the signed sample count.
__declspec(noinline) void* __fastcall construct_menu_voice_004f05f0(void* voice, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* const words = static_cast<std::uint8_t*>(_AddressOfReturnAddress()) + sizeof(void*);
    auto* const args = reinterpret_cast<volatile std::uint32_t*>(words);
    const auto callback = args[7];
    const auto position = args[1];
    const auto user = args[8];
    field<std::uint32_t>(voice, 0xc) = callback;
    const auto bus = args[5];
    field<std::uint32_t>(voice, 0x10) = user;
    const auto flags = args[3];
    field<std::uint32_t>(voice, 0x14) = position;
    const auto group = args[2];
    field<std::uint32_t>(voice, 0x24) = bus;
    field<std::uint32_t>(voice, 0x48) = flags;
    const auto active = *reinterpret_cast<volatile std::uint8_t*>(args + 9);
    field<std::uint32_t>(voice, 0x4c) = group;
    const auto gain = args[4];
    field<std::uint32_t>(voice, 0x28) = 0x3f800000;
    field<std::uint32_t>(voice, 0x30) = 0x3f800000;
    field<std::uint32_t>(voice, 0x3c) = 0x3f800000;
    const auto looping = *reinterpret_cast<volatile std::uint8_t*>(args + 6);
    field<std::uint8_t>(voice, 0x155) = active;

    field<std::uint32_t>(voice, 4) = 0;
    field<void*>(voice, 8) = nullptr;
    field<std::uint32_t>(voice, 0x18) = 0;
    field<std::uint32_t>(voice, 0x1c) = 0;
    field<std::uint32_t>(voice, 0x2c) = 0;
    field<std::uint32_t>(voice, 0x34) = 0;
    field<std::uint32_t>(voice, 0x38) = 0;
    field<std::uint8_t>(voice, 0x50) = 0;
    field<std::uint8_t>(voice, 0x51) = 0;
    field<std::uint32_t>(voice, 0x14e) = 0;
    field<std::uint8_t>(voice, 0x152) = 0;
    field<std::uint8_t>(voice, 0x153) = looping;
    field<std::uint8_t>(voice, 0x154) = 0;
    field<std::uint8_t>(voice, 0x156) = 0;
    field<std::uint32_t>(voice, 0x157) = 0;
    field<void* const*>(voice, 0) = menu_voice_table_006f3a30;
    set_menu_voice_gain_004f0790(voice, nullptr, gain);

    auto* const source = reinterpret_cast<void*>(args[0]);
    if (!source) return voice;
    using Open = void* (__thiscall*)(void*);
    auto* const child = reinterpret_cast<Open>(field<void**>(source, 0)[1])(source);
    field<void*>(voice, 8) = child;
    if (!child) return voice;

    using Prepare = void (__thiscall*)(void*);
    using Length = std::int32_t (__thiscall*)(void*);
    reinterpret_cast<Prepare>(field<void**>(child, 0)[5])(child);
    const auto count = reinterpret_cast<Length>(field<void**>(child, 0)[2])(child);
    args[6] = static_cast<std::uint32_t>(count);
    if (count == -1) {
        std::uint32_t sentinel;
        std::memcpy(&sentinel, audio_voice_duration_sentinel_006f3a2c, sizeof(sentinel));
        field<std::uint32_t>(voice, 0x18) = sentinel;
    } else {
        float scale;
        std::memcpy(&scale, &audio_relative_rate_scale_006f39f0, sizeof(scale));
        field<float>(voice, 0x18) = static_cast<float>(static_cast<double>(static_cast<std::int32_t>(args[6])) * scale);
    }
    return voice;
}

// Main 004ED0D0..004ED15B copies the rest of the arguments after allocating the voice.
__declspec(noinline) void** __fastcall create_menu_voice_holder_004ed0d0(void** holder, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* const words = static_cast<std::uint8_t*>(_AddressOfReturnAddress()) + sizeof(void*);
    auto* const args = reinterpret_cast<volatile std::uint32_t*>(words);
    const auto source = args[0];
    auto& owned = *static_cast<void* volatile*>(holder);
    owned = nullptr;
    if (!source) return holder;
    auto* const storage = allocate_menu_voice_004f0710(347);
    if (!storage) return holder;
    const auto active = args[9];
    const auto user = args[8];
    const auto callback = args[7];
    const auto group = args[2];
    const auto looping = args[6];
    const auto bus = args[5];
    const auto gain = args[4];
    const auto flags = args[3];
    const auto position = args[1];
    auto* const voice = construct_menu_voice_004f05f0(storage, nullptr, source, position, group, flags, gain,
                                                     bus, looping, callback, user, active);
    if (!voice) return holder;
    const auto old_refs = field<std::uint32_t>(voice, 4);
    owned = voice;
    field<std::uint32_t>(voice, 4) = old_refs + 1;
    field<std::uint32_t>(voice, 4) = old_refs + 2;
    field<std::uint32_t>(voice, 4) = old_refs + 1;
    if (old_refs + 1 == 0) {
        using Delete = void (__thiscall*)(void*, std::uint32_t);
        reinterpret_cast<Delete>(field<void**>(voice, 0)[0])(voice, 1);
    }
    register_audio_voice_004eeb20(holder, group);
    return holder;
}

} // namespace nr2003::menus
