#include "game_server_track_frame.h"
#include "game_server_track_reset.h"
#include "physics/coefficient_table.h"

namespace nr2003::core {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
using nr::physics::surface_quarter_006ea50c;
using nr::physics::ModelLapRecords;
using nr::physics::race_interface_00538ae0;
using nr::physics::snapshot_model_damage_00567630;
using nr::physics::get_model_damage_00567610;
using network::unlock_protected_005f58a0;
using menus::audio_fade_step_006ea4cc;
using nr::physics::coefficient_records_0074aa70;

namespace {

constexpr unsigned profile_value(unsigned record) {
    return record - 0x0074aa70 + offsetof(nr::physics::CoefficientRecord, value);
}

enum : unsigned {
    ai_fuel_use = profile_value(0x0074b0b8),
    ai_wall_offset = profile_value(0x0074b130),
    asc_update_interval = profile_value(0x0074b640),
    asc_max_str_delta_neg = profile_value(0x0074b658),
    asc_max_str_delta_pos = profile_value(0x0074b670),
    asc_kdt1 = profile_value(0x0074b688),
    asc_kdt3_ahead = profile_value(0x0074b6a0),
    asc_kdt3_behind = profile_value(0x0074b6b8),
    asc_kddt1 = profile_value(0x0074b6d0),
    asc_kddt3_fast = profile_value(0x0074b6e8),
    asc_kddt3_slow = profile_value(0x0074b700),
    asc_str_min = profile_value(0x0074b718),
    asc_str_max = profile_value(0x0074b730),
    asc_gain_rate = profile_value(0x0074b748),
    asc_base_bias_low = profile_value(0x0074b760),
    asc_base_bias_high = profile_value(0x0074b778),
};

// Main 0052D160. The 0052BEA0 leaf updates only the packed mask DWORD.
__declspec(noinline) void __cdecl apply_passive_masks_0052d160(std::uint8_t* model) {
    auto* state = server_packet_field<std::uint8_t*>(model, 0x5AE);
    if (!state) return;
    const auto kind = server_packet_field<std::uint32_t>(state, 0x50);
    if (kind - 1u > 4u) return;

    auto& flags = server_packet_field<std::uint32_t>(model, 0x16BA);
    flags = 0;
    switch (kind) {
    case 1:
        flags = flags | 2u;
        flags = flags | 8u;
        break;
    case 2:
        flags = flags | 8u;
        flags = flags | 32u;
        flags = flags | 4u;
        break;
    case 3:
    case 5:
        flags = flags | 2u;
        flags = flags | 8u;
        flags = flags | 32u;
        flags = flags | 4u;
        break;
    case 4:
        break;
    }
}

} // namespace

// Main 0052D030. Coordinate outputs can alias fields read by the projections.
__declspec(noinline) void __thiscall TrackFrameModel::update_passive_0052d030() {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto* state = server_packet_field<std::uint8_t*>(model, 0x5AE);
    const auto old_speed = server_packet_field<std::uint32_t>(model, 0x1872);
    std::uint32_t height, magnitude;
    __asm {
        mov edx, state
        mov ecx, model
        fld dword ptr [edx + 038h]
        fld dword ptr [edx + 034h]
        fpatan
        mov eax, dword ptr [ecx + 018d2h]
        mov height, eax
        fstp dword ptr [ecx + 01a92h]
    }
    write_track_reset_coordinates_0051e1c0(
        state, height, model + 0x186A, model + 0x1886, model + 0x18B6, model + 0x18AA,
        model + 0x1872, model + 0x188A, model + 0x18BA, model + 0x18AE,
        model + 0x1AA6, model + 0x1AB2);
    __asm {
        mov ecx, model
        mov edx, state
        fld dword ptr [ecx + 01872h]
        fsub old_speed
        fstp dword ptr [ecx + 01876h]
        fld dword ptr [edx + 070h]
        fmul dword ptr [ecx + 01abah]
        fld dword ptr [edx + 064h]
        fmul dword ptr [ecx + 01ab6h]
        faddp st(1), st(0)
        fld dword ptr [ecx + 01ab2h]
        fmul dword ptr [edx + 058h]
        faddp st(1), st(0)
        fstp dword ptr [ecx + 01a9eh]
        fld dword ptr [edx + 074h]
        fmul dword ptr [ecx + 01abah]
        fld dword ptr [edx + 068h]
        fmul dword ptr [ecx + 01ab6h]
        mov eax, dword ptr [ecx + 01a9eh]
        faddp st(1), st(0)
        fld dword ptr [edx + 05ch]
        fmul dword ptr [ecx + 01ab2h]
        faddp st(1), st(0)
        fst dword ptr [ecx + 01aa2h]
        fld dword ptr [ecx + 01a9eh]
        fxch st(1)
        fpatan
        fstp dword ptr [ecx + 018a6h]
        and eax, 07fffffffh
        mov magnitude, eax
        fld magnitude
        fmul dword ptr [track_reset_projection_scale_006f51dc]
        fadd dword ptr [track_finish_limit_006ef678]
        fstp dword ptr [ecx + 018f2h]
    }
    const auto tick = server_simulation_tick_00546840();
    auto* track = reinterpret_cast<SessionTrackModel*>(model);
    if (static_cast<std::uint8_t>(track->needs_update_0052be50(tick))) {
        apply_passive_masks_0052d160(model);
        track->notify_neighbors_0052b420();
    }
    // The native 00401A50 tail matches 00401AB0 after normalizing its two calls.
    return read_rules_00401ab0();
}

// NR2003.exe 0052C640, 2538 bytes. Callback outputs share the native 56-byte scratch region.
__declspec(noinline) void __cdecl update_track_models_0052c640() {
    struct Scratch {
        std::uint32_t header;
        std::uint8_t* model;
        std::uint32_t value, first, previous, other, index, query;
        std::uint32_t decoded[2], unused, world_x, unused2, world_z;
    };
    static_assert(sizeof(Scratch) == 56);
    volatile Scratch scratch;
    std::uint16_t status;
    std::uint32_t argument, index;
    std::uint8_t *model, *receiver, *table, *previous = nullptr;
    auto* active = reinterpret_cast<volatile std::uint8_t*>(&scratch.header) + 3;
    auto* flag = reinterpret_cast<volatile std::uint8_t*>(&scratch.header) + 2;
    if (!*track_target_pending_00bd79b8) {
        initialize_track_frame_0052c120();
        *track_target_pending_00bd79b8 = 1;
    }
    *active = 0;
    if (*track_target_mode_00bdaa28 && nr::physics::race_mode_005099b0() == 7 &&
        server_packet_field<std::uint8_t>(static_cast<std::uint8_t*>(nr::physics::model_interface_00538ab0()), 0x10327) == 0) {
        const auto selected = server_packet_field<std::int32_t>(static_cast<std::uint8_t*>(server_session_interface_00538ac0()), 0x30);
        if (selected >= 0) {
            auto counter = server_packet_field<std::uint32_t>(track_target_field_00bdaa2c, 0);
            __asm fld dword ptr [coefficient_records_0074aa70 + asc_update_interval]
            ++counter;
            server_packet_field<std::uint32_t>(track_target_field_00bdaa2c, 0) = counter;
            __asm {
                call _ftol
                mov argument, eax
            }
            if (static_cast<std::int32_t>(counter) >= static_cast<std::int32_t>(argument)) {
                server_packet_field<std::uint32_t>(track_target_field_00bdaa2c, 0) = 0;
                *active = 1;
                auto* first = nr::physics::get_model_record_004f5970(selected);
                auto* second = nr::physics::get_model_record_004f5970(selected_server_model_0055ab00());
                argument = selected_server_model_0055ab00();
                __asm {
                    push argument
                    mov eax, flag
                    push eax
                    call race_interface_00538ae0
                    mov ecx, eax
                    call ServerRaceFlags::read_flag_0053d5f0
                }
                bool invalid = (*flag & 3) || !server_packet_field<std::uint32_t>(second, 4);
                if (!invalid) {
                    const auto state = server_packet_field<std::uint8_t*>(second, 0x5AE);
                    if (!state) invalid = true;
                    else {
                        const auto kind = server_packet_field<std::uint32_t>(state, 0x50);
                        invalid = kind == 2 || kind == 4;
                    }
                }
                if (!invalid) {
                    invalid = !server_packet_field<std::uint32_t>(first, 4);
                    if (!invalid) {
                        const auto state = server_packet_field<std::uint8_t*>(first, 0x5AE);
                        if (!state) invalid = true;
                        else {
                            const auto kind = server_packet_field<std::uint32_t>(state, 0x50);
                            invalid = kind == 2 || kind == 4;
                        }
                    }
                }
                if (invalid) server_packet_field<std::uint32_t>(track_target_field_00bdaa2c, 8) = 0;
                __asm {
                    mov edi, second
                    fld dword ptr [edi + 0186ah]
                    fmul dword ptr [track_cache_wrap_00bd79d0]
                    fstp scratch.previous
                    fld scratch.previous
                    fistp scratch.first
                }
                table = server_packet_field<std::uint8_t*>(server_packet_field<std::uint8_t*>(track_notify_rows_00749378, 0), 0);
                argument = (scratch.first + 1) * 28;
                __asm {
                    mov eax, table
                    mov edx, argument
                    fld dword ptr [eax + edx]
                    fstp scratch.value
                    mov esi, first
                    fld dword ptr [esi + 0186ah]
                    fmul dword ptr [track_cache_wrap_00bd79d0]
                    fstp scratch.previous
                    fld scratch.previous
                    fistp scratch.first
                }
                table = server_packet_field<std::uint8_t*>(server_packet_field<std::uint8_t*>(track_notify_rows_00749378, 0), 0);
                argument = (scratch.first + 1) * 28;
                __asm {
                    mov eax, table
                    mov edx, argument
                    fld dword ptr [eax + edx]
                    fstp scratch.other
                }
                auto* first_interface = nr::physics::model_interface_00538ab0();
                auto* second_interface = nr::physics::model_interface_00538ab0();
                table = server_packet_field<std::uint8_t*>(server_packet_field<std::uint8_t*>(track_notify_rows_00749378, 0), 0);
                argument = server_packet_field<std::uint32_t>(track_frame_row_00b8faa0, 0) * 28;
                __asm {
                    mov eax, table
                    mov ecx, argument
                    fld dword ptr [eax + ecx]
                    fstp scratch.first
                }
                argument = selected_server_model_0055ab00();
                std::uint32_t laps;
                __asm {
                    mov ecx, first_interface
                    mov edx, dword ptr [ecx]
                    push argument
                    call dword ptr [edx + 030h]
                    mov ecx, eax
                    call ModelLapRecords::lap_count_005443c0
                    mov laps, eax
                    mov ecx, second_interface
                    mov eax, dword ptr [ecx]
                    push selected
                    call dword ptr [eax + 030h]
                    mov ecx, eax
                    call ModelLapRecords::lap_count_005443c0
                    sub laps, eax
                }
                scratch.previous = laps;
                __asm {
                    fild scratch.previous
                    fmul scratch.first
                    fld scratch.value
                    fsub scratch.other
                    faddp st(1), st(0)
                    fld dword ptr [track_target_first_00748520]
                    fld st(1)
                    fsub dword ptr [track_target_field_00bdaa2c + 4]
                    fdiv dword ptr [coefficient_records_0074aa70 + asc_update_interval]
                    fld st(2)
                    fcomp dword ptr [track_zero_006ea454]
                    fnstsw status
                }
                if ((status & 0x4100u) == 0) {
                    __asm fld dword ptr [coefficient_records_0074aa70 + asc_kdt3_behind]
                } else {
                    __asm fld dword ptr [coefficient_records_0074aa70 + asc_kdt3_ahead]
                }
                __asm {
                    fld st(1)
                    fcomp dword ptr [track_zero_006ea454]
                    fnstsw status
                }
                if ((status & 0x4100u) == 0) {
                    __asm fld dword ptr [coefficient_records_0074aa70 + asc_kddt3_slow]
                } else {
                    __asm fld dword ptr [coefficient_records_0074aa70 + asc_kddt3_fast]
                }
                __asm {
                    fmul st(0), st(2)
                    fmul st(0), st(2)
                    fmul st(0), st(2)
                    fxch st(1)
                    fmul st(0), st(4)
                    fmul st(0), st(4)
                    fmul st(0), st(4)
                    faddp st(1), st(0)
                    fld dword ptr [coefficient_records_0074aa70 + asc_kddt1]
                    fmul st(0), st(2)
                    faddp st(1), st(0)
                    fld dword ptr [coefficient_records_0074aa70 + asc_kdt1]
                    fmul st(0), st(4)
                    faddp st(1), st(0)
                    fld1
                    fpatan
                    fstp st(1)
                    fmul dword ptr [track_frame_angle_scale_006f51d8]
                    fcom dword ptr [track_zero_006ea454]
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0) {
                    __asm fmul dword ptr [coefficient_records_0074aa70 + asc_max_str_delta_neg]
                } else {
                    __asm fmul dword ptr [coefficient_records_0074aa70 + asc_max_str_delta_pos]
                }
                __asm {
                    fld dword ptr [track_target_field_00bdaa2c + 8]
                    fmul dword ptr [coefficient_records_0074aa70 + asc_update_interval]
                    fmul st(0), st(1)
                    fmul dword ptr [track_child_update_speed_bias_006efe48]
                    faddp st(2), st(0)
                    fstp st(0)
                    fld dword ptr [track_target_second_0074851c]
                    fsubr st(0), st(1)
                    fmul dword ptr [coefficient_records_0074aa70 + asc_update_interval]
                    fmul dword ptr [track_child_update_speed_bias_006efe48]
                    fcom dword ptr [track_zero_006ea454]
                    fnstsw status
                }
                if ((status & 0x4100u) == 0) {
                    __asm fld dword ptr [coefficient_records_0074aa70 + asc_base_bias_high]
                } else {
                    __asm fld dword ptr [coefficient_records_0074aa70 + asc_base_bias_low]
                }
                __asm {
                    fmul st(0), st(1)
                    fsubp st(2), st(0)
                    fstp st(0)
                    fcom dword ptr [coefficient_records_0074aa70 + asc_str_min]
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0) {
                    __asm {
                        fstp st(0)
                        fld dword ptr [coefficient_records_0074aa70 + asc_str_min]
                    }
                }
                __asm {
                    fcom dword ptr [coefficient_records_0074aa70 + asc_str_max]
                    fnstsw status
                }
                if ((status & 0x4100u) == 0) {
                    __asm {
                        fstp st(0)
                        fld dword ptr [coefficient_records_0074aa70 + asc_str_max]
                    }
                }
                __asm {
                    fstp dword ptr [track_target_first_00748520]
                    fld dword ptr [track_target_field_00bdaa2c + 8]
                    fcomp dword ptr [track_one_006e97d8]
                    fld dword ptr [coefficient_records_0074aa70 + asc_gain_rate]
                    fmul dword ptr [coefficient_records_0074aa70 + asc_update_interval]
                    fnstsw status
                    fmul dword ptr [track_child_update_speed_bias_006efe48]
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0) {
                    __asm {
                        fadd dword ptr [track_target_field_00bdaa2c + 8]
                        fst dword ptr [track_target_field_00bdaa2c + 8]
                        fcomp dword ptr [track_one_006e97d8]
                        fnstsw status
                    }
                    if ((status & 0x4100u) == 0)
                        server_packet_field<std::uint32_t>(track_target_field_00bdaa2c, 8) = 0x3F800000;
                } else {
                    __asm {
                        fsubr dword ptr [track_target_field_00bdaa2c + 8]
                        fst dword ptr [track_target_field_00bdaa2c + 8]
                        fcomp dword ptr [track_one_006e97d8]
                        fnstsw status
                    }
                    if (((status ^ (status >> 2)) & 0x100u) != 0)
                        server_packet_field<std::uint32_t>(track_target_field_00bdaa2c, 8) = 0x3F800000;
                }
                __asm fstp dword ptr [track_target_field_00bdaa2c + 4]
            }
        }
    }
    scratch.previous = 0;
    scratch.first = 0;
    scratch.model = nullptr;
    server_packet_field<std::uint32_t>(track_frame_count_00bdaa24, 0) = 0;
    while (nr::physics::next_enabled_model_004f5f70(reinterpret_cast<void**>(const_cast<std::uint8_t**>(&scratch.model)))) {
        model = scratch.model;
        if (server_packet_field<std::uint8_t>(model, 0x59B)) {
            server_packet_field<std::uint32_t>(model, 0x1916) = 0;
            server_packet_field<std::uint32_t>(model, 0x191A) = 0;
            server_packet_field<std::uint32_t>(model, 0x191E) = 0;
            server_packet_field<std::uint32_t>(scratch.model, 0x18B2) = 0;
        }
    }
    model = nullptr;
    for (;;) {
        if (!model) {
            model = server_packet_field<std::uint8_t*>(server_active_model_head_00acca24, 0);
        } else {
            const auto link = server_packet_field<std::uintptr_t>(model, 4);
            model = link ? reinterpret_cast<std::uint8_t*>(link - 4) : nullptr;
            if (model == server_packet_field<std::uint8_t*>(server_active_model_head_00acca24, 0)) {
                scratch.model = nullptr;
                break;
            }
        }
        scratch.model = model;
        if (!model) break;
        __asm {
            mov eax, model
            fld dword ptr [eax + 0186ah]
            fmul dword ptr [track_cache_wrap_00bd79d0]
            fstp scratch.other
            fld scratch.other
            fistp scratch.index
        }
        server_packet_field<std::uint32_t>(scratch.model, 0x186E) = scratch.index;
        model = scratch.model;
        if (!server_packet_field<std::uint8_t>(model, 0x59B)) {
            reinterpret_cast<TrackFrameModel*>(model)->update_passive_0052d030();
            index = server_packet_field<std::uint32_t>(server_packet_field<std::uint8_t*>(scratch.model, 0x5AE), 0x54) & 0x7FFF;
        } else {
            receiver = server_packet_field<std::uint8_t*>(model, 0x1A76);
            const auto count = server_packet_field<std::uint32_t>(track_frame_count_00bdaa24, 0);
            index = server_packet_field<std::uint32_t>(receiver, 0x54) & 0x7FFF;
            server_packet_field<std::uint32_t>(track_frame_count_00bdaa24, 0) = count + 1;
            receiver = server_packet_field<std::uint8_t*>(model, 0x1A76);
            if (receiver) {
                __asm {
                    mov eax, receiver
                    mov ecx, model
                    fld dword ptr [eax + 038h]
                    fmul dword ptr [eax + 024h]
                    fld dword ptr [eax + 034h]
                    fmul dword ptr [eax + 028h]
                    fsubp st(1), st(0)
                    fstp dword ptr [ecx + 01a96h]
                    mov eax, scratch.model
                    fld dword ptr [eax + 01a96h]
                    fld st(0)
                    fmul st(0), st(1)
                    fsubr dword ptr [track_one_006e97d8]
                    fsqrt
                    fstp dword ptr [eax + 01a9ah]
                    fstp st(0)
                }
            } else {
                server_packet_field<std::uint32_t>(model, 0x1A96) = 0;
                server_packet_field<std::uint32_t>(scratch.model, 0x1A9A) = 0x3F800000;
            }
            model = scratch.model;
            ++server_packet_field<std::uint32_t>(model, 0x1D2E);
            model = scratch.model;
            if (server_packet_field<std::int32_t>(model, 0x1D2E) >= 9) {
                server_packet_field<std::uint32_t>(model, 0x1D2E) = 0;
                __asm {
                    mov eax, scratch.model
                    push 03f800000h
                    fld dword ptr [eax + 01862h]
                    fmul dword ptr [track_child_forward_scale_006f410c]
                    sub esp, 0ch
                    lea ecx, [eax + 0ch]
                    fstp dword ptr [esp + 8]
                    fld dword ptr [track_frame_environment_00e0bb40]
                    fstp dword ptr [esp + 4]
                    fld dword ptr [track_frame_environment_00e0bb5c]
                    fstp dword ptr [esp]
                    push 03f8ccccdh
                    call TrackFrameController::configure_0051a830
                }
                model = scratch.model;
                scratch.query = 0;
                const auto last = server_packet_field<std::uint32_t>(model, 0x1906);
                const auto middle = server_packet_field<std::uint32_t>(model, 0x18FE);
                reinterpret_cast<TrackFrameController*>(model + 12)->query_0051a870(const_cast<std::uint32_t*>(&scratch.query), middle, last);
                __asm {
                    fld dword ptr [coefficient_records_0074aa70 + ai_fuel_use]
                    fmul dword ptr [surface_quarter_006ea50c]
                    mov edx, scratch.model
                    push ecx
                    fstp dword ptr [esp]
                    lea ecx, [edx + 0ch]
                    call TrackFrameController::step_0051aac0
                }
                auto* protected_value = scratch.model + 0x518;
                auto* lock_address = protected_value + 12;
                network::lock_protected_005f5890(lock_address);
                auto* mask = server_packet_field<std::uint8_t*>(protected_value, 8);
                auto* value = server_packet_field<std::uint8_t*>(protected_value, 0);
                for (std::uint32_t i = 0; i < 2; ++i) {
                    const auto word = server_packet_field<std::uint32_t>(value, i * 4);
                    scratch.decoded[i] = word ^ server_packet_field<std::uint32_t>(mask, i * 4);
                }
                std::uint8_t changed;
                std::uint8_t* snapshot;
                __asm {
                    push lock_address
                    call unlock_protected_005f58a0
                    mov eax, scratch.model
                    fld qword ptr scratch.decoded
                    mov ecx, dword ptr [eax + 058ah]
                    fadd dword ptr [ecx + 8]
                    fadd dword ptr [track_frame_height_bias_006f5134]
                    fstp dword ptr [eax + 0190eh]
                    mov edx, scratch.model
                    push dword ptr [edx + 05b2h]
                    call snapshot_model_damage_00567630
                    mov snapshot, eax
                    mov edx, scratch.model
                    add esp, 4
                    mov ecx, eax
                    fld dword ptr [edx + 01872h]
                    fmul dword ptr [track_response_power_scale_006ea620]
                    fstp dword ptr [esp]
                    call TrackFrameDamage::accumulate_0054b4f0
                    mov changed, al
                }
                if (changed) {
                    nr::physics::restore_model_damage_00567660(server_packet_field<std::int32_t>(scratch.model, 0x5B2));
                } else if (server_packet_field<std::uint32_t>(snapshot, 12) & 0x02000000u) {
                    argument = server_packet_field<std::uint32_t>(scratch.model, 0x5B2);
                    __asm {
                        push snapshot
                        push argument
                        call get_model_damage_00567610
                        add esp, 4
                        mov ecx, eax
                        call TrackFrameDamage::copy_accumulator_0054b550
                    }
                }
            }
            model = scratch.model;
            auto remaining = server_packet_field<std::int32_t>(model, 0x18FA);
            if (remaining > 0) {
                server_packet_field<std::uint32_t>(model, 0x18FA) = static_cast<std::uint32_t>(remaining) - 1;
                model = scratch.model;
            }
            if (static_cast<std::int32_t>(index) < server_packet_field<std::int32_t>(model, 0x1866)) {
                reinterpret_cast<TrackFrameModel*>(model)->rewind_segment_0052d340();
                model = scratch.model;
            }
            remaining = server_packet_field<std::int32_t>(model, 0x1B2A);
            if (remaining > 0) {
                server_packet_field<std::uint32_t>(model, 0x1B2A) = static_cast<std::uint32_t>(remaining) - 1;
                model = scratch.model;
            }
            remaining = server_packet_field<std::int32_t>(model, 0x1B12);
            if (remaining > 0) {
                server_packet_field<std::uint32_t>(model, 0x1B12) = static_cast<std::uint32_t>(remaining) - 1;
                model = scratch.model;
                if (server_packet_field<std::uint32_t>(model, 0x1B12) == 0) {
                    reinterpret_cast<TrackFrameModel*>(model)->detach_bank_0052e0d0();
                    model = scratch.model;
                }
            }
            remaining = server_packet_field<std::int32_t>(model, 0x1B1A);
            if (remaining > 0) {
                server_packet_field<std::uint32_t>(model, 0x1B1A) = static_cast<std::uint32_t>(remaining) - 1;
                model = scratch.model;
            }
            remaining = server_packet_field<std::int32_t>(model, 0x1B1E);
            if (remaining > 0) {
                server_packet_field<std::uint32_t>(model, 0x1B1E) = static_cast<std::uint32_t>(remaining) - 1;
                model = scratch.model;
            }
            server_packet_field<std::uint32_t>(model, 0x1D9B) = (server_packet_field<std::int8_t>(model, 0x1D9B) & 1u) * 2;
            receiver = nr::physics::get_model_damage_00567610(server_packet_field<std::int32_t>(scratch.model, 0x5B2));
            __asm {
                mov edx, scratch.model
                fld dword ptr [edx + 01872h]
                fmul dword ptr [track_frame_speed_scale_006f51d4]
                fst scratch.value
                fcomp dword ptr [track_zero_006ea454]
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) != 0) scratch.value = 0;
            reinterpret_cast<TrackFrameDamage*>(receiver)->total_0054ba90();
            __asm {
                fadd dword ptr [track_half_006ea44c]
                mov eax, scratch.model
                fsub scratch.value
                fmul dword ptr [track_child_update_speed_bias_006efe48]
                fadd dword ptr [eax + 01b2eh]
                fstp dword ptr [eax + 01b2eh]
                mov ecx, scratch.model
                fld dword ptr [ecx + 01b2eh]
                fcomp dword ptr [track_zero_006ea454]
                fnstsw status
            }
            model = scratch.model;
            if (((status ^ (status >> 2)) & 0x100u) != 0) {
                server_packet_field<std::uint32_t>(model, 0x1B2E) = 0;
                model = scratch.model;
            }
            if (*active) {
                reinterpret_cast<ModelPreparationWeights*>(model + 0x16BE)->finalize_004f6e90();
                model = scratch.model;
            }
            reinterpret_cast<ModelPreparationWeights*>(model + 0x16BE)->update_004f7200();
            std::uint32_t row;
            __asm {
                mov eax, scratch.model
                fld dword ptr [coefficient_records_0074aa70 + ai_wall_offset]
                fadd dword ptr [eax + 018f2h]
                mov ecx, dword ptr [eax + 013b3h]
                mov esi, dword ptr [eax + 0186eh]
                mov row, esi
                push eax
                fsub dword ptr [track_finish_limit_006ef678]
                mov edx, dword ptr [ecx]
                fstp scratch.value
                call dword ptr [edx + 050h]
                mov table, eax
            }
            const auto row_offset = row * 28;
            receiver = server_packet_field<std::uint8_t*>(table, 0x10);
            model = scratch.model;
            __asm {
                mov eax, receiver
                mov ecx, row_offset
                mov edx, model
                fld dword ptr [eax + ecx + 014h]
                fsub scratch.value
                fcomp dword ptr [edx + 01886h]
                fnstsw status
            }
            bool inside = false;
            if ((status & 0x4100u) == 0) {
                receiver = server_packet_field<std::uint8_t*>(table, 0x14);
                __asm {
                    mov eax, receiver
                    mov ecx, row_offset
                    mov edx, model
                    fld dword ptr [eax + ecx + 014h]
                    fadd scratch.value
                    fcomp dword ptr [edx + 01886h]
                    fnstsw status
                }
                inside = ((status ^ (status >> 2)) & 0x100u) != 0;
            }
            if (inside) {
                server_packet_field<std::uint32_t>(model, 0x139F) |= 0x20;
            } else {
                server_packet_field<std::uint32_t>(model, 0x139F) &= 0xFFFFFFDFu;
                model = scratch.model;
                receiver = server_packet_field<std::uint8_t*>(model, 0x13A7);
                using Query = std::uint8_t (__thiscall*)(void*, void*);
                const auto query = server_packet_field<Query>(server_packet_field<std::uint8_t*>(receiver, 0), 0x30);
                if (query(receiver, model)) reinterpret_cast<TrackFrameModel*>(scratch.model)->activate_bank_0052e0a0(0x42900000);
            }
            reinterpret_cast<TrackFrameModel*>(scratch.model)->read_rules_00401ab0();
            previous = reinterpret_cast<std::uint8_t*>(scratch.previous);
        }
        model = scratch.model;
        if (static_cast<std::int32_t>(index) < server_packet_field<std::int32_t>(model, 0x1866)) {
            reinterpret_cast<TrackFrameModel*>(model)->advance_segment_0052d470();
            model = scratch.model;
        }
        server_packet_field<std::uint32_t>(model, 0x1BCE) = 0;
        model = scratch.model;
        server_packet_field<std::uint32_t>(model, 0x1BDA) = 0;
        __asm {
            push index
            mov eax, scratch.model
            fld dword ptr [eax + 01872h]
            fld dword ptr [eax + 0188ah]
            fld st(0)
            fmul st(0), st(1)
            fld st(2)
            fmul st(0), st(3)
            faddp st(1), st(0)
            fsqrt
            fstp dword ptr [eax + 01862h]
            mov ecx, scratch.model
            fstp st(0)
            mov eax, dword ptr [ecx + 05aeh]
            add eax, 0ch
            fstp st(0)
            fld dword ptr [eax]
            fld dword ptr [eax + 4]
            fxch st(1)
            fsub dword ptr [track_frame_origin_00e0b840]
            mov edx, dword ptr [eax + 8]
            mov scratch.world_z, edx
            fstp scratch.world_x
            fsub dword ptr [track_frame_origin_00e0b840 + 4]
            fld scratch.world_z
            fsub dword ptr [track_frame_origin_00e0b840 + 8]
            fld st(0)
            fmul st(0), st(1)
            fld st(2)
            fmul st(0), st(3)
            faddp st(1), st(0)
            fld scratch.world_x
            fmul scratch.world_x
            faddp st(1), st(0)
            fsqrt
            fstp st(2)
            fstp st(0)
            fmul dword ptr [track_child_update_speed_bias_006efe48]
            fstp dword ptr [ecx + 05aah]
            mov eax, scratch.model
            mov dword ptr [eax + 059eh], 03f800000h
            mov ecx, scratch.model
            mov dword ptr [ecx + 05a2h], 03f800000h
            mov edx, scratch.model
            mov dword ptr [edx + 05a6h], 03f800000h
            call track_segment_radius_00516f1a
            fst scratch.value
            fcomp dword ptr [track_zero_006ea454]
            add esp, 4
            fnstsw status
        }
        if (((status ^ (status >> 4)) & 0x400u) == 0) {
            __asm {
                mov eax, scratch.model
                fld scratch.value
                fsub dword ptr [eax + 01886h]
                fld scratch.value
                fdivr st(0), st(1)
                fstp dword ptr [eax + 01ac2h]
                mov ecx, scratch.model
                fld dword ptr [ecx + 01ac2h]
                fcomp dword ptr [audio_fade_step_006ea4cc]
                fnstsw status
            }
            if ((status & 0x4100u) == 0) {
                __asm {
                    mov ecx, scratch.model
                    fld scratch.value
                    fdiv st(0), st(1)
                    fstp dword ptr [ecx + 01abeh]
                    fstp st(0)
                }
            } else {
                server_packet_field<std::uint32_t>(scratch.model, 0x1AC2) = 0x3DCCCCCD;
                model = scratch.model;
                __asm fstp st(0)
                server_packet_field<std::uint32_t>(model, 0x1ABE) = 0x41200000;
            }
        } else {
            server_packet_field<std::uint32_t>(scratch.model, 0x1ABE) = 0x3F800000;
            server_packet_field<std::uint32_t>(scratch.model, 0x1AC2) = 0x3F800000;
        }
        model = scratch.model;
        server_packet_field<std::uint32_t>(model, 0x1866) = index;
        if (previous) {
            track_frame_spacing_0051eff0(scratch.model, previous);
            __asm {
                mov edi, previous
                fstp dword ptr [edi + 01ac6h]
            }
        }
        if (!scratch.first) scratch.first = reinterpret_cast<std::uintptr_t>(scratch.model);
        model = scratch.model;
        previous = model;
        scratch.previous = reinterpret_cast<std::uintptr_t>(previous);
    }
    if (previous && scratch.first) {
        track_frame_spacing_0051eff0(reinterpret_cast<void*>(scratch.first), previous);
        __asm {
            mov edi, previous
            fstp dword ptr [edi + 01ac6h]
        }
    }
    finish_track_frame_0051f9b0();
}
}
