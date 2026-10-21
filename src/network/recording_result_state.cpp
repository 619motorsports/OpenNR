#include "recording_result_state.h"
#include "recording_grid_internal.h"
#include "session_chat.h"
#include "core/interface_startup.h"
#include "core/task_scheduler.h"
#include "core/game_server_model_prepare.h"
#include "physics/model_damage_totals.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using namespace grid_detail;
// NR2003.exe 00538B30, six bytes. The existing startup slot remains its genuine storage boundary.
ClientRaceFlags* __cdecl client_race_interface_00538b30() {
    return *reinterpret_cast<ClientRaceFlags* volatile*>(core::startup_interface_slot_00be0e44);
}
// NR2003.exe 0053DDF0, 20 bytes. EAX returns the original output pointer after the one-byte store.
std::uint8_t* __thiscall ClientRaceFlags::read_flag_0053ddf0(std::uint8_t* output, std::int32_t identity) {
    const auto flag = recording_byte(address(this) + static_cast<std::uint32_t>(identity) + 0x137u);
    *static_cast<volatile std::uint8_t*>(output) = flag;
    return output;
}
// NR2003.exe 00594F10, 117 bytes. Both the flag and final packet use the caller's original argument word.
std::uint32_t __cdecl recorded_result_class_00594f10(std::uint32_t) {
    auto* incoming = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto server = core::in_server_005f8890();
    const auto identity = incoming[0];
    auto* output = reinterpret_cast<std::uint8_t*>(const_cast<std::uint32_t*>(incoming));
    std::uint8_t* flag;
    if (server) {
        auto* race = static_cast<core::ServerRaceFlags*>(nr::physics::race_interface_00538ae0());
        flag = race->read_flag_0053d5f0(output, static_cast<std::int32_t>(identity));
    } else {
        flag = client_race_interface_00538b30()->read_flag_0053ddf0(output, static_cast<std::int32_t>(identity));
    }
    if ((*static_cast<volatile std::uint8_t*>(flag) & 2u) != 0) return 0x1c;
    std::uint8_t* model;
    if (core::in_server_005f8890()) model = nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(identity));
    else model = core::server_model_interface_00562f70(identity);
    if (model == nullptr) return 0x22;
    using Packet = void* (__thiscall*)(void*);
    const auto table = word(model);
    const auto callback = reinterpret_cast<Packet>(word(pointer(table + 4u)));
    incoming[0] = address(callback(model));
    return core::damage_packet_state_00547f90(pointer(incoming[0]));
}
// NR2003.exe 00594F90, 60 bytes. The callback can change the packed word before its late read.
void __cdecl classify_recorded_results_00594f90(void* results) {
    auto* packed = add(results, 4);
    for (std::uint32_t row = 0; row < 48; ++row) {
        const auto identity = recording_byte(address(packed) + 5u);
        if (identity != 0xffu) {
            const auto classification = recorded_result_class_00594f10(identity);
            const auto previous = word(packed);
            word(packed) = (((classification << 20u) ^ previous) & 0x3f00000u) ^ previous;
        }
        packed = add(packed, 10);
    }
}
// NR2003.exe 00594FD0, 175 bytes. Sample each identity again after the thread predicate.
void __cdecl refresh_recorded_result_states_00594fd0(void* results) {
    auto* original = results;
    auto identity_address = address(original) + 9u;
    for (std::uint32_t row = 0; row < 48; ++row) {
        if (recording_byte(identity_address) != 0xffu) {
            std::uint8_t* model;
            if (core::in_server_005f8890()) {
                const auto identity = recording_byte(identity_address);
                model = static_cast<std::uint8_t*>(add(nr::physics::get_model_record_004f5970(identity), 0x1186));
            } else model = client_model_record_00574370(recording_byte(identity_address));
            recording_byte(identity_address - 1u) = model == nullptr ? 0 : recording_byte(address(model) + 0xa4u);
        }
        identity_address += 10u;
    }
    if (recording_byte(address(original) + 0x1e9u) != 0xffu) {
        std::uint8_t* model;
        if (core::in_server_005f8890()) {
            const auto identity = recording_byte(address(original) + 0x1e9u);
            model = static_cast<std::uint8_t*>(add(nr::physics::get_model_record_004f5970(identity), 0x1186));
        } else model = client_model_record_00574370(recording_byte(address(original) + 0x1e9u));
        recording_byte(address(original) + 0x1e8u) = model == nullptr ? 0 : recording_byte(address(model) + 0xa4u);
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
