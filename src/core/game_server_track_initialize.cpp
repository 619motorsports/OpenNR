#include "game_server_track_initialize.h"

namespace nr2003::core {
using nr::physics::race_mode_005099b0;
using nr::physics::model_time_00509a20;
using nr::physics::surface_quarter_006ea50c;
using nr::physics::surface_three_quarters_006ed6c8;
using menus::audio_fade_step_006ea4cc;

// NR2003.exe 0052C120, 1055 bytes. The pose prefix and controller initialization reuse pending argument words.
__declspec(noinline) void __cdecl initialize_track_frame_0052c120() {
    struct Scratch {
        std::uint8_t* model;
        std::uint32_t integer[2], decoded[2], unused, zero[3];
    };
    static_assert(sizeof(Scratch) == 36);
    volatile Scratch scratch;
    scratch.model = nullptr;
    const auto first = server_packet_field<std::uint32_t>(track_initial_first_0074b0e0, 0);
    const auto second = server_packet_field<std::uint32_t>(track_initial_second_0074b0f8, 0);
    server_packet_field<std::uint32_t>(track_initial_first_0074bc0c, 0) = first;
    server_packet_field<std::uint32_t>(track_initial_second_0074bc10, 0) = second;
    if (race_mode_005099b0() == 5 || race_mode_005099b0() == 6) {
        __asm {
            fld dword ptr [track_initial_mode_scale_0074b128]
            fmul dword ptr [track_initial_first_0074bc0c]
            fstp dword ptr [track_initial_first_0074bc0c]
            fld dword ptr [track_initial_second_0074bc10]
            fdiv dword ptr [track_initial_mode_scale_0074b128]
            fstp dword ptr [track_initial_second_0074bc10]
        }
    }
    if (server_packet_field<std::uint32_t>(game_server_session_00bebd38, 0x4C) & 0x2000000u) {
        __asm {
            fld dword ptr [track_initial_flag_scale_0074b188]
            fmul dword ptr [track_initial_first_0074bc0c]
            fstp dword ptr [track_initial_first_0074bc0c]
            fld dword ptr [track_initial_flag_scale_0074b1a0]
            fmul dword ptr [track_initial_second_0074bc10]
            fstp dword ptr [track_initial_second_0074bc10]
        }
        if (race_mode_005099b0() == 5 || race_mode_005099b0() == 6) {
            __asm {
                fld dword ptr [track_initial_flag_scale_0074b1b8]
                fmul dword ptr [track_initial_first_0074bc0c]
                fstp dword ptr [track_initial_first_0074bc0c]
                fld dword ptr [track_initial_second_0074bc10]
                fdiv dword ptr [track_initial_flag_scale_0074b1b8]
                fstp dword ptr [track_initial_second_0074bc10]
            }
        }
    }
    while (nr::physics::next_enabled_model_004f5f70(reinterpret_cast<void**>(const_cast<std::uint8_t**>(&scratch.model)))) {
        auto* model = scratch.model;
        const auto row = server_packet_field<std::uint32_t>(server_packet_field<std::uint8_t*>(model, 0x21E8), 0);
        server_packet_field<std::uint32_t>(model, 0x13BB) = server_packet_field<std::uint32_t>(track_initial_rows_0074bb5c, row * 4u);
        if (server_packet_field<std::uint8_t>(scratch.model, 0x59B) == 0) continue;
        __asm {
            mov eax, scratch.model
            push eax
            call prepare_track_pose_0052c540
            mov eax, scratch.model
            push dword ptr [eax + 018b6h]
            push dword ptr [eax + 01886h]
            push dword ptr [eax + 0186ah]
            push dword ptr [eax + 01a76h]
            call set_track_pose_005f5a40
            mov eax, scratch.model
            lea ecx, scratch.zero
            mov scratch.zero[0], 0
            mov scratch.zero[4], 0
            mov scratch.zero[8], 0
            push ecx
            push ecx
            push dword ptr [eax + 01a76h]
            call set_track_velocity_005f5ac0
            mov eax, scratch.model
            add esp, 020h
            mov edx, dword ptr [eax + 01a76h]
            push 1
            mov ecx, dword ptr [edx + 054h]
            and ecx, 07fffh
            mov dword ptr [eax + 01866h], ecx
            mov ecx, scratch.model
            call TrackInitialModel::reset_0052d910
            push scratch.model
            call configure_track_controller_00401b90
            mov ecx, scratch.model
            mov eax, dword ptr [ecx + 05b2h]
            cdq
            mov esi, 9
            idiv esi
            mov dword ptr [ecx + 01d2eh], edx
            mov eax, scratch.model
            fld dword ptr [track_frame_environment_00e0bb40]
            fstp dword ptr [esp]
            lea ecx, [eax + 0ch]
            call TrackInitialController::initialize_0051a020
            mov esi, scratch.model
            fld dword ptr [esi + 057eh]
            fld qword ptr [track_initial_power_006ef688]
            call crt_x87_pow_006c5c40
            fmul dword ptr [track_initial_power_scale_006ea68c]
            fstp dword ptr [esi + 0185eh]
        }
        for (std::uint32_t offset = 0; offset < 16; offset += 4) {
            server_packet_field<std::uint32_t>(scratch.model, 0x1CEA + offset) = 0;
            server_packet_field<std::uint32_t>(scratch.model, 0x1CAE + offset) = 0;
            server_packet_field<std::uint32_t>(scratch.model, 0x1CBE + offset) = 0;
            server_packet_field<std::uint32_t>(scratch.model, 0x1CCE + offset) = 0x3C23D70Au;
            if (race_mode_005099b0() != 5) {
                auto* weight = scratch.model + 0x1CCE + offset;
                auto* configuration = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
                const auto flags = server_packet_field<std::uint32_t>(configuration, 0x50);
                scratch.integer[1] = 0;
                scratch.integer[0] = (flags & 3u) + 1u;
                __asm {
                    fild qword ptr scratch.integer
                    mov edi, weight
                    fmul dword ptr [edi]
                    fstp dword ptr [edi]
                }
            }
        }
        __asm {
            call model_time_00509a20
            mov ecx, scratch.model
            fstp dword ptr [ecx + 01caah]
        }
        server_packet_field<std::uint32_t>(scratch.model, 0x1CDE) = 0;
        server_packet_field<std::uint32_t>(scratch.model, 0x1CE2) = 0;
        server_packet_field<std::uint32_t>(scratch.model, 0x1CE6) = 0x3F800000u;
        reinterpret_cast<TrackInitialHistory*>(scratch.model + 0x1D9F)->reset_00541600();
        reinterpret_cast<TrackInitialHistory*>(scratch.model + 0x1E51)->reset_00541600();
        reinterpret_cast<TrackInitialHistory*>(scratch.model + 0x1F03)->reset_00541600();
        for (std::uint32_t offset = 0x1FB5; offset < 0x1FBA; ++offset)
            server_packet_field<std::uint8_t>(scratch.model, offset) = 0;
        server_packet_field<std::uint32_t>(scratch.model, 0x1FBA) = 0;
        server_packet_field<std::uint32_t>(scratch.model, 0x21D4) = 0;
        server_packet_field<std::uint32_t>(scratch.model, 0x21D8) = 0;
        auto* protected_value = scratch.model + 0x518;
        auto* lock = protected_value + 12;
        network::lock_protected_005f5890(lock);
        const auto mask = server_packet_field<std::uint32_t>(protected_value, 8);
        const auto value = server_packet_field<std::uint32_t>(protected_value, 0);
        read_protected_words_0040e980(const_cast<std::uint32_t*>(scratch.decoded), reinterpret_cast<void*>(value), reinterpret_cast<void*>(mask), 8);
        network::unlock_protected_005f58a0(lock);
        __asm {
            mov eax, scratch.model
            fld qword ptr scratch.decoded
            mov edx, dword ptr [eax + 058ah]
            fadd dword ptr [edx + 8]
            fadd dword ptr [track_frame_height_bias_006f5134]
            fstp dword ptr [eax + 0190eh]
        }
        reinterpret_cast<ModelPreparationWeights*>(scratch.model + 0x16BE)->bind_004f6e00(scratch.model);
        auto* geometry = reinterpret_cast<TrackInitialGeometry*>(server_packet_field<std::uint8_t*>(scratch.model, 0x58A));
        const auto first_bank = geometry->bank_0056ed60(0);
        auto* first_record = server_packet_field<std::uint8_t*>(server_packet_field<std::uint8_t*>(track_initial_banks_00734368, 0), first_bank * 4u);
        geometry = reinterpret_cast<TrackInitialGeometry*>(server_packet_field<std::uint8_t*>(scratch.model, 0x58A));
        const auto second_bank = geometry->bank_0056ed60(1);
        __asm {
            mov esi, first_record
            fld dword ptr [esi + 03ch]
            mov ecx, dword ptr [track_initial_banks_00734368]
            fmul dword ptr [surface_quarter_006ea50c]
            fld dword ptr [esi + 040h]
            mov eax, second_bank
            mov eax, dword ptr [ecx + eax * 4]
            fmul dword ptr [track_pair_grip_006f4164]
            fdivp st(1), st(0)
            fld dword ptr [eax + 03ch]
            fmul dword ptr [surface_three_quarters_006ed6c8]
            fld dword ptr [eax + 040h]
            fmul dword ptr [track_pair_grip_006f4164]
            fdivp st(1), st(0)
            faddp st(1), st(0)
            mov edx, scratch.model
            fstp dword ptr [edx + 0196ah]
            fld dword ptr [esi + 040h]
            fmul dword ptr [surface_quarter_006ea50c]
            fld dword ptr [eax + 040h]
            fmul dword ptr [surface_three_quarters_006ed6c8]
            faddp st(1), st(0)
            fmul dword ptr [track_initial_bank_scale_006f51d0]
            mov ecx, scratch.model
            fstp dword ptr [ecx + 0196eh]
            fld dword ptr [eax + 02ch]
            fdiv dword ptr [eax + 028h]
            fmul dword ptr [track_finish_floor_006ed020]
            fadd dword ptr [audio_fade_step_006ea4cc]
            mov edx, scratch.model
            fstp dword ptr [edx + 01af6h]
        }
    }
}
}
