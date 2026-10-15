#include "sound_bank_pool.h"
#include "../core/crt_startup.h"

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
