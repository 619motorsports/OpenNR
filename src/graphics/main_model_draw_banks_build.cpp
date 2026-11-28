#include "main_model_draw_dependencies.h"
#include "menus/startup_audio.h"

#if defined(NR2003_SERVER_FOREGROUND)
#define BANK_NAMESPACE nr2003::server
#define COLLECT_KEYS collect_model_bank_keys_004ea500
#define BUILD_RESOURCES build_model_bank_resources_004ea630
#define SELECT_BANKS select_model_sound_banks_004ea570
#define CREATE_BANK create_sound_bank_resource_004ea4a0
#else
#define BANK_NAMESPACE nr2003::menus
#define COLLECT_KEYS collect_model_bank_keys_004ea9f0
#define BUILD_RESOURCES build_model_bank_resources_004eab20
#define SELECT_BANKS select_model_sound_banks_004eaa60
#define CREATE_BANK create_sound_bank_resource_004ea990
#endif

namespace BANK_NAMESPACE {
using nr2003::menus::SoundBankResource;
#if defined(NR2003_SERVER_FOREGROUND)
void* __cdecl CREATE_BANK(void*, std::int32_t, std::uint32_t);
#endif

namespace {
using Word = std::uint32_t;
using Signed = std::int32_t;

volatile Word& word(Word address) { return *reinterpret_cast<volatile Word*>(address); }

Signed collect_keys(Word bank, const volatile Word& kind, volatile Word* output, const volatile Word& capacity) {
    if (!bank) return 0;
    const auto count = static_cast<Signed>(word(bank + 0x1820));
    if (count <= 0) return 0;
    auto cursor = bank + 0x17a0;
    Word used = 0;
    for (Signed i = 0; i < count; ++i, cursor += 4) {
        const auto sample = word(cursor);
        if (word(sample + 0xa8) != kind) continue;
        Word match = 0;
        if (used) {
            const auto key = word(sample + 0xb0);
            while (match < used && output[match] != key) ++match;
        }
        if (match == used && static_cast<Signed>(used) < static_cast<Signed>(capacity))
            output[used++] = word(sample + 0xb0);
    }
    return static_cast<Signed>(used);
}
}

// Main 004EA9F0 / Server 004EA500 read kind and capacity from the caller's slots.
__declspec(noinline) Signed __cdecl COLLECT_KEYS(void*, Word, Word*, Signed) {
    auto* const homes = static_cast<volatile Word*>(__builtin_frame_address(0)) + 2;
    return collect_keys(homes[0], homes[1], reinterpret_cast<volatile Word*>(homes[2]), homes[3]);
}

// Main 004EAB20 / Server 004EA630 reserve eight key slots for each kind.
__declspec(noinline) Signed __cdecl BUILD_RESOURCES(void*, SoundBankResource**, Signed) {
    auto* const homes = static_cast<volatile Word*>(__builtin_frame_address(0)) + 2;
    const auto capacity = homes[2];
    if (static_cast<Signed>(capacity) > 8) return 0;

    const auto bank = homes[0];
    const Word kind0 = 0, kind1 = 1;
    Word keys[16];
    const auto first = collect_keys(bank, kind0, keys, capacity);
    const Word remaining = capacity - static_cast<Word>(first);
    const auto second = collect_keys(bank, kind1, keys + 8, remaining);
    homes[2] = static_cast<Word>(second);
    if (first > 0) {
        auto* output = reinterpret_cast<SoundBankResource* volatile*>(homes[1]);
        auto* key = static_cast<const volatile Word*>(keys);
        homes[0] = static_cast<Word>(first);
        do {
            *output++ = static_cast<SoundBankResource*>(CREATE_BANK(reinterpret_cast<void*>(bank), 0, *key++));
            homes[0] = homes[0] - 1;
        } while (homes[0]);
    }
    if (static_cast<Signed>(homes[2]) > 0) {
        auto* output = reinterpret_cast<SoundBankResource* volatile*>(homes[1]) + first;
        for (Word i = 0;;) {
            const auto key = static_cast<const volatile Word*>(keys)[8 + i];
            *output++ = static_cast<SoundBankResource*>(CREATE_BANK(reinterpret_cast<void*>(bank), 1, key));
            const auto count = static_cast<Signed>(homes[2]);
            if (static_cast<Signed>(++i) >= count) break;
        }
    }

    const auto total = static_cast<Signed>(static_cast<Word>(first) + homes[2]);
    auto* const output = reinterpret_cast<SoundBankResource**>(homes[1]);
    SELECT_BANKS(output, total, -1);
    return total;
}
}
