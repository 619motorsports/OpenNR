#pragma once

#include "sound_dispatch_voice.h"
#include "../graphics/startup_graphics_options.h"

namespace nr2003::menus {

extern std::uint8_t sound_dispatch_profile_008a3940[];
extern char streaming_profile_description_00733528[];
extern char streaming_profile_key_00733568[];
extern char streaming_profile_section_00733578[];

std::int32_t __cdecl start_streaming_profile_00452ef0();
void __cdecl initialize_streaming_profile_00452f00();
std::int32_t __cdecl register_streaming_profile_exit_00452f50();
void __cdecl dispose_streaming_profile_00452f60();
std::int32_t __cdecl start_streaming_source_00452f70();
void __cdecl initialize_streaming_source_00452f80();
std::int32_t __cdecl register_streaming_source_exit_00452fa0();
void __cdecl dispose_streaming_source_00452fb0();
void* __fastcall construct_buffered_stream_source_005cfdf8(void*, void*, std::uint32_t, bool, bool);
void __fastcall destroy_buffered_stream_source_005cfdfe(void*);

}
