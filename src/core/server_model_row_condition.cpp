#include "model_row_condition.h"
#include "game_main.h"
#include "network/context_protected_values.h"
#include <intrin.h>

#pragma runtime_checks("", off)

namespace nr2003::server {
volatile float model_row_threshold_0074b9bc = 295.0f;

namespace {
using Word = std::uint32_t;
const Word track_one_006e87d8 = 0x3f800000;

struct ProtectedCondition {
    volatile Word* volatile data;
    volatile Word* volatile check;
    volatile Word* volatile key;
};
static_assert(sizeof(ProtectedCondition) == 0x0c);
}

// Server 0054ED70..0054EED6. The x87 stores round to Float32 in the original order.
__declspec(noinline) void __thiscall ModelRowCondition::update_force_0054ed70(Word, Word) {
    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* row = reinterpret_cast<std::uint8_t*>(this);
    auto* record = reinterpret_cast<ProtectedCondition*>(row + 0x26c);
    auto* lock = row + 0x278;
    Word quotient;
    __asm {
        mov ecx, home
        mov edx, row
        fld dword ptr [ecx + 4]
        mov eax, dword ptr [server_zero_state_00760000 + 492a70h]
        fdiv dword ptr [edx + 5ch]
        mov dword ptr [ecx + 4], eax
        fstp dword ptr [quotient]
    }

    lock_protected_005f53a0(lock);
    const auto* first_key = record->key;
    const auto* first_data = record->data;
    const Word first_data_bits = *first_data;
    const Word first_value = first_data_bits ^ *first_key;
    unlock_protected_005f53b0(lock);

    // Replace the magnitude argument with the target before the second read.
    __asm {
        mov ecx, home
        mov edx, row
        fld dword ptr [ecx + 4]
        fsqrt
        fadd dword ptr [track_one_006e87d8]
        fld dword ptr [first_value]
        fsub dword ptr [model_row_threshold_0074b9bc]
        fmulp st(1), st(0)
        fmul dword ptr [edx + 60h]
        fstp dword ptr [ecx + 4]
    }

    lock_protected_005f53a0(lock);
    const auto* second_data = record->data;
    const auto* second_key = record->key;
    const Word second_data_bits = *second_data;
    const Word second_value = second_data_bits ^ *second_key;
    unlock_protected_005f53b0(lock);

    // Replace the time argument with the new value before entering the write lock.
    __asm {
        mov eax, home
        fld dword ptr [second_value]
        fsub dword ptr [eax + 4]
        fmul dword ptr [eax]
        fadd dword ptr [quotient]
        fstp dword ptr [eax]
    }

    lock_protected_005f53a0(lock);
    const auto* check = record->check;
    const volatile Word& live_mask = *protected_values::mask();
    Word mask = live_mask;
    auto* data = record->data;
    home[1] = *check ^ mask;
    const Word decoded_check = home[1];
    if (decoded_check != *data) {
        Word stamp;
        do {
            stamp = static_cast<Word>(rdtsc_005cf80c());
            *protected_values::fault() = stamp;
        } while (stamp == 0);
    }

    // Rekey in place. Capture the destination before the timestamp call.
    if ((static_cast<Word>(rdtsc_005cf80c()) & 0x3fu) == 0) {
        auto* key = record->key;
        *key = static_cast<Word>(rdtsc_005cf80c());
    }
    const auto* key = record->key;
    const Word value = home[0];
    data = record->data;
    *data = *key ^ value;
    data = record->data;
    mask = live_mask;
    auto* new_check = record->check;
    *new_check = *data ^ mask;

    // Each relocation draws its own timestamp and reads its current slot.
    if ((static_cast<Word>(rdtsc_005cf80c()) & 0x3ffu) == 0) {
        record->key = static_cast<Word*>(relocate_protected_0051c0e0(
            record, nullptr, const_cast<Word*>(record->key)));
    }
    if ((static_cast<Word>(rdtsc_005cf80c()) & 0x1ffu) == 0) {
        record->data = static_cast<Word*>(relocate_protected_0051c0e0(
            record, nullptr, const_cast<Word*>(record->data)));
    }
    if ((static_cast<Word>(rdtsc_005cf80c()) & 0x7ffu) == 0) {
        record->check = static_cast<Word*>(relocate_protected_0051c0e0(
            record, nullptr, const_cast<Word*>(record->check)));
    }
    unlock_protected_005f53b0(lock);
}
}

#pragma runtime_checks("", restore)
