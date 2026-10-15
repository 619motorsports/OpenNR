#include "rts_custom_memory.h"

namespace nr::physics {

std::uint32_t rts_custom_reserved_bytes_10045114{};
std::uint32_t rts_custom_physical_bytes_10045118{};

// rts.dll 1000BF70, 188 bytes. The type-two case returns through the public query.
std::int32_t __cdecl rts_memory_trim_direct_1000bf70(std::uint32_t kind) {
    switch (kind) {
    case 1: case 4: case 8: case 15: {
        std::uint32_t ignored;
        if (rts_memory_windows_version_10014b60() == 3) {
            rts_memory_query_regions_1000c830(&kind, nullptr, nullptr, 0, 0,
                reinterpret_cast<void*>(0x10000), reinterpret_cast<void*>(0x7fff0000));
            rts_memory_query_regions_1000c830(&ignored, nullptr, nullptr, 0, 0,
                reinterpret_cast<void*>(0x80000000), reinterpret_cast<void*>(0xffffffff));
        } else {
            rts_memory_query_regions_1000c830(&kind, nullptr, nullptr, 0, 0,
                reinterpret_cast<void*>(0x400000), reinterpret_cast<void*>(0x80000000));
            rts_memory_query_regions_1000c830(&ignored, nullptr, nullptr, 0, 0,
                reinterpret_cast<void*>(0x80000000), reinterpret_cast<void*>(0xc0000000));
        }
        const auto physical = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_physical_bytes_10045118);
        const auto reserved = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_reserved_bytes_10045114);
        const auto available = (physical >> 1) - reserved;
        const auto occupied = *reinterpret_cast<volatile std::uint32_t*>(&kind);
        return occupied < available ? static_cast<std::int32_t>(available - occupied) : 0;
    }
    case 2:
        return static_cast<std::int32_t>(rts_memory_query_total_1000c100());
    default:
        return 0;
    }
}

// rts.dll 1000C100, 13 bytes.
std::uint32_t __cdecl rts_memory_query_total_1000c100() {
    return rts_memory_available_1000c410(15, nullptr);
}

// rts.dll 1000C410, 202 bytes in three code ranges. The callback can rewrite both caller arguments.
std::uint32_t __cdecl rts_memory_available_1000c410(std::uint32_t kind, std::uint32_t* output) {
    const auto direct = (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))();
    if (direct != 0) {
        auto* target = *reinterpret_cast<std::uint32_t* volatile*>(&output);
        if (target == nullptr)
            return static_cast<std::uint32_t>(rts_memory_trim_direct_1000bf70(
                *reinterpret_cast<volatile std::uint32_t*>(&kind)));
        *reinterpret_cast<std::uint32_t* volatile*>(&output) = target;
        const auto type = *reinterpret_cast<volatile std::uint32_t*>(&kind);
        std::uint32_t result;
        switch (type) {
        case 1: case 4: case 8: case 15:
            result = static_cast<std::uint32_t>(rts_memory_trim_direct_1000bf70(type));
            break;
        case 2:
            result = rts_memory_query_total_1000c100();
            break;
        default:
            return 0;
        }
        target = *reinterpret_cast<std::uint32_t* volatile*>(&output);
        *reinterpret_cast<volatile std::uint32_t*>(target) = result;
        return result;
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() == 0) return 0;
    const auto type = *reinterpret_cast<volatile std::uint32_t*>(&kind);
    volatile std::uint32_t operation[7];
    operation[0] = 3;
    operation[1] = type;
    operation[2] = 0;
    operation[3] = 0;
    operation[4] = 0;
    operation[5] = 0;
    operation[6] = 0;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_memory_operation_1000c110, reinterpret_cast<void**>(&kind), const_cast<std::uint32_t*>(operation));
    auto* target = *reinterpret_cast<std::uint32_t* volatile*>(&output);
    const auto result = *reinterpret_cast<volatile std::uint32_t*>(&kind);
    if (target != nullptr) *reinterpret_cast<volatile std::uint32_t*>(target) = result;
    return result;
}

}
