#include "main_model_render_update.h"
#include "core/game_background.h"
#include "core/game_server_session_step.h"
#include "core/game_server_track_extended.h"
#include "core/game_server_track_frame.h"
#include "network/recording_playback.h"
#include "network/communication.h"
#include "physics/model_drafting.h"
#include "physics/track_initialization.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_constant_006ed00c;
using nr::physics::track_constant_006e9808;
using nr::physics::track_constant_006f4630;
using core::track_frame_origin_00e0b840;
namespace model_update_detail {
template<class T> volatile T& field(const void* p, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p) + offset);
}
void* address(const void* p, std::uint32_t offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(p) + offset);
}
void style(void* model) {
    const auto configuration = model_render_configuration_004284f0(address(model, 0x58E));
    const auto index = field<std::uint32_t>(model, 0x14FC) & 7u;
    // The native style getter ignores its pending configuration word.
    (void)configuration;
    const auto alternative = model_render_style_00565830(index);
    const auto fresh_index = field<std::uint32_t>(model, 0x14FC) & 7u;
    model_render_style_pair_00565840(address(model, 0x1588), address(model, 0x158C), fresh_index, alternative);
}
void write_packet(void* model, void* object) {
    auto* packet = core::server_model_packet_00592db0(static_cast<std::uint8_t*>(model));
    core::write_session_model_packet_0054b0d0(packet, object, 1);
}
}
using model_update_detail::field;
using model_update_detail::address;

// NR2003.exe 005637E0..00563BCF. The model is captured before callbacks; the mode is captured later.
void __cdecl update_recorded_model_render_005637e0(void* model_home, std::uint32_t volatile mode_home) {
    void* volatile model = model_home;
    const auto selected = static_cast<std::uint8_t>(core::server_model_selected_0055ab10(field<std::uint32_t>(model, 0x5B2)));
    auto* frame = field<void*>(model, 0x5AE);
    core::extract_track_frame_angles_005f74c0(address(model, 0x1530), address(model, 0x1534),
        address(model, 0x1538), address(frame, 0x58));
    std::uint32_t volatile mode;
    std::uint16_t status;
    if (selected == 0) {
        __asm {
            mov ecx, model
            fld dword ptr [ecx + 150ch]
            fadd dword ptr [ecx + 1508h]
            fcom dword ptr [model_render_constant_006ecff8]
            fst dword ptr [ecx + 1508h]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x500u) == 0x100u) {
            __asm fstp st(0)
            field<std::uint32_t>(model, 0x1508) = 0x43960000;
        } else {
            __asm {
                fcomp dword ptr [model_render_constant_006f51f4]
                fnstsw ax
                mov status, ax
            }
            if ((status & 0x4100u) == 0) field<std::uint32_t>(model, 0x1508) = 0x46FA0000;
        }
        __asm {
            mov ecx, model
            fld dword ptr [ecx + 1514h]
            fadd dword ptr [ecx + 1510h]
            fcom dword ptr [track_zero_006ea454]
            fst dword ptr [ecx + 1510h]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x500u) == 0x100u) {
            __asm fstp st(0)
            field<std::uint32_t>(model, 0x1510) = 0;
        } else {
            __asm {
                fcomp dword ptr [track_one_006e97d8]
                fnstsw ax
                mov status, ax
            }
            if ((status & 0x4100u) == 0) field<std::uint32_t>(model, 0x1510) = 0x3F800000;
        }
        auto* current_frame = field<void*>(model, 0x5AE);
        transform_model_render_frame_00564be0(address(model, 0x1558), current_frame);
        mode = mode_home;
        prepare_model_render_frame_00564df0(model, mode);
        update_model_render_blend_00565770(model);
        field<std::uint32_t>(model, 0x151C) = 0x40ACCCCD;
        field<std::uint32_t>(model, 0x1520) = 0x42BE0000;
        field<std::uint32_t>(model, 0x1524) = 0x42B40000;
        field<std::uint32_t>(model, 0x1528) = 0x3F1CBC15;
        field<std::uint32_t>(model, 0x152C) = 0x415CCCCD;
        field<std::uint32_t>(model, 0x1504) = 0;
        field<std::uint32_t>(model, 0x1500) = 0;
        copy_model_render_frame_005657e0(model);
        model_update_detail::style(model);
        if ((mode & 0xFFu) == 0) {
            const auto index = field<std::uint32_t>(model, 0x5B2);
            auto* object = field<void*>(core::server_model_objects_00883500, index * 4u);
            model_update_detail::write_packet(model, object);
        }
    } else {
        mode = mode_home;
        if ((mode & 0xFFu) == 0) {
            if (context_mode_005c2d20(core::game_background_context_00c08194) == 1)
                select_model_render_frame_00551990(model);
            else model_update_detail::write_packet(model, field<void*>(model_render_packet_00c7e75c, 0));
        } else {
            update_model_render_blend_00565770(model);
            model_update_detail::style(model);
        }
    }
    __asm {
        mov ecx, model
        fld dword ptr [ecx + 1508h]
        fcomp dword ptr [ecx + 1518h]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100u) == 0) field<std::uint32_t>(model, 0x1518) = field<std::uint32_t>(model, 0x1508);
    __asm {
        mov ecx, model
        fld dword ptr [track_one_006e97d8]
        fsub dword ptr [ecx + 1510h]
        fld dword ptr [ecx + 1508h]
        fsub dword ptr [track_constant_006f4630]
        fmul st(0), st(1)
        fmulp st(1), st(0)
        fmul dword ptr [model_render_constant_006f5e2c]
        fsub dword ptr [track_one_006e97d8]
        fcom dword ptr [track_one_006e97d8]
        fst dword ptr [ecx + 15b0h]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            fcomp dword ptr [model_render_constant_006f5e28]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) == 0) field<std::uint32_t>(model, 0x15B0) = 0x4079999A;
        auto* current_frame = field<void*>(model, 0x5AE);
        __asm {
            mov ecx, current_frame
            mov edx, model
            fld dword ptr [ecx + 3ch]
            fadd dword ptr [edx + 1510h]
            fmul dword ptr [track_constant_006ed00c]
            fadd dword ptr [edx + 1508h]
            fld qword ptr [track_constant_006e9808]
            call model_render_binary_math_006c522a
            fmul dword ptr [model_render_constant_006f5950]
            mov ecx, model
            fsubr dword ptr [ecx + 15b0h]
            fst dword ptr [ecx + 15b0h]
            fcomp dword ptr [track_zero_006ea454]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x500u) == 0x100u) field<std::uint32_t>(model, 0x15B0) = 0;
    } else {
        __asm fstp st(0)
        field<std::uint32_t>(model, 0x15B0) = 0;
    }
    frame = field<void*>(model, 0x5AE);
    float rounded_x;
    std::uint32_t captured_z;
    __asm {
        mov eax, frame
        add eax, 0ch
        fld dword ptr [eax]
        fld dword ptr [eax + 4]
        fxch st(1)
        fsub dword ptr [track_frame_origin_00e0b840]
        mov edx, dword ptr [eax + 8]
        mov captured_z, edx
        fstp dword ptr rounded_x
        fsub dword ptr [track_frame_origin_00e0b840 + 4]
        fld dword ptr captured_z
        fsub dword ptr [track_frame_origin_00e0b840 + 8]
    }
    field<std::uint32_t>(model, 0x59E) = 0x3F800000;
    field<std::uint32_t>(model, 0x5A2) = 0x3F800000;
    field<std::uint32_t>(model, 0x5A6) = 0x3F800000;
    __asm {
        fld st(0)
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fld dword ptr rounded_x
        fmul dword ptr rounded_x
        faddp st(1), st(0)
        fsqrt
        mov ecx, model
        fstp dword ptr [ecx + 5aah]
        fstp st(0)
        fstp st(0)
    }
    auto* transition = (mode & 0xFFu) == 0 ? default_session_transition_0055a610() : recording_transition_00503470();
    if (field<void*>(transition, 0xC) == model) nr::physics::update_model_drafting_005afd80(model);
    if (field<std::uint8_t>(model_render_distance_enabled_00c53458, 0) != 0) {
        __asm {
            mov ecx, model
            fld dword ptr [ecx + 5aah]
            fld st(0)
            fmulp st(1), st(0)
            fmul dword ptr [ecx + 5aah]
            fmul dword ptr [ecx + 5a2h]
            fcom dword ptr [model_render_constant_006f5dc4]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) == 0) {
            __asm {
                fstp st(0)
                fld dword ptr [model_render_constant_006f5dc4]
            }
        }
        __asm {
            fld dword ptr [track_one_006e97d8]
            fdiv dword ptr [model_render_constant_006f5dc4]
            fmul st(0), st(1)
            mov ecx, model
            fstp dword ptr [ecx + 1196h]
            fstp st(0)
        }
    } else field<std::uint32_t>(model, 0x1196) = 0;
    if ((mode & 0xFFu) == 0) adjust_model_render_frame_00564b80(model, selected);
    draw_model_render_frame_00563bd0(model, mode);
}
}
#pragma optimize("", on)
