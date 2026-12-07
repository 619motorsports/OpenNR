#include "../platform/msvc_alias.h"
#include "ogl_startup_profile.h"
#include "ogl_first_context.h"
#include "ogl_rts_program_profile.h"
#include "ogl_float_conversion.h"
#include "ogl_crt_error.h"
#include "ogl_startup_fallback.h"

// === src/graphics/ogl_startup_profile.cpp ===
#pragma optimize("", off)
namespace nr::graphics {

char ogl_startup_profile_defaults_1007a520[0x10]{};

namespace {
using QueryString = const GLubyte* (APIENTRY*)(GLenum);
struct ReadScratch {
    std::int32_t flag, filter, anisotropy, stencil;
    OglRtsProgramProfile profile;
    char text[256];
};
NR_ASSERT_LAYOUT_32((sizeof(ReadScratch) == 0x220 && offsetof(ReadScratch, profile) == 16 && offsetof(ReadScratch, text) == 288), "");

void copy_default(char* output, const char* input) {
    char value;
    do {
        value = *reinterpret_cast<const volatile char*>(input++);
        *reinterpret_cast<volatile char*>(output++) = value;
    } while (value != 0);
}
}

// rend_ogl.dll 1001A700..1001AA9F. Preserve partial state updates on failed profile reads.
std::uint32_t __fastcall read_ogl_startup_profile_1001a700(void* object) {
    void* volatile owner = object;
    ReadScratch scratch;
    const auto home = fileGetHomeDir();
    if (fileChDir(home) == 0) return 0;
    ogl_rts_program_profile_open(&scratch.profile, nullptr, ogl_startup_profile_text_10071018);
    if (ogl_rts_program_profile_get_integer(&scratch.profile, nullptr, ogl_startup_profile_text_10071038,
        ogl_startup_profile_text_10071028, &scratch.flag, 0) != 1) scratch.flag = 0;
    ogl_frame_field<std::uint8_t>(owner, 0x3D) = scratch.flag != 0;
    if (ogl_rts_program_profile_get_integer(&scratch.profile, nullptr, ogl_startup_profile_text_1007105c,
        ogl_startup_profile_text_10071050, &scratch.flag, 0) != 1) scratch.flag = 0;
    ogl_frame_field<std::uint8_t>(owner, 0x3E) = scratch.flag != 0;
    if (ogl_rts_program_profile_get_integer(&scratch.profile, nullptr, ogl_startup_profile_text_1007108c,
        ogl_startup_profile_text_10071074, &scratch.flag, 0) != 1) scratch.flag = 0;
    QueryString volatile query = glGetString;
    ogl_frame_field<std::uint8_t>(owner, 0x3F) = scratch.flag != 0;
    auto* identity = reinterpret_cast<const char*>(query(GL_VENDOR));
    if (identity == nullptr) identity = ogl_startup_profile_text_100710a4;
    if (ogl_rts_program_profile_get_text(&scratch.profile, nullptr, ogl_startup_profile_text_100710b0,
        ogl_startup_profile_text_100710a8, scratch.text, ogl_startup_profile_defaults_1007a520, 255) != 1)
        copy_default(scratch.text, ogl_startup_profile_defaults_1007a520 + 1);
    if (compare_ogl_selector_prefix_10059db0(scratch.text, identity, 254) != 0) goto failed;
    identity = reinterpret_cast<const char*>(query(GL_VERSION));
    if (identity == nullptr) identity = ogl_startup_profile_text_100710c8;
    if (ogl_rts_program_profile_get_text(&scratch.profile, nullptr, ogl_startup_profile_text_100710d4,
        ogl_startup_profile_text_100710cc, scratch.text, ogl_startup_profile_defaults_1007a520 + 2, 255) != 1)
        copy_default(scratch.text, ogl_startup_profile_defaults_1007a520 + 3);
    if (compare_ogl_selector_prefix_10059db0(scratch.text, identity, 254) != 0) goto failed;
    identity = reinterpret_cast<const char*>(query(GL_RENDERER));
    if (identity == nullptr) identity = ogl_startup_profile_text_100710ec;
    if (ogl_rts_program_profile_get_text(&scratch.profile, nullptr, ogl_startup_profile_text_100710fc,
        ogl_startup_profile_text_100710f0, scratch.text, ogl_startup_profile_defaults_1007a520 + 4, 255) != 1)
        copy_default(scratch.text, ogl_startup_profile_defaults_1007a520 + 5);
    if (compare_ogl_selector_prefix_10059db0(scratch.text, identity, 254) != 0) goto failed;
    if (ogl_rts_program_profile_get_integer(&scratch.profile, nullptr, ogl_startup_profile_text_10071120,
        ogl_startup_profile_text_10071114, &scratch.filter, -1) != 1) { scratch.filter = -1; goto failed; }
    if (scratch.filter == -1) goto failed;
    ogl_frame_field<std::int32_t>(owner, 0x10) = scratch.filter;
    if (ogl_rts_program_profile_get_integer(&scratch.profile, nullptr, ogl_startup_profile_text_10071144,
        ogl_startup_profile_text_10071138, &scratch.filter, -1) != 1) { scratch.filter = -1; goto failed; }
    if (scratch.filter == -1) goto failed;
    ogl_frame_field<std::int32_t>(owner, 0x14) = scratch.filter;
    if (ogl_rts_program_profile_get_integer(&scratch.profile, nullptr, ogl_startup_profile_text_10071170,
        ogl_startup_profile_text_1007115c, &scratch.stencil, -1) != 1) { scratch.stencil = -1; goto failed; }
    if (scratch.stencil == -1) goto failed;
    ogl_frame_field<std::uint8_t>(owner, 0x3C) = scratch.stencil != 0;
    if (ogl_rts_program_profile_get_integer(&scratch.profile, nullptr, ogl_startup_profile_text_1007119c,
        ogl_startup_profile_text_10071188, &scratch.anisotropy, -1) != 1) { scratch.anisotropy = -1; goto failed; }
    if (scratch.anisotropy == -1) goto failed;
    {
        const auto level_float = static_cast<float>(scratch.anisotropy);
        ogl_frame_field<float>(owner, 0x18) = level_float;
        const auto maximum = ogl_frame_field<float>(ogl_capabilities_10075d60, 0x7B);
        if (static_cast<double>(scratch.anisotropy) > static_cast<double>(maximum))
            ogl_frame_field<float>(owner, 0x18) = maximum;
    }
    if (ogl_rts_program_profile_get_text(&scratch.profile, nullptr, ogl_startup_profile_text_100711c0,
        ogl_startup_profile_text_100711b4, scratch.text, ogl_startup_profile_defaults_1007a520 + 6, 255) != 1)
        copy_default(scratch.text, ogl_startup_profile_defaults_1007a520 + 7);
    {
        const volatile char* cursor = scratch.text;
        std::uint32_t remaining = 0xFFFFFFFF;
        while (remaining != 0) { --remaining; if (*cursor++ == 0) break; }
        if (~remaining - 1 != 0) ogl_frame_field<float>(owner, 0x1C) = static_cast<float>(parse_ogl_profile_number_1005a33b(scratch.text));
    }
    ogl_rts_program_profile_destroy(&scratch.profile);
    return 1;
failed:
    ogl_rts_program_profile_destroy(&scratch.profile);
    return 0;
}

// rend_ogl.dll 1001ACC0..1001AE22. Only exact success one advances the write sequence.
std::uint32_t __fastcall write_ogl_startup_profile_1001acc0(void* object) {
    void* volatile owner = object;
    OglRtsProgramProfile profile;
    const auto home = fileGetHomeDir();
    if (fileChDir(home) == 0) return 0;
    ogl_rts_program_profile_open(&profile, nullptr, ogl_startup_profile_text_100712c8);
    QueryString volatile query = glGetString;
    auto* text = reinterpret_cast<const char*>(query(GL_VENDOR));
    if (ogl_rts_program_profile_set_text(&profile, nullptr, ogl_startup_profile_text_100712e0,
        ogl_startup_profile_text_100712d8, text, 0) != 1) goto failed;
    text = reinterpret_cast<const char*>(query(GL_VERSION));
    if (ogl_rts_program_profile_set_text(&profile, nullptr, ogl_startup_profile_text_10071300,
        ogl_startup_profile_text_100712f8, text, 0) != 1) goto failed;
    text = reinterpret_cast<const char*>(query(GL_RENDERER));
    if (ogl_rts_program_profile_set_text(&profile, nullptr, ogl_startup_profile_text_10071324,
        ogl_startup_profile_text_10071318, text, 0) != 1) goto failed;
    if (ogl_rts_program_profile_set_integer(&profile, nullptr, ogl_startup_profile_text_10071348,
        ogl_startup_profile_text_1007133c, ogl_frame_field<std::int32_t>(owner, 0x10), 0) != 1) goto failed;
    if (ogl_rts_program_profile_set_integer(&profile, nullptr, ogl_startup_profile_text_1007136c,
        ogl_startup_profile_text_10071360, ogl_frame_field<std::int32_t>(owner, 0x14), 0) != 1) goto failed;
    if (ogl_rts_program_profile_set_integer(&profile, nullptr, ogl_startup_profile_text_10071398,
        ogl_startup_profile_text_10071384, ogl_frame_field<std::uint8_t>(owner, 0x3C) != 0, 0) != 1) goto failed;
    {
        const auto level = static_cast<std::int32_t>(ogl_frame_field<float>(owner, 0x18));
        if (ogl_rts_program_profile_set_integer(&profile, nullptr, ogl_startup_profile_text_100713c4,
            ogl_startup_profile_text_100713b0, level, 0) != 1) goto failed;
    }
    {
        const auto result = ogl_rts_program_profile_save(&profile, nullptr, nullptr);
        ogl_rts_program_profile_destroy(&profile);
        return result;
    }
failed:
    ogl_rts_program_profile_destroy(&profile);
    return 0;
}
}
#pragma optimize("", on)
#pragma optimize("", on)

// === src/graphics/ogl_startup_profile_number.cpp ===
#pragma optimize("", off)
namespace nr::graphics {
// rend_ogl.dll 1005EC6B..1005ECE9. The three trailing arguments are unused.
OglProfileNumber* __cdecl convert_ogl_profile_number_1005ec6b(OglProfileNumber* volatile output, const char* volatile text,
    std::uint32_t, std::uint32_t, std::uint32_t) {
#pragma pack(push, 1)
    struct { OglExtended12 extended; double value; const char* end; } scratch;
#pragma pack(pop)
    NR_ASSERT_LAYOUT_32((sizeof(scratch) == 24 && offsetof(decltype(scratch), value) == 12 && offsetof(decltype(scratch), end) == 20), "");
    std::uint32_t status = 0;
    auto parsed = parse_ogl_extended_100626ca(&scratch.extended, &scratch.end, text, 0, 0, 0, 0);
    if (parsed & 4) { status = 0x200; scratch.value = 0; }
    else {
        auto packed = pack_ogl_double_1005fcba(&scratch.extended, &scratch.value);
        if ((parsed & 2) != 0 || packed == 1) status = 0x80;
        if ((parsed & 1) != 0 || packed == 2) status |= 0x100;
    }
    auto* destination = output;
    const auto consumed = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(scratch.end) - reinterpret_cast<std::uintptr_t>(text));
    const double parsed_value = scratch.value;
    reinterpret_cast<volatile OglProfileNumber*>(destination)->status = status;
    reinterpret_cast<volatile OglProfileNumber*>(destination)->value = parsed_value;
    reinterpret_cast<volatile OglProfileNumber*>(destination)->consumed = consumed;
    return destination;
}

// rend_ogl.dll 1005A33B..1005A391. Skip unsigned source bytes using the current locale state.
double __cdecl parse_ogl_profile_number_1005a33b(const char* text) {
    auto* input = reinterpret_cast<const volatile std::uint8_t*>(text);
    for (;;) {
        const auto width = ogl_multibyte_width_10072bac;
        const auto character = *input;
        const auto space = width > 1 ? classify_ogl_character_1005d34b(character, 8)
            : *reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<const char*>(ogl_character_types_100729a0) + character * 2) & 8;
        if (space == 0) break;
        ++input;
    }
    const char* source = reinterpret_cast<const char*>(const_cast<const std::uint8_t*>(input));
    const auto size = ogl_strlen_1005d2d0(source);
    OglProfileNumber result;
    return convert_ogl_profile_number_1005ec6b(&result, source, size, 0, 0)->value;
}
}
#pragma optimize("", on)
#pragma optimize("", on)

// === src/graphics/ogl_startup_profile_data.cpp ===
namespace nr::graphics {
char ogl_startup_profile_text_10071018[13] = "rend_ogl.ini";
char ogl_startup_profile_text_10071028[14] = "ShowFrameRate";
char ogl_startup_profile_text_10071038[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_10071050[10] = "ShowStats";
char ogl_startup_profile_text_1007105c[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_10071074[21] = "ShowVerboseDebugInfo";
char ogl_startup_profile_text_1007108c[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_100710a4[2] = "?";
char ogl_startup_profile_text_100710a8[7] = "Vendor";
char ogl_startup_profile_text_100710b0[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_100710c8[2] = "?";
char ogl_startup_profile_text_100710cc[8] = "Version";
char ogl_startup_profile_text_100710d4[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_100710ec[2] = "?";
char ogl_startup_profile_text_100710f0[9] = "Renderer";
char ogl_startup_profile_text_100710fc[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_10071114[10] = "MagFilter";
char ogl_startup_profile_text_10071120[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_10071138[10] = "MinFilter";
char ogl_startup_profile_text_10071144[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_1007115c[17] = "UseStencilBuffer";
char ogl_startup_profile_text_10071170[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_10071188[17] = "AnisotropicLevel";
char ogl_startup_profile_text_1007119c[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_100711b4[9] = "PolyRate";
char ogl_startup_profile_text_100711c0[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_100712c8[13] = "rend_ogl.ini";
char ogl_startup_profile_text_100712d8[7] = "Vendor";
char ogl_startup_profile_text_100712e0[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_100712f8[8] = "Version";
char ogl_startup_profile_text_10071300[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_10071318[9] = "Renderer";
char ogl_startup_profile_text_10071324[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_1007133c[10] = "MagFilter";
char ogl_startup_profile_text_10071348[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_10071360[10] = "MinFilter";
char ogl_startup_profile_text_1007136c[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_10071384[17] = "UseStencilBuffer";
char ogl_startup_profile_text_10071398[24] = "3D Accelerator Analysis";
char ogl_startup_profile_text_100713b0[17] = "AnisotropicLevel";
char ogl_startup_profile_text_100713c4[24] = "3D Accelerator Analysis";
}

// === src/graphics/ogl_startup_fallback.cpp ===
#pragma optimize("", off)
namespace nr::graphics {
namespace {
bool ordered_greater(const void* value, const float* limit) {
    return *static_cast<const volatile float*>(value) > *limit;
}
}

// rend_ogl.dll 1001A5D0..1001A5E9. Only exact success one skips the actual fallback.
std::uint32_t __cdecl initialize_ogl_profile_1001a5d0() {
    if (read_ogl_startup_profile_1001a700(ogl_configuration_10079ed0) == 1) return 1;
    return select_ogl_profile_defaults_1001af90(ogl_configuration_10079ed0);
}

// rend_ogl.dll 1001AF90..1001B041. Writer failure does not change the native result one.
std::uint32_t __fastcall select_ogl_profile_defaults_1001af90(void* object) {
    void* volatile owner = object;
    auto* output = reinterpret_cast<std::uint8_t*>(static_cast<void*>(owner)) + 0x18;
    const float max_anisotropy = ogl_frame_field<float>(ogl_capabilities_10075d60, 0x7B);
    ogl_frame_field<float>(owner, 0x18) = max_anisotropy;
    if (max_anisotropy > ogl_region_extent_pad_10065f48 && ogl_frame_field<std::int32_t>(owner, 4) >= 1600)
        ogl_frame_field<std::uint32_t>(owner, 0x18) = 0x40000000;
    if (ordered_greater(output, &ogl_configuration_limit_10066184) && ogl_frame_field<std::int32_t>(owner, 4) >= 1280)
        ogl_frame_field<std::uint32_t>(owner, 0x18) = 0x40800000;
    if (ordered_greater(output, &ogl_texture_priority_limit_10066180) && ogl_frame_field<std::int32_t>(owner, 4) >= 1024)
        ogl_frame_field<std::uint32_t>(owner, 0x18) = 0x41000000;
    if (ordered_greater(output, &ogl_configuration_limit_1006617c) && ogl_frame_field<std::int32_t>(owner, 4) >= 800)
        ogl_frame_field<std::uint32_t>(owner, 0x18) = 0x41800000;
    if (ordered_greater(output, &ogl_configuration_limit_10066178))
        ogl_frame_field<std::uint32_t>(owner, 0x18) = 0x42000000;
    write_ogl_startup_profile_1001acc0(owner);
    return 1;
}
}
#pragma optimize("", on)
#pragma optimize("", on)

// === src/graphics/ogl_startup_fallback_data.cpp ===
namespace nr::graphics {

const float ogl_region_extent_pad_10065f48 = 2.0f;
const float ogl_configuration_limit_10066178 = 32.0f;
const float ogl_configuration_limit_1006617c = 16.0f;
const float ogl_configuration_limit_10066184 = 4.0f;

}
