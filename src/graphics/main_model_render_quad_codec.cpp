#include "main_model_render_quad_queue.h"
#include "core/task_clock_math.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
namespace {
const std::uint32_t quad_position_scale_006f7424 = 0x43000000;
const std::uint32_t quad_height_bias_006f687c = 0x3c75c28f;
const std::uint32_t model_render_constant_006ee398 = 0x3d800000;
}
#define ENCODE_QUAD encode_model_render_quad_005b4970
#else
namespace nr2003::network {
// Exact Main .rdata bits. Each x87 operand reads one 32-bit float.
const std::uint32_t quad_position_scale_006f7424 = 0x43000000;
const std::uint32_t quad_position_inverse_006f7428 = 0x3c000000;
const std::uint32_t quad_height_bias_006f687c = 0x3c75c28f;
#define ENCODE_QUAD encode_model_render_quad_005b4e60
#endif
namespace quad_codec_detail {
static volatile std::uint32_t& word(std::uintptr_t a) { return *reinterpret_cast<volatile std::uint32_t*>(a); }
static volatile std::uint8_t& byte(std::uintptr_t a) { return *reinterpret_cast<volatile std::uint8_t*>(a); }
static std::int32_t signed_field(std::uint32_t value, unsigned shift, unsigned right) {
    return static_cast<std::int32_t>(value << shift) >> right;
}
}
using namespace quad_codec_detail;

// The encoder uses a 60-byte scratch packet and may write to either incoming slot.
static std::uint32_t __cdecl encode_quad_packet(volatile std::uint32_t* incoming, volatile std::uint32_t* packet) {
    std::uintptr_t volatile source = incoming[1];
    auto* coordinate = packet + 3;
    for (unsigned vertex = 0; vertex != 4; ++vertex) {
        const auto cursor = source + vertex * 13u;
        __asm {
            mov esi, cursor
            mov edi, coordinate
            fld dword ptr [esi]
            fmul dword ptr [quad_position_scale_006f7424]
            call core::_ftol
            fld dword ptr [esi + 4]
            fmul dword ptr [quad_position_scale_006f7424]
            mov [edi], eax
            call core::_ftol
            fld dword ptr [esi + 8]
            fadd dword ptr [quad_height_bias_006f687c]
            mov [edi + 4], eax
            fmul dword ptr [quad_position_scale_006f7424]
            call core::_ftol
            mov [edi + 8], eax
        }
        coordinate += 3;
    }
    std::uintptr_t volatile output = incoming[0];
    const auto x = packet[3];
    const auto y = packet[4];
    word(output) = x;
    const auto z = packet[5];
    word(output + 4u) = y;
    word(output + 8u) = z;
    packet[2] = byte(source + 12u);
    std::uint32_t color;
    __asm {
        mov edi, packet
        fild dword ptr [edi + 8]
        fmul dword ptr [model_render_constant_006ee398]
        call core::_ftol
        mov color, eax
    }
    auto& first_color = *reinterpret_cast<volatile std::uint16_t*>(output + 12u);
    first_color = static_cast<std::uint16_t>((first_color & 0xFFF0u) | (color & 15u));
    packet[1] = 0;
    packet[0] = output + 14u;
    packet[2] = source + 25u;
    auto* next_coordinate = packet + 7;
    do {
        const auto dz = next_coordinate[1] - packet[5];
        const auto dy = next_coordinate[0] - packet[4];
        const auto dx = next_coordinate[-1] - packet[3];
        const auto destination = packet[0];
        const auto previous = word(destination);
        const auto packed_x = previous ^ ((previous ^ dx) & 0x3FFu);
        const auto packed_y = packed_x ^ (((dy << 10) ^ packed_x) & 0xFFC00u);
        const auto packed = packed_y ^ (((dz << 20) ^ packed_y) & 0xFF00000u);
        word(destination) = packed;
        const auto tested_x = signed_field(packed, 22, 22);
        if (static_cast<std::uint32_t>(tested_x) != dx ||
            static_cast<std::uint32_t>(signed_field(packed, 12, 22)) != dy ||
            static_cast<std::uint32_t>(signed_field(packed, 4, 24)) != dz)
            return static_cast<std::uint32_t>(tested_x) & 0xFFFFFF00u;
        auto next_color = packet[2];
        packet[2] = byte(next_color);
        __asm {
            mov edi, packet
            fild dword ptr [edi + 8]
            fmul dword ptr [model_render_constant_006ee398]
            call core::_ftol
            mov color, eax
        }
        const auto high = (color & 255u) << 28;
        next_coordinate += 3;
        // The native color write uses its captured packed word, not a fresh destination read.
        const auto color_destination = packet[0];
        const auto old_index = packet[1];
        word(color_destination) = high ^ ((high ^ packed) & 0x0FFFFFFFu);
        packet[1] = old_index + 1u;
        packet[2] = next_color + 13u;
        packet[0] = color_destination + 4u;
    } while (static_cast<std::int32_t>(packet[1]) < 3);
    const auto late_source = incoming[1];
    const auto late_output = incoming[0];
    byte(late_output + 26u) = byte(late_source + 52u);
    return (late_source & 0xFFFFFF00u) | 1u;
}

// Main 005B4E60 / Server 005B4970. AL is the status.
__declspec(naked) std::uint32_t __cdecl ENCODE_QUAD(void*, void*) {
    __asm {
        sub esp, 3Ch
        lea eax, [esp + 40h]
        lea edx, [esp]
        push edx
        push eax
        call encode_quad_packet
        add esp, 8
        add esp, 3Ch
        ret
    }
}

#if !defined(NR2003_SERVER_FOREGROUND)
// Readable decoder uses the original12-byte scratch and mutates both actual argument homes.
static void __cdecl decode_quad_packet(volatile std::uint32_t* incoming, volatile std::uint32_t* packet) {
    std::uintptr_t volatile output = incoming[0];
    std::uintptr_t volatile input = incoming[1];
    byte(output + 52u) = byte(input + 26u);
    __asm {
        mov edi, input
        mov ebx, output
        fild dword ptr [edi]
        fmul dword ptr [quad_position_inverse_006f7428]
        fstp dword ptr [ebx]
        fild dword ptr [edi + 4]
        fmul dword ptr [quad_position_inverse_006f7428]
        fstp dword ptr [ebx + 4]
        fild dword ptr [edi + 8]
        fmul dword ptr [quad_position_inverse_006f7428]
        fstp dword ptr [ebx + 8]
    }
    incoming[1] = byte(input + 12u) & 15u;
    std::uint32_t color;
    __asm {
        mov edi, incoming
        fild dword ptr [edi + 4]
        fmul dword ptr [model_render_constant_006f5950]
        call core::_ftol
        mov color, eax
    }
    byte(output + 48u) = static_cast<std::uint8_t>(color);
    incoming[1] = output + 49u;
    std::uintptr_t packed_cursor = input + 14u;
    std::uintptr_t destination = output + 12u;
    incoming[0] = 3;
    do {
        const auto dx = static_cast<std::uint32_t>(signed_field(word(packed_cursor), 22, 22));
        const auto base_x = word(input);
        packet[2] = 0;
        packet[0] = dx + base_x;
        __asm {
            mov edi, packet
            mov ebx, destination
            fild dword ptr [edi]
            fmul dword ptr [quad_position_inverse_006f7428]
            fstp dword ptr [ebx]
        }
        const auto dy = static_cast<std::uint32_t>(signed_field(word(packed_cursor), 12, 22));
        packet[0] = dy + word(input + 4u);
        __asm {
            mov edi, packet
            mov ebx, destination
            fild dword ptr [edi]
            fmul dword ptr [quad_position_inverse_006f7428]
            fstp dword ptr [ebx + 4]
        }
        const auto dz = static_cast<std::uint32_t>(signed_field(word(packed_cursor), 4, 24));
        packet[0] = dz + word(input + 8u);
        __asm {
            mov edi, packet
            mov ebx, destination
            fild dword ptr [edi]
            fmul dword ptr [quad_position_inverse_006f7428]
            fstp dword ptr [ebx + 8]
        }
        packet[1] = word(packed_cursor) >> 28;
        __asm {
            mov edi, packet
            fild qword ptr [edi + 4]
            fmul dword ptr [model_render_constant_006f5950]
            call core::_ftol
            mov color, eax
        }
        const auto color_output = incoming[1];
        destination += 12u;
        packed_cursor += 4u;
        byte(color_output) = static_cast<std::uint8_t>(color);
        const auto remaining = incoming[0];
        incoming[1] = color_output + 1u;
        incoming[0] = remaining - 1u;
    } while (incoming[0] != 0);
}

// NR2003.exe005B53E0..005B54E5. The color cursor and loop count occupy the actual public homes.
__declspec(naked) void __cdecl decode_model_render_quad_005b53e0(void*, void*) {
    __asm {
        sub esp, 0Ch
        lea eax, [esp + 10h]
        lea edx, [esp]
        push edx
        push eax
        call decode_quad_packet
        add esp, 8
        add esp, 0Ch
        ret
    }
}
#endif
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
