#include "rts_profile_defaults.h"

namespace nr::physics {
namespace {
void* volatile& next(void* node) {
    return *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(node) + 4);
}
}

// rts.dll 10011E40..10011E52. Publish the head before writing its link.
__declspec(noinline) void __cdecl rts_register_profile_defaults_10011e40(void* node) {
    auto* old_head = rts_profile_defaults_head_1004ce88[0];
    rts_profile_defaults_head_1004ce88[0] = node;
    next(node) = old_head;
}

// rts.dll 10011E60..10011E9B. The removed node retains its next link.
__declspec(noinline) void __cdecl rts_unregister_profile_defaults_10011e60(void* target) {
    auto* head = rts_profile_defaults_head_1004ce88[0];
    void* previous = nullptr;
    for (auto* node = head; node != nullptr; node = next(node)) {
        if (node == target) {
            if (node == head) {
                rts_profile_defaults_head_1004ce88[0] = next(node);
            } else {
                next(previous) = next(node);
            }
            return;
        }
        previous = node;
    }
}

// rts.dll 10011EA0..10011EBF. Each callback can replace the current node's link.
__declspec(noinline) std::uint32_t __cdecl rts_set_profile_defaults_10011ea0() {
    using Reset = void (__thiscall*)(void*);
    auto* node = rts_profile_defaults_head_1004ce88[0];
    while (node != nullptr) {
        auto* table = *reinterpret_cast<Reset* volatile*>(node);
        table[1](node);
        node = next(node);
    }
    return 1;
}
}
