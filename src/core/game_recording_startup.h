#pragma once

#include <cstdint>

namespace nr2003::core::background_detail {

// Main and Server 00410C50 use the same record offsets and one captured recorder.
template<class Insert>
void prime_recording_banks(const std::uint8_t* first, Insert insert) {
    constexpr std::uint32_t fixed[]{
        0x71f908, 0x71f960, 0x71f9b8, 0x71fa10, 0x720950, 0x7209a8, 0x720a00, 0x720a58,
    };
    constexpr std::uint32_t counted[]{
        0x71fa68, 0x71fb08, 0x71fba8, 0x71fc48, 0x71ff28, 0x71ffc8, 0x720068,
        0x720348, 0x7203e8, 0x720488, 0x7204e0, 0x720540, 0x7205a0, 0x7205f8,
        0x720650, 0x7206b0, 0x720710, 0x720768, 0x7207c8, 0x720828, 0x72084c,
        0x720870, 0x7208b8, 0x7208e0, 0x720928, 0x720ab0, 0x720b50, 0x720bf0,
        0x720ed0, 0x720f70, 0x721250, 0x7212f0, 0x721348, 0x7213a8, 0x721400,
        0x721458, 0x7214b8, 0x721510, 0x721570, 0x721598, 0x7215e0, 0x721628,
    };
    for (const auto address : fixed) insert(first + (address - 0x71f908), 0x58);
    for (const auto address : counted) {
        const auto* const data = first + (address - 0x71f908);
        const auto units = *reinterpret_cast<const volatile std::uint32_t*>(data + 8);
        insert(data, 0x14 + units * 4);
    }
}

} // namespace nr2003::core::background_detail
