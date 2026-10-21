#include "rts_tree_lifecycle.h"

namespace nr::physics {
namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}

// rts.dll 100024A0, 19 bytes. ECX supplies the initial node; EAX returns the result.
void* __fastcall rts_profile_leftmost_node_100024a0(void* node) {
    auto* child = field<void*>(node, 8);
    while (child != nullptr) {
        node = child;
        child = field<void*>(node, 8);
    }
    return node;
}
}
