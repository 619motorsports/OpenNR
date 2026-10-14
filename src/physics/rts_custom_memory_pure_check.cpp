#include "rts_custom_memory.h"

namespace nr::physics {
namespace {

bool coalesce_case(std::uint32_t neighbors) {
    alignas(4) std::uint8_t bytes[104];
    for (auto& byte : bytes) byte = 0xa5;
    struct GuardedRegion {
        std::uint8_t before[8];
        RtsCustomRegion region;
        std::uint8_t after[8];
    } guarded{};
    for (auto& byte : guarded.before) byte = 0xa5;
    for (auto& byte : guarded.after) byte = 0xa5;
    auto& region = guarded.region;
    auto* left = reinterpret_cast<RtsCustomBlock*>(bytes + 16);
    auto* middle = reinterpret_cast<RtsCustomBlock*>(bytes + 40);
    auto* right = reinterpret_cast<RtsCustomBlock*>(bytes + 64);
    const bool left_free = (neighbors & 1) != 0;
    const bool right_free = (neighbors & 2) != 0;
    left->tag = (left_free ? 8 : 9) | 0x5a000000;
    middle->tag = 9;
    right->tag = (right_free ? 8 : 9) | 0x5a000000;
    left->previous = nullptr;
    left->next = left_free && right_free ? right : nullptr;
    right->previous = left_free && right_free ? left : nullptr;
    right->next = nullptr;
    *reinterpret_cast<std::uint32_t*>(bytes + 36) = reinterpret_cast<std::uint32_t>(left);
    *reinterpret_cast<std::uint32_t*>(bytes + 60) = reinterpret_cast<std::uint32_t>(middle);
    *reinterpret_cast<std::uint32_t*>(bytes + 84) = reinterpret_cast<std::uint32_t>(right);
    region.begin = left;
    region.end = bytes + 88;
    region.allocated_blocks = 1 + !left_free + !right_free;
    region.first_free = left_free ? left : right_free ? right : nullptr;
    region.last_free = right_free ? right : left_free ? left : nullptr;
    region.free_classes[0] = region.first_free;
    middle->tag |= 0x5a000000;
    region.release_block_1000bd50(middle);
    auto* merged = left_free ? left : middle;
    const std::uint32_t tag = (left_free && right_free ? 32 : left_free || right_free ? 20 : 8) |
        0x5a000000;
    if (merged->tag != tag || merged->next != nullptr || merged->previous != nullptr) return false;
    if (region.allocated_blocks != static_cast<std::uint32_t>(!left_free + !right_free)) return false;
    if (region.first_free != merged || region.last_free != merged || region.free_classes[0] != merged) return false;
    const auto highest_class = rts_custom_size_class_1000b3f0((tag & 0xfffffe) * 2);
    for (std::int32_t i = 1; i < 16; ++i) {
        if (region.free_classes[i] != (i <= highest_class ? merged : nullptr)) return false;
    }
    const auto footer = reinterpret_cast<std::uint32_t*>(merged)[((tag >> 1) & 0x7fffff) + 1];
    if (footer != reinterpret_cast<std::uint32_t>(merged)) return false;
    for (std::uint32_t i = 0; i < 16; ++i) if (bytes[i] != 0xa5 || bytes[88 + i] != 0xa5) return false;
    for (const auto byte : guarded.before) if (byte != 0xa5) return false;
    for (const auto byte : guarded.after) if (byte != 0xa5) return false;
    return true;
}

bool single_case(std::uint32_t tag) {
    alignas(4) std::uint8_t bytes[48];
    for (auto& byte : bytes) byte = 0xa5;
    RtsCustomRegion region{};
    auto* block = reinterpret_cast<RtsCustomBlock*>(bytes + 8);
    block->tag = tag | 1;
    const auto extent = (tag & 0xfffffe) * 2 + 8;
    region.begin = block;
    region.end = bytes + 8 + extent;
    region.allocated_blocks = 1;
    region.release_block_1000bd50(block);
    if (block->tag != tag || block->next != nullptr || block->previous != nullptr || region.allocated_blocks != 0) return false;
    if (region.first_free != block || region.last_free != block) return false;
    if (tag == 4 && region.free_classes[0] != nullptr) return false;
    if (tag == 8 && region.free_classes[0] != block) return false;
    if (reinterpret_cast<std::uint32_t*>(block)[((tag >> 1) & 0x7fffff) + 1] != reinterpret_cast<std::uint32_t>(block)) return false;
    for (std::uint32_t i = 0; i < 8; ++i) if (bytes[i] != 0xa5 || bytes[8 + extent + i] != 0xa5) return false;
    return true;
}

}

bool check_rts_custom_memory_pure() {
    if (rts_custom_size_class_1000b3f0(0) != -1) return false;
    for (std::uint32_t power = 4; power < 32; ++power) {
        const auto value = std::uint32_t{1} << power;
        const auto index = power - 4 > 15 ? 15 : static_cast<std::int32_t>(power - 4);
        const auto before = power == 4 ? -1 : power - 5 > 15 ? 15 : static_cast<std::int32_t>(power - 5);
        if (rts_custom_size_class_1000b3f0(value - 1) != before ||
            rts_custom_size_class_1000b3f0(value) != index ||
            rts_custom_size_class_1000b3f0(value + 1) != index) return false;
    }
    if (rts_memory_default_unavailable_10014650() != 0 ||
        rts_memory_default_dispatch_enabled_10014660() != 0 ||
        rts_memory_default_direct_enabled_10014670() != 1) return false;
    rts_memory_default_dispatch_10014680(nullptr, nullptr, nullptr);
    for (std::uint32_t neighbors = 0; neighbors < 4; ++neighbors) if (!coalesce_case(neighbors)) return false;
    return single_case(8) && single_case(4);
}

}

#ifdef RTS_CUSTOM_MEMORY_PURE_CHECK_MAIN
int main() { return nr::physics::check_rts_custom_memory_pure() ? 0 : 1; }
#endif
