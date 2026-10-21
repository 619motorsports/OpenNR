#include "ogl_startup_profile.h"
#include "ogl_first_context.h"
#include "rts_program_profile_setters.h"
#include "network/rts_options_profile.h"
#include "physics/rts_custom_memory.h"

#pragma optimize("", off)
namespace nr::graphics {
namespace {
using QueryString = const GLubyte* (APIENTRY*)(GLenum);
struct ReadScratch {
    std::int32_t flag, filter, anisotropy, stencil;
    std::uint8_t profile[272];
    char text[256];
};
static_assert(sizeof(ReadScratch) == 0x220 && offsetof(ReadScratch, profile) == 16 && offsetof(ReadScratch, text) == 288);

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
    using namespace nr2003::network;
    void* volatile owner = object;
    ReadScratch scratch;
    const auto home = nr::physics::rts_memory_start_directory_10008040();
    if (nr::physics::rts_memory_change_directory_10007ee0(home) == 0) return 0;
    rts_program_profile_open_1000d8a0(scratch.profile, nullptr, ogl_startup_profile_text_10071018);
    if (rts_program_profile_get_integer_1000dd80(scratch.profile, nullptr, ogl_startup_profile_text_10071038,
        ogl_startup_profile_text_10071028, &scratch.flag, 0) != 1) scratch.flag = 0;
    ogl_frame_field<std::uint8_t>(owner, 0x3D) = scratch.flag != 0;
    if (rts_program_profile_get_integer_1000dd80(scratch.profile, nullptr, ogl_startup_profile_text_1007105c,
        ogl_startup_profile_text_10071050, &scratch.flag, 0) != 1) scratch.flag = 0;
    ogl_frame_field<std::uint8_t>(owner, 0x3E) = scratch.flag != 0;
    if (rts_program_profile_get_integer_1000dd80(scratch.profile, nullptr, ogl_startup_profile_text_1007108c,
        ogl_startup_profile_text_10071074, &scratch.flag, 0) != 1) scratch.flag = 0;
    QueryString volatile query = glGetString;
    ogl_frame_field<std::uint8_t>(owner, 0x3F) = scratch.flag != 0;
    auto* identity = reinterpret_cast<const char*>(query(GL_VENDOR));
    if (identity == nullptr) identity = ogl_startup_profile_text_100710a4;
    if (rts_program_profile_get_text_1000dcb0(scratch.profile, nullptr, ogl_startup_profile_text_100710b0,
        ogl_startup_profile_text_100710a8, scratch.text, ogl_startup_profile_defaults_1007a520, 255) != 1)
        copy_default(scratch.text, ogl_startup_profile_defaults_1007a520 + 1);
    if (compare_ogl_selector_prefix_10059db0(scratch.text, identity, 254) != 0) goto failed;
    identity = reinterpret_cast<const char*>(query(GL_VERSION));
    if (identity == nullptr) identity = ogl_startup_profile_text_100710c8;
    if (rts_program_profile_get_text_1000dcb0(scratch.profile, nullptr, ogl_startup_profile_text_100710d4,
        ogl_startup_profile_text_100710cc, scratch.text, ogl_startup_profile_defaults_1007a520 + 2, 255) != 1)
        copy_default(scratch.text, ogl_startup_profile_defaults_1007a520 + 3);
    if (compare_ogl_selector_prefix_10059db0(scratch.text, identity, 254) != 0) goto failed;
    identity = reinterpret_cast<const char*>(query(GL_RENDERER));
    if (identity == nullptr) identity = ogl_startup_profile_text_100710ec;
    if (rts_program_profile_get_text_1000dcb0(scratch.profile, nullptr, ogl_startup_profile_text_100710fc,
        ogl_startup_profile_text_100710f0, scratch.text, ogl_startup_profile_defaults_1007a520 + 4, 255) != 1)
        copy_default(scratch.text, ogl_startup_profile_defaults_1007a520 + 5);
    if (compare_ogl_selector_prefix_10059db0(scratch.text, identity, 254) != 0) goto failed;
    if (rts_program_profile_get_integer_1000dd80(scratch.profile, nullptr, ogl_startup_profile_text_10071120,
        ogl_startup_profile_text_10071114, &scratch.filter, -1) != 1) { scratch.filter = -1; goto failed; }
    if (scratch.filter == -1) goto failed;
    ogl_frame_field<std::int32_t>(owner, 0x10) = scratch.filter;
    if (rts_program_profile_get_integer_1000dd80(scratch.profile, nullptr, ogl_startup_profile_text_10071144,
        ogl_startup_profile_text_10071138, &scratch.filter, -1) != 1) { scratch.filter = -1; goto failed; }
    if (scratch.filter == -1) goto failed;
    ogl_frame_field<std::int32_t>(owner, 0x14) = scratch.filter;
    if (rts_program_profile_get_integer_1000dd80(scratch.profile, nullptr, ogl_startup_profile_text_10071170,
        ogl_startup_profile_text_1007115c, &scratch.stencil, -1) != 1) { scratch.stencil = -1; goto failed; }
    if (scratch.stencil == -1) goto failed;
    ogl_frame_field<std::uint8_t>(owner, 0x3C) = scratch.stencil != 0;
    if (rts_program_profile_get_integer_1000dd80(scratch.profile, nullptr, ogl_startup_profile_text_1007119c,
        ogl_startup_profile_text_10071188, &scratch.anisotropy, -1) != 1) { scratch.anisotropy = -1; goto failed; }
    if (scratch.anisotropy == -1) goto failed;
    {
        auto* output = reinterpret_cast<std::uint8_t*>(static_cast<void*>(owner));
        auto* maximum = ogl_capabilities_10075d60 + 0x7B;
        std::uint16_t status;
        auto level = scratch.anisotropy;
        __asm {
            mov edx, output
            mov ecx, maximum
            fild level
            fst dword ptr [edx+18h]
            fld dword ptr [ecx]
            fxch st(1)
            fcompp
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100) == 0)
            ogl_frame_field<float>(owner, 0x18) = ogl_frame_field<float>(ogl_capabilities_10075d60, 0x7B);
    }
    if (rts_program_profile_get_text_1000dcb0(scratch.profile, nullptr, ogl_startup_profile_text_100711c0,
        ogl_startup_profile_text_100711b4, scratch.text, ogl_startup_profile_defaults_1007a520 + 6, 255) != 1)
        copy_default(scratch.text, ogl_startup_profile_defaults_1007a520 + 7);
    {
        const volatile char* cursor = scratch.text;
        std::uint32_t remaining = 0xFFFFFFFF;
        while (remaining != 0) { --remaining; if (*cursor++ == 0) break; }
        if (~remaining - 1 != 0) ogl_frame_field<float>(owner, 0x1C) = static_cast<float>(parse_ogl_profile_number_1005a33b(scratch.text));
    }
    rts_program_profile_destroy_1000d8e0(scratch.profile, nullptr);
    return 1;
failed:
    rts_program_profile_destroy_1000d8e0(scratch.profile, nullptr);
    return 0;
}

// rend_ogl.dll 1001ACC0..1001AE22. Only exact success one advances the write sequence.
std::uint32_t __fastcall write_ogl_startup_profile_1001acc0(void* object) {
    using namespace nr2003::network;
    void* volatile owner = object;
    std::uint8_t profile[272];
    const auto home = nr::physics::rts_memory_start_directory_10008040();
    if (nr::physics::rts_memory_change_directory_10007ee0(home) == 0) return 0;
    rts_program_profile_open_1000d8a0(profile, nullptr, ogl_startup_profile_text_100712c8);
    QueryString volatile query = glGetString;
    auto* text = reinterpret_cast<const char*>(query(GL_VENDOR));
    if (rts_program_profile_set_text_1000da20(profile, nullptr, ogl_startup_profile_text_100712e0,
        ogl_startup_profile_text_100712d8, text, 0) != 1) goto failed;
    text = reinterpret_cast<const char*>(query(GL_VERSION));
    if (rts_program_profile_set_text_1000da20(profile, nullptr, ogl_startup_profile_text_10071300,
        ogl_startup_profile_text_100712f8, text, 0) != 1) goto failed;
    text = reinterpret_cast<const char*>(query(GL_RENDERER));
    if (rts_program_profile_set_text_1000da20(profile, nullptr, ogl_startup_profile_text_10071324,
        ogl_startup_profile_text_10071318, text, 0) != 1) goto failed;
    if (rts_program_profile_set_integer_1000dc70(profile, nullptr, ogl_startup_profile_text_10071348,
        ogl_startup_profile_text_1007133c, ogl_frame_field<std::int32_t>(owner, 0x10), 0) != 1) goto failed;
    if (rts_program_profile_set_integer_1000dc70(profile, nullptr, ogl_startup_profile_text_1007136c,
        ogl_startup_profile_text_10071360, ogl_frame_field<std::int32_t>(owner, 0x14), 0) != 1) goto failed;
    if (rts_program_profile_set_integer_1000dc70(profile, nullptr, ogl_startup_profile_text_10071398,
        ogl_startup_profile_text_10071384, ogl_frame_field<std::uint8_t>(owner, 0x3C) != 0, 0) != 1) goto failed;
    {
        std::int32_t level;
        auto* input = reinterpret_cast<std::uint8_t*>(static_cast<void*>(owner));
        __asm {
            mov eax, input
            fld dword ptr [eax+18h]
            call truncate_ogl_x87_10059614
            mov level, eax
        }
        if (rts_program_profile_set_integer_1000dc70(profile, nullptr, ogl_startup_profile_text_100713c4,
            ogl_startup_profile_text_100713b0, level, 0) != 1) goto failed;
    }
    {
        const auto result = rts_options_save_1000d960(profile, nullptr, nullptr);
        rts_program_profile_destroy_1000d8e0(profile, nullptr);
        return result;
    }
failed:
    rts_program_profile_destroy_1000d8e0(profile, nullptr);
    return 0;
}
}
#pragma optimize("", on)
