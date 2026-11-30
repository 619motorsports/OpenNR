#include "sound_bank_resource.h"
#include "runtime/rts_startup.h"

namespace nr2003 {
namespace {
using menus::SoundBankResource;

__forceinline void unlink_sound_bank_resource(void* receiver, SoundBankResource* resource) {
    const auto base = reinterpret_cast<std::uintptr_t>(receiver);
    auto* count = reinterpret_cast<volatile std::uint32_t*>(base + 0x18);
    const auto length = static_cast<std::int32_t>(*count);
    if (length <= 0) return;
    std::int32_t index = 0;
    while (*reinterpret_cast<SoundBankResource* volatile*>(base + 8u + 4u * index) != resource) {
        if (++index >= length) return;
    }
    if (index < length - 1) {
        auto source = base + 12u + 4u * index;
        auto destination = base + 8u + 4u * index;
        auto words = ((static_cast<std::uint32_t>(length) - static_cast<std::uint32_t>(index)) * 4u - 4u) >> 2;
        while (words) {
            *reinterpret_cast<std::uint32_t*>(destination) = *reinterpret_cast<std::uint32_t*>(source);
            source += 4;
            destination += 4;
            --words;
        }
    }
    *count = *count - 1u;
}

template<auto Unlink>
void destroy_sound_bank_resource(SoundBankResource* resource, void** base, void** voiceBase) {
    auto* parent = resource->parent;
    resource->table = base;
    if (parent) {
        if (resource->owns_parent) {
            using Delete = void (__thiscall*)(void*, std::uint32_t);
            auto* table = *static_cast<void***>(parent);
            reinterpret_cast<Delete>(table[0])(parent, 1);
            resource->parent = nullptr;
        } else {
            Unlink(parent, nullptr, resource);
        }
    }
    for (std::uint32_t index = 0; index != 32; ++index) {
        auto* voice = resource->voices[index];
        if (voice) {
            using Delete = void (__thiscall*)(void*, std::uint32_t);
            auto* table = *reinterpret_cast<void***>(voice);
            reinterpret_cast<Delete>(table[0])(voice, 1);
            resource->voices[index] = nullptr;
        }
    }
    resource->table = voiceBase;
}

}

#if !defined(NR2003_SERVER_AUDIO)
namespace menus {

void __fastcall unlink_sound_bank_resource_004f0270(void* receiver, void*, SoundBankResource* resource) {
    unlink_sound_bank_resource(receiver, resource);
}

void __fastcall destroy_sound_bank_resource_004ea920(SoundBankResource* resource, void*) {
    destroy_sound_bank_resource<unlink_sound_bank_resource_004f0270>(
        resource, sound_bank_base_table_006f38fc, wave_voice_table_006f3938);
}

SoundBankResource* __fastcall delete_sound_bank_base_004eceb0(
    SoundBankResource* resource, void*, volatile std::uint8_t flags) {
    destroy_sound_bank_resource_004ea920(resource, nullptr);
    if ((flags & 1) && resource) mem_free_005cfccc(resource);
    return resource;
}

SoundBankResource* __fastcall delete_sound_bank_zero_004ecf30(
    SoundBankResource* resource, void*, volatile std::uint8_t flags) {
    destroy_sound_bank_resource_004ea920(resource, nullptr);
    if (flags & 1) free_sound_bank_zero_004ecbe0(reinterpret_cast<SoundBankEntry*>(resource), 0x7C4);
    return resource;
}

SoundBankResource* __fastcall delete_sound_bank_one_004ecf60(
    SoundBankResource* resource, void*, volatile std::uint8_t flags) {
    destroy_sound_bank_resource_004ea920(resource, nullptr);
    if (flags & 1) free_sound_bank_one_004ece60(reinterpret_cast<SoundBankEntry*>(resource), 0x7C4);
    return resource;
}

}
#else

namespace server {

extern void* const wave_voice_table_006f2938[11];
void __cdecl free_sound_bank_zero_004ec6f0(menus::SoundBankEntry*, std::uint32_t);
void __cdecl free_sound_bank_one_004ec970(menus::SoundBankEntry*, std::uint32_t);

void __fastcall unlink_sound_bank_resource_004efd80(void* receiver, void*, SoundBankResource* resource) {
    unlink_sound_bank_resource(receiver, resource);
}

void __fastcall destroy_sound_bank_resource_004ea430(SoundBankResource* resource, void*) {
    destroy_sound_bank_resource<unlink_sound_bank_resource_004efd80>(
        resource, sound_bank_base_table_006f28fc, const_cast<void**>(wave_voice_table_006f2938));
}

SoundBankResource* __fastcall delete_sound_bank_base_004ec9c0(
    SoundBankResource* resource, void*, std::uint8_t flags) {
    destroy_sound_bank_resource_004ea430(resource, nullptr);
    if ((flags & 1) && resource) ::_memFree(resource);
    return resource;
}

SoundBankResource* __fastcall delete_sound_bank_zero_004eca40(
    SoundBankResource* resource, void*, std::uint8_t flags) {
    destroy_sound_bank_resource_004ea430(resource, nullptr);
    if (flags & 1) free_sound_bank_zero_004ec6f0(reinterpret_cast<menus::SoundBankEntry*>(resource), 0x7C4);
    return resource;
}

SoundBankResource* __fastcall delete_sound_bank_one_004eca70(
    SoundBankResource* resource, void*, std::uint8_t flags) {
    destroy_sound_bank_resource_004ea430(resource, nullptr);
    if (flags & 1) free_sound_bank_one_004ec970(reinterpret_cast<menus::SoundBankEntry*>(resource), 0x7C4);
    return resource;
}
}
#endif

}
