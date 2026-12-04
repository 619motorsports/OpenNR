#include "rts_tree_lifecycle.h"

namespace nr::physics {
namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}

// rts.dll 100124D0, 139 bytes. The second guard test follows the native exit-registration call.
void __thiscall RtsProfileOpaque::erase_section_nodes_100124d0(void* node) {
    if (node == nullptr)
        return;
    auto* left = field<void*>(node, 8);
    if (left != nullptr)
        erase_section_nodes_100124d0(left);
    auto* right = field<void*>(node, 12);
    field<void*>(node, 8) = nullptr;
    if (right != nullptr)
        erase_section_nodes_100124d0(right);
    auto& guard = *reinterpret_cast<volatile std::uint8_t*>(&rts_profile_guard_10058f36);
    const auto flags = guard;
    field<void*>(node, 12) = nullptr;
    if ((flags & 1) == 0) {
        guard = flags | 1;
        rts_register_exit_100167b9(rts_profile_teardown_10012750);
        const auto next_flags = guard;
        if ((next_flags & 1) == 0) {
            guard = next_flags | 1;
            rts_register_exit_100167b9(rts_profile_teardown_10012750);
        }
    }
    rts_memory_free_1000c5b0(node);
    const auto count = field<std::uint32_t>(this, 0);
    field<std::uint32_t>(this, 0) = count - 1;
}

// rts.dll 10012560, 139 bytes. This tree uses its distinct native guard and exit callback.
void __thiscall RtsProfileOpaque::erase_file_nodes_10012560(void* node) {
    if (node == nullptr)
        return;
    auto* left = field<void*>(node, 8);
    if (left != nullptr)
        erase_file_nodes_10012560(left);
    auto* right = field<void*>(node, 12);
    field<void*>(node, 8) = nullptr;
    if (right != nullptr)
        erase_file_nodes_10012560(right);
    auto& guard = *reinterpret_cast<volatile std::uint8_t*>(&rts_profile_file_pool_guard_10058f35);
    const auto flags = guard;
    field<void*>(node, 12) = nullptr;
    if ((flags & 1) == 0) {
        guard = flags | 1;
        rts_register_exit_100167b9(rts_profile_file_pool_exit_10012740);
        const auto next_flags = guard;
        if ((next_flags & 1) == 0) {
            guard = next_flags | 1;
            rts_register_exit_100167b9(rts_profile_file_pool_exit_10012740);
        }
    }
    rts_memory_free_1000c5b0(node);
    const auto count = field<std::uint32_t>(this, 0);
    field<std::uint32_t>(this, 0) = count - 1;
}

}
