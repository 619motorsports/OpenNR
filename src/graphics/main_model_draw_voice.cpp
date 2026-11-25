#include "main_model_draw_dependencies.h"
#include "menus/sound_dispatch_voice.h"
#include "network/session_transition.h"
#include "physics/track_coordinates.h"
#include <intrin.h>

#if defined(NR2003_SERVER_FOREGROUND)
#define BANK_NAMESPACE nr2003::server
#define SNAPSHOT_GROUP snapshot_model_bank_group_004eff00
#define RESTORE_GROUP restore_model_bank_group_004eff20
#define SNAPSHOT_PARENT snapshot_model_bank_parent_004eff40
#define RESTORE_PARENT restore_model_bank_parent_004effa0
#define SET_SPATIAL set_model_voice_spatial_004f0430
#else
#define BANK_NAMESPACE nr2003::menus
#define SNAPSHOT_GROUP snapshot_model_bank_group_004f03f0
#define RESTORE_GROUP restore_model_bank_group_004f0410
#define SNAPSHOT_PARENT snapshot_model_bank_parent_004f0430
#define RESTORE_PARENT restore_model_bank_parent_004f0490
#define SET_SPATIAL set_model_voice_spatial_004f0920
#endif

namespace {
using Word = std::uint32_t;

#pragma pack(push, 1)
template<class T> struct Unaligned { T value; };
#pragma pack(pop)

template<class T = Word>
volatile T& field(void* object, unsigned offset) {
    return reinterpret_cast<volatile Unaligned<T>*>(static_cast<std::byte*>(object) + offset)->value;
}
template<class T = Word>
const volatile T& field(const void* object, unsigned offset) {
    return reinterpret_cast<const volatile Unaligned<T>*>(static_cast<const std::byte*>(object) + offset)->value;
}
template<class Method>
Method method(void* object, unsigned slot) {
    return reinterpret_cast<Method>(field<void**>(object, 0)[slot / sizeof(void*)]);
}

void restore_position(void* child, Word value) {
    method<void (__thiscall*)(void*, Word)>(child, 0x18)(child, value);
}
float bank_position(void* child) {
    return method<float (__thiscall*)(void*)>(child, 0x1c)(child);
}
}

namespace BANK_NAMESPACE {
using nr2003::menus::SoundBankParent;
using nr2003::menus::SoundBankResource;

// Main 004F0430 / Server 004EFF40 read the output home after the first callback.
void __fastcall SNAPSHOT_PARENT(SoundBankParent* parent, void*, void* volatile output) {
    void* destination;
    if (auto* const primary = field<void*>(parent, 4)) {
        const float position = bank_position(primary);
        destination = output;
        field<float>(destination, 0) = position;
    } else {
        destination = output;
        field(destination, 0) = 0;
    }
    if (field(parent, 0x18)) {
        field<float>(destination, 4) = bank_position(field<void*>(parent, 8));
    } else {
        field(destination, 4) = 0;
    }
    const Word first = field(parent, 0x1c);
    const Word second = field(parent, 0x20);
    const Word third = field(parent, 0x24);
    field(destination, 8) = first;
    const Word fourth = field(parent, 0x28);
    field(destination, 12) = second;
    const Word fifth = field(parent, 0x2c);
    field(destination, 16) = third;
    field(destination, 20) = fourth;
    field(destination, 24) = fifth;
}

// Main 004F0490 / Server 004EFFA0 reload child positions after each callback.
void __fastcall RESTORE_PARENT(SoundBankParent* parent, void*, const void* input) {
    const Word first = field(input, 8);
    auto* const primary = field<void*>(parent, 4);
    field(parent, 0x1c) = first;
    if (primary) restore_position(primary, field(input, 0));
    const auto count = static_cast<std::int32_t>(field(parent, 0x18));
    for (std::int32_t i = 0; i < count; ++i) {
        auto* const child = field<void*>(parent, 8 + i * 4);
        restore_position(child, field(input, 4));
    }
    const Word second = field(input, 12);
    const Word third = field(input, 16);
    const Word fourth = field(input, 20);
    field(parent, 0x20) = second;
    const Word fifth = field(input, 24);
    field(parent, 0x24) = third;
    field(parent, 0x28) = fourth;
    field(parent, 0x2c) = fifth;
}

// Main 004F03F0 / Server 004EFF00 and Main 004F0410 / Server 004EFF20.
void __cdecl SNAPSHOT_GROUP(void* output, SoundBankResource** banks, std::int32_t count) {
    if (count) {
        if (auto* parent = static_cast<SoundBankParent*>((*banks)->parent))
            SNAPSHOT_PARENT(parent, nullptr, output);
    }
}
void __cdecl RESTORE_GROUP(void* input, SoundBankResource** banks, std::int32_t count) {
    if (count) {
        if (auto* parent = static_cast<SoundBankParent*>((*banks)->parent))
            RESTORE_PARENT(parent, nullptr, input);
    }
}

// Main 004F0920 / Server 004F0430 copy forward, including overlapping inputs.
void __fastcall SET_SPATIAL(void* voice, void*, const void* first, const void* second, Word flags) {
    field<std::uint8_t>(voice, 0x152) = static_cast<std::uint8_t>(flags);
    field<std::uint8_t>(voice, 0x50) = first != nullptr;
    field<std::uint8_t>(voice, 0x51) = second != nullptr;
    if (first) {
        field(voice, 0x52) = field(first, 0);
        const Word y = field(first, 4), z = field(first, 8);
        field(voice, 0x56) = y;
        field(voice, 0x5a) = z;
    }
    if (second) {
        auto* const destination = static_cast<std::byte*>(voice) + 0x5e;
        __movsd(reinterpret_cast<unsigned long*>(destination), static_cast<const unsigned long*>(second), 38);
    }
}

#if !defined(NR2003_SERVER_FOREGROUND)
// Main 004F07E0 replaces ordered nonpositive pitch and preserves raw NaNs.
void __fastcall set_model_voice_pitch_004f07e0(void* voice, void*, Word volatile value) {
    std::uint16_t status;
    __asm {
        fld dword ptr [value]
        fcomp dword ptr [nr::physics::track_zero_006ea454]
        fnstsw ax
        mov status, ax
    }
    const auto order = status & 0x4100u;
    field(voice, 0x28) = (order == 0x0100u || order == 0x4000u) ? 0x3f800000u : value;
}

// Main 004ED1D0 passes the caller's raw pitch word only when the holder is live.
void __fastcall set_model_voice_holder_pitch_004ed1d0(void** holder, void*, Word value) {
    if (auto* const voice = field<void*>(holder, 0)) set_model_voice_pitch_004f07e0(voice, nullptr, value);
}

// Main 004F0AA0 writes the unaligned blend word.
void __fastcall set_model_voice_blend_004f0aa0(void* voice, void*, Word value) { field(voice, 0x157) = value; }
#endif
}

#if defined(NR2003_SERVER_FOREGROUND)
#define VOICE_NAMESPACE nr2003::server
#define COMPLETE_VOICE complete_model_voice_00564590
#else
#define VOICE_NAMESPACE nr2003::graphics
#define COMPLETE_VOICE complete_model_voice_00564a80
#endif

namespace VOICE_NAMESPACE {
// Main 00564A80 / Server 00564590 reuse the original model argument as the holder.
__declspec(noinline) void __cdecl COMPLETE_VOICE(void*) {
    auto** const home = static_cast<void**>(_AddressOfReturnAddress()) + 1;
    auto* const model = field<void*>(home, 0);
    if (!model) return;
#if defined(NR2003_SERVER_FOREGROUND)
    auto** const holder = clear_replay_voice_holder_004ecbd0(home);
#else
    auto** const holder = reinterpret_cast<void**>(network::clear_session_object_holder_004ed0c0(home));
#endif
    auto* const old = field<void*>(model, 0x13af);
    if (old != field<void*>(holder, 0)) {
        if (old) {
            auto& references = field(old, 4);
            const auto remaining = references - 1;
            references = remaining;
            if (!remaining) method<void (__thiscall*)(void*, Word)>(old, 0)(old, 1);
        }
        auto* const next = field<void*>(holder, 0);
        field<void*>(model, 0x13af) = next;
        if (next) ++field(next, 4);
    }
#if defined(NR2003_SERVER_FOREGROUND)
    release_replay_voice_holder_004ecc70(home);
#else
    network::release_session_object_holder_004ed160(home);
#endif
}
}
