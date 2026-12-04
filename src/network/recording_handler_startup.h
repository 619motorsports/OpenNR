#pragma once
#include "recording_playback.h"

namespace nr2003::network {
// The native clear interval is not a recovered containing-class extent.
extern std::uint8_t recording_handler_table_00e6fab8[];
using RecordedOneCallback = void (__cdecl*)(std::uint32_t);
using RecordedStepCallback = void (__cdecl*)(std::uint32_t, std::uint32_t);

void __cdecl initialize_recorded_handlers_005aaef0();
void __cdecl default_recorded_event_005ab220(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl register_recorded_callbacks_005ab250(std::uint32_t, RecordedStepCallback, RecordedEventHandler, RecordedStepCallback);
void __cdecl register_recorded_callbacks_005ab280(std::uint32_t, RecordedOneCallback, RecordedStepCallback,
    RecordedEventHandler, RecordedStepCallback, RecordedOneCallback);
void __cdecl register_recorded_callbacks_005ab2c0(std::uint32_t, RecordedOneCallback, RecordedOneCallback,
    RecordedOneCallback, RecordedOneCallback, RecordedOneCallback, RecordedStepCallback,
    RecordedEventHandler, RecordedStepCallback, RecordedOneCallback);
void __cdecl register_recorded_event_005ab330(std::uint32_t, RecordedEventHandler);
void __cdecl dispatch_recorded_column_zero_005ab360();
void __cdecl dispatch_recorded_column_one_005ab390();
void __cdecl recording_callback_005abfa0(std::uint32_t, std::uint32_t, void*, std::uint32_t);
void __cdecl start_recorded_sound_pool_00557380();
std::uint32_t __cdecl play_recorded_sound_00557480(std::uint32_t, const void*, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);

extern std::uint8_t recording_descriptor_00e7325c[];
extern std::uint8_t recording_descriptor_00e733cc[];
extern std::uint8_t recording_descriptor_00e73240[];
extern std::uint8_t recording_descriptor_00e7336c[];
extern std::uint8_t recording_descriptor_00e733e8[];
extern std::uint8_t recording_descriptor_00e73404[];
extern std::uint8_t recording_descriptor_00e73430[];
extern std::uint8_t recording_descriptor_00e733b4[];
}
