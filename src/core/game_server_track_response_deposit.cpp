#include "game_server_track_response.h"

namespace nr2003::core {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
extern const std::uint8_t track_response_deposit_limit_006f52dc[];

// NR2003.exe 00533EA0, 430 bytes. The first stack argument remains unused.
__declspec(noinline) void __thiscall SessionTrackFinishChild::deposit_response_00533ea0(
    void*, std::uint32_t response, std::uint32_t damping) {
    auto* volatile child = reinterpret_cast<std::uint8_t*>(this);
    const auto first = static_cast<std::int32_t>(static_cast<std::uint32_t>(
        track_response_index_005337e0(server_packet_field<std::uint32_t>(child, 0))) - 1u);
    const auto last = static_cast<std::int32_t>(static_cast<std::uint32_t>(
        track_response_index_005337e0(server_packet_field<std::uint32_t>(child, 4))) + 1u);
    auto middle = track_response_index_005337e0(server_packet_field<std::uint32_t>(child, 8));
    struct Scratch { std::uint32_t additive, up, down, middle, left_inverse, right_inverse; };
    static_assert(sizeof(Scratch) == 24);
    volatile Scratch scratch;
    scratch.right_inverse = static_cast<std::uint32_t>(middle) - static_cast<std::uint32_t>(first);
    auto right = static_cast<std::uint32_t>(last) - static_cast<std::uint32_t>(middle);
    __asm {
        fild scratch.right_inverse
        mov eax, right
        mov scratch.right_inverse, eax
        mov eax, middle
        mov scratch.middle, eax
        fdivr dword ptr [track_one_006e97d8]
        fstp scratch.left_inverse
        fild scratch.right_inverse
        fdivr dword ptr [track_one_006e97d8]
        fstp scratch.right_inverse
    }
    if (first > last) return;
    auto* volatile limits = *reinterpret_cast<std::uint8_t* volatile*>(track_response_limits_0074bf54);
    scratch.up = 0;
    scratch.down = static_cast<std::uint32_t>(last) - static_cast<std::uint32_t>(first);
    std::int32_t index = first;
    std::uint16_t status;
    do {
        __asm {
            fld damping
            fcomp dword ptr [track_zero_006ea454]
            mov scratch.additive, 0
            fnstsw status
        }
        if ((status & 0x4100u) == 0) {
            if (index <= static_cast<std::int32_t>(scratch.middle)) {
                __asm { fild scratch.up }
                __asm { fmul scratch.left_inverse }
            } else {
                __asm { fild scratch.down }
                __asm { fmul scratch.right_inverse }
            }
            __asm { fmul damping }
            __asm { fstp scratch.additive }
        }
        __asm {
            fld response
            fld response
            fcomp dword ptr [track_response_deposit_limit_006f52dc]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) {
            __asm fstp st(0)
            if (index <= static_cast<std::int32_t>(scratch.middle)) {
                __asm { fild scratch.up }
                __asm { fmul scratch.left_inverse }
            } else {
                __asm { fild scratch.down }
                __asm { fmul scratch.right_inverse }
            }
            __asm {
                fadd dword ptr [track_one_006e97d8]
                fmul dword ptr [track_half_006ea44c]
                fmul response
            }
        }
        std::uint8_t* samples;
        __asm {
            fadd scratch.additive
            mov edi, dword ptr [track_response_samples_0074bf4c]
            mov samples, edi
            mov ecx, index
            fld st(0)
            fcomp dword ptr [edi + ecx * 4]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) {
            __asm {
                mov edi, samples
                mov ecx, index
                fstp dword ptr [edi + ecx * 4]
            }
            auto* marks = *reinterpret_cast<std::uint8_t* volatile*>(track_response_marks_0074bf50);
            server_packet_field<std::uint8_t*>(marks, static_cast<std::uint32_t>(index) * 4u) = child;
            limits = *reinterpret_cast<std::uint8_t* volatile*>(track_response_limits_0074bf54);
            __asm {
                mov esi, child
                mov edx, limits
                mov ecx, index
                fld dword ptr [esi + 020h]
                fcomp dword ptr [edx + ecx * 4]
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) != 0) {
                __asm {
                    mov esi, child
                    mov edx, limits
                    mov ecx, index
                    fld dword ptr [esi + 020h]
                    fstp dword ptr [edx + ecx * 4]
                }
                limits = *reinterpret_cast<std::uint8_t* volatile*>(track_response_limits_0074bf54);
            }
        } else {
            __asm {
                fstp st(0)
                mov esi, child
                mov edx, limits
                mov ecx, index
                fld dword ptr [esi + 020h]
                fcomp dword ptr [edx + ecx * 4]
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) == 0) {
                __asm {
                    fld scratch.additive
                    fcomp dword ptr [track_zero_006ea454]
                    fnstsw status
                }
                if ((status & 0x4100u) != 0) goto next_sample;
                __asm {
                    mov edx, limits
                    mov ecx, index
                    fld dword ptr [edx + ecx * 4]
                    fcomp dword ptr [track_response_cell_limit_006f5254]
                    fnstsw status
                }
                if (((status ^ (status >> 4)) & 0x400u) == 0) goto next_sample;
            }
            __asm {
                mov esi, child
                mov edx, limits
                mov ecx, index
                fld dword ptr [esi + 020h]
                fstp dword ptr [edx + ecx * 4]
                mov eax, dword ptr [track_response_samples_0074bf4c]
                fld scratch.additive
                fadd dword ptr [eax + ecx * 4]
                fstp dword ptr [eax + ecx * 4]
            }
            auto* marks = *reinterpret_cast<std::uint8_t* volatile*>(track_response_marks_0074bf50);
            auto& mark = server_packet_field<std::uint8_t*>(marks, static_cast<std::uint32_t>(index) * 4u);
            if (!mark) mark = child;
            limits = *reinterpret_cast<std::uint8_t* volatile*>(track_response_limits_0074bf54);
        }
    next_sample:
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u);
        scratch.up = scratch.up + 1u;
        scratch.down = scratch.down - 1u;
    } while (index <= last);
}
}
