#include "short_model_decode.h"

namespace nr2003::core {
using nr::physics::track_half_006ea44c;
using nr::physics::track_one_006e97d8;
using nr::physics::surface_three_quarters_006ed6c8;
// NR2003.exe 0059FAD0, 1374 bytes. The frame and incoming words are mutable native storage.
__declspec(noinline) std::uint32_t __thiscall ShortModelPrediction::predict_0059fad0(std::int32_t, void*, std::uint32_t, std::uint32_t) {
    struct Scratch {
        std::uint32_t unused;
        float ticks;
        std::uint32_t temporary[2];
        float velocity[3], angular[3], temp[3], difference[3], acceleration[3], direction[3];
    };
    static_assert(sizeof(Scratch) == 88);
    volatile Scratch scratch;
    struct Capture { void* model; void* frame; volatile std::uint32_t* incoming; std::uint8_t mode; } volatile saved;
    __asm {
        mov saved.model, ecx
        lea eax, [ebp + 8]
        mov saved.incoming, eax
        mov edx, [eax + 4]
        mov saved.frame, edx
        mov dl, [eax + 0ch]
        mov saved.mode, dl
        mov esi, ecx
        mov edi, saved.frame
        fld dword ptr [edi]
        fsub dword ptr [esi + 4]
        fld dword ptr [edi + 4]
        fsub dword ptr [esi + 8]
        fld dword ptr [edi + 8]
        fsub dword ptr [esi + 0ch]
        fstp dword ptr scratch.velocity[8]
        fild dword ptr [eax]
        fstp scratch.ticks
        fld dword ptr [eax + 8]
        fdiv scratch.ticks
        fstp dword ptr [eax + 8]
        fxch st(1)
        fmul dword ptr [eax + 8]
        fstp dword ptr scratch.velocity[0]
        fmul dword ptr [eax + 8]
        fstp dword ptr scratch.velocity[4]
        fld dword ptr scratch.velocity[8]
        fmul dword ptr [eax + 8]
        fstp dword ptr scratch.velocity[8]
    }
    if (saved.mode != 0) {
        if (track_reset_field<std::uint8_t>(saved.model, 0x324) & 4u) {
            __asm {
                mov esi, saved.model
                fld dword ptr scratch.velocity[8]
                fmul dword ptr scratch.velocity[8]
                fld dword ptr scratch.velocity[4]
                fmul dword ptr scratch.velocity[4]
                faddp st(1), st(0)
                fld dword ptr scratch.velocity[0]
                fmul dword ptr scratch.velocity[0]
                faddp st(1), st(0)
                fsqrt
                fmul dword ptr [short_model_literal_006f6ea4]
                fld dword ptr [model_prepare_scalar_00b8f258]
                fmul dword ptr [short_model_literal_006f6ea0]
                fdivp st(1), st(0)
                fld st(0)
                fmul dword ptr [esi + 0b4h]
                fadd dword ptr scratch.velocity[0]
                fstp dword ptr scratch.direction[0]
                fmul dword ptr [esi + 0b8h]
                fadd dword ptr scratch.velocity[4]
                fstp dword ptr scratch.direction[4]
            }
        } else {
            __asm {
                mov eax, dword ptr scratch.velocity[0]
                mov ecx, dword ptr scratch.velocity[4]
                mov dword ptr scratch.direction[0], eax
                mov dword ptr scratch.direction[4], ecx
            }
        }
        __asm {
            mov edi, saved.frame
            mov esi, saved.incoming
            lea edx, [edi + 024h]
            lea eax, scratch.direction
            push edx
            lea ecx, [esi + 0ch]
            push eax
            lea edx, [esi]
            push ecx
            lea eax, [esi + 4]
            push edx
            push eax
            call track_direction_angles_005f5d60
            mov esi, saved.incoming
            mov ecx, [esi + 0ch]
            mov edx, [esi]
            mov eax, [esi + 4]
            push ecx
            push edx
            push eax
            mov edi, saved.frame
            push edi
            call write_track_angles_005f5a90
            add esp, 024h
        }
    }
    if (track_reset_field<std::uint8_t>(saved.model, 0x324) & 2u) {
        std::uint16_t status;
        __asm {
            mov esi, saved.model
            mov edi, saved.frame
            fld dword ptr [edi + 07ch]
            fsub dword ptr [esi + 080h]
            fstp dword ptr scratch.difference[0]
            fld dword ptr [edi + 080h]
            fsub dword ptr [esi + 084h]
            fstp dword ptr scratch.difference[4]
            fld dword ptr [edi + 084h]
            fsub dword ptr [esi + 088h]
            fstp dword ptr scratch.difference[8]
            fld dword ptr [edi + 088h]
            fsub dword ptr [esi + 08ch]
            fld dword ptr scratch.difference[8]
            fmul dword ptr scratch.difference[8]
            fld dword ptr scratch.difference[4]
            fmul dword ptr scratch.difference[4]
            faddp st(1), st(0)
            fld dword ptr scratch.difference[0]
            fmul dword ptr scratch.difference[0]
            faddp st(1), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fcomp dword ptr [track_one_006e97d8]
            fnstsw status
        }
        if ((status & 0x100u) == 0) {
            __asm {
                mov esi, saved.model
                mov edi, saved.frame
                fstp st(0)
                fld dword ptr [edi + 07ch]
                fadd dword ptr [esi + 080h]
                fld dword ptr [edi + 080h]
                fadd dword ptr [esi + 084h]
                fld dword ptr [edi + 084h]
                fadd dword ptr [esi + 088h]
                fxch st(2)
                fstp dword ptr scratch.difference[0]
                fstp dword ptr scratch.difference[4]
                fstp dword ptr scratch.difference[8]
                fld dword ptr [esi + 08ch]
                fadd dword ptr [edi + 088h]
            }
        }
        __asm {
            mov esi, saved.model
            mov edi, saved.frame
            fld dword ptr [edi + 088h]
            fld dword ptr scratch.difference[0]
            fmul st(0), st(1)
            fstp dword ptr scratch.angular[0]
            fld dword ptr scratch.difference[4]
            fmul st(0), st(1)
            fstp dword ptr scratch.angular[4]
            fld dword ptr scratch.difference[8]
            fmul st(0), st(1)
            fstp dword ptr scratch.angular[8]
            fstp st(0)
            fld st(0)
            fmul dword ptr [edi + 07ch]
            fstp dword ptr scratch.temp[0]
            fld st(0)
            fmul dword ptr [edi + 080h]
            fstp dword ptr scratch.temp[4]
            fmul dword ptr [edi + 084h]
            fld dword ptr scratch.angular[0]
            fsub dword ptr scratch.temp[0]
            fld dword ptr scratch.angular[4]
            fsub dword ptr scratch.temp[4]
            fstp dword ptr scratch.angular[4]
            fld dword ptr scratch.angular[8]
            fsub st(0), st(2)
            fstp dword ptr scratch.angular[8]
            fld dword ptr scratch.difference[4]
            fmul dword ptr [edi + 07ch]
            fld dword ptr scratch.difference[0]
            fmul dword ptr [edi + 080h]
            fsubp st(1), st(0)
            fstp dword ptr scratch.temp[8]
            fld dword ptr scratch.difference[8]
            fmul dword ptr [edi + 080h]
            fld dword ptr scratch.difference[4]
            fmul dword ptr [edi + 084h]
            fsubp st(1), st(0)
            fld dword ptr scratch.difference[0]
            fmul dword ptr [edi + 084h]
            fld dword ptr scratch.difference[8]
            fmul dword ptr [edi + 07ch]
            fsubp st(1), st(0)
            fstp dword ptr scratch.temp[4]
            fxch st(1)
            fsub st(0), st(1)
            fstp st(2)
            fstp st(0)
            fld dword ptr scratch.angular[4]
            fsub dword ptr scratch.temp[4]
            fld dword ptr scratch.angular[8]
            fsub dword ptr scratch.temp[8]
            fstp dword ptr scratch.angular[8]
            mov eax, saved.incoming
            fld dword ptr [eax + 8]
            fadd st(0), st(0)
            fst dword ptr scratch.unused
            fmul st(0), st(2)
            fstp dword ptr scratch.angular[0]
            fmul dword ptr scratch.unused
            fstp dword ptr scratch.angular[4]
            fstp st(0)
            fld dword ptr scratch.angular[8]
            fmul dword ptr scratch.unused
            fstp dword ptr scratch.angular[8]
            fld dword ptr [esi + 09ch]
            fmul dword ptr [track_half_006ea44c]
            fstp dword ptr scratch.temp[0]
            fld dword ptr [esi + 0a0h]
            fmul dword ptr [track_half_006ea44c]
            fstp dword ptr scratch.temp[4]
            fld dword ptr [esi + 0a4h]
            fmul dword ptr [track_half_006ea44c]
            fstp dword ptr scratch.temp[8]
            fld dword ptr scratch.velocity[0]
            fmul dword ptr [track_half_006ea44c]
            fstp dword ptr scratch.velocity[0]
            fld dword ptr scratch.velocity[4]
            fmul dword ptr [track_half_006ea44c]
            fstp dword ptr scratch.velocity[4]
            fld dword ptr scratch.velocity[8]
            fmul dword ptr [track_half_006ea44c]
            fstp dword ptr scratch.velocity[8]
            fld dword ptr scratch.velocity[0]
            fadd dword ptr scratch.temp[0]
            fld dword ptr scratch.velocity[4]
            fadd dword ptr scratch.temp[4]
            fld dword ptr scratch.velocity[8]
            fadd dword ptr scratch.temp[8]
            fxch st(2)
            fstp dword ptr scratch.velocity[0]
            fstp dword ptr scratch.velocity[4]
            fstp dword ptr scratch.velocity[8]
        }
        // The original tick spill survives the hemisphere and vector temporaries.
        std::uint8_t flags;
        __asm {
            mov esi, saved.model
            fld scratch.ticks
            fmul dword ptr [surface_three_quarters_006ed6c8]
            fld dword ptr [esi + 0c4h]
            fmul dword ptr [track_half_006ea44c]
            mov al, [esi + 0324h]
            mov flags, al
            faddp st(1), st(0)
            fstp dword ptr [esi + 0c4h]
            fld dword ptr scratch.velocity[0]
            fsub dword ptr [esi + 09ch]
            fld dword ptr scratch.velocity[4]
            fsub dword ptr [esi + 0a0h]
            fld dword ptr scratch.velocity[8]
            fsub dword ptr [esi + 0a4h]
            fstp dword ptr scratch.acceleration[8]
            fxch st(1)
            mov eax, saved.incoming
            fmul dword ptr [eax + 8]
            fstp dword ptr scratch.acceleration[0]
            fmul dword ptr [eax + 8]
            fstp dword ptr scratch.acceleration[4]
            fld dword ptr scratch.acceleration[8]
            fmul dword ptr [eax + 8]
        }
        if (flags & 4u) {
            __asm {
                mov esi, saved.model
                fld dword ptr [esi + 0b4h]
                fmul dword ptr [track_half_006ea44c]
                lea edx, scratch.temp
                mov eax, saved.incoming
                mov [eax + 8], edx
                fstp dword ptr scratch.temp[0]
                fld dword ptr [esi + 0b8h]
                fmul dword ptr [track_half_006ea44c]
                fstp dword ptr scratch.temp[4]
                fld dword ptr [esi + 0bch]
                fmul dword ptr [track_half_006ea44c]
                fstp dword ptr scratch.temp[8]
                fld dword ptr scratch.acceleration[0]
                fmul dword ptr [track_half_006ea44c]
                fstp dword ptr scratch.acceleration[0]
                fld dword ptr scratch.acceleration[4]
                fmul dword ptr [track_half_006ea44c]
                fstp dword ptr scratch.acceleration[4]
                fmul dword ptr [track_half_006ea44c]
                fstp dword ptr scratch.acceleration[8]
                mov eax, saved.incoming
                mov ecx, [eax + 8]
                fld dword ptr scratch.acceleration[0]
                fadd dword ptr [ecx]
                fld dword ptr scratch.acceleration[4]
                fadd dword ptr [ecx + 4]
                fld dword ptr scratch.acceleration[8]
                fadd dword ptr [ecx + 8]
                fxch st(2)
                fstp dword ptr scratch.acceleration[0]
                fstp dword ptr scratch.acceleration[4]
                fstp dword ptr scratch.acceleration[8]
                fld dword ptr [esi + 0a8h]
                fmul dword ptr [track_half_006ea44c]
                lea edx, scratch.temp
                mov eax, saved.incoming
                mov [eax + 8], edx
                fstp dword ptr scratch.temp[0]
                fld dword ptr [esi + 0ach]
                fmul dword ptr [track_half_006ea44c]
                fstp dword ptr scratch.temp[4]
                fld dword ptr [esi + 0b0h]
                fmul dword ptr [track_half_006ea44c]
                fstp dword ptr scratch.temp[8]
                fld dword ptr scratch.angular[0]
                fmul dword ptr [track_half_006ea44c]
                fstp dword ptr scratch.angular[0]
                fld dword ptr scratch.angular[4]
                fmul dword ptr [track_half_006ea44c]
                fstp dword ptr scratch.angular[4]
                fld dword ptr scratch.angular[8]
                fmul dword ptr [track_half_006ea44c]
                fstp dword ptr scratch.angular[8]
                mov eax, saved.incoming
                mov ecx, [eax + 8]
                fld dword ptr scratch.angular[0]
                fadd dword ptr [ecx]
                fld dword ptr scratch.angular[4]
                fadd dword ptr [ecx + 4]
                fld dword ptr scratch.angular[8]
                fadd dword ptr [ecx + 8]
                fxch st(2)
                fstp dword ptr scratch.angular[0]
                fstp dword ptr scratch.angular[4]
                fstp dword ptr scratch.angular[8]
                fld dword ptr scratch.acceleration[8]
            }
        }
        const auto ax = reinterpret_cast<const volatile std::uint32_t*>(scratch.acceleration)[0];
        const auto ay = reinterpret_cast<const volatile std::uint32_t*>(scratch.acceleration)[1];
        __asm {
            mov esi, saved.model
            fstp dword ptr [esi + 0bch]
        }
        track_reset_field<std::uint32_t>(saved.model, 0xB4) = ax;
        const auto wx = reinterpret_cast<const volatile std::uint32_t*>(scratch.angular)[0];
        track_reset_field<std::uint32_t>(saved.model, 0xB8) = ay;
        const auto wy = reinterpret_cast<const volatile std::uint32_t*>(scratch.angular)[1];
        track_reset_field<std::uint32_t>(saved.model, 0xA8) = wx;
        const auto wz = reinterpret_cast<const volatile std::uint32_t*>(scratch.angular)[2];
        track_reset_field<std::uint32_t>(saved.model, 0xAC) = wy;
        track_reset_field<std::uint32_t>(saved.model, 0xB0) = wz;
        track_reset_field<std::uint32_t>(saved.model, 0x324) |= 4u;
    } else {
        __asm {
            fld scratch.ticks
            fmul dword ptr [track_half_006ea44c]
        }
        track_reset_field<std::uint32_t>(saved.model, 0xA8) = 0;
        track_reset_field<std::uint32_t>(saved.model, 0xAC) = 0;
        track_reset_field<std::uint32_t>(saved.model, 0xB0) = 0;
        __asm {
            mov esi, saved.model
            fstp dword ptr [esi + 0c4h]
        }
    }
    const auto vx = reinterpret_cast<const volatile std::uint32_t*>(scratch.velocity)[0];
    const auto vy = reinterpret_cast<const volatile std::uint32_t*>(scratch.velocity)[1];
    const auto vz = reinterpret_cast<const volatile std::uint32_t*>(scratch.velocity)[2];
    track_reset_field<std::uint32_t>(saved.model, 0x9C) = vx;
    track_reset_field<std::uint32_t>(saved.model, 0xA0) = vy;
    track_reset_field<std::uint32_t>(saved.model, 0xA4) = vz;
    const auto result = track_reset_field<std::uint32_t>(saved.model, 0x324) | 2u;
    track_reset_field<std::uint32_t>(saved.model, 0x324) = result;
    return result;
}
}
