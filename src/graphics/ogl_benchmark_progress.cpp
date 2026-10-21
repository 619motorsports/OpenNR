#include "ogl_benchmark_progress.h"
#include "ogl_configuration_construct.h"
#include "ogl_texture_interface.h"
#include "ogl_texture_convert.h"
#include "ogl_first_context.h"
#include "ogl_crt_format.h"

#pragma optimize("", off)
namespace nr::graphics {
namespace {
struct ProgressScratch {
    std::uint8_t pink[4], yellow[4], black[4];
    char text[512];
};
static_assert(sizeof(ProgressScratch) == 0x20C && offsetof(ProgressScratch, text) == 12);

void* renderer() {
    return *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
}

void draw_line(ProgressScratch* scratch, const std::uint8_t* color, std::int32_t y) {
    auto* table = ogl_frame_field<void*>(renderer(), 0);
    auto* text = scratch->text;
    // The real color-copy provider writes the pending by-value color word beside its zero neighbor.
    __asm {
        mov edi, table
        mov edx, color
        push 0
        push ecx
        mov ecx, esp
        push edx
        call copy_ogl_upload_color_10003ba0
        mov ecx, dword ptr [ogl_renderer_interface_10079e64]
        mov eax, text
        push eax
        push y
        push 30
        call dword ptr [edi+8Ch]
    }
}

void projection(void* owner) {
    double width, height;
    __asm {
        mov eax, owner
        fild dword ptr [eax+8]
        fstp qword ptr height
        fild dword ptr [eax+4]
        fstp qword ptr width
    }
    ortho_ogl_100594f0(0.0, width, 0.0, height);
}
}

// rend_ogl.dll 1001CC80..1001CC97. Retain the first sampled pop target across matrix-mode callbacks.
void __cdecl restore_ogl_benchmark_matrices_1001cc80() {
    auto pop = &glPopMatrix;
    pop();
    glMatrixMode(GL_MODELVIEW);
    pop();
}

// rend_ogl.dll 1001CB40..1001CC73. Capability fields remain views into the real unsized object.
void __fastcall setup_ogl_benchmark_state_1001cb40(void* object) {
    void* volatile owner = object;
    auto units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
    auto disable_client = &glDisableClientState;
    auto disable = &glDisable;
    if (units > 1) {
        for (auto index = units - 1; index >= 0; --index) {
            if (units > 1) {
                auto client = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2F);
                if (client != nullptr) {
                    const auto base = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
                    client(base + static_cast<std::uint32_t>(index));
                    units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
                }
                if (units > 1) {
                    auto active = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2B);
                    if (active != nullptr) {
                        const auto base = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
                        ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x0C) = index;
                        active(base + static_cast<std::uint32_t>(index));
                    }
                }
            }
            disable(GL_TEXTURE_2D);
            disable_client(GL_TEXTURE_COORD_ARRAY);
            if (index != 0) units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
        }
    }
    disable_client(GL_NORMAL_ARRAY);
    auto mode = &glMatrixMode;
    mode(GL_MODELVIEW);
    auto push = &glPushMatrix;
    push();
    auto identity = &glLoadIdentity;
    identity();
    mode(GL_PROJECTION);
    push();
    const auto height = ogl_frame_field<std::int32_t>(owner, 8);
    const auto width = ogl_frame_field<std::int32_t>(owner, 4);
    glViewport(0, 0, width, height);
    identity();
    disable(GL_LIGHTING);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_ALWAYS);
    disable(GL_BLEND);
    disable(GL_ALPHA_TEST);
    disable(GL_SCISSOR_TEST);
    glEnable(GL_TEXTURE_2D);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, static_cast<float>(GL_REPLACE));
    projection(owner);
}

// rend_ogl.dll 1001C850..1001CB3B. The public status word is read after the first two text callbacks.
void __fastcall draw_ogl_benchmark_progress_1001c850(void* object, void*, const char* volatile status_home) {
    void* volatile owner = object;
    ProgressScratch scratch;
    restore_ogl_benchmark_matrices_1001cc80();
    initialize_ogl_draw_state_100133b0(static_cast<OglRendererStorage*>(renderer()));
    glDisable(GL_SCISSOR_TEST);
    const auto height = ogl_frame_field<std::int32_t>(owner, 8);
    const auto width = ogl_frame_field<std::int32_t>(owner, 4);
    glViewport(0, 0, width, height);
    projection(owner);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    scratch.pink[0] = 0xFF; scratch.pink[1] = 0x9B; scratch.pink[2] = 0xFF; scratch.pink[3] = 0xFF;
    scratch.yellow[0] = 0x9B; scratch.yellow[1] = 0x9B; scratch.yellow[2] = 0xFF; scratch.yellow[3] = 0xFF;
    const auto next = ogl_benchmark_spinner_index_1007a51c + 1u;
    ogl_benchmark_spinner_index_1007a51c = next;
    if (next > 3) ogl_benchmark_spinner_index_1007a51c = 0;
    format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_1007163c);
    draw_line(&scratch, scratch.pink, 0x50);
    format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_10071674);
    draw_line(&scratch, scratch.pink, 0x5E);
    const auto index = ogl_benchmark_spinner_index_1007a51c;
    const auto status = status_home;
    const auto spinner = ogl_frame_field<std::int8_t>(ogl_benchmark_spinner_10066150, index);
    format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_100716a0, static_cast<int>(spinner), status);
    draw_line(&scratch, scratch.pink, 0x82);
    auto memory = ogl_frame_field<std::uint32_t>(owner, 0x44) >> 10;
    if (memory > 32000) format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_100716b4, memory >> 10);
    else format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_100716e4, memory);
    draw_line(&scratch, scratch.pink, 0x90);
    format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_10071714,
        ogl_frame_field<const char*>(ogl_configuration_10079ed0, 0x68));
    draw_line(&scratch, scratch.yellow, 0xC2);
    format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_10071720,
        ogl_frame_field<const char*>(ogl_configuration_10079ed0, 0x58));
    draw_line(&scratch, scratch.yellow, 0xD0);
    format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_10071730,
        ogl_frame_field<const char*>(ogl_configuration_10079ed0, 0x5C));
    draw_line(&scratch, scratch.yellow, 0xDE);
    scratch.black[0] = 0; scratch.black[1] = 0; scratch.black[2] = 0; scratch.black[3] = 0xFF;
    auto* current = renderer();
    using Present = void (__thiscall*)(void*, std::uint32_t, const std::uint8_t*);
    auto table = ogl_frame_field<const volatile std::uintptr_t*>(current, 0);
    reinterpret_cast<Present>(table[0x48 / 4])(current, 0, scratch.black);
    setup_ogl_benchmark_state_1001cb40(owner);
}
}
#pragma optimize("", on)
