#include "ogl_texture_pressure.h"

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {
namespace {
std::uint16_t compare_priority(long double priority, const volatile float& threshold) {
    const long double rhs = static_cast<long double>(threshold);
    if (priority > rhs) return 0x0000u;
    if (priority < rhs) return 0x0100u;
    if (priority == rhs) return 0x4000u;
    return 0x4500u;
}

bool below_priority(long double priority, const volatile float& threshold) {
    const auto order = compare_priority(priority, threshold) & 0x0500;
    return order == 0x0100 || order == 0x0400;
}

long double texture_priority(void* texture) {
    const auto age = ogl_frame_field<std::int32_t>(texture, 0xb8);
    return static_cast<long double>(age) + ogl_frame_field<float>(texture, 0x60);
}
}

// rend_ogl.dll 10035F80, 430 bytes.
std::uint32_t __cdecl process_ogl_textures_10035f80() {
    const auto budget_pointer = ogl_frame_field<volatile std::uint32_t*>(ogl_configuration_10079ed0, 0x40);
    const auto budget = *budget_pointer;
    if (ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 0) <= budget) return 1;
    auto renderer = ogl_frame_field<void*>(&ogl_renderer_interface_10079e64, 0);
    const auto table = ogl_frame_field<std::uintptr_t>(renderer, 0);
    const auto callback = *reinterpret_cast<void (__thiscall* volatile*)(void*)>(table + 0x180);
    callback(renderer);
    bool changed = true;
    while (ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 0) > budget) {
        auto* threshold = reinterpret_cast<volatile float*>(ogl_texture_accounting_1016fa1c + 8);
        if (!changed && (compare_priority(*threshold, ogl_texture_priority_limit_10066180) & 0x4100) == 0)
            return 0;
        auto* root = ogl_texture_cache_1016f9f4.end.left;
        ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 8) = 0x447A0000u;
        void* node;
        if (root) node = leftmost_ogl_node_10011cc0(root);
        else end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr, &node);
        while (node != &ogl_texture_cache_1016f9f4.end) {
            auto texture = ogl_frame_field<void*>(node, 0x18);
            const auto age = ogl_frame_field<std::int32_t>(texture, 0xb8);
            const auto mips = ogl_frame_field<std::int32_t>(texture, 0x78);
            const long double priority = static_cast<long double>(age) + ogl_frame_field<float>(texture, 0x60);
            if (mips > 3 && below_priority(priority, *threshold))
                *threshold = static_cast<float>(priority);
            auto right = ogl_frame_field<void*>(node, 0xC);
            if (right) node = leftmost_ogl_node_10011cc0(right);
            else {
                auto parent = ogl_frame_field<void*>(node, 4);
                if (node == ogl_frame_field<void*>(parent, 0xC)) {
                    do {
                        node = parent;
                        parent = ogl_frame_field<void*>(parent, 4);
                    } while (node == ogl_frame_field<void*>(parent, 0xC));
                }
                node = parent;
            }
        }
        const long double higher_threshold = static_cast<long double>(*threshold) + ogl_texture_priority_step_100653d8;
        root = ogl_texture_cache_1016f9f4.end.left;
        changed = false;
        *threshold = static_cast<float>(higher_threshold);
        if (root) node = leftmost_ogl_node_10011cc0(root);
        else end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr, &node);
        while (node != &ogl_texture_cache_1016f9f4.end) {
            auto texture = ogl_frame_field<void*>(node, 0x18);
            if (ogl_frame_field<std::int32_t>(texture, 0x78) > 3) {
                if (below_priority(texture_priority(texture), *threshold) && evict_ogl_texture_mip_10036130(texture) == 1)
                    changed = true;
            }
            auto right = ogl_frame_field<void*>(node, 0xC);
            if (right) {
                node = right;
                auto left = ogl_frame_field<void*>(node, 8);
                while (left) {
                    node = left;
                    left = ogl_frame_field<void*>(node, 8);
                }
            } else {
                auto parent = ogl_frame_field<void*>(node, 4);
                if (node == ogl_frame_field<void*>(parent, 0xC)) {
                    do {
                        node = parent;
                        parent = ogl_frame_field<void*>(parent, 4);
                    } while (node == ogl_frame_field<void*>(parent, 0xC));
                }
                node = parent;
            }
        }
    }
    return 1;
}
}
