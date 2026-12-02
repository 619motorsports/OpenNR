#include "button_audio_input.h"
#include "menu_voice_lifecycle.h"
#include "window_dialog_events.h"

namespace nr2003::menus {
using pump_detail::field;

namespace {

using FillPayloadFn = void(__thiscall*)(void*, std::uint32_t*);
using NotifyParentFn = std::uint32_t(__thiscall*)(void*, void*, std::uint32_t, std::uint32_t);
using ObserverNotifyFn = std::uint32_t(__thiscall*)(void*);

inline std::uint32_t notify_button_parent(void* control, std::uint32_t event_id, std::uint32_t payload) {
    void* parent = field<void*>(control, 0x0A);
    auto* vtable = field<const std::uintptr_t*>(parent, 0);
    return reinterpret_cast<NotifyParentFn>(vtable[0x40 / 4])(parent, control, event_id, payload);
}

} // namespace

// NR2003.exe 00602A90.
std::uint32_t __fastcall clear_button_payload_00602a90(void*, void*, std::uint32_t* output) {
    auto* const captured = output;
    *static_cast<volatile std::uint32_t*>(captured) = 0;
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(captured));
}

// NR2003.exe 0061AC40.
__declspec(noinline) std::uint32_t __fastcall activate_button_control_0061ac40(void* control, void*) {
    std::uint32_t payload = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(control));
    auto* sound = field<void*>(control, 0x17);
    if (sound && !field<std::uint8_t>(control, 0x1ad))
        play_menu_resource_sound_00619cc0(sound, nullptr, field<std::uint32_t>(control, 0x1b));
    auto* vtable = field<const std::uintptr_t*>(control, 0);
    reinterpret_cast<FillPayloadFn>(vtable[0x34 / 4])(control, &payload);
    return notify_button_parent(control, 0xAAA0000u, payload);
}

// NR2003.exe 0060B360.
std::uint32_t __fastcall press_button_control_0060b360(void* control, void*) {
    const auto state = field<std::uint32_t>(control, 0x1ae);
    if (!(state & 4u)) {
        set_layout_child_state_0060b1d0(control, nullptr, (state & 2u) | 4u);
        notify_button_parent(control, 0xAAA1002u, 0u);
        notify_button_parent(control, 0xAAA1001u, 0u);
        const auto period = field<std::uint32_t>(control, 0x1ba);
        if (static_cast<std::int32_t>(period) > 0) {
            field<std::uint32_t>(control, 0x1be) = period << 2;
            activate_button_control_0061ac40(control, nullptr);
        }
    }
    std::uint32_t result = field<std::uint32_t>(control, 0x1c6);
    if (result) result = reinterpret_cast<std::uint32_t(__cdecl*)(void*)>(result)(control);
    auto cursor = field<std::uint32_t>(control, 0x1d6);
    const auto count = field<std::uint32_t>(control, 0x1ca);
    const auto end = cursor + count * 4u;
    while (cursor != end) {
        auto* observer = field<void*>(reinterpret_cast<void*>(cursor), 0);
        auto* observer_vtable = field<const std::uintptr_t*>(observer, 0);
        result = reinterpret_cast<ObserverNotifyFn>(observer_vtable[1])(observer);
        cursor += 4;
    }
    return result;
}

// NR2003.exe 0060B440.
std::uint32_t __fastcall release_button_control_0060b440(void* control, void*) {
    return notify_button_parent(control, 0xAAA1004u, 1u);
}

} // namespace nr2003::menus
