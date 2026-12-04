#include "ogl_configuration_construct.h"
#include "ogl_configuration_warmup.h"
#include "ogl_configuration_callback.h"
#include "ogl_white_resource.h"
#include "ogl_texture_upload.h"
#include "ogl_configuration_filter.h"
#include "ogl_first_context.h"

// === src/graphics/ogl_configuration_construct.cpp ===
#pragma optimize("", off)
namespace nr::graphics {
// rend_ogl.dll 1001A670..1001A6F8. Preserve store widths/order and untouched gaps.
void* __fastcall construct_ogl_configuration_1001a670(void* object) {
    ogl_frame_field<std::uint32_t>(object, 4) = 640;
    ogl_frame_field<std::uint32_t>(object, 8) = 480;
    ogl_frame_field<std::uint32_t>(object, 0xC) = 16;
    ogl_frame_field<std::uint32_t>(object, 0x10) = 0x2601;
    ogl_frame_field<std::uint32_t>(object, 0x14) = 0x2703;
    ogl_frame_field<std::uint32_t>(object, 0x18) = 0x3F800000;
    ogl_frame_field<std::uint32_t>(object, 0x1C) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x20) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x21) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x22) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x23) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x24) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x25) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x27) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x28) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x29) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x2E) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x2F) = 1;
    ogl_frame_field<std::uint32_t>(object, 0x30) = 1;
    ogl_frame_field<std::uint32_t>(object, 0x38) = 1;
    auto* counter = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object) + 0x44);
    ogl_frame_field<std::uint8_t>(object, 0x26) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2A) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x34) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x3C) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x3D) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x3E) = 0;
    ogl_frame_field<void*>(object, 0x40) = counter;
    ogl_frame_field<std::uint32_t>(counter, 0) = 0x400000;
    ogl_frame_field<std::uint32_t>(object, 0x48) = 0x400000;
    ogl_frame_field<const std::uint32_t*>(object, 0) = ogl_configuration_table_10066158;
    return object;
}

// rend_ogl.dll 1001CF40..1001CF5F. Capture the low flag byte before the table store.
void* __fastcall delete_ogl_configuration_1001cf40(void* object, void*, std::uint32_t volatile flags) {
    const auto requested = static_cast<std::uint8_t>(flags);
    void* volatile owner = object;
    ogl_frame_field<const std::uint32_t*>(owner, 0) = ogl_configuration_table_10066158;
    if (requested & 1) ogl_mem_free_10057d08(owner);
    return owner;
}

// rend_ogl.dll 1001A320..1001A329. Preserve the registration result after construction.
std::int32_t __cdecl initialize_ogl_configuration_1001a320() {
    construct_ogl_global_configuration_1001a330();
    return register_ogl_configuration_exit_1001a340();
}

// rend_ogl.dll 1001A330..1001A339.
void* __cdecl construct_ogl_global_configuration_1001a330() {
    return construct_ogl_configuration_1001a670(ogl_configuration_10079ed0);
}

// rend_ogl.dll 1001A340..1001A34B.
std::int32_t __cdecl register_ogl_configuration_exit_1001a340() {
    return register_ogl_exit_callback_100595d3(destroy_ogl_global_configuration_1001a350);
}

// rend_ogl.dll 1001A350..1001A35A. No other configuration field is cleared.
void __cdecl destroy_ogl_global_configuration_1001a350() {
    ogl_frame_field<const std::uint32_t*>(ogl_configuration_10079ed0, 0) = ogl_configuration_table_10066158;
}
}
#pragma optimize("", on)
#pragma optimize("", on)

// === src/graphics/ogl_configuration_construct_data.cpp ===
namespace nr::graphics {

// Loader-zero configuration state; the timer starts at 10079F40.
alignas(4) std::uint8_t ogl_configuration_10079ed0[0x6c];
// 1016D960, 1016D964 and 1016D968 are loader-zero mask words.
alignas(4) std::uint8_t ogl_configuration_masks_1016d960[12]{};

// rend_ogl.dll 10066158..1006615B. Following zero alignment and doubles are separate.
const std::uint32_t ogl_configuration_table_10066158[1] = {
    reinterpret_cast<std::uint32_t>(&delete_ogl_configuration_1001cf40)
};

}

// === src/graphics/ogl_configuration_warmup.cpp ===
#pragma optimize("", off)
namespace nr::graphics {
// rend_ogl.dll 100147F4..10014859, 102 bytes. Table 100659F8 + 38h, cell 10065A30.
std::uint32_t __fastcall configure_ogl_window_100147f4(void* owner, void*,
    std::uint32_t volatile mode_home, HWND volatile window_home,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t volatile window_message_home, std::uint32_t volatile option_home) {
    ogl_frame_field<std::uint8_t>(owner, 0x7C) = *reinterpret_cast<const volatile std::uint8_t*>(&mode_home);
    ogl_frame_field<std::uint8_t>(owner, 0x7B) = *reinterpret_cast<const volatile std::uint8_t*>(&option_home);
    ogl_frame_field<std::uint8_t>(owner, 0x7D) = *reinterpret_cast<const volatile std::uint8_t*>(&window_message_home);
    const auto published_window = window_home;
    ogl_configuration_window_10079e8c = published_window;
    // The late full-word read can observe the preceding aliased byte stores.
    if ((mode_home & 0xFFu) == 0)
        return reinterpret_cast<std::uint32_t>(published_window);
    if (ogl_frame_field<std::uint8_t>(owner, 0x7D) != 0)
        return static_cast<std::uint32_t>(SendMessageA(window_home, 0xD88, 0,
            reinterpret_cast<LPARAM>(ogl_configuration_callback_1001486f)));
    // The native XOR EAX,EAX precedes the actual empty callback, which leaves EAX intact.
    ogl_configuration_callback_1001486f();
    return 0;
}

// rend_ogl.dll 1001485A..1001486E. The renderer receiver is intentionally unused.
void __fastcall warm_ogl_renderer_textures_1001485a(void*) {
    warm_ogl_cached_textures_1001c380(ogl_configuration_10079ed0);
}

// rend_ogl.dll 1001C380..1001C4BC. Capture each successor before invoking GL callbacks.
void __fastcall warm_ogl_cached_textures_1001c380(void* owner) {
    setup_ogl_benchmark_state_1001cb40(owner);
    auto* root = ogl_texture_cache_1016f9f4.end.left;
    void* node;
    if (root) node = leftmost_ogl_node_10011cc0(root);
    else end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr, &node);
    if (node != &ogl_texture_cache_1016f9f4.end) {
        auto vertex = &glVertex2i;
        auto coordinate = &glTexCoord2f;
        do {
            auto* current = node;
            const auto right = ogl_frame_field<void*>(current, 0xC);
            if (right) node = leftmost_ogl_node_10011cc0(right);
            else {
                auto* parent = ogl_frame_field<void*>(current, 4);
                auto* child = current;
                if (child == ogl_frame_field<void*>(parent, 0xC)) {
                    do {
                        child = parent;
                        parent = ogl_frame_field<void*>(child, 4);
                    } while (child == ogl_frame_field<void*>(parent, 0xC));
                }
                node = parent;
            }
            auto* texture = ogl_frame_field<void*>(current, 0x18);
            if (ogl_frame_field<std::uint8_t>(texture, 0x86) != 0 &&
                ogl_frame_field<std::int32_t>(texture, 0x78) > 0) {
                const auto index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
                const auto name = *reinterpret_cast<const volatile GLuint*>(
                    reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u);
                glBindTexture(GL_TEXTURE_2D, name);
                float coordinate_value = 0.05f;
                std::uint16_t status;
                do {
                    glBegin(GL_POLYGON);
                    coordinate(0, 0); vertex(0, 0);
                    const auto captured = coordinate_value;
                    coordinate(0, captured); vertex(16, 0);
                    coordinate(captured, captured); vertex(16, 16);
                    coordinate(captured, 0); vertex(0, 16);
                    glEnd();
                    const double next_coord = static_cast<double>(coordinate_value) + static_cast<double>(ogl_warmup_step_100661a4);
                    coordinate_value = static_cast<float>(next_coord);
                    status = next_coord < static_cast<double>(ogl_upload_one_100653d0) ? 0x0100u : 0u;
                } while ((status & 0x4500) == 0x100);
            }
        } while (node != &ogl_texture_cache_1016f9f4.end);
    }
    restore_ogl_benchmark_matrices_1001cc80();
    initialize_ogl_draw_state_100133b0(static_cast<OglRendererStorage*>(
        *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64)));
}
}
#pragma optimize("", on)
#pragma optimize("", on)

// === src/graphics/ogl_configuration_filter.cpp ===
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
        const float aniso = ogl_frame_field<float>(ogl_configuration_10079ed0, 0x18);
        const float clamped = aniso < ogl_upload_one_100653d0 ? 1.0f : aniso;
        Word bits = 0;
        std::memcpy(&bits, &clamped, sizeof(bits));
        packet[1] = bits;
    }
    auto* root = ogl_texture_cache_1016f9f4.end.left;
    void* node;
    if (root) {
        node = leftmost_ogl_node_10011cc0(root);
        packet[2] = reinterpret_cast<Word>(node);
    } else {
        end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr,
            const_cast<Word*>(packet + 2));
        node = reinterpret_cast<void*>(packet[2]);
    }
    auto* const sentinel = &ogl_texture_cache_1016f9f4.end;
    if (node != sentinel) {
        // These stdcall packets carry raw float words, without a C++ conversion.
        using ParameterWord = void (APIENTRY*)(GLenum, GLenum, Word);
        const ParameterWord parameter = reinterpret_cast<ParameterWord>(&glTexParameterf);
        const auto bind = &glBindTexture;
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

// rend_ogl.dll 10036AD0..10036C1A.
std::uint32_t __cdecl refresh_ogl_texture_filters_10036ad0() {
    std::uint32_t packet[4]{};
    return refresh_filters_in_frame(packet);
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
    field<Word>(ogl_configuration_masks_1016d960, 4) = mask;
    if (field<std::uint8_t>(ogl_configuration_10079ed0, 0x25) == 0) {
        mask = field<Word>(ogl_configuration_masks_1016d960, 4) | 4u;
        field<Word>(ogl_configuration_masks_1016d960, 4) = mask;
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
    return static_cast<std::int64_t>(ogl_frame_field<float>(ogl_capabilities_10075d60, 0x7b));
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
    const float limit = read_ogl_capability_limit_10015b70(ogl_capabilities_10075d60);
    if (limit > ogl_upload_one_100653d0) return 1u;
    if (limit < ogl_upload_one_100653d0) return 0x0100u;
    if (limit == ogl_upload_one_100653d0) return 0x4000u;
    return 0x4100u;
}
}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)

// === src/graphics/ogl_configuration_warmup_data.cpp ===
namespace nr::graphics {
// rend_ogl.dll 100661A4, native bits3E4CCCCD.
const float ogl_warmup_step_100661a4 = 0.20000000298023224f;
}
