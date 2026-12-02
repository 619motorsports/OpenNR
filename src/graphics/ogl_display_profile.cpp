#include "ogl_display_modes.h"
#include "ogl_texture_interface.h"
#include "ogl_crt_error.h"
#include <GL/gl.h>
#include <intrin.h>
#include "ogl_profile_export_leaves.h"
#include "ogl_compiled_state.h"
#include "ogl_display_adapter.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_named_resource_virtuals.h"
#include "ogl_screenshot.h"
#include "ogl_display_profile.h"
#include "ogl_startup_profile.h"
#include "ogl_crt_format.h"
#include "ogl_rts_program_profile.h"

#pragma optimize("", off)
namespace nr::graphics {
namespace {
using QueryDimension = std::uint32_t (__thiscall*)(void*);
struct ReadScratch {
    std::int32_t value, texture;
    OglRtsProgramProfile profile;
    char text[256];
};
struct WriteScratch {
    OglRtsProgramProfile profile;
    char text[256];
};
static_assert(sizeof(ReadScratch) == 0x218 && offsetof(ReadScratch, profile) == 8 && offsetof(ReadScratch, text) == 280);
static_assert(sizeof(WriteScratch) == 0x210 && offsetof(WriteScratch, text) == 272);
}

// rend_ogl.dll 1001AAA0..1001ACBC. Failed reads retain earlier configuration updates.
std::uint32_t __fastcall read_ogl_display_profile_1001aaa0(void* object, void*, void* volatile provider_home) {
    void* volatile owner = object;
    void* provider;
    const volatile std::uintptr_t* table;
    QueryDimension query;
    ReadScratch scratch;
    const auto home = fileGetHomeDir();
    if (fileChDir(home) == 0) return 0;
    ogl_rts_program_profile_open(&scratch.profile, nullptr, ogl_display_profile_text_100711d8);
    if (ogl_rts_program_profile_get_integer(&scratch.profile, nullptr, ogl_display_profile_text_100711f0,
        ogl_display_profile_text_100711e8, &scratch.value, -1) != 1) { scratch.value = -1; goto failed; }
    if (scratch.value == -1) goto failed;
    provider = provider_home;
    ogl_frame_field<std::int32_t>(owner, 4) = scratch.value;
    query = reinterpret_cast<QueryDimension>(ogl_frame_field<const volatile std::uintptr_t*>(provider, 0)[0]);
    {
        const auto value = query(provider);
        if (ogl_frame_field<std::uint32_t>(owner, 4) != value) goto failed;
    }
    if (ogl_rts_program_profile_get_integer(&scratch.profile, nullptr, ogl_display_profile_text_10071210,
        ogl_display_profile_text_10071208, &scratch.value, -1) != 1) { scratch.value = -1; goto failed; }
    if (scratch.value == -1) goto failed;
    table = ogl_frame_field<const volatile std::uintptr_t*>(provider, 0);
    ogl_frame_field<std::int32_t>(owner, 8) = scratch.value;
    query = reinterpret_cast<QueryDimension>(table[1]);
    {
        const auto value = query(provider);
        if (ogl_frame_field<std::uint32_t>(owner, 8) != value) goto failed;
    }
    if (ogl_rts_program_profile_get_integer(&scratch.profile, nullptr, ogl_display_profile_text_10071238,
        ogl_display_profile_text_10071228, &scratch.value, -1) != 1) { scratch.value = -1; goto failed; }
    if (scratch.value == -1) goto failed;
    table = ogl_frame_field<const volatile std::uintptr_t*>(provider, 0);
    ogl_frame_field<std::int32_t>(owner, 12) = scratch.value;
    query = reinterpret_cast<QueryDimension>(table[2]);
    {
        const auto value = query(provider);
        if (ogl_frame_field<std::uint32_t>(owner, 12) != value) goto failed;
    }
    if (ogl_rts_program_profile_get_integer(&scratch.profile, nullptr, ogl_display_profile_text_10071260,
        ogl_display_profile_text_10071250, &scratch.texture, 0) != 1) { scratch.texture = 0; goto failed; }
    if (scratch.texture == 0) goto failed;
    ogl_frame_field<std::int32_t>(owner, 0x44) = scratch.texture;
    if (ogl_rts_program_profile_get_integer(&scratch.profile, nullptr, ogl_display_profile_text_1007128c,
        ogl_display_profile_text_10071278, &scratch.value, -1) != 1) { scratch.value = -1; goto failed; }
    if (scratch.value == -1) goto failed;
    {
        const auto renderer = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
        const auto full_screen = ogl_frame_field<std::uint8_t>(renderer, 0x7C);
        if (static_cast<std::uint32_t>(scratch.value != 0) != full_screen) goto failed;
    }
    if (ogl_rts_program_profile_get_text(&scratch.profile, nullptr, ogl_display_profile_text_100712b0,
        ogl_display_profile_text_100712a4, scratch.text, ogl_startup_profile_defaults_1007a520 + 8, 255) != 1) {
        std::uint32_t index = 0;
        char value;
        do {
            value = *reinterpret_cast<volatile char*>(ogl_startup_profile_defaults_1007a520 + 9 + index);
            *reinterpret_cast<volatile char*>(scratch.text + index++) = value;
        } while (value != 0);
    }
    {
        const volatile char* cursor = scratch.text;
        std::uint32_t remaining = 0xFFFFFFFF;
        while (remaining != 0) { --remaining; if (*cursor++ == 0) break; }
        if (~remaining - 1 == 0) goto failed;
        ogl_frame_field<float>(owner, 0x1C) = static_cast<float>(parse_ogl_profile_number_1005a33b(scratch.text));
    }
    ogl_rts_program_profile_destroy(&scratch.profile);
    return 1;
failed:
    ogl_rts_program_profile_destroy(&scratch.profile);
    return 0;
}

// rend_ogl.dll 1001AE30..1001AF82. Only exact success one advances the write sequence.
std::uint32_t __fastcall write_ogl_display_profile_1001ae30(void* object) {
    void* volatile owner = object;
    WriteScratch scratch;
    const auto home = fileGetHomeDir();
    if (fileChDir(home) == 0) return 0;
    ogl_rts_program_profile_open(&scratch.profile, nullptr, ogl_display_profile_text_100713dc);
    if (ogl_rts_program_profile_set_integer(&scratch.profile, nullptr, ogl_display_profile_text_100713f4,
        ogl_display_profile_text_100713ec, ogl_frame_field<std::int32_t>(owner, 4), 0) != 1) goto failed;
    if (ogl_rts_program_profile_set_integer(&scratch.profile, nullptr, ogl_display_profile_text_10071414,
        ogl_display_profile_text_1007140c, ogl_frame_field<std::int32_t>(owner, 8), 0) != 1) goto failed;
    if (ogl_rts_program_profile_set_integer(&scratch.profile, nullptr, ogl_display_profile_text_1007143c,
        ogl_display_profile_text_1007142c, ogl_frame_field<std::int32_t>(owner, 12), 0) != 1) goto failed;
    if (ogl_rts_program_profile_set_integer(&scratch.profile, nullptr, ogl_display_profile_text_10071464,
        ogl_display_profile_text_10071454, ogl_frame_field<std::int32_t>(owner, 0x44), 0) != 1) goto failed;
    {
        const auto renderer = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
        if (ogl_rts_program_profile_set_integer(&scratch.profile, nullptr, ogl_display_profile_text_10071490,
            ogl_display_profile_text_1007147c, ogl_frame_field<std::uint8_t>(renderer, 0x7C) != 0, 0) != 1) goto failed;
    }
    {
        float raw_value;
        std::memcpy(&raw_value, static_cast<const std::uint8_t*>(owner) + 0x1c, sizeof(raw_value));
        format_ogl_effect_name_10059e2e(scratch.text, ogl_display_profile_text_100714a8, static_cast<double>(raw_value));
    }
    if (ogl_rts_program_profile_set_text(&scratch.profile, nullptr, ogl_display_profile_text_100714bc,
        ogl_display_profile_text_100714b0, scratch.text, 0) != 1) goto failed;
    {
        const auto result = ogl_rts_program_profile_save(&scratch.profile, nullptr, nullptr);
        ogl_rts_program_profile_destroy(&scratch.profile);
        return result;
    }
failed:
    ogl_rts_program_profile_destroy(&scratch.profile);
    return 0;
}
}
#pragma optimize("", on)
#pragma optimize("", on)

