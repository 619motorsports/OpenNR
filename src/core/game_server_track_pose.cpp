#include "game_server_track_initialize.h"
#include "../physics/track_frame.h"
#include "../physics/pit_lane_query.h"

namespace nr2003::core {
using nr::physics::calculate_track_frame_005f5960;
using nr::physics::selected_model_00760b38;

// NR2003.exe 0052C540, 251 bytes. The virtual callback overwrites the incoming model word with an angle.
__declspec(noinline) void __cdecl prepare_track_pose_0052c540(void*) {
    struct Scratch {
        std::uint32_t distance, offset, cosine, input, output, vector[3];
    };
    static_assert(sizeof(Scratch) == 32);
    volatile Scratch scratch;
    std::uint8_t* volatile model;
    volatile std::uint32_t* incoming;
    __asm {
        mov eax, [ebp + 8]
        mov model, eax
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    auto* geometry = server_packet_field<std::uint8_t*>(model, 0x13A3);
    using Prepare = void (__thiscall*)(void*, void*, volatile std::uint32_t*,
        volatile std::uint32_t*, volatile std::uint32_t*);
    const auto method = server_packet_field<Prepare>(server_packet_field<std::uint8_t*>(geometry, 0), 0x14);
    method(geometry, model, &scratch.distance, &scratch.offset, incoming);
    __asm {
        mov esi, model
        push 0
        push scratch.offset
        push scratch.distance
        lea edi, [esi + 01bf2h]
        push edi
        call calculate_track_frame_005f5960
        fld dword ptr [esi + 01c2ah]
        fld dword ptr [esi + 01c26h]
        fpatan
        mov eax, [esi + 021e8h]
        mov ecx, dword ptr [selected_model_00760b38]
        add esp, 010h
        cmp esi, ecx
        mov edx, incoming
        fadd dword ptr [edx]
        fld st(0)
        fcos
        fstp scratch.cosine
        fsin
        fld dword ptr [eax + 014h]
        fld dword ptr [eax + 018h]
        jne regular_offsets
        fstp st(0)
        fstp st(0)
        fld dword ptr [eax + 01ch]
        fld dword ptr [eax + 020h]
    regular_offsets:
        fld st(1)
        fmul scratch.cosine
        fld st(1)
        fmul st(0), st(4)
        lea edx, scratch.vector
        lea eax, scratch.vector
        mov scratch.vector[8], 0
        mov scratch.input, edx
        fsubp st(1), st(0)
        mov scratch.output, eax
        fstp scratch.vector[0]
        fxch st(1)
        fmul st(0), st(2)
        fxch st(1)
        fmul scratch.cosine
        mov scratch.cosine, edi
        faddp st(1), st(0)
        fstp scratch.vector[4]
        fstp st(0)
        mov eax, scratch.output
        mov ebx, scratch.input
        mov ecx, scratch.cosine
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
        lea ecx, scratch.vector
        add esi, 01c4ah
        push ecx
        push esi
        call write_track_position_005f58d0
        add esp, 8
    }
}

// NR2003.exe 005F58D0, 131 bytes. Coordinate outputs replace both incoming argument words.
__declspec(noinline) void __cdecl write_track_position_005f58d0(void*, const void*) {
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    auto* volatile destination = reinterpret_cast<std::uint8_t*>(incoming[0]);
    auto* source = reinterpret_cast<volatile std::uint32_t*>(incoming[1]);
    *reinterpret_cast<volatile std::uint32_t*>(destination) = source[0];
    *reinterpret_cast<volatile std::uint32_t*>(destination + 4) = source[1];
    const auto z = source[2];
    const auto bank = *reinterpret_cast<volatile std::uint32_t*>(destination + 0x54);
    *reinterpret_cast<volatile std::uint32_t*>(destination + 8) = z;
    const auto input_z = source[2];
    const auto input_y = source[1];
    const auto input_x = source[0];
    const auto result = convert_track_position_0051370a(
        destination + 0x3C, destination + 0x40, destination + 0x18,
        destination + 0x1C, destination + 0x20, destination + 0x30,
        destination + 0x24, destination + 0x28, destination + 0x2C,
        destination + 0x34, destination + 0x38, incoming + 1, incoming,
        input_x, input_y, input_z, bank);
    __asm {
        mov ecx, incoming
        fld dword ptr [ecx + 4]
        mov esi, destination
        mov eax, result
        mov [esi + 054h], eax
        call ftol_006c5018
        mov ecx, incoming
        fld dword ptr [ecx]
        mov [esi + 04ch], eax
        call ftol_006c5018
        mov [esi + 050h], eax
    }
}

// NR2003.exe 00541600, 64 bytes. Each record has a 25-byte stride and an untouched nine-byte tail.
void* __thiscall TrackInitialHistory::reset_00541600() {
    auto* bytes = reinterpret_cast<std::uint8_t*>(this);
    *reinterpret_cast<volatile std::uint32_t*>(bytes) = 0xDE7AD7E3u;
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 4) = 0x71C33234u;
    for (std::uint32_t offset = 8; offset <= 0x18; offset += 4)
        *reinterpret_cast<volatile std::uint32_t*>(bytes + offset) = 0;
    auto* cursor = bytes + 0x24;
    for (std::uint32_t count = 6; count != 0; --count, cursor += 0x19) {
        *reinterpret_cast<volatile std::uint32_t*>(cursor - 8) = 0;
        *reinterpret_cast<volatile std::uint32_t*>(cursor - 4) = 0xBFF00000u;
        *reinterpret_cast<volatile std::uint32_t*>(cursor) = 0;
        *reinterpret_cast<volatile std::uint32_t*>(cursor + 4) = 0x3FF00000u;
    }
    return cursor;
}
}
