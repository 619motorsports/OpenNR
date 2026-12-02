#include "lap_time_class.h"

namespace nr2003::menus {

// Main 00543A40, 123 bytes.
double __fastcall lap_class_unsigned28_bit_timestamp_difference_and_extended_x87_in_00543a40(
    void* grid, void*, std::uint32_t slot, std::uint32_t lap) {
    const double invalid_sentinel = *reinterpret_cast<const double*>(lap_class_data_006ea4b8);
    const auto lap_index = static_cast<std::int32_t>(lap);
    const auto* base = static_cast<const std::uint8_t*>(grid);
    const auto max_laps = *reinterpret_cast<const std::int32_t*>(base + 0x04);
    if (lap_index < 1 || lap_index >= max_laps) {
        return invalid_sentinel;
    }

    using Flag28Fn = std::uint32_t(__thiscall*)(void*, std::uint32_t, std::uint32_t);
    const auto flag = reinterpret_cast<Flag28Fn>(&lap_class_provider_005438c0)(grid, slot, lap);
    if (static_cast<std::uint8_t>(flag) != 0) {
        return invalid_sentinel;
    }

    const auto shift = *reinterpret_cast<const std::uint32_t*>(base + 0x08);
    const auto* entries = *reinterpret_cast<const std::uint32_t* const*>(base + 0x0C);
    const std::uint32_t entry_index = (slot << (shift & 0x1Fu)) + lap;
    const std::uint32_t prev_ts = entries[entry_index - 1u] & 0x0FFFFFFFu;
    const std::uint32_t curr_ts = entries[entry_index] & 0x0FFFFFFFu;
    if (prev_ts == 0 || curr_ts == 0) {
        return invalid_sentinel;
    }

    const std::uint32_t delta = curr_ts - prev_ts;
    return static_cast<double>(static_cast<std::int64_t>(static_cast<std::uint64_t>(delta))) *
        *reinterpret_cast<const double*>(lap_class_data_006ed098);
}

} // namespace nr2003::menus
