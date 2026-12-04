#include "game_server_session_step.h"
#include "task_scheduler.h"

namespace nr2003::core {
// NR2003.exe 0055AB10, 18 bytes; 00538B20, six bytes; 00546840, 30 bytes.
std::uint32_t __cdecl server_model_selected_0055ab10(std::uint32_t model) {
    const auto selected = *reinterpret_cast<volatile std::uint32_t*>(server_selected_model_00c06926);
    return selected == *reinterpret_cast<volatile std::uint32_t*>(&model);
}
void* __cdecl server_background_interface_00538b20() {
    return *reinterpret_cast<void* volatile*>(server_background_interface_00be0e40);
}
std::uint32_t __cdecl server_simulation_tick_00546840() {
    if (game_server_phase_00544e60() == 2 && game_server_phase_count_00544e90() >= 2) return server_ticks_00509a60();
    return static_cast<std::uint32_t>(network::server_count_005f7cc0());
}

// NR2003.exe 0053B550, 15 bytes; 0053B560, 18 bytes; 005A13F0, 41 bytes.
std::uint32_t __thiscall ServerStepInterface::mark_model_0053b550(std::uint32_t model) {
    server_packet_field<std::uint8_t>(reinterpret_cast<std::uint8_t*>(this), model + 0x278u) = 1;
    return model;
}
void __thiscall ServerStepInterface::set_model_flag_0053b560(std::uint32_t model, std::uint8_t flag) {
    server_packet_field<std::uint8_t>(reinterpret_cast<std::uint8_t*>(this), model + 0x398u) = flag;
}
std::uint8_t __thiscall ServerStepAuxiliary::query_state_005a13f0(std::uint8_t** output) {
    auto* auxiliary = reinterpret_cast<std::uint8_t*>(this);
    if ((server_packet_field<std::uint8_t>(auxiliary, 0x324) & 0x10) != 0) {
        *reinterpret_cast<std::uint8_t* volatile*>(output) = auxiliary + 0x164;
        return 1;
    }
    *reinterpret_cast<std::uint8_t* volatile*>(output) = nullptr;
    return 0;
}

// NR2003.exe 00551800, 118 bytes. Each selected-index query precedes its own auxiliary reset.
void __cdecl initialize_session_packets_00551800() {
    if (in_background_005f8870() && *reinterpret_cast<volatile std::uint8_t*>(server_background_pending_00bf6e04)) {
        auto* object = static_cast<std::uint8_t*>(server_background_interface_00538b20());
        auto* table = server_packet_field<std::uint8_t*>(object, 0);
        using Callback = void (__fastcall*)(void*);
        server_packet_field<Callback>(table, 0x30)(object);
    }
    *reinterpret_cast<volatile std::uint8_t*>(server_background_pending_00bf6e04) = 0;
    const auto first = static_cast<std::uint32_t>(selected_server_model_0055ab00());
    auto* selected = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(server_selected_auxiliary_00c087a8) + first * 0x32Cu);
    nr::physics::initialize_model_aux_0059fa90(selected);
    server_packet_field<std::uint32_t>(selected, 0x270) = first;
    const auto second = static_cast<std::uint32_t>(selected_server_model_0055ab00());
    auto* auxiliary = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20) + second * 0x32Cu);
    nr::physics::initialize_model_aux_0059fa90(auxiliary);
    server_packet_field<std::uint32_t>(auxiliary, 0x270) = second;
}

// NR2003.exe 00578E60, 18 bytes; 00578F20, 85 bytes.
void* __thiscall ServerModelBank::attach_model_00578e60(std::uint32_t model, void* object) {
    server_packet_field<void*>(reinterpret_cast<std::uint8_t*>(this), 0x9870u + model * 4u) = object;
    return object;
}
void __thiscall ServerModelBank::detach_model_00578f20(std::uint32_t model) {
    auto* bank = reinterpret_cast<std::uint8_t*>(this);
    auto* object = server_packet_field<std::uint8_t*>(bank, 0x9870u + model * 4u);
    if (object == nullptr) return;
    server_packet_field<std::uint8_t>(object, 0x5A) = 0;
    object = server_packet_field<std::uint8_t*>(bank, 0x9870u + model * 4u);
    if (server_packet_field<std::uint32_t>(object, 0x54) == 0) return;
    if (server_packet_field<std::uint8_t>(object, 0x59) != 0) return;
    if (server_packet_field<std::uint8_t>(object, 0x5A) != 0) return;
    auto* destination = server_packet_field<std::uint8_t*>(object, 0x54);
    auto* next = server_packet_field<std::uint8_t*>(object, 0x50);
    server_packet_field<std::uint8_t*>(destination, 0) = next;
    next = server_packet_field<std::uint8_t*>(object, 0x50);
    if (next != nullptr) server_packet_field<std::uint8_t*>(next, 0x54) = server_packet_field<std::uint8_t*>(object, 0x54);
    server_packet_field<std::uint32_t>(object, 0x50) = 0;
    server_packet_field<std::uint32_t>(object, 0x54) = 0;
}

// NR2003.exe 00433610, 67 bytes.
std::uint32_t __cdecl prepare_session_model_type_00433610(std::uint32_t kind) {
    auto& entry = server_packet_field<void*>(server_model_types_00890490, kind * 4u);
    if (entry == nullptr) {
        auto* types = load_session_model_types_00433660();
        entry = types;
        if (types == nullptr) return 0;
        for (std::uint32_t index = 0; index < 6; ++index)
            if (index != kind) server_packet_field<void*>(server_model_types_00890490, index * 4u) = entry;
    }
    return 1;
}

// NR2003.exe 00434780, 33 bytes.
void __cdecl activate_session_model_00434780(std::uint32_t model, std::uint8_t enabled) {
    auto* state = server_packet_field<std::uint8_t*>(server_model_states_008903c8, model * 4u);
    server_packet_field<std::uint8_t*>(state, 0x40) = state + (enabled ? 0x28 : 0x10);
}

// NR2003.exe 00433CB0, 198 bytes. Capture the descriptor words before the type-provider call.
std::uint32_t __cdecl copy_session_model_00433cb0(std::uint32_t model, void* descriptor, void* auxiliary) {
    auto* bytes = static_cast<std::uint8_t*>(descriptor);
    const auto kind = server_packet_field<std::uint32_t>(bytes, 0);
    const auto flags = server_packet_field<std::uint32_t>(bytes, 8);
    if (prepare_session_model_type_00433610(kind) == 0) return 0;
    const auto index = *reinterpret_cast<volatile std::uint32_t*>(&model);
    if (server_model_selected_0055ab10(index) != 0)
        return copy_selected_session_model_00432d90(index, flags, kind, *reinterpret_cast<void* volatile*>(&auxiliary));
    auto* previous = server_packet_field<std::uint8_t*>(server_model_objects_00883500, index * 4u);
    if (previous != nullptr) {
        const auto count = server_packet_field<std::uint32_t>(previous, 0x3C) - 1u;
        server_packet_field<std::uint32_t>(previous, 0x3C) = count;
        if (static_cast<std::int32_t>(count) <= 0) {
            auto* table = server_packet_field<std::uint8_t*>(previous, 0);
            using Destroy = void (__fastcall*)(void*, void*, std::uint32_t);
            server_packet_field<Destroy>(table, 0)(previous, nullptr, 1);
        }
        server_packet_field<std::uint32_t>(server_model_objects_00883500, index * 4u) = 0;
        server_packet_field<std::uint32_t>(server_model_states_008903c8, index * 4u) = 0;
    }
    auto* output = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(server_model_states_008903c8) + index * 4u);
    auto* created = create_session_model_00433d80(index, flags, kind, *reinterpret_cast<void* volatile*>(&auxiliary), output);
    server_packet_field<void*>(server_model_objects_00883500, index * 4u) = created;
    if (created == nullptr) return 0;
    auto* object = static_cast<std::uint8_t*>(created);
    server_packet_field<std::uint32_t>(object, 0x3C) = server_packet_field<std::uint32_t>(object, 0x3C) + 1u;
    reinterpret_cast<ServerModelBank*>(server_model_bank_00c74e20)->attach_model_00578e60(index, created);
    activate_session_model_00434780(index, 1);
    return 1;
}

// NR2003.exe 004F60C0, 201 bytes. Native link values point four bytes inside each record.
void __cdecl unlink_session_model_004f60c0(void* model) {
    auto* record = static_cast<std::uint8_t*>(model);
    reinterpret_cast<ServerModelBank*>(server_model_bank_00c74e20)->detach_model_00578f20(server_packet_field<std::uint32_t>(record, 0x5B2));
    const auto forward = server_packet_field<std::uint32_t>(record, 4);
    const auto next = forward ? forward - 4u : 0;
    if (next == reinterpret_cast<std::uintptr_t>(record)) {
        *reinterpret_cast<volatile std::uint32_t*>(server_active_model_head_00acca24) = 0;
    } else {
        if (*reinterpret_cast<std::uint8_t* volatile*>(server_active_model_head_00acca24) == record)
            *reinterpret_cast<volatile std::uint32_t*>(server_active_model_head_00acca24) = next;
        auto backward = server_packet_field<std::uint32_t>(record, 8);
        const auto previous_node = backward ? backward - 4u : 0;
        auto forward_link = previous_node ? previous_node + 4u : 0;
        auto link = server_packet_field<std::uint32_t>(record, 4);
        auto node = link ? link - 4u : 0;
        *reinterpret_cast<volatile std::uint32_t*>(node + 8u) = forward_link;
        link = server_packet_field<std::uint32_t>(record, 4);
        node = link ? link - 4u : 0;
        forward_link = node ? node + 4u : 0;
        backward = server_packet_field<std::uint32_t>(record, 8);
        node = backward ? backward - 4u : 0;
        *reinterpret_cast<volatile std::uint32_t*>(node + 4u) = forward_link;
    }
    auto& count = *reinterpret_cast<volatile std::uint32_t*>(server_active_model_count_00acca28);
    count = count - 1u;
    server_packet_field<std::uint32_t>(record, 4) = 0;
}
}
