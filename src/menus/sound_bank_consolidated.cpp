#include "sound_bank_pool.h"
#include "../core/crt_startup.h"
#include "sound_bank_pcm.h"

// === src/menus/sound_bank_pool_startup.cpp ===
namespace nr2003::menus {

void __cdecl initialize_sound_bank_pool_004ea780() {
    auto& pool = sound_bank_pool_storage_009af310;
    auto cursor = reinterpret_cast<std::uintptr_t>(sound_bank_entries_009af324);
    std::uint32_t stride = 0x7C4;
    pool.begin = reinterpret_cast<SoundBankEntry*>(cursor);
    pool.bytes = 0x9C488;
    pool.stride = stride;
    const auto end = reinterpret_cast<std::uintptr_t>(sound_bank_entries_009af324 + 322);
    do {
        *reinterpret_cast<std::uint32_t*>(cursor) = cursor + stride;
        stride = pool.stride;
        cursor += stride;
    } while (cursor < end);
    cursor -= stride;
    *reinterpret_cast<std::uint32_t*>(cursor) = 0;
    pool.first = pool.begin;
    pool.last = reinterpret_cast<SoundBankEntry*>(cursor);
}

void __cdecl finalize_sound_bank_pool_004ea7e0() {
    // 004EA7E0: the complete native body is one RET byte.
}

std::int32_t __cdecl register_sound_bank_pool_exit_004ea7d0() {
    return nr2003::core::register_exit_006c4f40(finalize_sound_bank_pool_004ea7e0);
}

std::int32_t __cdecl start_sound_bank_pool_004ea770() {
    initialize_sound_bank_pool_004ea780();
    return register_sound_bank_pool_exit_004ea7d0();
}

void __cdecl bind_sound_bank_pool_004ea800() {
    sound_bank_pool_00a4b7ac = &sound_bank_pool_storage_009af310;
}

void __cdecl start_sound_bank_pool_binding_004ea7f0() {
    bind_sound_bank_pool_004ea800();
}

}

// === src/menus/sound_bank_pool_allocators.cpp ===
namespace nr2003::menus {

SoundBankEntry* __cdecl allocate_sound_bank_zero_004ecbc0(std::uint32_t) {
    auto* pool = sound_bank_pool_00a4b7ac;
    auto* first = pool->first;
    auto* last = pool->last;
    if (first == last) return nullptr;
    pool->first = first->next;
    return first;
}

SoundBankEntry* __cdecl allocate_sound_bank_one_004ece40(std::uint32_t) {
    auto* pool = sound_bank_pool_00a4b7ac;
    auto* first = pool->first;
    auto* last = pool->last;
    if (first == last) return nullptr;
    pool->first = first->next;
    return first;
}

void __cdecl free_sound_bank_zero_004ecbe0(SoundBankEntry* entry, std::uint32_t) {
    auto* pool = sound_bank_pool_00a4b7ac;
    auto* last = pool->last;
    pool->last = entry;
    last->next = entry;
}

void __cdecl free_sound_bank_one_004ece60(SoundBankEntry* entry, std::uint32_t) {
    auto* pool = sound_bank_pool_00a4b7ac;
    auto* last = pool->last;
    pool->last = entry;
    last->next = entry;
}

}

// === src/menus/sound_bank_weight_data.cpp ===
namespace nr2003::menus {

const std::uint32_t sound_bank_weight_epsilon_006ea480 = 0x3727C5AC;

// Main 006EF6D8 is one qword shared by the mixer, ambient voices, and model sound.
alignas(8) const std::uint8_t sound_bank_mix_threshold_006ef6d8[8]{
    0x2d, 0x43, 0x1c, 0xeb, 0xe2, 0x36, 0x1a, 0x3f};

}

// === src/menus/sound_bank_mmx_import.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::menus {

std::uint8_t __cdecl sound_mmx_available_005cfea6() {
    return ::mmxOk();
}

}

namespace nr2003::server {

std::uint8_t __cdecl sound_mmx_available_005cf9b6() {
    return ::mmxOk();
}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)
