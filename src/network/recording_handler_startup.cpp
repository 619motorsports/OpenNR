#include "../platform/msvc_alias.h"
#include "recording_handler_startup.h"
#include "core/game_server_track_reset_startup.h"
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");
#pragma runtime_checks("", off)

namespace nr2003::network {
// Required code entrypoints: these are table call-site contracts, not recovered bodies.
void __cdecl recording_callback_005ab4e0(std::uint32_t);
void __cdecl recording_callback_005ac070(std::uint32_t);
void __cdecl recording_callback_005ac080(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_005ac9c0(std::uint32_t, std::uint32_t);
void __cdecl recording_callback_005ac9e0(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_005aca20(std::uint32_t, std::uint32_t);
void __cdecl recording_callback_005aca50(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_005acc30(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_005abf80(std::uint32_t, std::uint32_t);
void __cdecl recording_callback_005ac020(std::uint32_t, std::uint32_t);
void __cdecl recording_callback_005accd0(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_00583090(std::uint32_t, std::uint32_t);
void __cdecl recording_callback_005830d0(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_005b5760(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_00557750(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_005acd30(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_005934d0(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_005991e0(std::uint32_t, std::uint32_t);
void __cdecl recording_callback_00599250(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_005ace10(std::uint32_t, std::uint32_t);
void __cdecl recording_callback_005ace70(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_005866d0(std::uint32_t, std::uint32_t);
void __cdecl recording_callback_00586710(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_005aced0(std::uint32_t, std::uint32_t);
void __cdecl recording_callback_005acf10(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_005acf60(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_00524e40(std::uint32_t, std::uint32_t);
void __cdecl recording_callback_00524ec0(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_00508800(std::uint32_t);
void __cdecl recording_callback_00508810(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_00508830(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_00508850(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_00508870(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_00508930(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_005089a0(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_00508a10(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_00508ac0(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_00508ae0(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_00508b40(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl recording_callback_005acfc0(std::uint32_t, std::uint32_t);
void __cdecl recording_callback_005acfe0(std::uint32_t, std::uint32_t, void*, std::uint32_t);


// NR2003.exe 005AB250..005AB278, 41 original bytes.
__declspec(noinline) void __cdecl register_recorded_callbacks_005ab250(std::uint32_t kind,
    RecordedStepCallback begin, RecordedEventHandler event, RecordedStepCallback end) {
    const auto row = reinterpret_cast<std::uintptr_t>(recording_handler_table_00e6fab8) + kind * 36u;
    recording_word(reinterpret_cast<void*>(row + 20u)) = reinterpret_cast<std::uintptr_t>(begin);
    recording_word(reinterpret_cast<void*>(row + 24u)) = reinterpret_cast<std::uintptr_t>(event);
    recording_word(reinterpret_cast<void*>(row + 28u)) = reinterpret_cast<std::uintptr_t>(end);
}

// NR2003.exe 005AB280..005AB2BC, 61 original bytes.
__declspec(noinline) void __cdecl register_recorded_callbacks_005ab280(std::uint32_t kind,
    RecordedOneCallback reset, RecordedStepCallback begin, RecordedEventHandler event,
    RecordedStepCallback end, RecordedOneCallback release) {
    const auto row = reinterpret_cast<std::uintptr_t>(recording_handler_table_00e6fab8) + kind * 36u;
    recording_word(reinterpret_cast<void*>(row + 16u)) = reinterpret_cast<std::uintptr_t>(reset);
    recording_word(reinterpret_cast<void*>(row + 20u)) = reinterpret_cast<std::uintptr_t>(begin);
    recording_word(reinterpret_cast<void*>(row + 24u)) = reinterpret_cast<std::uintptr_t>(event);
    recording_word(reinterpret_cast<void*>(row + 28u)) = reinterpret_cast<std::uintptr_t>(end);
    recording_word(reinterpret_cast<void*>(row + 32u)) = reinterpret_cast<std::uintptr_t>(release);
}

// NR2003.exe 005AB2C0..005AB324, 101 original bytes.
__declspec(noinline) void __cdecl register_recorded_callbacks_005ab2c0(std::uint32_t kind,
    RecordedOneCallback zero, RecordedOneCallback one, RecordedOneCallback two,
    RecordedOneCallback three, RecordedOneCallback four, RecordedStepCallback begin,
    RecordedEventHandler event, RecordedStepCallback end, RecordedOneCallback release) {
    const auto row = reinterpret_cast<std::uintptr_t>(recording_handler_table_00e6fab8) + kind * 36u;
    recording_word(reinterpret_cast<void*>(row)) = reinterpret_cast<std::uintptr_t>(zero);
    recording_word(reinterpret_cast<void*>(row + 4u)) = reinterpret_cast<std::uintptr_t>(one);
    recording_word(reinterpret_cast<void*>(row + 8u)) = reinterpret_cast<std::uintptr_t>(two);
    recording_word(reinterpret_cast<void*>(row + 12u)) = reinterpret_cast<std::uintptr_t>(three);
    recording_word(reinterpret_cast<void*>(row + 16u)) = reinterpret_cast<std::uintptr_t>(four);
    recording_word(reinterpret_cast<void*>(row + 20u)) = reinterpret_cast<std::uintptr_t>(begin);
    recording_word(reinterpret_cast<void*>(row + 24u)) = reinterpret_cast<std::uintptr_t>(event);
    recording_word(reinterpret_cast<void*>(row + 28u)) = reinterpret_cast<std::uintptr_t>(end);
    recording_word(reinterpret_cast<void*>(row + 32u)) = reinterpret_cast<std::uintptr_t>(release);
}

// NR2003.exe 005AB330..005AB346, 23 original bytes.
__declspec(noinline) void __cdecl register_recorded_event_005ab330(std::uint32_t kind, RecordedEventHandler event) {
    register_recorded_callbacks_005ab250(kind, nullptr, event, nullptr);
}

// NR2003.exe 005AB220, original C3 callback entry; it deliberately reads no argument.
__declspec(noinline) void __cdecl default_recorded_event_005ab220(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
}

// NR2003.exe 005AB360..005AB383, 36 original bytes.
__declspec(noinline) void __cdecl dispatch_recorded_column_zero_005ab360() {
    auto cell = reinterpret_cast<std::uintptr_t>(recording_handler_table_00e6fab8);
    for (std::uint32_t kind = 0; kind != 256; ++kind) {
        const auto target = recording_word(reinterpret_cast<void*>(cell));
        if (target != 0) reinterpret_cast<RecordedOneCallback>(target)(kind);
        cell += 36u;
    }
}

// NR2003.exe 005AB390..005AB3B3, 36 original bytes.
__declspec(noinline) void __cdecl dispatch_recorded_column_one_005ab390() {
    auto cell = reinterpret_cast<std::uintptr_t>(recording_handler_table_00e6fab8) + 4u;
    for (std::uint32_t kind = 0; kind != 256; ++kind) {
        const auto target = recording_word(reinterpret_cast<void*>(cell));
        if (target != 0) reinterpret_cast<RecordedOneCallback>(target)(kind);
        cell += 36u;
    }
}

// NR2003.exe 005AAEF0..005AB210, 801 original bytes.
__declspec(noinline) void __cdecl initialize_recorded_handlers_005aaef0() {
    const auto base = reinterpret_cast<std::uintptr_t>(recording_handler_table_00e6fab8);
    for (std::uint32_t index = 0; index != 0x900; ++index)
        recording_word(reinterpret_cast<void*>(base + index * 4u)) = 0;
    for (std::uint32_t kind = 0; kind != 255; ++kind)
        register_recorded_event_005ab330(kind, default_recorded_event_005ab220);
    register_recorded_callbacks_005ab2c0(1, recording_callback_005ab4e0, nullptr, nullptr, nullptr,
        recording_callback_005ac070, nullptr, recording_callback_005ac080, nullptr, nullptr);
    core::initialize_track_reset_descriptor_005bea40(recording_descriptor_00e7325c, 16.0f, 1.57079637f, 10, 1);
    core::initialize_track_reset_descriptor_005bea40(recording_descriptor_00e733cc, 16.0f, 3.14159274f, 10, 1);
    core::initialize_track_reset_descriptor_005bea40(recording_descriptor_00e73240, 1024.0f, 50.0f, 12, 0);
    core::initialize_track_reset_descriptor_005bea40(recording_descriptor_00e7336c, 512.0f, 300.0f, 20, 1);
    core::initialize_track_reset_descriptor_005bea40(recording_descriptor_00e733e8, 16.0f, 32000.0f, 10, 0);
    core::initialize_track_reset_descriptor_005bea40(recording_descriptor_00e73404, 128.0f, 0.52359879f, 7, 1);
    core::initialize_track_reset_descriptor_005bea40(recording_descriptor_00e73430, 256.0f, 0.3f, 7, 1);
    core::initialize_track_reset_descriptor_005bea40(recording_descriptor_00e733b4, 256.0f, 0.62831855f, 7, 1);
    register_recorded_callbacks_005ab250(0x11, recording_callback_005ac9c0, recording_callback_005ac9e0, nullptr);
    register_recorded_callbacks_005ab250(0x20, recording_callback_005aca20, recording_callback_005aca50, nullptr);
    register_recorded_event_005ab330(2, recording_callback_005acc30);
    register_recorded_callbacks_005ab250(3, recording_callback_005abf80, recording_callback_005abfa0, recording_callback_005ac020);
    register_recorded_event_005ab330(4, recording_callback_005accd0);
    register_recorded_callbacks_005ab250(5, recording_callback_00583090, recording_callback_005830d0, nullptr);
    register_recorded_event_005ab330(14, recording_callback_005b5760);
    register_recorded_event_005ab330(6, recording_callback_00557750);
    register_recorded_event_005ab330(8, recording_callback_005acd30);
    register_recorded_event_005ab330(18, recording_callback_005934d0);
    register_recorded_callbacks_005ab250(9, recording_callback_005991e0, recording_callback_00599250, nullptr);
    register_recorded_callbacks_005ab250(10, recording_callback_005ace10, recording_callback_005ace70, nullptr);
    register_recorded_callbacks_005ab250(11, recording_callback_005866d0, recording_callback_00586710, nullptr);
    register_recorded_callbacks_005ab250(12, recording_callback_005aced0, recording_callback_005acf10, nullptr);
    register_recorded_event_005ab330(13, recording_callback_005acf60);
    register_recorded_callbacks_005ab250(16, recording_callback_00524e40, recording_callback_00524ec0, nullptr);
    register_recorded_callbacks_005ab280(19, recording_callback_00508800, nullptr, recording_callback_00508810, nullptr, nullptr);
    register_recorded_event_005ab330(20, recording_callback_00508830);
    register_recorded_event_005ab330(21, recording_callback_00508850);
    register_recorded_event_005ab330(22, recording_callback_00508870);
    register_recorded_event_005ab330(23, recording_callback_00508930);
    register_recorded_event_005ab330(24, recording_callback_005089a0);
    register_recorded_event_005ab330(25, recording_callback_00508a10);
    register_recorded_event_005ab330(26, recording_callback_00508ac0);
    register_recorded_event_005ab330(27, recording_callback_00508ae0);
    register_recorded_event_005ab330(28, recording_callback_00508b40);
    register_recorded_event_005ab330(100, default_recorded_event_005ab220);
    register_recorded_event_005ab330(101, default_recorded_event_005ab220);
    register_recorded_event_005ab330(102, default_recorded_event_005ab220);
    register_recorded_event_005ab330(103, default_recorded_event_005ab220);
    register_recorded_event_005ab330(104, default_recorded_event_005ab220);
    register_recorded_event_005ab330(105, default_recorded_event_005ab220);
    register_recorded_event_005ab330(116, default_recorded_event_005ab220);
    register_recorded_event_005ab330(117, default_recorded_event_005ab220);
    register_recorded_callbacks_005ab250(125, recording_callback_005acfc0, recording_callback_005acfe0, nullptr);
}
}
