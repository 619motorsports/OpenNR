#include "recording_ambient.h"
#include "session_transition.h"
#include "session_protected_double.h"
#include "recording_result_state.h"
#include "record_controller_finish.h"
#include "menus/menu_voice_lifecycle.h"
#include "menus/audio_tick.h"
#include "menus/sound_resource_startup.h"
#include "menus/sound_bank_pcm.h"
#include "physics/track_coordinates.h"
#include "core/x87_integer.h"
#include "core/x87_trig.h"

namespace nr2003::network {
float ambient_voice_fade_00750988 = 1.0f;

namespace {
enum AmbientOffset : std::uint32_t {
    voice_count = 0x00,
    session_kind = 0x04,
    sent_gain = 0x08,
    target_gain = 0x0c,
    mix_gain = 0x10,
    active = 0x15,
    update_tick = 0x18,
    live = 0x1c,
    fading = 0x1d,
};

constexpr float fade_step = 0.02f;    // 006EA48C
constexpr float event_scale = 255.0f; // 006EE4D0
using core::X87Order;

template<class T>
volatile T& field(void* base, std::uint32_t offset = 0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base) + offset);
}

template<class T>
volatile T& state(AmbientOffset offset) {
    return field<T>(ambient_voice_state_00d8c308, offset);
}

std::int32_t count() {
    return state<std::int32_t>(voice_count);
}

void** slot(std::int32_t index) {
    return reinterpret_cast<void**>(reinterpret_cast<std::uintptr_t>(ambient_voice_slots_00d8ac78)
        + static_cast<std::uint32_t>(index) * 0x60u + 0x5cu);
}

X87Order compare_threshold(AmbientOffset offset) {
    return core::binding_compare_double(core::binding_load_float(state<float>(offset)),
        menus::sound_bank_mix_threshold_006ef6d8);
}

void assign(void** output, void** source, bool retain_helper) {
    auto* const old = field<void*>(output);
    if (old == field<void*>(source)) return;

    if (old != nullptr && --field<std::uint32_t>(old, 4) == 0) {
        using Destroy = void (__thiscall*)(void*, std::uint32_t);
        auto* const table = field<void*>(old);
        field<Destroy>(table)(old, 1);
    }

    auto* const next = field<void*>(source);
    field<void*>(output) = next;
    if (retain_helper) menus::retain_audio_voice_reference_00483be0(output);
    else if (next != nullptr) ++field<std::uint32_t>(next, 4);
}

void clear_slot(void** output, void** temporary, bool retain_helper) {
    auto** const source = reinterpret_cast<void**>(clear_session_object_holder_004ed0c0(temporary));
    assign(output, source, retain_helper);
    release_session_object_holder_004ed160(temporary);
}

void clear_slots(std::int32_t initial_count, bool retain_helper, void** temporary) {
    if (initial_count <= 0) return;
    std::int32_t index = 0;
    do {
        clear_slot(slot(index), temporary, retain_helper);
        ++index;
    } while (index < count());
}

void create_slots(std::int32_t initial_count, std::uint32_t group, bool retain_helper, void** temporary) {
    if (initial_count <= 0) return;
    std::int32_t index = 0;
    do {
        auto** const output = slot(index);
        const auto resource = reinterpret_cast<std::uintptr_t>(
            static_cast<void* volatile&>(menus::sound_resources_00d8c358[10]));
        const auto position = reinterpret_cast<std::uintptr_t>(output) - 0x58u;
        auto** const source = menus::create_menu_voice_holder_004ed0d0(
            temporary, nullptr, resource, position, group, 0, 0, 6, 1, 0, 0, 0);
        assign(output, source, retain_helper);
        release_session_object_holder_004ed160(temporary);
        if (field<void*>(output) == nullptr) {
            state<std::uint8_t>(active) = 0;
            for (std::int32_t made = 0; made < index; ++made) clear_slot(slot(made), temporary, false);
            return;
        }
        ++index;
    } while (index < count());
}

__attribute__((used, noinline)) void __fastcall write_gain_event(const volatile float* gain) {
    begin_controller_event_00501870(18);
    if (auto* const payload = static_cast<volatile std::uint8_t*>(reserve_controller_event_00501a20(1))) {
        const auto scaled = core::binding_multiply_float(core::binding_load_float(*gain), event_scale);
        *payload = static_cast<std::uint8_t>(core::binding_truncate_integer(scaled));
    }
}
}

// 00593470: sample the count again after releasing each temporary holder.
__declspec(noinline) void __cdecl clear_ambient_voices_00593470() {
    void* temporary;
    clear_slots(count(), false, &temporary);
}

// 00593650: use group one for live races and group two during replay.
__declspec(noinline) void __cdecl prepare_ambient_voices_00593650(std::uint32_t force) {
    void* temporary;
    if (static_cast<std::uint8_t>(force) == 0) {
        state<std::uint8_t>(live) = 1;
        if (selected_session_kind_00567280() == state<std::int32_t>(session_kind)) return;
        state<std::int32_t>(session_kind) = selected_session_kind_00567280();
        state<std::uint32_t>(update_tick) = 0;
        state<std::uint32_t>(sent_gain) = 0;
        const auto selected = selected_session_kind_00567280();
        const auto limit = count();
        if (selected == 7) {
            state<std::uint32_t>(target_gain) = 0x3ecccccdu;
            state<std::uint8_t>(active) = 1;
            create_slots(limit, 1, true, &temporary);
        } else {
            state<std::uint8_t>(active) = 0;
            state<std::uint32_t>(target_gain) = 0;
            clear_slots(limit, true, &temporary);
        }
        return;
    }

    const auto previous = compare_threshold(sent_gain);
    state<std::uint8_t>(live) = 0;
    state<std::int32_t>(session_kind) = 0;
    if ((previous == X87Order::less || state<std::uint8_t>(active) == 0) &&
        compare_threshold(target_gain) == X87Order::greater) {
        state<std::uint32_t>(sent_gain) = state<std::uint32_t>(target_gain);
        const auto limit = count();
        state<std::uint8_t>(active) = 1;
        create_slots(limit, 2, false, &temporary);
        return;
    }
    if (compare_threshold(sent_gain) == X87Order::greater && compare_threshold(target_gain) == X87Order::less) {
        const auto limit = count();
        state<std::uint8_t>(active) = 0;
        clear_slots(limit, false, &temporary);
    }
}

// 00593990: read and round the scaled gain again for each holder.
__declspec(noinline) void __cdecl apply_ambient_gain_00593990(std::uint32_t, std::uint32_t) {
    const auto* homes = static_cast<const unsigned char*>(__builtin_frame_address(0)) + 8;
    const bool fixed = static_cast<const volatile std::uint8_t*>(homes)[4] != 0;
    for (std::int32_t index = 0; index < count(); ++index) {
        std::uint32_t gain;
        if (fixed) {
            gain = state<std::uint32_t>(target_gain);
        } else {
            const auto scaled = core::binding_multiply_float(core::binding_load_float(ambient_voice_fade_00750988),
                *reinterpret_cast<const volatile float*>(homes));
            core::binding_store_float(&gain, scaled);
        }
        menus::set_voice_holder_gain_004ed190(slot(index), nullptr, gain);
    }
}

// 00593A00: leave the extended result in ST(0).
__declspec(noinline) long double __cdecl ambient_gain_00593a00() {
    const auto one = core::binding_load_float(nr::physics::track_one_006e97d8);
    const auto remaining = core::binding_subtract_float(one, state<float>(target_gain));
    const auto mixed = core::binding_multiply_float(remaining, state<float>(mix_gain));
    return core::binding_add_float(mixed, state<float>(target_gain));
}

// 00593A20: commit has no argument but must inherit the original gain word and return address.
__declspec(naked) void __cdecl publish_ambient_gain_00593a20(std::uint32_t) {
    __asm {
        lea ecx, [esp+4]
        call write_gain_event
        jmp commit_controller_event_00501a40
    }
}

// 00593510: reuse the incoming mode word for the rounded gain and the publish tail.
__declspec(noinline) void __cdecl update_ambient_voices_00593510(std::uint32_t) {
    auto* const home = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto& gain = *reinterpret_cast<const volatile float*>(home);
    auto tick = (state<std::uint32_t>(update_tick) + 1u) & 0x80000003u;
    if (static_cast<std::int32_t>(tick) < 0) tick = ((tick - 1u) | 0xfffffffcu) + 1u;
    state<std::uint32_t>(update_tick) = tick;
    if (*reinterpret_cast<const volatile std::uint8_t*>(home) != 0) {
        prepare_ambient_voices_00593650(1);
        apply_ambient_gain_00593990(0, 1);
        return;
    }

    bool fade = state<std::uint8_t>(fading) != 0;
    if (!fade) {
        auto* const client = client_race_interface_00538b30();
        if ((field<std::uint8_t>(client, 0x2c) & 4u) != 0) {
            state<std::uint8_t>(fading) = 1;
            static_cast<volatile float&>(ambient_voice_fade_00750988) = 1.0f;
        } else {
            fade = state<std::uint8_t>(fading) != 0;
        }
    }
    if (fade) {
        const auto& zero = nr::physics::track_zero_006ea454;
        if (core::binding_compare_float(core::binding_load_float(ambient_voice_fade_00750988), zero)
            != X87Order::greater) return;
        const auto next = core::binding_subtract_float(core::binding_load_float(ambient_voice_fade_00750988), fade_step);
        core::binding_copy_float(&ambient_voice_fade_00750988, next);
        if (core::binding_compare_float(next, zero) == X87Order::less) {
            clear_ambient_voices_00593470();
            [[clang::musttail]] return publish_ambient_gain_00593a20(0);
        }
    }

    prepare_ambient_voices_00593650(0);
    *home = 0;
    if (selected_session_kind_00567280() == 7) {
        core::binding_store_float(const_cast<std::uint32_t*>(home), ambient_gain_00593a00());
        apply_ambient_gain_00593990(*home, 0);
    }

    // The native parity test skips equality only. An unordered gain still updates sent_gain.
    if (core::binding_compare_float(core::binding_load_float(gain), state<float>(sent_gain)) == X87Order::equal) return;
    const auto counter = state<std::uint32_t>(update_tick);
    state<std::uint32_t>(sent_gain) = *home;
    if (counter == 1 || core::binding_compare_double(core::binding_load_float(gain),
            menus::sound_bank_mix_threshold_006ef6d8) == X87Order::less) {
        [[clang::musttail]] return publish_ambient_gain_00593a20(*home);
    }
}
}
namespace nr2003::menus {
// 004ED190: keep the caller's gain word, return address, and the setter's raw EAX result.
__declspec(naked) void __fastcall set_voice_holder_gain_004ed190(void**, void*, std::uint32_t) {
    __asm {
        mov ecx, [ecx]
        test ecx, ecx
        jz empty_holder
        mov eax, [esp+4]
        mov [esp+4], eax
        jmp set_menu_voice_gain_004f0790
    empty_holder:
        ret 4
    }
}
}
