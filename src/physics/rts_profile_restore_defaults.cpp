#include "rts_startup_providers.h"
#include "rts_tree_lifecycle.h"

namespace nr::physics {
namespace {

template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

void* end_node(void* tree) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4);
}

void restore(void* value) {
    using Restore = void (__thiscall*)(void*);
    auto* table = field<void*>(value, 0);
    reinterpret_cast<Restore>(field<void*>(table, 16))(value);
}

}

// rts.dll 10011FE0, 19 bytes. This distinct native entry receives its node in ECX.
void* __fastcall rts_profile_section_leftmost_10011fe0(void* node) {
    auto* child = field<void*>(node, 8);
    while (child != nullptr) {
        node = child;
        child = field<void*>(node, 8);
    }
    return node;
}

// rts.dll 10010EE0, 385 bytes. Virtual restore calls can change the subsequent native links.
void __cdecl rts_restore_profile_defaults_10010ee0(std::int32_t identifier) {
    if (*reinterpret_cast<volatile std::uint8_t*>(&rts_profiles_initialized_1004ce74) == 0) {
        auto* value = *reinterpret_cast<nr2003::core::SeriesProfileValue* volatile*>(
            rts_profile_deferred_head_10010340());
        if (value == nullptr) return;
        const auto wanted = *reinterpret_cast<volatile std::int32_t*>(&identifier);
        do {
            if (field<std::int32_t>(value, 4) == wanted) restore(value);
            value = field<nr2003::core::SeriesProfileValue*>(value, 30);
        } while (value != nullptr);
        return;
    }
    const auto wanted = *reinterpret_cast<volatile std::int32_t*>(&identifier);
    volatile std::uint32_t key[3];
    key[2] = 0;
    key[1] = static_cast<std::uint32_t>(wanted);
    key[0] = reinterpret_cast<std::uintptr_t>(rts_profile_file_table_10025420);
    auto* tree = rts_profile_file_tree_10010350();
    auto* node = field<void*>(tree, 12);
    void* candidate = nullptr;
    while (node != nullptr) {
        if (field<std::int32_t>(field<void*>(node, 16), 4) < wanted)
            node = field<void*>(node, 12);
        else {
            candidate = node;
            node = field<void*>(node, 8);
        }
    }
    auto** file_slot = reinterpret_cast<void**>(&identifier);
    if (candidate != nullptr && wanted >= field<std::int32_t>(field<void*>(candidate, 16), 4))
        *reinterpret_cast<void* volatile*>(file_slot) = candidate;
    else
        reinterpret_cast<RtsProfileOpaque*>(tree)->tree_end_100124c0(file_slot);
    tree = rts_profile_file_tree_10010350();
    auto* file = *reinterpret_cast<void* volatile*>(file_slot);
    if (file != end_node(tree)) {
        auto* sections = field<void*>(field<void*>(file, 16), 8);
        if (sections != nullptr) {
            auto* root = field<void*>(sections, 12);
            auto* section = root != nullptr ? rts_profile_leftmost_node_100024a0(root) : end_node(sections);
            if (section != end_node(sections)) {
                do {
                    auto* values = field<void*>(field<void*>(section, 16), 8);
                    if (values != nullptr) {
                        root = field<void*>(values, 12);
                        auto* value = root != nullptr ? rts_profile_leftmost_node_100024a0(root) : end_node(values);
                        const auto* end = end_node(values);
                        while (value != end) {
                            restore(field<void*>(field<void*>(value, 16), 0));
                            auto* right = field<void*>(value, 12);
                            if (right != nullptr) {
                                auto* left = field<void*>(right, 8);
                                while (left != nullptr) {
                                    right = left;
                                    left = field<void*>(right, 8);
                                }
                                value = right;
                            } else {
                                auto* parent = field<void*>(value, 4);
                                while (value == field<void*>(parent, 12)) {
                                    value = parent;
                                    parent = field<void*>(parent, 4);
                                }
                                value = parent;
                            }
                        }
                        auto* right = field<void*>(section, 12);
                        if (right != nullptr)
                            section = rts_profile_section_leftmost_10011fe0(right);
                        else {
                            auto* parent = field<void*>(section, 4);
                            while (section == field<void*>(parent, 12)) {
                                section = parent;
                                parent = field<void*>(parent, 4);
                            }
                            section = parent;
                        }
                        file = *reinterpret_cast<void* volatile*>(file_slot);
                    }
                } while (section != end_node(field<void*>(field<void*>(file, 16), 8)));
            }
        }
    }
    reinterpret_cast<RtsProfileOpaque*>(const_cast<std::uint32_t*>(key))->destroy_file_key_10010270();
}

}
