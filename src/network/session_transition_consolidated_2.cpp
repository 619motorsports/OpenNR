#include "session_transition.h"
#include "internet_client_fields.h"
#include "menus/audio_root_registry.h"
#include "menus/audio_tick.h"
#include <intrin.h>
#include "physics/track_coordinates.h"
#include <cmath>

// === src/network/session_transition_snapshot.cpp ===
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}

namespace nr2003::network {

extern std::uint8_t session_transition_destroyed_00c5c279;

namespace {

void fill_transition_words(void* base, std::uint32_t offset, std::uint32_t count, std::uint32_t value) {
    for (; count != 0; --count, offset += 4)
        client_field<std::uint32_t>(base, offset) = value;
}

void release_snapshot_reference(void* object) {
    if (!object) return;
    auto& refs = client_field<std::uint32_t>(object, 4);
    const auto remaining = refs - 1u;
    refs = remaining;
    if (remaining == 0) {
        using Destroy = void (__thiscall*)(void*, std::uint32_t);
        reinterpret_cast<Destroy>((*static_cast<void***>(object))[0])(object, 1);
    }
}

void copy_snapshot_reference(void* volatile& slot, void** source) {
    // The old object's destructor can write to the temporary.
    auto* const next = client_field<void*>(source, 0);
    slot = next;
    if (next) {
        auto& refs = client_field<std::uint32_t>(next, 4);
        refs = refs + 1u;
    }
}

} // namespace

// Main 00568A20..00568C2F. All four holder lifetimes reuse the saved-ECX local.
__declspec(noinline) void __thiscall SessionTransition::initialize_00568a20(void*, void*, std::uint32_t) {
    constexpr auto one = 0x3f800000u;
    constexpr auto unset = 0xffffffffu;
    auto* const scratch = core::main_zero_state_00761000 + (0x00c5c1c8 - 0x00761000);
    fill_transition_words(scratch, 0, 0x2c, 0);
    client_field<std::uint16_t>(scratch, 0xb0) = 0;
    static_cast<volatile std::uint8_t&>(session_transition_destroyed_00c5c279) = 0;
    client_field<std::uint32_t>(scratch, 0xad) = unset;
    client_field<std::uint32_t>(scratch, 0xa9) = 0;

    void* temporary;
    client_field<std::uint32_t>(this, 0) = one;
    {
        auto** const source = reinterpret_cast<void**>(clear_session_audio_holder_006c4980(&temporary));
        auto& slot = client_field<void*>(this, 8);
        auto* const old = slot;
        if (old != client_field<void*>(source, 0)) {
            if (old) menus::release_audio_reference_004c0e30(old);
            slot = client_field<void*>(source, 0);
            menus::retain_audio_root_reference_004f0120(const_cast<void**>(&slot));
        }
        release_session_audio_holder_006c4a00(&temporary);
    }
    client_field<std::uint32_t>(this, 4) = 0;
    client_field<std::uint32_t>(this, 0xc) = 0;
    client_field<std::uint8_t>(this, 0x162) = 0;
    {
        auto** const source = reinterpret_cast<void**>(clear_session_object_holder_004ed0c0(&temporary));
        auto& slot = client_field<void*>(this, 0x192);
        auto* const old = slot;
        if (old != client_field<void*>(source, 0)) {
            if (old) menus::release_audio_reference_004c0e30(old);
            copy_snapshot_reference(slot, source);
        }
        release_session_object_holder_004ed160(&temporary);
    }
    fill_transition_words(this, 0x165, 3, unset);
    fill_transition_words(this, 0x171, 6, 0);
    {
        auto** const source = reinterpret_cast<void**>(clear_session_audio_holder_006c4980(&temporary));
        auto& slot = client_field<void*>(this, 0x19a);
        auto* const old = slot;
        if (old != client_field<void*>(source, 0)) {
            release_snapshot_reference(old);
            copy_snapshot_reference(slot, source);
        }
        release_session_audio_holder_006c4a00(&temporary);
    }
    client_field<std::uint32_t>(this, 0x196) = 0;
    client_field<std::uint32_t>(this, 0x19e) = 0;
    client_field<std::uint8_t>(this, 0x2f4) = 0;
    {
        auto** const source = reinterpret_cast<void**>(clear_session_object_holder_004ed0c0(&temporary));
        auto& slot = client_field<void*>(this, 0x324);
        auto* const old = slot;
        if (old != client_field<void*>(source, 0)) {
            release_snapshot_reference(old);
            copy_snapshot_reference(slot, source);
        }
        release_session_object_holder_004ed160(&temporary);
    }

    // Read the actual argument homes after the last release.
    auto* const homes = static_cast<std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    auto* const model = client_field<void*>(homes, 4);
    client_field<std::uint32_t>(this, 0x2f7) = unset;
    auto* const model_head = client_field<void*>(homes, 0);
    client_field<std::uint32_t>(this, 0x2fb) = unset;
    client_field<std::uint32_t>(this, 0x2ff) = unset;
    const auto mode = client_field<std::uint32_t>(homes, 8);
    fill_transition_words(this, 0x303, 6, 0);
    client_field<void*>(this, 0x32c) = model;
    client_field<void*>(this, 0x328) = model_head;
    client_field<std::uint32_t>(this, 0x330) = mode;
    client_field<std::uint32_t>(this, 0x334) = 0;
    client_field<std::uint32_t>(this, 0x338) = one;
    fill_transition_words(this, 0x33c, 5, 0);
    client_field<std::uint32_t>(this, 0x350) = one;
    client_field<std::uint32_t>(this, 0x354) = 0;
}

// Main 00568C30. Clear the session flag before releasing either snapshot.
void __thiscall SessionTransition::destroy_00568c30() {
    static_cast<volatile std::uint8_t&>(session_transition_destroyed_00c5c279) = 0;
    const auto address = reinterpret_cast<std::uintptr_t>(this);
    reset_session_snapshot_00568c60(reinterpret_cast<void*>(address + 4));
    reset_session_snapshot_00568c60(reinterpret_cast<void*>(address + 0x196));
}

// NR2003.exe 00568C60..00568D04. The actual input word holds both temporary references.
__declspec(noinline) std::uint32_t __stdcall reset_session_snapshot_00568c60(void*) {
    auto** const holder = static_cast<void**>(_AddressOfReturnAddress()) + 1;
    struct Capture { void* record; void** holder; void* old; void* next; std::uint32_t raw; };
    volatile Capture saved{client_field<void*>(holder, 0), holder, nullptr, nullptr, 0};
    if (client_field<void*>(saved.record, 4) != nullptr) {
        saved.raw = clear_session_audio_holder_006c4980(saved.holder);
        saved.old = client_field<void*>(saved.record, 4);
        if (saved.old != client_field<void*>(saved.holder, 0)) {
            if (saved.old != nullptr) {
                const auto count = client_field<std::uint32_t>(saved.old, 4) - 1u;
                client_field<std::uint32_t>(saved.old, 4) = count;
                if (count == 0) {
                    using Destroy = std::uint32_t (__thiscall*)(void*, std::uint32_t);
                    auto* method = (*static_cast<void***>(saved.old))[0];
                    reinterpret_cast<Destroy>(method)(saved.old, 1);
                }
            }
            saved.next = client_field<void*>(saved.holder, 0);
            saved.raw = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(saved.next));
            client_field<void*>(saved.record, 4) = saved.next;
            if (saved.next != nullptr) ++client_field<std::uint32_t>(saved.next, 4);
        }
        saved.raw = release_session_audio_holder_006c4a00(saved.holder, saved.raw);
    }
    client_field<std::uint32_t>(saved.record, 0) = 0;
    client_field<std::uint32_t>(saved.record, 8) = 0;
    client_field<std::uint8_t>(saved.record, 0x15E) = 0;
    saved.raw = clear_session_object_holder_004ed0c0(saved.holder);
    saved.old = client_field<void*>(saved.record, 0x18E);
    if (saved.old != client_field<void*>(saved.holder, 0)) {
        if (saved.old != nullptr) {
            const auto count = client_field<std::uint32_t>(saved.old, 4) - 1u;
            client_field<std::uint32_t>(saved.old, 4) = count;
            if (count == 0) {
                using Destroy = std::uint32_t (__thiscall*)(void*, std::uint32_t);
                auto* method = (*static_cast<void***>(saved.old))[0];
                reinterpret_cast<Destroy>(method)(saved.old, 1);
            }
        }
        saved.next = client_field<void*>(saved.holder, 0);
        saved.raw = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(saved.next));
        client_field<void*>(saved.record, 0x18E) = saved.next;
        if (saved.next != nullptr) ++client_field<std::uint32_t>(saved.next, 4);
    }
    saved.raw = release_session_object_holder_004ed160(saved.holder, saved.raw);
    client_field<std::uint32_t>(saved.record, 0x186) = 0;
    client_field<std::uint32_t>(saved.record, 0x18A) = 0;
    return saved.raw;
}

}

// === src/network/session_transition_scalar.cpp ===
namespace nr2003::network {
using nr::physics::track_one_006e97d8;

// NR2003.exe 00569210..00569224.
float __cdecl session_square_complement_00569210(float value) {
    const float diff = track_one_006e97d8 - value;
    return track_one_006e97d8 - diff * diff;
}

// NR2003.exe 00569230..00569242.
float __cdecl session_root_complement_00569230(float value) {
    return track_one_006e97d8 - std::sqrt(track_one_006e97d8 - value);
}

// NR2003.exe 00569250..00569258.
float __cdecl session_square_00569250(float value) {
    return value * value;
}

// NR2003.exe 00569260..00569266.
float __cdecl session_root_00569260(float value) {
    return std::sqrt(value);
}

}
