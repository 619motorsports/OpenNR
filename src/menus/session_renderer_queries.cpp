#include "session_renderer_queries.h"
#include "core/game_current_view_rate.h"
#if !defined(NR2003_SERVER_FOREGROUND)
#include "bff_input.h"
#include "core/vehicle_state_startup.h"
#endif

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

#if defined(NR2003_SERVER_FOREGROUND)
#define SESSION_RENDERER_IMAGE(main, server) server
#else
#define SESSION_RENDERER_IMAGE(main, server) main
#endif

namespace nr2003::SESSION_RENDERER_IMAGE(core, server) {
extern const std::uint32_t SESSION_RENDERER_IMAGE(model_reset_curve_width_coefficient_006f5cd4,
                                                  model_reset_curve_width_coefficient_006f4cd4);
}

namespace nr2003::SESSION_RENDERER_IMAGE(menus, server) {
namespace {
const double SESSION_RENDERER_IMAGE(magnitude_limit_006ed030, magnitude_limit_006ec030) = 20.0;
const float SESSION_RENDERER_IMAGE(render_angle_offset_006f5e74, render_angle_offset_006f4e74) =
    0x1.921fa0p+0f;
#if defined(NR2003_SERVER_FOREGROUND)
const double magnitude_limit_006e9440 = 60.0;
#endif
}

// Main [00565B10, 00565B40) / Server [00565620, 00565650). ECX and EDX are live.
__declspec(naked) std::int32_t __cdecl
SESSION_RENDERER_IMAGE(classify_float_magnitude_00565b10, classify_float_magnitude_00565620)(float) {
    __asm {
        fld dword ptr [esp + 4]
        fabs
        fcom qword ptr [SESSION_RENDERER_IMAGE(magnitude_limit_006ed030, magnitude_limit_006ec030)]
        fnstsw ax
        test ah, 5
        jp compare_second_limit
        fstp st(0)
        xor eax, eax
        ret
    compare_second_limit:
        fcomp qword ptr [SESSION_RENDERER_IMAGE(core::vehicle_garage_delay_006ea440, magnitude_limit_006e9440)]
        fnstsw ax
        test ah, 5
        mov eax, 1
        jnp classify_done
        mov eax, 2
    classify_done:
        ret
    }
}

#define DISPATCH_CLASSIFIED_FLOAT(receiver_offset, source_offset) \
    __asm mov ecx, dword ptr [esi + receiver_offset] \
    __asm mov eax, dword ptr [edi + source_offset] \
    __asm push eax \
    __asm mov edx, dword ptr [ecx] \
    __asm call SESSION_RENDERER_IMAGE(classify_float_magnitude_00565b10, classify_float_magnitude_00565620) \
    __asm mov dword ptr [esp + 0x10], eax \
    __asm fild dword ptr [esp + 0x10] \
    __asm fstp dword ptr [esp] \
    __asm call dword ptr [edx]

// Main [00566240, 005662C5) / Server [00565D50, 00565DD5).
// The first table load precedes the push; the other three follow it.
// Reuse the first incoming argument word as integer scratch, then overwrite
// the pushed float. Each slot-zero thiscall pops that float with ret 4.
__declspec(naked) std::uint32_t __cdecl
SESSION_RENDERER_IMAGE(dispatch_four_classified_floats_00566240,
                       dispatch_four_classified_floats_00565d50)(const void*, const void*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 8]
        push edi
        mov edi, dword ptr [esp + 0x10]
        mov ecx, dword ptr [esi + 0x2b8]
        mov eax, dword ptr [edi + 0x54]
        mov edx, dword ptr [ecx]
        push eax
        call SESSION_RENDERER_IMAGE(classify_float_magnitude_00565b10, classify_float_magnitude_00565620)
        mov dword ptr [esp + 0x10], eax
        fild dword ptr [esp + 0x10]
        fstp dword ptr [esp]
        call dword ptr [edx]
    }
    DISPATCH_CLASSIFIED_FLOAT(0x2bc, 0x58)
    DISPATCH_CLASSIFIED_FLOAT(0x2c0, 0x5c)
    DISPATCH_CLASSIFIED_FLOAT(0x2c4, 0x60)
    __asm {
        pop edi
        pop esi
        ret
    }
}
#undef DISPATCH_CLASSIFIED_FLOAT

#define DISPATCH_OPTIONAL_CLASSIFIED_FLOAT(receiver_offset, source_offset, next) \
    __asm mov ecx, dword ptr [esi + receiver_offset] \
    __asm test ecx, ecx \
    __asm je next \
    __asm mov eax, dword ptr [edi + source_offset] \
    __asm mov edx, dword ptr [ecx] \
    __asm push eax \
    __asm call SESSION_RENDERER_IMAGE(classify_float_magnitude_00565b10, classify_float_magnitude_00565620) \
    __asm mov dword ptr [esp + 0x10], eax \
    __asm fild dword ptr [esp + 0x10] \
    __asm fstp dword ptr [esp] \
    __asm call dword ptr [edx]

// Main [00566050, 005660E5) / Server [00565B60, 00565BF5).
// Null slots do not touch EAX or read the corresponding source word.
__declspec(naked) std::uint32_t __cdecl
SESSION_RENDERER_IMAGE(dispatch_optional_classified_floats_00566050,
                       dispatch_optional_classified_floats_00565b60)(const void*, const void*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 8]
        push edi
        mov edi, dword ptr [esp + 0x10]
    }
    DISPATCH_OPTIONAL_CLASSIFIED_FLOAT(0x2f8, 0x54, second_slot)
    __asm second_slot:
    DISPATCH_OPTIONAL_CLASSIFIED_FLOAT(0x2fc, 0x58, third_slot)
    __asm third_slot:
    DISPATCH_OPTIONAL_CLASSIFIED_FLOAT(0x300, 0x5c, fourth_slot)
    __asm fourth_slot:
    DISPATCH_OPTIONAL_CLASSIFIED_FLOAT(0x304, 0x60, dispatch_done)
    __asm {
    dispatch_done:
        pop edi
        pop esi
        ret
    }
}
#undef DISPATCH_OPTIONAL_CLASSIFIED_FLOAT

#define ZERO_RENDER_SLOT_0(receiver_offset, row_offset, second_offset, first_offset) \
    __asm mov edx, dword ptr [edi + row_offset] \
    __asm mov ecx, dword ptr [esi + receiver_offset] \
    __asm push edx \
    __asm mov edx, dword ptr [esi + second_offset] \
    __asm mov eax, dword ptr [ecx] \
    __asm push edx \
    __asm mov edx, dword ptr [esi + first_offset] \
    __asm push edx \
    __asm call dword ptr [eax]

#define ZERO_RENDER_ANGLE(receiver_offset, row_offset, angle_base, angle_offset, second_offset) \
    __asm mov edx, dword ptr [edi + row_offset] \
    __asm mov ecx, dword ptr [esi + receiver_offset] \
    __asm fld dword ptr [angle_base + angle_offset] \
    __asm fadd dword ptr [SESSION_RENDERER_IMAGE(render_angle_offset_006f5e74, render_angle_offset_006f4e74)] \
    __asm mov eax, dword ptr [ecx] \
    __asm push edx \
    __asm mov edx, dword ptr [esi + second_offset] \
    __asm push edx \
    __asm push ecx \
    __asm fstp dword ptr [esp] \
    __asm call dword ptr [eax + 8]

// Main [005660F0, 00566232) / Server [00565C00, 00565D42).
// Reload each callback receiver and its table; each callback pops three words.
__declspec(naked) std::uint32_t __cdecl
SESSION_RENDERER_IMAGE(render_route_zero_005660f0, render_route_zero_00565c00)(const void*, const void*) {
    __asm {
        push ebx
        mov ebx, dword ptr [esp + 0xc]
        push esi
        push edi
        mov ecx, ebx
        call SESSION_RENDERER_IMAGE(core::CurrentViewSnapshotOwner::presented_row_direct_005ba130, CurrentViewSnapshotOwner::presented_row_direct_005b9c40)
        mov esi, dword ptr [esp + 0x10]
        mov edi, eax
    }
    ZERO_RENDER_SLOT_0(0xf0, 0xd8, 0x230, 0x22c)
    ZERO_RENDER_SLOT_0(0xf8, 0xdc, 0x23c, 0x238)
    ZERO_RENDER_ANGLE(0xf0, 0xe8, edi, 0xbc, 0x264)
    ZERO_RENDER_ANGLE(0xf8, 0xec, edi, 0xbc, 0x270)
    ZERO_RENDER_SLOT_0(0x100, 0xe0, 0x248, 0x244)
    ZERO_RENDER_SLOT_0(0x108, 0xe4, 0x254, 0x250)
    ZERO_RENDER_ANGLE(0x100, 0xf0, esi, 0x274, 0x27c)
    __asm {
        // The last angle callback loads its table and middle word before fadd.
        mov ecx, dword ptr [esi + 0x108]
        mov edx, dword ptr [edi + 0xf4]
        push edx
        mov eax, dword ptr [ecx]
        fld dword ptr [esi + 0x280]
        mov edx, dword ptr [esi + 0x288]
        fadd dword ptr [SESSION_RENDERER_IMAGE(render_angle_offset_006f5e74, render_angle_offset_006f4e74)]
        push edx
        push ecx
        fstp dword ptr [esp]
        call dword ptr [eax + 8]
        push ebx
        push esi
        call SESSION_RENDERER_IMAGE(dispatch_four_classified_floats_00566240, dispatch_four_classified_floats_00565d50)
        add esp, 8
        pop edi
        pop esi
        pop ebx
        ret
    }
}
#undef ZERO_RENDER_ANGLE
#undef ZERO_RENDER_SLOT_0

#define GAUGE_ANGLE_CLAMP \
    SESSION_RENDERER_IMAGE(clamp_and_scale_gauge_angle_0056f040, \
                           clamp_and_scale_gauge_angle_0056eb50)

// Main [0056F040, 0056F085) / Server [0056EB50, 0056EB95).
// Keep the x87 status tests and repeated reads of both input bounds.
__declspec(naked) float __cdecl GAUGE_ANGLE_CLAMP(const float*, float) {
    __asm {
        fld dword ptr [esp + 8]
        mov ecx, dword ptr [esp + 4]
        fld st(0)
        fcomp dword ptr [ecx]
        fnstsw ax
        test ah, 5
        jp check_upper_bound
        fstp st(0)
        fld dword ptr [ecx]
        jmp scale_angle
    check_upper_bound:
        fcom dword ptr [ecx + 4]
        fnstsw ax
        and eax, 0x4100
        jne scale_angle
        fstp st(0)
        fld dword ptr [ecx + 4]
    scale_angle:
        fsub dword ptr [ecx]
        fld dword ptr [ecx + 4]
        fsub dword ptr [ecx]
        fdivp st(1), st
        fld dword ptr [ecx + 0xc]
        fsub dword ptr [ecx + 8]
        fmulp st(1), st
        fadd dword ptr [ecx + 8]
        fmul dword ptr [SESSION_RENDERER_IMAGE(core::model_reset_curve_width_coefficient_006f5cd4, server::model_reset_curve_width_coefficient_006f4cd4)]
        ret
    }
}

#define DISPATCH_PRIMARY_GAUGE(receiver_offset, value_home, bounds_offset, middle_offset, next) \
    __asm mov eax, dword ptr [esi + receiver_offset] \
    __asm test eax, eax \
    __asm je next \
    __asm mov ebx, dword ptr [eax] \
    __asm mov eax, dword ptr [esp + value_home] \
    __asm lea ecx, [edi + bounds_offset] \
    __asm push eax \
    __asm push ecx \
    __asm call GAUGE_ANGLE_CLAMP \
    __asm mov edx, dword ptr [esi + middle_offset] \
    __asm mov ecx, dword ptr [esi + receiver_offset] \
    __asm fstp dword ptr [esp + 4] \
    __asm add esp, 4 \
    __asm push edx \
    __asm push 0 \
    __asm call dword ptr [ebx + 8]

#define DISPATCH_SECONDARY_GAUGE(receiver_offset) \
    __asm call GAUGE_ANGLE_CLAMP \
    __asm fstp dword ptr [esp + 4] \
    __asm mov ecx, dword ptr [esi + receiver_offset] \
    __asm add esp, 4 \
    __asm push 0 \
    __asm push 0 \
    __asm call dword ptr [ebp + 8]

// Main [0056EDD0, 0056F03F) / Server [0056E8E0, 0056EB4F).
// Every slot +8 callback pops three words; the angle reuses the clamp's value home.
__declspec(naked) std::uint32_t __cdecl
SESSION_RENDERER_IMAGE(dispatch_gauge_angles_0056edd0, dispatch_gauge_angles_0056e8e0)(
    const void*, const void*, float, float, float, float, float, float) {
    __asm {
        push ebx
        push ebp
        push esi
        mov esi, dword ptr [esp + 0x10]
        push edi
        mov edi, dword ptr [esp + 0x18]
    }
    DISPATCH_PRIMARY_GAUGE(0x124, 0x1c, 0x148, 0x148, primary_130)
    __asm primary_130:
    DISPATCH_PRIMARY_GAUGE(0x130, 0x20, 0x168, 0x16c, primary_134)
    __asm primary_134:
    DISPATCH_PRIMARY_GAUGE(0x134, 0x24, 0x178, 0x178, primary_12c)
    __asm primary_12c:
    DISPATCH_PRIMARY_GAUGE(0x12c, 0x28, 0x188, 0x160, primary_128)
    __asm primary_128:
    DISPATCH_PRIMARY_GAUGE(0x128, 0x2c, 0x198, 0x154, primary_138)
    __asm {
    primary_138:
        // Keep the sixth value across callbacks, even if this receiver is null.
        mov eax, dword ptr [esi + 0x138]
        mov ebx, dword ptr [esp + 0x30]
        test eax, eax
        je secondary_gate
        mov ebp, dword ptr [eax]
        lea eax, [edi + 0x1a8]
        push ebx
        push eax
        call GAUGE_ANGLE_CLAMP
        mov ecx, dword ptr [esi + 0x184]
        add esp, 4
        fstp dword ptr [esp]
        push ecx
        mov ecx, dword ptr [esi + 0x138]
        push 0
        call dword ptr [ebp + 8]
    secondary_gate:
        mov eax, dword ptr [esi + 0x68]
        test eax, eax
        je gauge_dispatch_done
        mov eax, dword ptr [esi + 0x74]
        test eax, eax
        je secondary_80
        mov ebp, dword ptr [eax]
        mov edx, dword ptr [esp + 0x1c]
        lea eax, [edi + 0x148]
        push edx
        push eax
    }
    DISPATCH_SECONDARY_GAUGE(0x74)
    __asm {
    secondary_80:
        mov eax, dword ptr [esi + 0x80]
        test eax, eax
        je secondary_84
        mov ecx, dword ptr [esp + 0x20]
        mov ebp, dword ptr [eax]
        lea edx, [edi + 0x168]
        push ecx
        push edx
    }
    DISPATCH_SECONDARY_GAUGE(0x80)
    __asm {
    secondary_84:
        mov eax, dword ptr [esi + 0x84]
        test eax, eax
        je secondary_7c
        mov ebp, dword ptr [eax]
        mov eax, dword ptr [esp + 0x24]
        lea ecx, [edi + 0x178]
        push eax
        push ecx
    }
    DISPATCH_SECONDARY_GAUGE(0x84)
    __asm {
    secondary_7c:
        mov eax, dword ptr [esi + 0x7c]
        test eax, eax
        je secondary_78
        mov ebp, dword ptr [eax]
        mov edx, dword ptr [esp + 0x28]
        lea eax, [edi + 0x188]
        push edx
        push eax
    }
    DISPATCH_SECONDARY_GAUGE(0x7c)
    __asm {
    secondary_78:
        mov eax, dword ptr [esi + 0x78]
        test eax, eax
        je secondary_88
        mov ecx, dword ptr [esp + 0x2c]
        mov ebp, dword ptr [eax]
        lea edx, [edi + 0x198]
        push ecx
        push edx
    }
    DISPATCH_SECONDARY_GAUGE(0x78)
    __asm {
    secondary_88:
        mov eax, dword ptr [esi + 0x88]
        test eax, eax
        je gauge_dispatch_done
        mov ebp, dword ptr [eax]
        add edi, 0x1a8
        push ebx
        push edi
    }
    DISPATCH_SECONDARY_GAUGE(0x88)
    __asm {
    gauge_dispatch_done:
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    }
}
#undef DISPATCH_SECONDARY_GAUGE
#undef DISPATCH_PRIMARY_GAUGE
#undef GAUGE_ANGLE_CLAMP
}
#undef SESSION_RENDERER_IMAGE

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern void* renderer_00f5d8e4;

// Server 005D3020..005D302D.
std::int32_t __cdecl query_renderer_c8_005d3020() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xC8 / 4])(receiver);
}

// Server 005D3030..005D303D.
std::int32_t __cdecl query_renderer_cc_005d3030() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xCC / 4])(receiver);
}

// Server 005D3040..005D304D.
std::int32_t __cdecl query_renderer_d0_005d3040() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD0 / 4])(receiver);
}

// Server 005D3050..005D305D.
std::uint8_t __cdecl query_renderer_d4_005d3050() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint8_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD4 / 4])(receiver);
}

// Server 005D3060..005D306D.
std::uint8_t __cdecl query_renderer_d8_005d3060() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint8_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD8 / 4])(receiver);
}

// Server 005D3070..005D307D.
std::int32_t __cdecl query_renderer_dc_005d3070() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xDC / 4])(receiver);
}

// Server 005D49C0..005D49CD.
__declspec(naked) std::uint8_t __cdecl query_renderer_188_005d49c0() {
    __asm {
        mov ecx, dword ptr [renderer_00f5d8e4]
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 188h]
    }
}

// Server 005D49D0..005D49E3.
std::uint32_t __cdecl forward_renderer_158_005d49d0(std::uint32_t value) {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    const auto argument = static_cast<const std::uint32_t volatile&>(value);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    return reinterpret_cast<Call>(table[0x158 / 4])(receiver, argument);
}

// Server 005D4AB0..005D4ABD.
__declspec(naked) double __cdecl query_renderer_190_005d4ab0() {
    __asm {
        mov ecx, dword ptr [renderer_00f5d8e4]
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 190h]
    }
}

}
#else
namespace nr2003::menus {
// Main 005D3510..005D351D.
std::int32_t __cdecl query_renderer_c8_005d3510() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xC8 / 4])(receiver);
}

// Main 005D3520..005D352D.
std::int32_t __cdecl query_renderer_cc_005d3520() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xCC / 4])(receiver);
}

// Main 005D3530..005D353D.
std::int32_t __cdecl query_renderer_d0_005d3530() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD0 / 4])(receiver);
}

// Main 005D3540..005D354D.
std::uint8_t __cdecl query_renderer_d4_005d3540() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint8_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD4 / 4])(receiver);
}

// Main 005D3550..005D355D.
std::uint8_t __cdecl query_renderer_d8_005d3550() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint8_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD8 / 4])(receiver);
}

// Main 005D3560..005D356D.
std::int32_t __cdecl query_renderer_dc_005d3560() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xDC / 4])(receiver);
}

// Main 005D4EB0..005D4EBD.
__declspec(naked) std::uint8_t __cdecl query_renderer_188_005d4eb0() {
    __asm {
        mov ecx, dword ptr [renderer_00f5e874]
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 188h]
    }
}

// Main 005D4EC0..005D4ED3.
std::uint32_t __cdecl forward_renderer_158_005d4ec0(std::uint32_t value) {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    const auto argument = static_cast<const std::uint32_t volatile&>(value);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    return reinterpret_cast<Call>(table[0x158 / 4])(receiver, argument);
}

// Main 005D4FA0..005D4FAD.
__declspec(naked) double __cdecl query_renderer_190_005d4fa0() {
    __asm {
        mov ecx, dword ptr [renderer_00f5e874]
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 190h]
    }
}

}
#endif
#pragma optimize("", on)
#pragma runtime_checks("", restore)
