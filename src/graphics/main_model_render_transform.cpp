#include "main_model_render_transform.h"
#include "core/game_server_track_initialize.h"
#include "core/game_server_track_reactions.h"
#include "core/game_server_track_notify_gates.h"
#include "menus/audio_backend_dispatch.h"
#include "menus/audio_tick.h"
#include <cstddef>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
namespace render_transform_detail {
template<class T> volatile T& field(const void* p, std::uint32_t offset = 0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p) + offset);
}
void* address(const void* p, std::uint32_t offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(p) + offset);
}
struct Scratch {
    float delta[3];
    std::uint32_t index_or_point;
    std::uint32_t scaled_or_point;
    float point[3];
    float direction[3];
    std::uint8_t converted[0x58];
};
static_assert(offsetof(Scratch, point) == 0x14);
static_assert(offsetof(Scratch, direction) == 0x20);
static_assert(offsetof(Scratch, converted) == 0x2C && sizeof(Scratch) == 0x84);
}
using render_transform_detail::field;
using render_transform_detail::address;

// NR2003.exe 00564BE0..00564DE7. Keep the actual point/conversion packet adjacency.
__declspec(noinline) void __cdecl transform_model_render_frame_00564be0(void*, void*) {
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
    void* volatile captured_frame = reinterpret_cast<void*>(incoming[1]);
    render_transform_detail::Scratch scratch;
    const auto position = field<std::uint32_t>(captured_frame, 0x3C);
    __asm {
        push position
        call core::track_position_wrap_0051700a
        fld dword ptr [model_render_scale_00c11fec]
        fmul st(0), st(1)
        add esp, 4
        fstp dword ptr scratch.scaled_or_point
        fstp st(0)
        fld dword ptr scratch.scaled_or_point
        fistp dword ptr scratch.index_or_point
    }
    const auto row_offset = scratch.index_or_point * 28u;
    auto* rows = field<void*>(core::track_notify_rows_00749378);
    auto* boundary = address(field<void*>(rows, 4), row_offset + 0x14u);
    std::uint16_t status;
    __asm {
        mov eax, boundary
        mov esi, captured_frame
        fld dword ptr [eax]
        fcomp dword ptr [esi + 40h]
        fnstsw ax
        mov status, ax
    }
    bool interior = (status & 0x500u) == 0x100u;
    if (interior) {
        boundary = address(field<void*>(rows, 8), row_offset + 0x14u);
        __asm {
            mov edx, boundary
            mov esi, captured_frame
            fld dword ptr [edx]
            fcomp dword ptr [esi + 40h]
            fnstsw ax
            mov status, ax
        }
        interior = (status & 0x4100u) == 0;
    }
    if (interior) {
        __asm {
            mov esi, captured_frame
            fld dword ptr [esi + 18h]
            fsub dword ptr [esi]
            fstp dword ptr scratch.delta
            fld dword ptr [esi + 1ch]
            fsub dword ptr [esi + 4]
            fstp dword ptr scratch.delta[4]
            fld dword ptr [esi + 30h]
            fsub dword ptr [esi + 8]
            fstp dword ptr scratch.delta[8]
        }
        auto* matrix = reinterpret_cast<const float*>(address(captured_frame, 0x58));
        menus::transform_listener_vector_005f6dc0(scratch.delta, matrix, scratch.delta);
        menus::transform_listener_vector_005f6dc0(scratch.direction, matrix,
            reinterpret_cast<const float*>(address(captured_frame, 0x24)));
        void* volatile output = reinterpret_cast<void*>(incoming[0]);
        for (std::uint32_t offset = 0; offset != 16; offset += 4) {
            auto* point = address(model_render_points_00c533c8, offset * 3u);
            auto* minimum = address(model_render_minimum_00c533a8, offset);
            auto* maximum = address(model_render_maximum_00c533b8, offset);
            __asm {
                mov edx, point
                fld dword ptr scratch.delta
                fsub dword ptr [edx]
                fld dword ptr scratch.delta[4]
                fsub dword ptr [edx + 4]
                fld dword ptr scratch.delta[8]
                fsub dword ptr [edx + 8]
                fld dword ptr scratch.direction[4]
                fmul st(0), st(2)
                fld dword ptr scratch.direction[8]
                fmul st(0), st(2)
                faddp st(1), st(0)
                fld dword ptr scratch.direction
                fmul st(0), st(4)
                faddp st(1), st(0)
                fstp st(3)
                fstp st(0)
                fstp st(0)
                mov ecx, minimum
                fcom dword ptr [ecx]
                fnstsw ax
                mov status, ax
            }
            if ((status & 0x500u) == 0x100u) {
                __asm {fstp st(0)
                    mov ecx, minimum
                    fld dword ptr [ecx]}
            } else {
                __asm {mov ecx, maximum
                    fcom dword ptr [ecx]
                    fnstsw ax
                    mov status, ax}
                if ((status & 0x4100u) == 0) {
                    __asm {fstp st(0)
                        mov ecx, maximum
                        fld dword ptr [ecx]}
                }
            }
            auto* destination = address(output, offset);
            __asm {mov eax, destination
                fstp dword ptr [eax]}
        }
        return;
    }
    scratch.index_or_point = reinterpret_cast<std::uintptr_t>(scratch.point);
    scratch.scaled_or_point = reinterpret_cast<std::uintptr_t>(scratch.point);
    for (std::uint32_t offset = 0; offset != 16; offset += 4) {
        menus::transform_audio_voice_vector_005f6d20(scratch.point,
            reinterpret_cast<const float*>(address(captured_frame, 0x58)),
            reinterpret_cast<const float*>(address(model_render_points_00c533c8, offset * 3u)));
        auto* destination = reinterpret_cast<void*>(scratch.scaled_or_point);
        auto* source = reinterpret_cast<void*>(scratch.index_or_point);
        auto* translation = reinterpret_cast<void*>(incoming[1]);
        __asm {
            mov eax, destination
            mov ebx, source
            mov ecx, translation
            fld dword ptr [ebx]
            fadd dword ptr [ecx]
            fld dword ptr [ebx + 4]
            fadd dword ptr [ecx + 4]
            fld dword ptr [ebx + 8]
            fadd dword ptr [ecx + 8]
            fxch st(2)
            fstp dword ptr [eax]
            fstp dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
        }
        const auto bank = field<std::uint32_t>(captured_frame, 0x54);
        field<std::uint32_t>(scratch.converted, 0x54) = bank;
        core::write_track_position_005f58d0(scratch.converted, scratch.point);
        __asm {
            fld dword ptr scratch.converted[30h]
            fsub dword ptr scratch.point[8]
        }
        auto* minimum = address(model_render_minimum_00c533a8, offset);
        auto* maximum = address(model_render_maximum_00c533b8, offset);
        __asm {mov ecx, minimum
            fcom dword ptr [ecx]
            fnstsw ax
            mov status, ax}
        if ((status & 0x500u) == 0x100u) {
            __asm {fstp st(0)
                mov ecx, minimum
                fld dword ptr [ecx]}
        } else {
            __asm {mov ecx, maximum
                fcom dword ptr [ecx]
                fnstsw ax
                mov status, ax}
            if ((status & 0x4100u) == 0) {
                __asm {fstp st(0)
                    mov ecx, maximum
                    fld dword ptr [ecx]}
            }
        }
        auto* current_output = address(reinterpret_cast<void*>(incoming[0]), offset);
        __asm {mov eax, current_output
            fstp dword ptr [eax]}
    }
}
}
#pragma optimize("", on)
