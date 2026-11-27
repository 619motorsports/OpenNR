#include "main_model_render_selection.h"
#include "../physics/track_coordinates.h"

namespace nr2003::core {
extern std::uint8_t server_background_pending_00bf6e04[];
}

namespace nr2003::network {

// The native caller reads the result from x87 ST0.
void __cdecl model_frame_suspension_00560550(std::uint32_t wheel) {
    using nr::physics::track_zero_006ea454;
    switch (wheel) {
    case 0:
        __asm {
            mov eax, dword ptr [model_frame_view_00c084c0]
            fld dword ptr [eax + 4ch]
        }
        return;
    case 1:
        __asm {
            mov ecx, dword ptr [model_frame_view_00c08310]
            fld dword ptr [ecx + 4ch]
        }
        return;
    case 2:
        __asm {
            mov edx, dword ptr [model_frame_view_00c084b4]
            mov eax, dword ptr [model_frame_view_00c08254]
            fld dword ptr [edx + 4ch]
            fadd dword ptr [eax + 4ch]
            fadd dword ptr [model_frame_view_00c0869c]
        }
        return;
    case 3:
        __asm {
            mov ecx, dword ptr [model_frame_view_00c084b8]
            mov edx, dword ptr [model_frame_view_00c08254]
            fld dword ptr [ecx + 4ch]
            fadd dword ptr [edx + 4ch]
            fsub dword ptr [model_frame_view_00c0869c]
        }
        return;
    default:
        __asm fld dword ptr [track_zero_006ea454]
        return;
    }
}

// Main 00551880..00551885, 6 bytes. Return the unmodified flag byte.
std::uint8_t __cdecl model_frame_enabled_00551880() {
    return *static_cast<volatile std::uint8_t*>(core::server_background_pending_00bf6e04);
}

// Main 00551890. Preserve the incoming wheel value while using its argument home as scratch.
void __cdecl model_frame_height_00551890(std::uint32_t wheel) {
    auto* argument_home = static_cast<std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const volatile std::uint32_t captured_wheel = wheel;
    if (captured_wheel == 0) {
        *static_cast<volatile std::uint32_t*>(argument_home) =
            *reinterpret_cast<volatile std::uint32_t*>(model_frame_view_00bf6d74);
    } else if (captured_wheel == 1) {
        *static_cast<volatile std::uint32_t*>(argument_home) =
            *reinterpret_cast<volatile std::uint32_t*>(model_frame_view_00bf6d8c);
    } else {
        __asm {
            fld dword ptr [model_frame_view_00bf6dac]
            fsin
            fmul dword ptr [model_frame_view_00c0839c]
            cmp captured_wheel, 2
            je add_base
            fsubr dword ptr [model_frame_view_00bf6da4]
            jmp save_base
        add_base:
            fadd dword ptr [model_frame_view_00bf6da4]
        save_base:
            mov eax, argument_home
            fstp dword ptr [eax]
        }
    }

    const auto* minimum = core::track_response_positive_scale_006f52cc;
    using nr::physics::track_zero_006ea454;
    __asm {
        push captured_wheel
        call model_frame_suspension_00560550
        mov eax, argument_home
        fadd dword ptr [eax]
        add esp, 4
        fcom dword ptr [track_zero_006ea454]
        fnstsw ax
        and eax, 04100h
        jne test_minimum
        fstp st(0)
        fld dword ptr [track_zero_006ea454]
        jmp height_ready
    test_minimum:
        mov eax, minimum
        fcom dword ptr [eax]
        fnstsw ax
        test ah, 5
        jp height_ready
        fstp st(0)
        mov eax, minimum
        fld dword ptr [eax]
    height_ready:
    }
}


// Main 004284F0, 25 bytes. Keep unsigned wrap and the single index read.
void* __cdecl model_render_configuration_004284f0(void* state) {
    const auto index = *reinterpret_cast<volatile std::uint32_t*>(
        reinterpret_cast<std::uintptr_t>(state) + 8u);
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(
        model_render_configuration_bank_008726f8) + index * 0xe00u);
}
}
