#include "renderer_texture_image_lifetime.h"
#include "menus/bff_tree.h"
#include "core/crt_startup.h"
#include <intrin.h>

using nr2003::core::register_exit_006c4f40;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

#pragma runtime_checks("", off)
// Main 005EA8C0..005EA972. Reload the original output home after freeing the node.
__declspec(noinline) void* __fastcall texture_image_cache_erase_005ea8c0(void* tree, void*, void*, ResourceNodeBase*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(tree);
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (*reinterpret_cast<const volatile Word*>(self) == 0) {
        const Word output = homes[0];
        *reinterpret_cast<volatile Word*>(output) = self + 4u;
        return reinterpret_cast<void*>(output);
    }
    const Word selected = homes[1];
    const Word right = *reinterpret_cast<const volatile Word*>(selected + 0xCu);
    Word successor;
    if (right) {
        successor = reinterpret_cast<Word>(bff_minimum_004712e0(reinterpret_cast<ResourceNodeBase*>(right)));
    } else {
        Word parent = *reinterpret_cast<const volatile Word*>(selected + 4u);
        if (selected == *reinterpret_cast<const volatile Word*>(parent + 0xCu)) {
            Word child;
            do {
                child = parent;
                parent = *reinterpret_cast<const volatile Word*>(parent + 4u);
            } while (child == *reinterpret_cast<const volatile Word*>(parent + 0xCu));
        }
        successor = parent;
    }
    const Word count = *reinterpret_cast<const volatile Word*>(self);
    *reinterpret_cast<volatile Word*>(self) = count - 1u;
    reinterpret_cast<ResourceNodeBase*>(self + 4u)->remove_005cfe04(reinterpret_cast<ResourceNodeBase*>(selected));
    *reinterpret_cast<volatile Word*>(selected + 8u) = 0;
    *reinterpret_cast<volatile Word*>(selected + 0xCu) = 0;
    *reinterpret_cast<volatile Word*>(selected + 4u) = 0;
    auto* guard = static_cast<volatile std::uint8_t*>(&texture_image_cache_guard_00fae600);
    const std::uint8_t first = *guard;
    if ((first & 1u) == 0) {
        *guard = first | 1u;
        register_exit_006c4f40(cleanup_texture_node_allocator_005e49c0);
        const std::uint8_t second = *guard;
        if ((second & 1u) == 0) {
            *guard = second | 1u;
            register_exit_006c4f40(cleanup_texture_node_allocator_005e49c0);
        }
    }
    _memFree(reinterpret_cast<void*>(selected));
    const Word output = homes[0];
    *reinterpret_cast<volatile Word*>(output) = successor;
    return reinterpret_cast<void*>(output);
}
#pragma runtime_checks("", restore)

}
