#include "short_model_decode.h"

namespace nr2003::core {
// NR2003.exe 005A0590, 458 bytes. Only the two audited callers discard EAX.
__declspec(noinline) void __thiscall ServerModelDecoder::decode_short_005a0590(std::uint8_t*, std::uint32_t) {
    struct Scratch { std::uint32_t angles[6]; std::uint32_t frame[38]; };
    volatile Scratch scratch;
    struct Capture { void* model; const void* packet; volatile std::uint32_t* incoming; } volatile saved;
    __asm {
        mov saved.model, ecx
        lea eax, [ebp + 8]
        mov saved.incoming, eax
        mov eax, [eax]
        mov saved.packet, eax
    }
    unpack_short_frame_005a2cc0(
        const_cast<std::uint32_t*>(&scratch.angles[3]), const_cast<std::uint32_t*>(&scratch.angles[5]),
        const_cast<std::uint32_t*>(&scratch.angles[1]), const_cast<std::uint32_t*>(&scratch.angles[4]),
        const_cast<std::uint32_t*>(&scratch.angles[2]), const_cast<std::uint32_t*>(&scratch.angles[0]), saved.packet);
    void* record;
    if (in_background_005f8870()) {
        record = server_model_interface_00562f70(track_reset_field<std::uint8_t>(saved.packet, 7) & 0x7Fu);
    } else {
        record = nr::physics::get_model_record_004f5970(track_reset_field<std::uint8_t>(saved.packet, 7) & 0x7Fu);
    }
    const auto state = track_reset_field<void*>(record, 0x5AE);
    if (state) scratch.frame[21] = track_reset_field<std::uint32_t>(state, 0x54);
    else scratch.frame[21] = 0;
    __asm {
        mov eax, dword ptr scratch.angles[4]
        mov ecx, dword ptr scratch.angles[20]
        mov edx, dword ptr scratch.angles[12]
        push eax
        push ecx
        lea eax, scratch.frame
        push edx
        push eax
        call set_track_pose_005f5a40
        mov ecx, dword ptr scratch.angles[0]
        mov edx, dword ptr scratch.angles[8]
        mov eax, dword ptr scratch.angles[16]
        push ecx
        push edx
        lea ecx, scratch.frame
        push eax
        push ecx
        call write_track_angles_005f5a90
    }
    const auto encoded = track_reset_field<std::uint32_t>(saved.packet, 8);
    const auto old_sign = track_reset_field<std::uint32_t>(saved.model, 0x328);
    __asm add esp, 020h
    if (old_sign != static_cast<std::uint32_t>(static_cast<std::int32_t>(encoded << 11) >> 31)) {
        const auto index = track_reset_field<std::uint8_t>(saved.packet, 7) & 0x7Fu;
        __asm {
            mov ecx, saved.model
            mov eax, [ecx]
            push index
            call dword ptr [eax + 4]
        }
        nr::physics::initialize_model_aux_0059fa90(saved.model);
    }
    std::uint32_t result;
    if (track_reset_field<std::uint8_t>(saved.model, 0x324) & 1u) {
        const auto tick = (track_reset_field<std::uint16_t>(saved.packet, 0) >> 1) & 0x3FFu;
        const auto previous = track_reset_field<std::uint32_t>(saved.model, 0x314);
        const auto difference = network::difference10_005ceb90(tick, previous);
        result = static_cast<std::uint32_t>(difference);
        track_reset_field<std::uint32_t>(saved.model, 0x320) = result;
        if (difference > 0 && difference <= 36) {
            reinterpret_cast<ShortModelPrediction*>(saved.model)->predict_0059fad0(
                difference, const_cast<std::uint32_t*>(scratch.frame), saved.incoming[1], 0);
        } else if (difference < -36) {
            nr::physics::initialize_model_aux_0059fa90(saved.model);
        } else if (difference <= 0) {
            __asm mov eax, result
            return;
        }
    }
    for (std::uint32_t index = 0; index != 38; ++index)
        track_reset_field<std::uint32_t>(saved.model, 4 + index * 4) = scratch.frame[index];
    std::uint8_t flags;
    __asm {
        mov esi, saved.model
        fld dword ptr [esi + 0ch]
        fsub dword ptr [esi + 024h]
        fmul dword ptr [esi + 030h]
        mov cl, [esi + 0324h]
        mov flags, cl
        fstp dword ptr [esi + 0c0h]
    }
    result = (track_reset_field<std::uint16_t>(saved.packet, 0) >> 1) & 0x3FFu;
    track_reset_field<std::uint32_t>(saved.model, 0x314) = result;
    bool retain = false;
    if (flags & 0x10u) {
        const auto previous = track_reset_field<std::uint32_t>(saved.model, 0x318);
        const auto difference = network::difference10_005ceb90(result, previous);
        result = static_cast<std::uint32_t>(difference);
        retain = difference <= 36;
    }
    if (!retain) {
        result = network::count10_005cebb0(track_reset_field<std::uint32_t>(saved.model, 0x314) - 36u);
        track_reset_field<std::uint32_t>(saved.model, 0x318) = result;
    }
    track_reset_field<std::uint32_t>(saved.model, 0x324) |= 1u;
    result = static_cast<std::uint32_t>(static_cast<std::int32_t>(track_reset_field<std::uint32_t>(saved.packet, 8) << 11) >> 31);
    track_reset_field<std::uint32_t>(saved.model, 0x328) = result;
    __asm mov eax, result
}
}
