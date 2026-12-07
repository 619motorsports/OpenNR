#pragma once
#include "../platform/msvc_alias.h"

#include <cstdint>
#include <cstddef>

namespace nr2003::menus {

struct SoundBankEntry {
    SoundBankEntry* next;
    std::uint8_t payload[0x7C0];
};
struct SoundBankPool {
    SoundBankEntry* volatile first;
    SoundBankEntry* volatile last;
    SoundBankEntry* volatile begin;
    volatile std::uint32_t bytes;
    volatile std::uint32_t stride;
};
NR_ASSERT_LAYOUT_32((sizeof(SoundBankEntry) == 0x7C4), "");
NR_ASSERT_LAYOUT_32((322 * sizeof(SoundBankEntry) == 0x9C488), "");
NR_ASSERT_LAYOUT_32((sizeof(SoundBankPool) == 20), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBankPool, stride) == 16), "");
extern SoundBankPool sound_bank_pool_storage_009af310;
extern SoundBankEntry sound_bank_entries_009af324[322];
extern SoundBankPool* volatile sound_bank_pool_00a4b7ac;

std::int32_t __cdecl start_sound_bank_pool_004ea770();
void __cdecl initialize_sound_bank_pool_004ea780();
std::int32_t __cdecl register_sound_bank_pool_exit_004ea7d0();
void __cdecl finalize_sound_bank_pool_004ea7e0();
void __cdecl start_sound_bank_pool_binding_004ea7f0();
void __cdecl bind_sound_bank_pool_004ea800();
SoundBankEntry* __cdecl allocate_sound_bank_zero_004ecbc0(std::uint32_t);
void __cdecl free_sound_bank_zero_004ecbe0(SoundBankEntry*, std::uint32_t);
SoundBankEntry* __cdecl allocate_sound_bank_one_004ece40(std::uint32_t);
void __cdecl free_sound_bank_one_004ece60(SoundBankEntry*, std::uint32_t);

}
