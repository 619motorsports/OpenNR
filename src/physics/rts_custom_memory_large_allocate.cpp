#include "rts_custom_memory.h"

namespace nr::physics {

// rts.dll 1000B480, 116 bytes.
std::uint32_t __cdecl rts_custom_allocate_large_1000b480(void** output, std::uint32_t bytes) {
    auto allocation = bytes + 20u;
    const auto remainder = allocation & 0xfffu;
    if (remainder != 0) allocation += 0x1000u - remainder;
    auto* block = static_cast<volatile std::uint32_t*>(rts_custom_global_allocate_1000cb00(allocation, &bytes));
    if (block == nullptr) {
        auto** target = *reinterpret_cast<void** volatile*>(&output);
        *reinterpret_cast<void* volatile*>(target) = nullptr;
        return 0;
    }
    auto* head = *reinterpret_cast<std::uint32_t* volatile*>(&rts_custom_large_head_1004511c);
    block[0] = allocation;
    const auto requested = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    block[4] = 0x0abcdef0;
    block[1] = requested;
    block[3] = 0;
    block[2] = reinterpret_cast<std::uint32_t>(head);
    if (head != nullptr) reinterpret_cast<volatile std::uint32_t*>(head)[3] = reinterpret_cast<std::uint32_t>(block);
    auto** target = *reinterpret_cast<void** volatile*>(&output);
    *reinterpret_cast<std::uint32_t* volatile*>(&rts_custom_large_head_1004511c) = const_cast<std::uint32_t*>(block);
    *reinterpret_cast<void* volatile*>(target) = const_cast<std::uint32_t*>(block);
    return 1;
}

}
