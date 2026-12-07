#include "../platform/msvc_alias.h"
#include "interface_startup.h"
#include "background_configuration_file.h"
#include "game_background.h"
#include "network/recording_playback_results.h"
#include "network/session_result_native_construction.h"
#include "physics/model_wear.h"
#include <intrin.h>

namespace nr2003::network {
// Main 0041B410 tail-jumps to this clock and ignores the row receiver.
ValueClockEntry const value_table_006eccf0[1] = {nr::physics::model_time_00509a20};
NR_ASSERT_LAYOUT_32((sizeof(value_table_006eccf0) == 4), "");
}

namespace nr2003::core {
float startup_scalar_0074c6ec = 10.0f;
float startup_scalar_0074c6f0 = 10.0f;
std::uint32_t published_interface_session_0074c6f8 = UINT32_MAX;

namespace {

void* interface_pointer(const void* slot) {
    return *reinterpret_cast<void* const volatile*>(slot);
}

template<unsigned Slot>
void call_interface(void* object) {
    auto* const table = *reinterpret_cast<void* const* volatile*>(object);
    reinterpret_cast<void (__fastcall*)(void*, const void*)>(table[Slot])(object, table);
}

template<unsigned Slot>
void visit_background_lists() {
    for (std::uint32_t i = 0; i < 26; ++i) call_interface<Slot>(background_record_interface_00538b90(i));
    for (std::uint32_t i = 0; i < 2; ++i) call_interface<Slot>(background_named_interface_00538b70(i));
    if constexpr (Slot == 1) {
        for (std::uint32_t i = 0; i < 2; ++i) call_interface<Slot>(background_player_interface_00538b80(i));
    }
    call_interface<Slot>(background_auxiliary_interface_00538b60());
    call_interface<Slot>(interface_pointer(server_background_interface_00be0e40));
    call_interface<Slot>(background_model_interface_00538b40());
    call_interface<Slot>(interface_pointer(startup_interface_slot_00be0e4c));
    call_interface<Slot>(interface_pointer(startup_interface_slot_00be0e44));
    call_interface<Slot>(background_second_object_00538b10());
    call_interface<Slot>(background_first_object_00538b00());
}
}

// Main 005390E0. Read each receiver after the preceding callback returns.
void __cdecl reset_background_interfaces_005390e0() {
    visit_background_lists<1>();
}

// Main 00539180.
void __cdecl begin_background_interfaces_00539180() {
    call_interface<2>(background_first_object_00538b00());
    call_interface<2>(background_second_object_00538b10());
    call_interface<2>(interface_pointer(startup_interface_slot_00be0e44));
    call_interface<2>(background_model_interface_00538b40());
    call_interface<2>(interface_pointer(startup_interface_slot_00be0e4c));
    call_interface<2>(interface_pointer(server_background_interface_00be0e40));
    call_interface<2>(background_auxiliary_interface_00538b60());
    for (std::uint32_t i = 0; i < 2; ++i) call_interface<2>(background_named_interface_00538b70(i));
    for (std::uint32_t i = 0; i < 2; ++i) call_interface<2>(background_player_interface_00538b80(i));
    for (std::uint32_t i = 0; i < 26; ++i) call_interface<2>(background_record_interface_00538b90(i));
    static_cast<volatile std::uint32_t&>(published_interface_session_0074c6f8) =
        network::selected_recorded_session_00567260();
}

// Main 00539230. The two player interfaces do not receive this slot.
void __cdecl finalize_background_interfaces_00539230() {
    visit_background_lists<3>();
}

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

__declspec(noinline) void __cdecl publish_interfaces_005389d0(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* incoming = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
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
    reinterpret_cast<StartupModelFields*>(model)->initialize_0053a460();
    if (startup_scalar_0074c6ec < 0.5f) startup_scalar_0074c6ec = 0.5f;
    if (startup_scalar_0074c6f0 < 0.5f) startup_scalar_0074c6f0 = 0.5f;
}
}
