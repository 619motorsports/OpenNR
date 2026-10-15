#include "game_server_session_step.h"

namespace nr2003::core {
static std::uintptr_t model_from_link(std::uintptr_t link) { return link ? link - 4u : 0; }

static void sort_session_models() {
    if (*reinterpret_cast<volatile std::int32_t*>(server_active_model_count_00acca28) <= 1) return;
    const auto first = *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24);
    auto winner = first;
    auto* data = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(first), 0x5AE);
    const auto initial_link = server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(first), 4);
    __asm {
        mov eax, data
        fld dword ptr [eax + 3Ch]
    }
    auto current = model_from_link(initial_link);
    do {
        auto* candidate = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(current), 0x5AE);
        std::uint16_t status;
        __asm {
            mov eax, candidate
            fcom dword ptr [eax + 3Ch]
            fnstsw status
        }
        if ((status & 0x4100) == 0) {
            __asm {
                fstp st(0)
                mov eax, candidate
                fld dword ptr [eax + 3Ch]
            }
            winner = current;
        }
        current = model_from_link(server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(current), 4));
    } while (current != first);
    *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24) = winner;
    current = model_from_link(server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(winner), 4));
    __asm fstp st(0)
    current = model_from_link(server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(current), 4));
    if (current == winner) return;
    do {
        auto* model = reinterpret_cast<std::uint8_t*>(current);
        const auto next_outer = model_from_link(server_packet_field<std::uintptr_t>(model, 4));
        for (;;) {
            const auto backward = server_packet_field<std::uintptr_t>(model, 8);
            const auto previous = model_from_link(backward);
            auto* before = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(previous), 0x5AE);
            auto* value = server_packet_field<std::uint8_t*>(model, 0x5AE);
            std::uint16_t status;
            __asm {
                mov eax, before
                fld dword ptr [eax + 3Ch]
                mov eax, value
                fcomp dword ptr [eax + 3Ch]
                fnstsw status
            }
            if ((status & 0x4100) != 0) break;
            const auto next = model_from_link(server_packet_field<std::uintptr_t>(model, 4));
            const auto previous_previous = model_from_link(server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(previous), 8));
            const auto previous_link = previous + 4u;
            const auto model_link = current + 4u;
            server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(next), 8) = previous_link;
            server_packet_field<std::uintptr_t>(model, 4) = previous_link;
            server_packet_field<std::uintptr_t>(model, 8) = previous_previous ? previous_previous + 4u : 0;
            *reinterpret_cast<volatile std::uintptr_t*>(previous_link) = next + 4u;
            server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(previous), 8) = model_link;
            server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(previous_previous), 4) = model_link;
        }
        current = next_outer;
    } while (current != *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24));
}

static bool session_interface_due(void* object, std::uint32_t offset, const double& time) {
    const auto address = reinterpret_cast<std::uintptr_t>(object) + offset;
    std::uint16_t status;
    __asm {
        mov eax, address
        fld qword ptr [eax]
        mov eax, time
        fcomp qword ptr [eax]
        fnstsw status
    }
    return (status & 0x0500) == 0x0100;
}
static void step_interface_callback(void* object, std::uint32_t slot) {
    auto* table = server_packet_field<std::uint8_t*>(static_cast<std::uint8_t*>(object), 0);
    using Callback = void (__fastcall*)(void*);
    server_packet_field<Callback>(table, slot)(object);
}

// This lower-address tail belongs to 00545E80, not another counted native function.
static void finish_session_step() {
    using nr::physics::model_time_00509a20;
    double time;
    __asm {
        call model_time_00509a20
        fstp time
    }
    if (session_interface_due(server_session_interface_00538ac0(), 0x0C, time))
        step_interface_callback(server_session_interface_00538ac0(), 0x20);
    if (session_interface_due(server_named_interface_00538af0(0), 0x0C, time))
        for (std::uint32_t index = 0; index < 26; ++index) step_interface_callback(server_named_interface_00538af0(index), 0x20);
    if (session_interface_due(server_simulation_interface_00538ad0(), 0x0C, time))
        step_interface_callback(server_simulation_interface_00538ad0(), 0x20);
    if (session_interface_due(nr::physics::race_interface_00538ae0(), 0x0C, time))
        step_interface_callback(nr::physics::race_interface_00538ae0(), 0x20);
    if (session_interface_due(nr::physics::model_interface_00538ab0(), 0x0C, time))
        step_interface_callback(nr::physics::model_interface_00538ab0(), 0x20);
    if (session_interface_due(server_named_interface_00538af0(0), 0x1C, time))
        for (std::uint32_t index = 0; index < 26; ++index) step_interface_callback(server_named_interface_00538af0(index), 0x24);
    if (session_interface_due(server_simulation_interface_00538ad0(), 0x1C, time))
        step_interface_callback(server_simulation_interface_00538ad0(), 0x24);
    if (session_interface_due(nr::physics::race_interface_00538ae0(), 0x1C, time))
        step_interface_callback(nr::physics::race_interface_00538ae0(), 0x24);
    if (session_interface_due(server_session_interface_00538ac0(), 0x1C, time))
        step_interface_callback(server_session_interface_00538ac0(), 0x24);
    if (session_interface_due(nr::physics::model_interface_00538ab0(), 0x1C, time))
        step_interface_callback(nr::physics::model_interface_00538ab0(), 0x24);
}

// NR2003.exe 00545E80: 749 entry bytes plus the 365-byte tail at 00538EC0.
void __cdecl step_server_session_00545e80() {
    increment_server_ticks_00509a50();
    server_simulation_interface_00538ad0();
    using nr::physics::model_time_00509a20;
    double time;
    __asm {
        call model_time_00509a20
        fstp time
    }
    const auto session = game_server_session_index_00509990();
    reinterpret_cast<ServerStepEngine*>(server_session_engine_00e0ba38)->advance_005a4cc0(session, time, server_session_track_00be0d90);
    if (*reinterpret_cast<volatile std::uint8_t*>(server_step_selected_00b8fac5)) {
        const auto first = static_cast<std::uint32_t>(selected_server_model_0055ab00());
        static_cast<ServerStepInterface*>(server_session_interface_00538ac0())->mark_model_0053b550(first);
        const auto second = static_cast<std::uint32_t>(selected_server_model_0055ab00());
        static_cast<ServerStepInterface*>(server_session_interface_00538ac0())->set_model_flag_0053b560(second, 1);
    }
    update_session_track_0050f010();
    const auto tick = server_simulation_tick_00546840();
    for (std::uint32_t index = 0; index < 48; ++index) {
        const auto step = *reinterpret_cast<volatile std::uint32_t*>(&nr::physics::model_task_step_00b32e18);
        auto* auxiliary = reinterpret_cast<ServerStepAuxiliary*>(nr::physics::model_aux_records_00b32e20[index]);
        auxiliary->advance_005a0b60(tick, step);
    }
    prepare_session_models_004facc0();
    void* cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        reinterpret_cast<ServerStepModel*>(model + 12)->prepare_0051bfe0();
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        reinterpret_cast<ServerStepModel*>(model)->advance_005a1910();
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        const auto index = server_packet_field<std::uint32_t>(model, 0x5B2);
        auto* auxiliary = reinterpret_cast<ServerStepAuxiliary*>(reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20) + index * 0x32Cu);
        std::uint8_t* state;
        const auto present = auxiliary->query_state_005a13f0(&state);
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        if (present != 0) {
            server_packet_field<std::uint8_t*>(model, 0x5AE) = state;
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            if (server_packet_field<std::uint32_t>(model, 4) == 0) link_session_model_004f5fa0(model);
        } else {
            if (server_packet_field<std::uint32_t>(model, 4) != 0) {
                unlink_session_model_004f60c0(model);
                model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            }
            server_packet_field<std::uint32_t>(model, 0x5AE) = 0;
        }
    }
    sort_session_models();
    visit_session_models_005b2190(nr::physics::get_model_record_004f5970, nr::physics::next_enabled_model_004f5f70);
    update_session_model_packets_005490f0();
    cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        auto* table = server_packet_field<std::uint8_t*>(model, 0);
        const auto index = server_packet_field<std::uint32_t>(model, 0x5B2);
        using Callback = void (__fastcall*)(void*);
        server_packet_field<Callback>(table, 0x10)(model);
        const auto selected = server_model_selected_0055ab10(index);
        auto* object = selected ? server_packet_field<void*>(server_model_bank_00c74e20, 0x993C)
            : server_packet_field<void*>(server_model_objects_00883500, index * 4u);
        auto* damage = nr::physics::get_model_damage_00567610(index);
        write_session_model_packet_0054b0d0(damage, object, selected ? 0 : 1);
    }
    finish_session_step();
}
}
