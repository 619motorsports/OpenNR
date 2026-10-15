#include "rts_initialized_loader.h"

namespace nr::physics {
namespace {

template<class T>
T field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

void* end_node(void* tree) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4);
}

}

// rts.dll 100110F0, 130 bytes. The file-tree provider is called twice, and cleanup precedes the final payload read.
void* __cdecl rts_find_profile_file_100110f0(std::int32_t wanted) {
    volatile std::uint32_t key[3];
    key[1] = static_cast<std::uint32_t>(wanted);
    key[2] = 0;
    key[0] = reinterpret_cast<std::uintptr_t>(rts_profile_file_table_10025420);
    auto* tree = rts_profile_file_tree_10010350();
    auto* node = field<void*>(tree, 12);
    void* candidate = nullptr;
    while (node != nullptr) {
        auto* entry = field<void*>(node, 16);
        if (field<std::int32_t>(entry, 4) < wanted)
            node = field<void*>(node, 12);
        else {
            candidate = node;
            node = field<void*>(node, 8);
        }
    }
    if (candidate == nullptr || wanted < field<std::int32_t>(field<void*>(candidate, 16), 4))
        candidate = end_node(tree);
    auto* current_tree = rts_profile_file_tree_10010350();
    auto* local = reinterpret_cast<RtsProfileOpaque*>(const_cast<std::uint32_t*>(key));
    if (candidate == end_node(current_tree)) {
        local->destroy_file_key_10010270();
        return nullptr;
    }
    local->destroy_file_key_10010270();
    return field<void*>(field<void*>(candidate, 16), 8);
}

// rts.dll 10011180, 214 bytes. Preserve nullable-name ordering, actual cleanup, and the pre-cleanup payload capture.
void* __cdecl rts_find_profile_section_10011180(void* tree, const char* wanted) {
    auto* node = field<void*>(tree, 12);
    volatile std::uint32_t key[3];
    key[1] = reinterpret_cast<std::uintptr_t>(wanted);
    key[2] = 0;
    key[0] = reinterpret_cast<std::uintptr_t>(rts_profile_section_table_1002541c);
    void* candidate = nullptr;
    while (node != nullptr) {
        const auto* name = field<const char*>(field<void*>(node, 16), 4);
        const auto less = name == nullptr ? wanted != nullptr :
            wanted != nullptr && rts_compare_profile_names_100180e0(name, wanted) < 0;
        if (less)
            node = field<void*>(node, 12);
        else {
            candidate = node;
            node = field<void*>(node, 8);
        }
    }
    bool matched = candidate != nullptr;
    if (matched) {
        auto* entry = field<void*>(candidate, 16);
        if (wanted == nullptr && field<const char*>(entry, 4) != nullptr)
            matched = false;
        else {
            const auto* name = field<const char*>(entry, 4);
            if (name != nullptr && rts_compare_profile_names_100180e0(wanted, name) < 0)
                matched = false;
        }
    }
    if (!matched)
        reinterpret_cast<RtsProfileOpaque*>(tree)->section_tree_end_10012250(&candidate);
    auto* local = reinterpret_cast<RtsProfileOpaque*>(const_cast<std::uint32_t*>(key));
    if (candidate == end_node(tree)) {
        local->destroy_section_key_10010190();
        return nullptr;
    }
    auto* result = field<void*>(field<void*>(candidate, 16), 8);
    local->destroy_section_key_10010190();
    return result;
}

// rts.dll 10012250, 12 bytes.
void __thiscall RtsProfileOpaque::section_tree_end_10012250(void** output) {
    *reinterpret_cast<void* volatile*>(output) = end_node(this);
}

}
