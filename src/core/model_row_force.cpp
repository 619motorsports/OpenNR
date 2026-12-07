#include "../platform/msvc_alias.h"
#include "model_row_condition.h"
#include "game_main.h"
#include "graphics/main_model_render_selection.h"
#include "network/context_protocol.h"
#include "network/context_protected_values.h"
#include <cmath>
#include <cstring>
#include <intrin.h>

#pragma runtime_checks("", off)

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
volatile float model_row_threshold_0074b9bc = 295.0f;
#define ROW_FORCE_ENTRY update_force_0054ed70
#define ROW_FORCE_SQRT_PTR (server_zero_state_00760000 + 0x492a70u)
#define ROW_FORCE_THRESHOLD_VALUE static_cast<double>(model_row_threshold_0074b9bc)
#else
namespace nr2003::core {
using network::model_frame_view_00bf3a00;
#define ROW_FORCE_ENTRY update_force_0054f260
#define ROW_FORCE_SQRT_PTR model_frame_view_00bf3a00
#define ROW_FORCE_THRESHOLD_VALUE static_cast<double>(bits_to_float(*reinterpret_cast<const volatile Word*>(model_row_view_0074c954)))
#endif
namespace {
using Word = std::uint32_t;

float bits_to_float(Word bits) {
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

Word float_to_bits(float value) {
    Word bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

struct ProtectedCondition {
    volatile Word* volatile data;
    volatile Word* volatile check;
    volatile Word* volatile key;
};
NR_ASSERT_LAYOUT_32((sizeof(ProtectedCondition) == 0x0c), "");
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
    const float quotient = static_cast<float>(
        static_cast<double>(bits_to_float(home[1])) /
        static_cast<double>(*reinterpret_cast<const float*>(row + 0x5c)));
    home[1] = *reinterpret_cast<const volatile Word*>(ROW_FORCE_SQRT_PTR);

    enter_lock(lock);
    const auto* first_key = record->key;
    const auto* first_data = record->data;
    const Word first_data_bits = *first_data;
    const Word first_value = first_data_bits ^ *first_key;
    leave_lock(lock);

    // Replace the magnitude argument with the target before the second read.
    const double target =
        (std::sqrt(static_cast<double>(bits_to_float(home[1]))) + 1.0) *
        (static_cast<double>(bits_to_float(first_value)) -
         ROW_FORCE_THRESHOLD_VALUE) *
        static_cast<double>(*reinterpret_cast<const float*>(row + 0x60));
    home[1] = float_to_bits(static_cast<float>(target));

    enter_lock(lock);
    const auto* second_data = record->data;
    const auto* second_key = record->key;
    const Word second_data_bits = *second_data;
    const Word second_value = second_data_bits ^ *second_key;
    leave_lock(lock);

    // Replace the time argument with the new value before entering the write lock.
    const double updated =
        (static_cast<double>(quotient) -
         static_cast<double>(bits_to_float(home[1]))) *
            static_cast<double>(bits_to_float(home[0])) +
        static_cast<double>(bits_to_float(second_value));
    home[0] = float_to_bits(static_cast<float>(updated));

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
#undef ROW_FORCE_SQRT_PTR
#undef ROW_FORCE_THRESHOLD_VALUE

#pragma runtime_checks("", restore)
