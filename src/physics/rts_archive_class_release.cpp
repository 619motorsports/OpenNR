#include "rts_persistent_archive_lifecycle.h"
#include "rts_persistent_fields.h"
#include "rts_profile.h"

namespace nr::physics {
using namespace persistent_detail;
namespace {
void free_class_nodes(void* tree, void* node, std::uint8_t* guard, void (__cdecl* exit)()) {
    if (node == nullptr) return;
    auto* left = pointer(word(node, 8));
    if (left != nullptr) free_class_nodes(tree, left, guard, exit);
    auto* right = pointer(word(node, 12));
    word(node, 8) = 0;
    if (right != nullptr) free_class_nodes(tree, right, guard, exit);
    const auto previous = *reinterpret_cast<volatile std::uint8_t*>(guard);
    word(node, 12) = 0;
    if ((previous & 1u) == 0) {
        *reinterpret_cast<volatile std::uint8_t*>(guard) = previous | 1u;
        rts_register_exit_100167b9(exit);
        const auto current = *reinterpret_cast<volatile std::uint8_t*>(guard);
        if ((current & 1u) == 0) {
            *reinterpret_cast<volatile std::uint8_t*>(guard) = current | 1u;
            rts_register_exit_100167b9(exit);
        }
    }
    rts_memory_free_1000c5b0(node);
    const auto count = word(tree);
    word(tree) = count - 1u;
}
}
void __thiscall RtsArchiveClassTree::free_names_10002800(void* node) {
    free_class_nodes(this, node, persistent_name_pool_guard_10058ff6, persistent_name_pool_exit_10002c60);
}
void __thiscall RtsArchiveClassTree::free_identifiers_10002b30(void* node) {
    free_class_nodes(this, node, persistent_id_pool_guard_10058ff5, persistent_id_pool_exit_10002c50);
}
std::uint32_t* __thiscall RtsArchiveClassTree::end_10002890(std::uint32_t* output) {
    auto* destination = output;
    word(destination) = address(this) + 4u;
    return destination;
}
}
