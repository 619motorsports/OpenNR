#include "ogl_configuration_filter.h"
#include "ogl_configuration_construct.h"
#include "ogl_white_resource.h"
#include "ogl_texture_upload.h"
#include "ogl_first_context.h"

#pragma runtime_checks("", off)
namespace nr::graphics {
namespace {
using Word = std::uint32_t;
template<class T> T volatile& field(void* object, Word offset = 0) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

Word refresh_filters_in_frame(volatile Word* packet) {
    const Word mode = field<Word>(ogl_configuration_10079ed0, 0x2a);
    packet[1] = 0x3f800000;
    packet[3] = mode;
    if (mode == 2) {
        __asm {
            mov edx, packet
            fld dword ptr [ogl_configuration_10079ed0 + 0x18]
            fst dword ptr [edx + 4]
            fcomp dword ptr [ogl_upload_one_100653d0]
            fnstsw ax
            test ah, 5
            jp retain_anisotropy
            mov dword ptr [edx + 4], 0x3f800000
        retain_anisotropy:
        }
    }
    auto* root = field<void*>(&ogl_texture_cache_root_1016fa00);
    void* node;
    if (root) {
        node = leftmost_ogl_node_10011cc0(root);
        packet[2] = reinterpret_cast<Word>(node);
    } else {
        end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr,
            const_cast<Word*>(packet + 2));
        node = reinterpret_cast<void*>(packet[2]);
    }
    auto* const sentinel = &ogl_texture_cache_sentinel_1016f9f8;
    if (node != sentinel) {
        // These stdcall packets carry raw float words, without a C++ conversion.
        using ParameterWord = void (APIENTRY*)(GLenum, GLenum, Word);
        ParameterWord parameter;
        decltype(&glBindTexture) bind;
        __asm {
            mov eax, dword ptr [glTexParameterf]
            mov parameter, eax
            mov eax, dword ptr [glBindTexture]
            mov bind, eax
        }
        do {
            auto* texture = field<void*>(node, 0x18);
            if (field<std::uint8_t>(texture, 0x86) != 0 && field<std::int32_t>(texture, 0x78) > 0) {
                const Word index = field<Word>(texture, 0x8c);
                const Word name = field<Word>(const_cast<Word*>(ogl_texture_names_1016d9d0), index * 4u);
                bind(GL_TEXTURE_2D, name);
                parameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, 0x46180400);
                const Word selected = packet[3];
                packet[0] = 0x461c0c00;
                if (selected == 0) packet[0] = 0x461c0400;
                if (field<std::int32_t>(texture, 0x78) == 1) packet[0] = 0x46180400;
                parameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, packet[0]);
                if (field<std::uint8_t>(texture, 0x88) != 0)
                    parameter(GL_TEXTURE_2D, 0x84fe, packet[1]);
            }
            auto* right = field<void*>(node, 0xc);
            if (right) {
                node = right;
                auto* child = field<void*>(node, 8);
                while (child != nullptr) {
                    node = child;
                    child = field<void*>(node, 8);
                }
            } else {
                auto* parent = field<void*>(node, 4);
                if (node == field<void*>(parent, 0xc)) {
                    do {
                        node = parent;
                        parent = field<void*>(parent, 4);
                    } while (node == field<void*>(parent, 0xc));
                }
                node = parent;
            }
        } while (node != sentinel);
    }
    return reinterpret_cast<Word>(sentinel);
}
}

// rend_ogl.dll 10036AD0..10036C1A. The iterator output remains at original S-8.
__declspec(naked) std::uint32_t __cdecl refresh_ogl_texture_filters_10036ad0() {
    __asm {
        sub esp, 0x10
        mov eax, esp
        push eax
        call refresh_filters_in_frame
        add esp, 0x14
        ret
    }
}

// rend_ogl.dll 1001A380..1001A401. Copy forward, then read current policy bytes.
std::uint32_t __fastcall apply_ogl_draw_settings_1001a380(void* owner, void*, const void* volatile settings) {
    const Word previous = field<Word>(ogl_configuration_10079ed0, 0x2a);
    auto* source = reinterpret_cast<const volatile Word*>(settings);
    auto* destination = reinterpret_cast<volatile Word*>(ogl_configuration_10079ed0 + 0x20);
    for (Word index = 0; index < 7; ++index) destination[index] = source[index];
    const auto first = field<std::uint8_t>(ogl_configuration_10079ed0, 0x21);
    Word mask = 0;
    field<Word>(ogl_configuration_masks_1016d960) = mask;
    if (first == 0) {
        mask = 8;
        field<Word>(ogl_configuration_masks_1016d960) = mask;
    }
    if (field<std::uint8_t>(ogl_configuration_10079ed0, 0x24) == 0) {
        mask |= 4;
        field<Word>(ogl_configuration_masks_1016d960) = mask;
    }
    mask &= 0xfffffffb;
    field<Word>(ogl_configuration_masks_1016d964) = mask;
    if (field<std::uint8_t>(ogl_configuration_10079ed0, 0x25) == 0) {
        mask = field<Word>(ogl_configuration_masks_1016d964) | 4u;
        field<Word>(ogl_configuration_masks_1016d964) = mask;
    }
    field<std::uint8_t>(owner, 0x6bf) = field<std::uint8_t>(ogl_configuration_10079ed0, 0x27);
    const Word current = field<Word>(ogl_configuration_10079ed0, 0x2a);
    if (previous != current) return refresh_ogl_texture_filters_10036ad0();
    return current;
}

// rend_ogl.dll 1001A410..1001A415. Return the actual seven-word subview.
const std::uint32_t* __fastcall get_ogl_draw_settings_1001a410(void*) {
    return reinterpret_cast<const std::uint32_t*>(ogl_configuration_10079ed0 + 0x20);
}

// rend_ogl.dll 1001A520..1001A525, renderer slot C8.
std::uint32_t __fastcall read_ogl_capability_word_1001a520(void*) {
    return field<Word>(ogl_capabilities_10075d60, 0x19);
}

// rend_ogl.dll 1001A530..1001A535, renderer slot CC.
std::uint32_t __fastcall read_ogl_capability_word_1001a530(void*) {
    return field<Word>(ogl_capabilities_10075d60, 0x1D);
}

// rend_ogl.dll 1001A540..1001A54A, renderer slot D0. Preserve the native x87 conversion.
std::int64_t __fastcall read_ogl_capability_integer_1001a540(void*) {
    std::int64_t result;
    __asm {
        fld dword ptr [ogl_capabilities_10075d60 + 7Bh]
        call truncate_ogl_x87_10059614
        mov dword ptr result, eax
        mov dword ptr result[4], edx
    }
    return result;
}

// rend_ogl.dll 1001A550..1001A555, renderer slot D4. Consumers read only AL.
std::uint8_t __fastcall read_ogl_capability_byte_1001a550(void*) {
    return field<std::uint8_t>(ogl_capabilities_10075d60, 0x21);
}

// rend_ogl.dll 1001A560..1001A565, renderer slot D8. Consumers read only AL.
std::uint8_t __fastcall read_ogl_capability_byte_1001a560(void*) {
    return field<std::uint8_t>(ogl_capabilities_10075d60, 0x22);
}

// rend_ogl.dll 1001A570..1001A575, renderer slot DC.
std::uint32_t __fastcall read_ogl_capability_word_1001a570(void*) {
    return field<Word>(ogl_capabilities_10075d60, 0x23);
}

// rend_ogl.dll 10015B70..10015B73. The native float load returns through ST0.
__declspec(noinline) double __fastcall read_ogl_capability_limit_10015b70(void* capabilities) {
    return field<float>(capabilities, 0x7B);
}

// rend_ogl.dll 10015B80..10015B83. The benchmark stores the rate at offset 1C.
__declspec(noinline) double __fastcall read_ogl_configuration_rate_10015b80(void* configuration) {
    return field<float>(configuration, 0x1C);
}

// rend_ogl.dll 10014B55..10014B69, renderer slot 190.
double __fastcall read_ogl_renderer_rate_10014b55(void*) {
    return read_ogl_configuration_rate_10015b80(ogl_configuration_10079ed0);
}

// rend_ogl.dll 10014B1C..10014B54, renderer slot 18C. Retain the masked status above AL.
std::uint32_t __fastcall test_ogl_capability_limit_10014b1c(void*) {
    Word status;
    __asm {
        mov ecx, offset ogl_capabilities_10075d60
        call read_ogl_capability_limit_10015b70
        fcomp dword ptr [ogl_upload_one_100653d0]
        fnstsw ax
        mov status, eax
    }
    const auto masked = status & 0x4100u;
    return masked ? masked : 1u;
}
}
#pragma runtime_checks("", restore)
