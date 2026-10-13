#include "crt_startup.h"

namespace nr2003::core {

ExitFunction* exit_functions_00fafcb0{};
ExitFunction* exit_next_00fafcac{};

void __cdecl lock_exit_array_006c7ba4() { crt_lock_006d0236(13); }
void __cdecl unlock_exit_array_006c7bad() { crt_unlock_006d0297(13); }

ExitFunction __cdecl append_exit_006c4ec2(ExitFunction function) {
    lock_exit_array_006c7ba4();
    const auto capacity = crt_heap_size_006cc3be(exit_functions_00fafcb0);
    const auto needed = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(exit_next_00fafcac)
        - reinterpret_cast<std::uintptr_t>(exit_functions_00fafcb0) + 4);
    if (capacity < needed) {
        const auto expanded_size = crt_heap_size_006cc3be(exit_functions_00fafcb0) + 16;
        auto* expanded = static_cast<ExitFunction*>(crt_reallocate_006cc08f(exit_functions_00fafcb0, expanded_size));
        if (expanded == nullptr) {
            unlock_exit_array_006c7bad();
            return nullptr;
        }
        const auto difference = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(exit_next_00fafcac)
            - reinterpret_cast<std::uintptr_t>(exit_functions_00fafcb0));
        exit_functions_00fafcb0 = expanded;
        const auto offset = static_cast<std::uint32_t>(difference >> 2) * 4;
        exit_next_00fafcac = reinterpret_cast<ExitFunction*>(reinterpret_cast<std::uintptr_t>(expanded) + offset);
    }
    *exit_next_00fafcac = function;
    exit_next_00fafcac = reinterpret_cast<ExitFunction*>(reinterpret_cast<std::uintptr_t>(exit_next_00fafcac) + 4);
    unlock_exit_array_006c7bad();
    return function;
}

std::int32_t __cdecl register_exit_006c4f40(ExitFunction function) {
    return append_exit_006c4ec2(function) != nullptr ? 0 : -1;
}

void __cdecl initialize_exit_array_006c4f52() {
    exit_functions_00fafcb0 = static_cast<ExitFunction*>(crt_allocate_006c683a(0x80));
    if (exit_functions_00fafcb0 == nullptr) crt_message_exit_006c6708(0x18);
    *exit_functions_00fafcb0 = nullptr;
    exit_next_00fafcac = exit_functions_00fafcb0;
}

}
