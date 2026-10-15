#include "rts_custom_memory.h"

namespace nr::physics {

// rts.dll 0x1000c110, 187 bytes. Native dispatch has ten cases.
void __cdecl rts_memory_operation_1000c110(std::int32_t* output, std::uint32_t* operation) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(operation);
    std::int32_t result = 0;
    switch (words[0]) {
    case 0: {
        const auto enabled = words[1] != 0;
        const auto argument = (reinterpret_cast<std::uint32_t>(operation) & 0xffffff00u) | static_cast<std::uint32_t>(enabled);
        rts_memory_set_mode_direct_1000c300(argument);
        break;
    }
    case 1: result = rts_memory_initialize_direct_1000bf10(0); break;
    case 2: rts_memory_shutdown_direct_1000bf40(); break;
    case 3: result = rts_memory_trim_direct_1000bf70(15); break;
    case 4: {
        const auto bytes = words[2];
        auto** target = reinterpret_cast<void**>(words[1]);
        result = rts_memory_allocate_direct_1000c050(target, bytes);
        break;
    }
    case 5: rts_memory_free_direct_1000c200(reinterpret_cast<void*>(words[1])); break;
    case 6: {
        const auto bytes = words[2];
        auto** target = reinterpret_cast<void**>(words[1]);
        result = rts_memory_resize_direct_1000c290(target, bytes);
        break;
    }
    case 7: rts_memory_query_direct_1000c270(reinterpret_cast<void*>(words[1])); break;
    case 8: {
        const auto last = words[4];
        const auto third = words[3];
        const auto bytes = words[2];
        auto** target = reinterpret_cast<void**>(words[1]);
        result = rts_memory_allocate_extended_direct_1000c310(target, bytes, third, last);
        break;
    }
    case 9: rts_memory_release_direct_1000c2f0(reinterpret_cast<void*>(words[1])); break;
    }
    auto* target = *reinterpret_cast<std::int32_t** volatile>(&output);
    if (target != nullptr) *reinterpret_cast<volatile std::int32_t*>(target) = result;
}

}
