#include "interface_startup.h"
#include "network/session_result_native_construction.h"
#include "physics/model_wear.h"

namespace nr2003::network {
// Main 0041B410 tail-jumps to this clock and ignores the row receiver.
ValueClockEntry const value_table_006eccf0[1] = {nr::physics::model_time_00509a20};
static_assert(sizeof(value_table_006eccf0) == 4);
}

namespace nr2003::core {
void __cdecl begin_00415220() {
    for (std::uint32_t i = 0; i < 2; ++i)
        startup_word(startup_pairs_0086be00 + i * 4) = startup_address(startup_pair_source_007a67c0 + i * 0x9B);
    for (std::uint32_t i = 0; i < 2; ++i)
        startup_word(startup_pairs_0079c5b0 + i * 4) = startup_address(startup_pair_source_007a6c60 + i * 0x9B);
    for (std::uint32_t i = 0; i < 26; ++i) {
        startup_word(startup_named_0086bd98 + i * 4) = startup_address(startup_named_source_00798a78 + i * 0x247);
        startup_word(startup_named_007a6db0 + i * 4) = startup_address(startup_named_source_007be430 + i * 0x9B);
    }
    publish_interfaces_005389d0(startup_address(startup_model_0076f620), startup_address(startup_session_007a7ef0),
        startup_address(startup_simulation_007a6e28), startup_address(track_session_rules_0076b230),
        startup_address(startup_records_007bf3f0), startup_address(startup_interface_0076b140),
        startup_address(startup_background_0079c5b8), startup_address(startup_interface_0086be30),
        startup_address(startup_interface_007a6998), startup_address(startup_interface_0086be08),
        startup_address(startup_pairs_0086be00), startup_address(startup_pairs_0079c5b0),
        startup_address(startup_named_0086bd98), startup_address(startup_named_007a6db0),
        startup_address(startup_interface_007a68f8));
}

__declspec(noinline) std::uint32_t __cdecl publish_interfaces_005389d0(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    auto first = incoming[1];
    auto second = incoming[2];
    startup_word(server_session_interface_00be0e2c) = first;
    first = incoming[3];
    startup_word(server_simulation_interface_00be0e30) = second;
    second = incoming[4];
    startup_word(&nr::physics::race_interface_00be0e34) = first;
    first = incoming[5];
    startup_word(startup_interface_slot_00be0e38) = second;
    second = incoming[6];
    startup_word(startup_interface_slot_00be0e3c) = first;
    first = incoming[7];
    startup_word(server_background_interface_00be0e40) = second;
    second = incoming[8];
    const auto model = incoming[0];
    startup_word(startup_interface_slot_00be0e44) = first;
    first = incoming[9];
    startup_word(startup_interface_slot_00be0e48) = second;
    second = incoming[10];
    startup_word(startup_interface_slot_00be0e4c) = first;
    first = incoming[11];
    startup_word(startup_interface_slot_00be0e50) = second;
    second = incoming[12];
    startup_word(startup_interface_slot_00be0e54) = first;
    first = incoming[13];
    startup_word(server_named_interfaces_00be0e58) = second;
    second = incoming[14];
    startup_word(&nr::physics::model_interface_00be0e28) = model;
    startup_word(startup_interface_slot_00be0e5c) = first;
    startup_word(startup_interface_slot_00be0e60) = second;
    const auto initialized = reinterpret_cast<StartupModelFields*>(model)->initialize_0053a460();
    std::uint32_t result;
    __asm {
        mov eax, initialized
        fld dword ptr [startup_scalar_0074c6ec]
        fcomp dword ptr [nr::physics::track_half_006ea44c]
        fnstsw ax
        test ah, 5
        jp first_ready
        mov dword ptr [startup_scalar_0074c6ec], 03f000000h
    first_ready:
        fld dword ptr [startup_scalar_0074c6f0]
        fcomp dword ptr [nr::physics::track_half_006ea44c]
        fnstsw ax
        test ah, 5
        jp second_ready
        mov dword ptr [startup_scalar_0074c6f0], 03f000000h
    second_ready:
        mov result, eax
    }
    return result;
}
}
