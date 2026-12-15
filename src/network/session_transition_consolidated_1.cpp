#include "session_transition.h"
#include "../platform/ptr32.h"
#include "internet_client_fields.h"
#include "socket_service.h"
#include "core/task_clock_math.h"
#include "menus/audio_root_registry.h"
#include "menus/audio_tick.h"
#include "physics/track_coordinates.h"
#include <intrin.h>

// === src/network/session_transition.cpp ===
namespace nr2003::network {
using nr::physics::track_one_006e97d8;

// NR2003.exe 0055A610..0055A615. The address view has no known storage extent.
SessionTransition* __cdecl default_session_transition_0055a610() {
    return reinterpret_cast<SessionTransition*>(default_session_transition_00c069d7);
}

// Main 00569270..00569278. ECX is the receiver; RET 4 consumes the raw rate word.
__declspec(noinline) void __thiscall SessionTransition::set_replay_rate_00569270(
    std::uint32_t rate_bits) {
    client_field<std::uint32_t>(this, 0) = rate_bits;
}

// NR2003.exe 00568D10..00568D2A. The fourth word comes from the current link.
std::uint32_t __thiscall SessionTransition::set_linked_00568d10(
    std::uint32_t state, std::uint32_t kind, float duration) {
    return set_00568e20(state, kind, duration, client_field<void*>(this, 0xC));
}

// NR2003.exe 00568E20..005691E0. Keep actual argument words live across reference callbacks.
__declspec(noinline) std::uint32_t __thiscall SessionTransition::set_00568e20(
    std::uint32_t state, std::uint32_t kind, float duration, void* link) {
    struct Capture {
        std::uint8_t* receiver;
        void** holder;
        void* old;
        void* next;
        std::uint32_t state, kind, previous, scalar, raw;
        std::int32_t rate;
        std::uint8_t interpolate;
    } volatile saved;
    void* holder_slot = nullptr;
    saved.receiver = reinterpret_cast<std::uint8_t*>(this);
    saved.holder = &holder_slot;
    reset_session_snapshot_00568c60(saved.receiver + 0x196);
    client_field<std::uint32_t>(saved.receiver, 0x196) = client_field<std::uint32_t>(saved.receiver, 4);
    saved.next = client_field<void*>(saved.receiver, 8);
    saved.old = client_field<void*>(saved.receiver, 0x19A);
    if (saved.old != saved.next) {
        if (saved.old != nullptr) menus::release_audio_reference_004c0e30(saved.old);
        client_field<void*>(saved.receiver, 0x19A) = client_field<void*>(saved.receiver, 8);
        menus::retain_audio_root_reference_004f0120(reinterpret_cast<void**>(saved.receiver + 0x19A));
    }
    client_field<std::uint32_t>(saved.receiver, 0x19E) = client_field<std::uint32_t>(saved.receiver, 0xC);
    for (std::uint32_t offset = 0; offset < 0xA8; offset += 4)
        client_field<std::uint32_t>(saved.receiver, 0x1A2 + offset) = client_field<std::uint32_t>(saved.receiver, 0x10 + offset);
    client_field<std::uint8_t>(saved.receiver, 0x24A) = client_field<std::uint8_t>(saved.receiver, 0xB8);
    for (std::uint32_t offset = 0; offset < 0xA8; offset += 4)
        client_field<std::uint32_t>(saved.receiver, 0x24B + offset) = client_field<std::uint32_t>(saved.receiver, 0xB9 + offset);
    client_field<std::uint8_t>(saved.receiver, 0x2F3) = client_field<std::uint8_t>(saved.receiver, 0x161);
    for (std::uint32_t offset = 0; offset < 3; ++offset)
        client_field<std::uint8_t>(saved.receiver, 0x2F4 + offset) = client_field<std::uint8_t>(saved.receiver, 0x162 + offset);
    for (std::uint32_t offset = 0; offset < 12; offset += 4)
        client_field<std::uint32_t>(saved.receiver, 0x2F7 + offset) = client_field<std::uint32_t>(saved.receiver, 0x165 + offset);
    for (std::uint32_t offset = 0; offset < 12; offset += 4)
        client_field<std::uint32_t>(saved.receiver, 0x303 + offset) = client_field<std::uint32_t>(saved.receiver, 0x171 + offset);
    for (std::uint32_t offset = 0; offset < 12; offset += 4)
        client_field<std::uint32_t>(saved.receiver, 0x30F + offset) = client_field<std::uint32_t>(saved.receiver, 0x17D + offset);
    client_field<std::uint8_t>(saved.receiver, 0x31B) = client_field<std::uint8_t>(saved.receiver, 0x189);
    client_field<std::uint32_t>(saved.receiver, 0x31C) = client_field<std::uint32_t>(saved.receiver, 0x18A);
    client_field<std::uint32_t>(saved.receiver, 0x320) = client_field<std::uint32_t>(saved.receiver, 0x18E);
    saved.old = client_field<void*>(saved.receiver, 0x324);
    if (saved.old != client_field<void*>(saved.receiver, 0x192)) {
        if (saved.old != nullptr) menus::release_audio_reference_004c0e30(saved.old);
        saved.next = client_field<void*>(saved.receiver, 0x192);
        client_field<void*>(saved.receiver, 0x324) = saved.next;
        if (saved.next != nullptr) ++client_field<std::uint32_t>(saved.next, 4);
    }
    saved.state = state;
    client_field<std::uint32_t>(saved.receiver, 4) = saved.state;
    saved.raw = clear_session_audio_holder_006c4980(saved.holder);
    saved.old = client_field<void*>(saved.receiver, 8);
    if (saved.old != client_field<void*>(saved.holder, 0)) {
        if (saved.old != nullptr) {
            const auto count = client_field<std::uint32_t>(saved.old, 4) - 1u;
            client_field<std::uint32_t>(saved.old, 4) = count;
            if (count == 0) {
                using Destroy = std::uint32_t (__thiscall*)(void*, std::uint32_t);
                reinterpret_cast<Destroy>((*static_cast<void***>(saved.old))[0])(saved.old, 1);
            }
        }
        saved.next = client_field<void*>(saved.holder, 0);
        saved.raw = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(saved.next));
        client_field<void*>(saved.receiver, 8) = saved.next;
        if (saved.next != nullptr) ++client_field<std::uint32_t>(saved.next, 4);
    }
    release_session_audio_holder_006c4a00(saved.holder, saved.raw);
    saved.next = link;
    client_field<void*>(saved.receiver, 0xC) = saved.next;
    saved.kind = kind;
    bool changed = saved.kind == 1;
    if (!changed) {
        saved.previous = client_field<std::uint32_t>(saved.receiver, 0x196);
        changed = saved.previous != client_field<std::uint32_t>(saved.receiver, 4);
    }
    if (changed) {
        client_field<std::uint8_t>(saved.receiver, 0x162) = 0;
        saved.raw = clear_session_object_holder_004ed0c0(saved.holder);
        saved.old = client_field<void*>(saved.receiver, 0x192);
        if (saved.old != client_field<void*>(saved.holder, 0)) {
            if (saved.old != nullptr) {
                const auto count = client_field<std::uint32_t>(saved.old, 4) - 1u;
                client_field<std::uint32_t>(saved.old, 4) = count;
                if (count == 0) {
                    using Destroy = std::uint32_t (__thiscall*)(void*, std::uint32_t);
                    reinterpret_cast<Destroy>((*static_cast<void***>(saved.old))[0])(saved.old, 1);
                }
            }
            saved.next = client_field<void*>(saved.holder, 0);
            saved.raw = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(saved.next));
            client_field<void*>(saved.receiver, 0x192) = saved.next;
            if (saved.next != nullptr) ++client_field<std::uint32_t>(saved.next, 4);
        }
        release_session_object_holder_004ed160(saved.holder, saved.raw);
    }
    switch (saved.state) {
    case 1:
        saved.previous = client_field<std::uint32_t>(saved.receiver, 0x196);
        if (saved.previous == 2 || saved.previous == 3) {
            const float scalar = client_field<float>(saved.receiver, 0x344);
            client_field<std::uint32_t>(saved.receiver, 0x348) = 0;
            client_field<float>(saved.receiver, 0x344) =
                session_root_00569260(session_square_complement_00569210(scalar));
        } else {
            client_field<std::uint32_t>(saved.receiver, 0x348) = 0;
            client_field<std::uint32_t>(saved.receiver, 0x344) = 0;
        }
        break;
    case 2:
    case 3:
        saved.previous = client_field<std::uint32_t>(saved.receiver, 0x196);
        client_field<std::uint32_t>(saved.receiver, 0x348) = 0x3F800000;
        if (saved.previous == 1) {
            const float scalar = client_field<float>(saved.receiver, 0x344);
            client_field<float>(saved.receiver, 0x344) =
                session_root_complement_00569230(session_square_00569250(scalar));
        } else client_field<std::uint32_t>(saved.receiver, 0x344) = 0;
        client_field<std::uint32_t>(saved.receiver, 0x350) = saved.state == 2 ? 0x3F800000u : 0xBF800000u;
        break;
    case 16:
        if (client_field<std::uint32_t>(saved.receiver, 0x196) == 16) {
            for (std::uint32_t offset = 0; offset < 12; offset += 4)
                client_field<std::uint32_t>(saved.receiver, 0x171 + offset) = client_field<std::uint32_t>(saved.receiver, 0x303 + offset);
            for (std::uint32_t offset = 0; offset < 12; offset += 4)
                client_field<std::uint32_t>(saved.receiver, 0x17D + offset) = client_field<std::uint32_t>(saved.receiver, 0x30F + offset);
        }
        break;
    case 19:
    case 20:
    case 21:
        client_field<std::uint32_t>(saved.receiver, 0x165) = 0xFFFFFFFF;
        client_field<std::uint32_t>(saved.receiver, 0x169) = 0xFFFFFFFF;
        client_field<std::uint32_t>(saved.receiver, 0x16D) = 0xFFFFFFFF;
        break;
    }
    saved.kind = kind;
    if (saved.kind == 1) {
        reset_session_snapshot_00568c60(saved.receiver + 0x196);
        client_field<std::uint32_t>(saved.receiver, 0x338) = 0x3F800000;
        client_field<std::uint32_t>(saved.receiver, 0x33C) = 0;
        saved.rate = task_rate_005f7c50();
        saved.raw = static_cast<std::uint32_t>(
            static_cast<std::int32_t>(static_cast<double>(saved.rate) * static_cast<double>(duration)));
        client_field<std::uint32_t>(saved.receiver, 0x340) = saved.raw;
        return saved.raw;
    }
    if (saved.kind != 0) return saved.kind - 1u;
    saved.rate = task_rate_005f7c50();
    saved.interpolate =
        (static_cast<double>(track_one_006e97d8) / static_cast<double>(saved.rate)) < static_cast<double>(duration)
            ? 1u
            : 0u;
    if (saved.interpolate != 0) {
        client_field<std::uint32_t>(saved.receiver, 0x334) = 0;
        client_field<std::uint32_t>(saved.receiver, 0x338) = 0;
        saved.rate = task_rate_005f7c50();
        client_field<std::uint32_t>(saved.receiver, 0x340) = 0;
        client_field<float>(saved.receiver, 0x33C) = static_cast<float>(
            static_cast<double>(track_one_006e97d8) /
            (static_cast<double>(saved.rate) * static_cast<double>(duration)));
        return static_cast<std::uint32_t>(saved.rate);
    }
    saved.raw = reset_session_snapshot_00568c60(saved.receiver + 0x196);
    client_field<std::uint32_t>(saved.receiver, 0x338) = 0x3F800000;
    client_field<std::uint32_t>(saved.receiver, 0x33C) = 0;
    client_field<std::uint32_t>(saved.receiver, 0x340) = 0;
    return saved.raw;
}

}

// === src/network/session_transition_reference.cpp ===
namespace nr2003::network {

// NR2003.exe 006C4980..006C4988, nine bytes.
std::uint32_t __fastcall clear_session_audio_holder_006c4980(void** cell) {
#ifndef _WIN32
    *reinterpret_cast<volatile std::uint32_t*>(cell) = 0u;
    return nr::platform::ptr_to_u32(cell);
#else
    *static_cast<void* volatile*>(cell) = nullptr;
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(cell));
#endif
}

// NR2003.exe 004ED0C0..004ED0C8, nine bytes.
std::uint32_t __fastcall clear_session_object_holder_004ed0c0(void** cell) {
#ifndef _WIN32
    *reinterpret_cast<volatile std::uint32_t*>(cell) = 0u;
    return nr::platform::ptr_to_u32(cell);
#else
    *static_cast<void* volatile*>(cell) = nullptr;
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(cell));
#endif
}

namespace {
std::uint32_t release_transition_holder(void** cell, std::uint32_t incoming) {
#ifndef _WIN32
    auto* const object = nr::platform::u32_to_ptr<void>(*reinterpret_cast<const volatile std::uint32_t*>(cell));
#else
    auto* const object = *static_cast<void* volatile*>(cell);
#endif
    if (!object) return incoming;
    auto& refs = *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 4);
    const auto remaining = refs - 1;
    refs = remaining;
    if (remaining) return remaining;
    using Delete = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    return reinterpret_cast<Delete>((*static_cast<void***>(object))[0])(object, 1);
}
}

// 006C4A00 and 004ED160 leave incoming EAX unchanged for a null holder.
std::uint32_t __fastcall release_session_audio_holder_006c4a00(void** cell, std::uint32_t incoming) {
    return release_transition_holder(cell, incoming);
}

std::uint32_t __fastcall release_session_object_holder_004ed160(void** cell, std::uint32_t incoming) {
    return release_transition_holder(cell, incoming);
}

}
