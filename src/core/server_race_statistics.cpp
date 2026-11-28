#include "x87_integer.h"
#include "network/context_status_ratio.h"
#include "network/rts_ring.h"
#include "network/server_context_lifecycle.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

#pragma STDC FENV_ACCESS ON

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl context_state_005c2850(const void*);
bool __cdecl next_state_context_005c28c0(std::uint8_t**);
std::int32_t __cdecl task_get_rate_005f7760();
std::uint32_t __cdecl interrupt_count_005f77e0();

namespace {

#pragma pack(push, 1)
template<class T> struct Packed { T value; };
#pragma pack(pop)

template<class T>
volatile T& field(const std::uint8_t* record, std::size_t offset) {
    return reinterpret_cast<volatile Packed<T>*>(const_cast<std::uint8_t*>(record) + offset)->value;
}

constexpr auto* context_records = server_zero_state_00760000 + (0x00be0088 - 0x00760000);
constexpr auto* statistics = server_zero_state_00760000 + (0x00bee35a - 0x00760000);
constexpr std::size_t refresh_tick = 0;    // 00BEE35A
constexpr std::size_t sample_count = 4;    // 00BEE35E
constexpr std::size_t highest_slot = 8;    // 00BEE362
constexpr std::size_t row_data = 12;       // 00BEE366
constexpr std::size_t model_link = 0x18f;  // 00BE0217 in the first record
constexpr std::size_t last_send = 0x25b;   // 00BE02E3 in the first record
constexpr std::int32_t slot_count = 48;

std::uint8_t* context_record(const std::uint8_t* context) {
    return context_records + static_cast<std::uint32_t>(context_index_005c2920(context)) * 0x3ec;
}

// 006C4B28 converts to a signed 64-bit integer. The caller clamps only EAX.
std::uint16_t quantize(long double value) {
    const auto low_word = static_cast<std::uint32_t>(core::binding_truncate_integer(value));
    const auto truncated = static_cast<std::int32_t>(low_word);
    if (truncated < 0) return 0;
    if (truncated > 0x7f) return 0x7f;
    return static_cast<std::uint16_t>(truncated);
}

// 005C3360 tests the real outgoing transfer ring, not the protocol status word.
bool context_has_transfers_005c3360(std::uint8_t* context) {
    return ::ringbufUsed(context + 0xb6) > 0;
}

// 00547327: rebuild all 48 two-byte rows with a fresh context iterator.
void refresh_statistics() {
    std::memset(statistics + row_data, 0, slot_count * sizeof(std::uint16_t));
    std::int32_t highest = -1;
    std::uint8_t* context = nullptr;
    while (next_state_context_005c28c0(&context)) {
        const auto* record = context_record(context);
        if (context_state_005c2850(context) != 2) continue;
        const auto* model = field<std::uint8_t*>(record, model_link);
        if (!model) continue;
        const auto slot = field<std::int32_t>(model, 0x5b2);
        if (slot < 0 || slot >= slot_count) continue;

        const auto offset = row_data + slot * sizeof(std::uint16_t);
        auto& present = field<std::uint8_t>(statistics, offset);
        present = static_cast<std::uint8_t>(present | 1);
        auto& row = field<std::uint16_t>(statistics, offset);
        const auto ratio = quantize(context_status_ratio_005c2e30(context) * 100.0f + 0.01f);
        row = static_cast<std::uint16_t>((row & 0xff01) | (ratio << 1));

        // 00547408 stores latency to float. The following products stay on x87.
        const volatile float latency = static_cast<float>(context_latency_005c2de0(context));
        const auto rate = task_get_rate_005f7760();
        const auto delay = quantize(static_cast<long double>(rate) * latency * 4.0f + 0.01f);
        row = static_cast<std::uint16_t>((row & 0x80ff) | (delay << 8));
        if (slot > highest) highest = slot;

        // The original clears the rows, but does not reset this count on refresh.
        auto& count = field<std::uint32_t>(statistics, sample_count);
        count = count + 1;
    }
    field<std::int32_t>(statistics, highest_slot) = highest;
    field<std::uint32_t>(statistics, refresh_tick) = interrupt_count_005f77e0();
}

} // namespace

// Server 00547260. Main uses the same two scans at 00547750.
void __cdecl service_race_statistics_00547260() {
    std::uint8_t* context = nullptr;
    while (next_state_context_005c28c0(&context)) {
        if (context_state_005c2850(context) != 2) continue;
        auto* const record = context_record(context);
        const auto* model = field<std::uint8_t*>(record, model_link);
        const std::uint32_t seconds = model && field<std::uint32_t>(model, 4) != 0 ? 30 : 5;
        const auto rate = static_cast<std::uint32_t>(task_get_rate_005f7760());
        const auto send_due = rate * seconds + field<std::uint32_t>(record, last_send);
        if (static_cast<std::int32_t>(interrupt_count_005f77e0()) <= static_cast<std::int32_t>(send_due) ||
            context_has_transfers_005c3360(context)) continue;

        const auto refresh_rate = static_cast<std::uint32_t>(task_get_rate_005f7760());
        const auto refresh_due = refresh_rate * 3u + field<std::uint32_t>(statistics, refresh_tick);
        if (static_cast<std::int32_t>(interrupt_count_005f77e0()) > static_cast<std::int32_t>(refresh_due))
            refresh_statistics();

        if (field<std::int32_t>(statistics, sample_count) <= 0) continue;
        const auto last = static_cast<std::uint32_t>(field<std::int32_t>(statistics, highest_slot));
        const auto size = last * 2u + 2u;
        if (submit_context_transfer_005c33c0(context, 0x87, size, statistics + row_data))
            field<std::uint32_t>(record, last_send) = interrupt_count_005f77e0();
    }
}

} // namespace nr2003::server
