#include "sound_bank_pool.h"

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
