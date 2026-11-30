#include "game_server_track_frame.h"

#include "crt_curve_math.h"
#include "game_server_model_prepare.h"
#include "game_server_session_transition.h"
#include "game_server_track_updates.h"
#include "menus/audio_root.h"
#include "menus/lap_time_class.h"
#include "physics/model_lap_discovery_value.h"
#include "physics/model_wear.h"
#include "physics/track_coordinates.h"
#include "physics/track_frame.h"
#include "platform_input.h"
#include "recorded_model_activation.h"

namespace nr2003::core {

namespace {
const DWORD length_scale_bits_006f51e0 = 0xba03126fu;

__forceinline void read_recorded_bank_sample(std::uint8_t* record, volatile DWORD& sample) {
    auto* const lock = record + 0x80;
    network::lock_protected_005f5890(lock);
    auto* const key = server_packet_field<const volatile std::uint32_t*>(record, 0x7c);
    auto* const encoded = server_packet_field<const volatile std::uint32_t*>(record, 0x74);
    const auto encoded_bits = *encoded;
    const auto key_bits = *key;
    sample = encoded_bits ^ key_bits;
    network::unlock_protected_005f58a0(lock);
}
} // namespace

// Main 0052D340–0052D464. The packed counters are all read before any are written.
void TrackFrameModel::rewind_segment_0052d340() {
    using menus::audio_percent_scale_006ea4a4;
    using nr::physics::read_model_lap_value_005443e0;
    using nr::physics::track_length_00516e1a;
    using nr::physics::track_one_006e97d8;

    auto* model = reinterpret_cast<std::uint8_t*>(this);
    const auto counter_1a7a = server_packet_field<std::uint32_t>(model, 0x1a7a);
    const auto counter_1a7e = server_packet_field<std::uint32_t>(model, 0x1a7e);
    const auto counter_1a82 = server_packet_field<std::uint32_t>(model, 0x1a82);
    server_packet_field<std::uint32_t>(model, 0x1a7a) = counter_1a7a + 1u;
    server_packet_field<std::uint32_t>(model, 0x1a7e) = counter_1a7e + 1u;
    server_packet_field<std::uint32_t>(model, 0x1a82) = counter_1a82 + 1u;

    std::uint64_t x87_home;
    if (nr::physics::race_mode_005099b0() == 7) {
        auto session_laps = server_session_laps_00509a00();
        __asm {
            fild dword ptr session_laps
            fstp dword ptr session_laps
        }

        auto* model_interface = nr::physics::model_interface_00538ab0();
        std::uint32_t lap_output, laps_remaining;
        // The +30h virtual call leaves the scratch argument for the lap reader's ret 4.
        __asm {
            mov eax, model_interface
            mov edx, dword ptr [eax]
            lea ecx, lap_output
            push ecx
            mov ecx, eax
            call dword ptr [edx + 30h]
            mov ecx, eax
            call read_model_lap_value_005443e0
            mov laps_remaining, eax
            fild dword ptr laps_remaining
            fsubr dword ptr session_laps
            fstp dword ptr laps_remaining
        }

        auto* configuration = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
        const auto configured_span = server_packet_field<std::uint32_t>(configuration, 0x60);
        // Zero-extend the span before FILD; retain the native FCOM parity branch.
        __asm {
            mov esi, model
            mov eax, configured_span
            mov dword ptr [x87_home + 4], 0
            mov dword ptr [x87_home], eax
            fild qword ptr x87_home
            fmul dword ptr [audio_percent_scale_006ea4a4]
            fcom dword ptr [input_span_threshold_006e9824]
            fnstsw ax
            test ah, 5
            jp use_session_laps
            fdivr dword ptr [input_span_threshold_006e9824]
            fmul dword ptr session_laps
            jmp set_weight_blend
        use_session_laps:
            fstp st(0)
            fld dword ptr session_laps
        set_weight_blend:
            fld dword ptr laps_remaining
            fdiv st(0), st(1)
            push ecx
            lea ecx, [esi + 16beh]
            fsubr dword ptr [track_one_006e97d8]
            fstp dword ptr [esp]
            fstp st(0)
            call ModelPreparationWeights::set_blend_004f71b0
        }
    }

    // The pow kernel consumes exponent in ST0 and base in ST1. Keep both blend reads
    // and load the controller before the store, but its table only after the store.
    __asm {
        mov esi, model
        mov dword ptr [x87_home], 0
        mov dword ptr [x87_home + 4], 40000000h
        call track_length_00516e1a
        fmul dword ptr [length_scale_bits_006f51e0]
        fld qword ptr x87_home
        fxch st(1)
        call crt_x87_pow_006c5c40
        fsubr dword ptr [track_one_006e97d8]
        fld dword ptr [track_one_006e97d8]
        fsub dword ptr [esi + 1a86h]
        mov ecx, dword ptr [esi + 13a3h]
        push esi
        fmulp st(1), st(0)
        fadd dword ptr [esi + 1a86h]
        fstp dword ptr [esi + 1a86h]
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 8]
    }
}

// Main 0052D470–0052D6FD.
void TrackFrameModel::advance_segment_0052d470() {
    using menus::lap_class_unsigned28_bit_timestamp_difference_and_extended_x87_in_00543a40;
    using nr::physics::ModelLapFlags;
    using nr::physics::ModelLapRecords;
    using nr::physics::model_interface_00538ab0;
    using nr::physics::race_interface_00538ae0;
    using nr::physics::surface_quarter_006ea50c;
    using nr::physics::track_one_006e97d8;

    auto* const model = reinterpret_cast<std::uint8_t*>(this);
    do {
        if (server_packet_field<std::uint32_t>(model, 0x2210) == 0)
            break;

        std::int32_t lap;
        // The +30h virtual leaves the arguments for each following callee to pop.
        __asm {
            mov eax, model
            mov edi, dword ptr [eax + 5b2h]
            call model_interface_00538ab0
            mov edx, dword ptr [eax]
            push edi
            mov ecx, eax
            call dword ptr [edx + 30h]
            mov ecx, eax
            call ModelLapRecords::lap_count_005443c0
            mov lap, eax
        }
        if (lap < 0)
            break;

        std::uint8_t lap_flag;
        __asm {
            mov eax, model
            mov ebx, dword ptr [eax + 5b2h]
            mov edi, lap
            call model_interface_00538ab0
            mov edx, dword ptr [eax]
            push edi
            push ebx
            mov ecx, eax
            call dword ptr [edx + 30h]
            mov ecx, eax
            call ModelLapFlags::lap_flag_005438c0
            mov lap_flag, al
        }
        if (lap_flag != 0)
            break;

        std::uint32_t timestamp;
        __asm {
            mov eax, model
            mov ebx, dword ptr [eax + 5b2h]
            mov edi, lap
            call model_interface_00538ab0
            mov edx, dword ptr [eax]
            push edi
            push ebx
            mov ecx, eax
            call dword ptr [edx + 30h]
            mov ecx, eax
            call lap_class_unsigned28_bit_timestamp_difference_and_extended_x87_in_00543a40
            mov ecx, model
            mov eax, dword ptr [ecx + 21f0h]
            fst dword ptr timestamp
            fstp dword ptr [ecx + eax * 4 + 21f4h]
        }

        auto& write_index = server_packet_field<std::uint32_t>(model, 0x21f0);
        const auto incremented = write_index + 1u;
        write_index = incremented;
        if (static_cast<std::int32_t>(incremented) > 5)
            write_index = 0;

        server_packet_field<std::uint32_t>(model, 0x2208) =
            server_packet_field<std::uint32_t>(model, 0x21f4);
        // Compare four candidates with the native condition-code mask. A winning
        // candidate is copied from a fresh DWORD read, not from the x87 operand.
        __asm {
            mov esi, model
            lea ecx, [esi + 21f8h]
            mov edx, 4
        compare_candidate:
            fld dword ptr [esi + 2208h]
            fcomp dword ptr [ecx]
            fnstsw ax
            and eax, 4100h
            jne next_candidate
            mov eax, dword ptr [ecx]
            mov dword ptr [esi + 2208h], eax
        next_candidate:
            add ecx, 4
            dec edx
            jne compare_candidate
            fld dword ptr [esi + 2208h]
            fcomp dword ptr [track_one_006e97d8]
            fnstsw ax
            and eax, 4100h
            jne use_one
            fld dword ptr [track_one_006e97d8]
            fdiv dword ptr [esi + 2208h]
            fstp dword ptr [esi + 220ch]
            jmp reciprocal_done
        use_one:
            mov dword ptr [esi + 220ch], 3f800000h
        reciprocal_done:
        }

        if (lap >= server_packet_field<std::int32_t>(track_target_count_00bdaa38, 0))
            break;
        if (nr::physics::race_mode_005099b0() != 7)
            break;
        auto* const model_interface = static_cast<std::uint8_t*>(model_interface_00538ab0());
        if (server_packet_field<std::uint8_t>(model_interface, 0x10327) != 0)
            break;

        auto* const session = static_cast<std::uint8_t*>(server_session_interface_00538ac0());
        const auto active = server_packet_field<std::uint8_t>(model, 0x59b);
        const auto selected = server_packet_field<std::uint32_t>(session, 0x30);
        auto* const row = reinterpret_cast<std::uint8_t*>(
            reinterpret_cast<std::uintptr_t>(track_values_00bd7a20) + static_cast<std::uint32_t>(lap) * 24u);
        if (active == 0) {
            server_packet_field<std::uint32_t>(row, 0) = timestamp;
            // The selected CRT initializer constructs these four records.
            volatile DWORD sample0, sample1, sample2, sample3;
            read_recorded_bank_sample(recorded_banks_00bf3a20, sample0);
            read_recorded_bank_sample(recorded_banks_00bf3a20 + 0xa39u, sample1);
            read_recorded_bank_sample(recorded_banks_00bf3a20 + 2 * 0xa39u, sample2);
            read_recorded_bank_sample(recorded_banks_00bf3a20 + 3 * 0xa39u, sample3);
            __asm {
                mov ecx, row
                fld dword ptr sample0
                fadd dword ptr sample1
                fadd dword ptr sample2
                fadd dword ptr sample3
                fmul dword ptr [surface_quarter_006ea50c]
                fstp dword ptr [ecx + 4]
            }
        } else if (server_packet_field<std::uint32_t>(model, 0x5b2) == selected) {
            __asm {
                mov eax, row
                mov esi, model
                mov edx, timestamp
                mov ecx, dword ptr [track_target_first_00748520]
                mov dword ptr [eax + 0ch], edx
                fld dword ptr [esi + 1cbah]
                fadd dword ptr [esi + 1cb6h]
                fadd dword ptr [esi + 1cb2h]
                fadd dword ptr [esi + 1caeh]
                mov dword ptr [eax + 14h], ecx
                fmul dword ptr [surface_quarter_006ea50c]
                fstp dword ptr [eax + 10h]
            }
        }
    } while (false);

    __asm {
        call race_interface_00538ae0
        mov edx, dword ptr [eax]
        mov ecx, eax
        call dword ptr [edx + 38h]
        neg eax
        sbb eax, eax
        inc eax
        mov ecx, model
        mov dword ptr [ecx + 2210h], eax
    }
}

// Main 0052E0A0. The conversion uses the current x87 rounding mode.
void TrackFrameModel::activate_bank_0052e0a0(std::uint32_t amount_bits) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    const auto index = server_packet_field<std::uint32_t>(model, 0x5b2);
    activate_bank_model_00578ec0(server_model_bank_00c74e20, nullptr, index);
    std::int32_t rounded;
    __asm {
        fld dword ptr amount_bits
        fistp dword ptr rounded
    }
    server_packet_field<std::int32_t>(model, 0x1b12) = rounded;
}

// Main 0052E0D0, 18 bytes.
void TrackFrameModel::detach_bank_0052e0d0() {
    const auto index = server_packet_field<std::uint32_t>(reinterpret_cast<std::uint8_t*>(this), 0x5b2);
    reinterpret_cast<ServerModelBank*>(server_model_bank_00c74e20)->detach_model_00578f20(index);
}

}
