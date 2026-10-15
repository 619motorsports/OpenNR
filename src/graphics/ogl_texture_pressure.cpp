#include "ogl_texture_pressure.h"

namespace nr::graphics {
// rend_ogl.dll 10035F80, 430 bytes.
std::uint32_t __cdecl process_ogl_textures_10035f80() {
    const auto budget_pointer = ogl_frame_field<volatile std::uint32_t*>(ogl_texture_filter_state_10079ee0, 0x30);
    const auto budget = *budget_pointer;
    if (ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 0) <= budget) return 1;
    auto renderer = ogl_frame_field<void*>(&ogl_renderer_interface_10079e64, 0);
    const auto table = ogl_frame_field<std::uintptr_t>(renderer, 0);
    const auto callback = *reinterpret_cast<void (__thiscall* volatile*)(void*)>(table + 0x180);
    callback(renderer);
    bool changed = true;
    while (ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 0) > budget) {
        auto* threshold = reinterpret_cast<volatile float*>(ogl_texture_accounting_1016fa1c + 8);
        if (!changed) {
            std::uint16_t status;
            __asm {
                MOV EAX, threshold
                FLD DWORD PTR [EAX]
                FCOMP DWORD PTR [ogl_texture_priority_limit_10066180]
                FNSTSW AX
                MOV status, AX
            }
            if (!(status & 0x4100)) return 0;
        }
        auto root = ogl_frame_field<void*>(&ogl_texture_cache_root_1016fa00, 0);
        ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 8) = 0x447A0000u;
        void* node;
        if (root) node = leftmost_ogl_node_10011cc0(root);
        else end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr, &node);
        while (node != &ogl_texture_cache_sentinel_1016f9f8) {
            auto texture = ogl_frame_field<void*>(node, 0x18);
            __asm {
                MOV EAX, texture
                MOV EDX, threshold
                FILD DWORD PTR [EAX + 0xB8]
                CMP DWORD PTR [EAX + 0x78], 3
                FADD DWORD PTR [EAX + 0x60]
                JLE discard_priority
                FCOM DWORD PTR [EDX]
                FNSTSW AX
                TEST AH, 5
                JP discard_priority
                FSTP DWORD PTR [EDX]
                JMP priority_done
            discard_priority:
                FSTP ST(0)
            priority_done:
            }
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
        __asm {
            MOV EAX, threshold
            FLD DWORD PTR [EAX]
            FADD DWORD PTR [ogl_texture_priority_step_100653d8]
        }
        root = ogl_frame_field<void*>(&ogl_texture_cache_root_1016fa00, 0);
        changed = false;
        __asm {
            MOV EAX, threshold
            FSTP DWORD PTR [EAX]
        }
        if (root) node = leftmost_ogl_node_10011cc0(root);
        else end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr, &node);
        while (node != &ogl_texture_cache_sentinel_1016f9f8) {
            auto texture = ogl_frame_field<void*>(node, 0x18);
            if (ogl_frame_field<std::int32_t>(texture, 0x78) > 3) {
                std::uint16_t status;
                __asm {
                    MOV ECX, texture
                    MOV EDX, threshold
                    FILD DWORD PTR [ECX + 0xB8]
                    FADD DWORD PTR [ECX + 0x60]
                    FCOMP DWORD PTR [EDX]
                    FNSTSW AX
                    MOV status, AX
                }
                const auto comparison = (status >> 8) & 5;
                if ((comparison == 1 || comparison == 4) && evict_ogl_texture_mip_10036130(texture) == 1) changed = true;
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
