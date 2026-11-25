#include "model_row_condition.h"
#include "game_main.h"
#include "graphics/main_model_render_selection.h"
#include "network/context_protocol.h"
#include "network/context_protected_values.h"
#include <intrin.h>

#pragma runtime_checks("", off)

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
volatile float model_row_threshold_0074b9bc = 295.0f;
#define ROW_FORCE_ENTRY update_force_0054ed70
#define ROW_FORCE_SQRT server_zero_state_00760000 + 492a70h
#define ROW_FORCE_THRESHOLD model_row_threshold_0074b9bc
#else
namespace nr2003::core {
using network::model_frame_view_00bf3a00;
#define ROW_FORCE_ENTRY update_force_0054f260
#define ROW_FORCE_SQRT model_frame_view_00bf3a00
#define ROW_FORCE_THRESHOLD model_row_view_0074c954
#endif
namespace {
using Word = std::uint32_t;
const Word one = 0x3f800000;

struct ProtectedCondition {
    volatile Word* volatile data;
    volatile Word* volatile check;
    volatile Word* volatile key;
};
static_assert(sizeof(ProtectedCondition) == 0x0c);
}

// Main 0054F260 and Server 0054ED70. Only the image bindings differ.
__declspec(noinline) void __thiscall ModelRowCondition::ROW_FORCE_ENTRY(Word, Word) {
#if defined(NR2003_SERVER_FOREGROUND)
    constexpr auto timestamp = rdtsc_005cf80c;
    constexpr auto enter_lock = lock_protected_005f53a0;
    constexpr auto leave_lock = unlock_protected_005f53b0;
    constexpr auto relocate = relocate_protected_0051c0e0;
    const volatile Word& live_mask = *protected_values::mask();
    volatile auto& fault = *protected_values::fault();
#else
    constexpr auto timestamp = rdtsc_005cfcfc;
    constexpr auto enter_lock = network::lock_protected_005f5890;
    constexpr auto leave_lock = network::unlock_protected_005f58a0;
    constexpr auto relocate = network::relocate_protected_0051c5d0;
    const volatile Word& live_mask = network::protected_mask_00f72118;
    volatile auto& fault = network::protected_fault_00f7212c;
#endif
    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* row = reinterpret_cast<std::uint8_t*>(this);
    auto* record = reinterpret_cast<ProtectedCondition*>(row + 0x26c);
    auto* lock = row + 0x278;
    Word quotient;
    __asm {
        mov ecx, home
        mov edx, row
        fld dword ptr [ecx + 4]
        mov eax, dword ptr [ROW_FORCE_SQRT]
        fdiv dword ptr [edx + 5ch]
        mov dword ptr [ecx + 4], eax
        fstp dword ptr [quotient]
    }

    enter_lock(lock);
    const auto* first_key = record->key;
    const auto* first_data = record->data;
    const Word first_data_bits = *first_data;
    const Word first_value = first_data_bits ^ *first_key;
    leave_lock(lock);

    // Replace the magnitude argument with the target before the second read.
    __asm {
        mov ecx, home
        mov edx, row
        fld dword ptr [ecx + 4]
        fsqrt
        fadd dword ptr [one]
        fld dword ptr [first_value]
        fsub dword ptr [ROW_FORCE_THRESHOLD]
        fmulp st(1), st(0)
        fmul dword ptr [edx + 60h]
        fstp dword ptr [ecx + 4]
    }

    enter_lock(lock);
    const auto* second_data = record->data;
    const auto* second_key = record->key;
    const Word second_data_bits = *second_data;
    const Word second_value = second_data_bits ^ *second_key;
    leave_lock(lock);

    // Replace the time argument with the new value before entering the write lock.
    __asm {
        mov eax, home
        fld dword ptr [quotient]
        fsub dword ptr [eax + 4]
        fmul dword ptr [eax]
        fadd dword ptr [second_value]
        fstp dword ptr [eax]
    }

    enter_lock(lock);
    const auto* check = record->check;
    Word mask = live_mask;
    auto* data = record->data;
    home[1] = *check ^ mask;
    const Word decoded_check = home[1];
    if (decoded_check != *data) {
        Word stamp;
        do {
            stamp = static_cast<Word>(timestamp());
            fault = stamp;
        } while (stamp == 0);
    }

    // Rekey in place. Capture the destination before the timestamp call.
    if ((static_cast<Word>(timestamp()) & 0x3fu) == 0) {
        auto* key = record->key;
        *key = static_cast<Word>(timestamp());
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
    if ((static_cast<Word>(timestamp()) & 0x3ffu) == 0) {
        record->key = static_cast<Word*>(relocate(
            record, nullptr, const_cast<Word*>(record->key)));
    }
    if ((static_cast<Word>(timestamp()) & 0x1ffu) == 0) {
        record->data = static_cast<Word*>(relocate(
            record, nullptr, const_cast<Word*>(record->data)));
    }
    if ((static_cast<Word>(timestamp()) & 0x7ffu) == 0) {
        record->check = static_cast<Word*>(relocate(
            record, nullptr, const_cast<Word*>(record->check)));
    }
    leave_lock(lock);
}
}

#undef ROW_FORCE_ENTRY
#undef ROW_FORCE_SQRT
#undef ROW_FORCE_THRESHOLD

#pragma runtime_checks("", restore)
