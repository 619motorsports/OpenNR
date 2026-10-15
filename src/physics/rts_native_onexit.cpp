#include "rts_native_heap_resize.h"

namespace nr::physics {

// rts.dll 0x1001673b, 126 bytes. Keep both capacity queries and the native null-callback store.
RtsTermFunction __cdecl rts_onexit_1001673b(RtsTermFunction function) {
    auto& begin = *reinterpret_cast<RtsTermFunction* volatile*>(&rts_onexit_begin_1005a390);
    auto& end = *reinterpret_cast<RtsTermFunction* volatile*>(&rts_onexit_end_1005a38c);
    rts_lockexit();
    const auto capacity = rts_heap_size_100190d0(begin);
    const auto original_begin = reinterpret_cast<std::uintptr_t>(begin);
    auto* position = end;
    const auto needed = reinterpret_cast<std::uintptr_t>(position) - original_begin + 4;
    if (capacity < needed) {
        const auto expanded_size = rts_heap_size_100190d0(reinterpret_cast<void*>(original_begin)) + 16;
        auto* expanded = static_cast<RtsTermFunction*>(rts_reallocate_10018da1(begin, expanded_size));
        if (expanded == nullptr) {
            rts_unlockexit();
            return nullptr;
        }
        const auto previous_end = reinterpret_cast<std::uintptr_t>(end);
        const auto difference = static_cast<std::int32_t>(previous_end - reinterpret_cast<std::uintptr_t>(begin));
        begin = expanded;
        const auto offset = static_cast<std::uint32_t>(difference >> 2) * 4;
        position = reinterpret_cast<RtsTermFunction*>(reinterpret_cast<std::uintptr_t>(expanded) + offset);
        end = position;
    }
    *reinterpret_cast<RtsTermFunction volatile*>(position) = function;
    end = reinterpret_cast<RtsTermFunction*>(reinterpret_cast<std::uintptr_t>(end) + 4);
    rts_unlockexit();
    return function;
}

// rts.dll 0x100167b9, 18 bytes. A null callback is appended before this reports failure.
std::int32_t __cdecl rts_register_exit_100167b9(RtsTermFunction function) {
    return rts_onexit_1001673b(function) != nullptr ? 0 : -1;
}

}
