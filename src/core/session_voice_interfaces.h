#pragma once

#include "session_voice_decode.h"
#include "../menus/wave_voice_methods.h"

namespace nr2003::core {
using SessionSourceVoice = menus::WaveVoice;
void __fastcall dispose_source_mono_004f2e40(SessionSourceVoice*);
void __fastcall dispose_source_nonmono_004f24c0(SessionSourceVoice*);
SessionSourceVoice* __fastcall clone_source_mono_004f2e70(SessionSourceVoice*);
SessionSourceVoice* __fastcall clone_source_nonmono_004f24f0(SessionSourceVoice*);
void* __fastcall attach_source_mono_004f2f10(SessionSourceVoice*, void*, void*);
void* __fastcall attach_source_nonmono_004f2590(SessionSourceVoice*, void*, void*);
std::uint32_t __fastcall source_mono_length_004f2f30(SessionSourceVoice*);
std::uint32_t __fastcall source_nonmono_length_004f25b0(SessionSourceVoice*);
void __cdecl free_source_mono_004f2f70(SessionSourceVoice*, std::uint32_t);
void __cdecl free_source_nonmono_004f25f0(SessionSourceVoice*, std::uint32_t);
std::uint32_t __fastcall read_source_mono_004f2f90(SessionSourceVoice*, void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall read_source_nonmono_004f2610(SessionSourceVoice*, void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall skip_source_mono_004f2fd0(SessionSourceVoice*, void*, std::uint32_t);
std::uint32_t __fastcall skip_source_nonmono_004f2660(SessionSourceVoice*, void*, std::uint32_t);
void __fastcall seek_source_mono_004f3010(SessionSourceVoice*, void*, std::uint32_t);
void __fastcall seek_source_nonmono_004f26b0(SessionSourceVoice*, void*, std::uint32_t);
float __fastcall source_mono_position_004f3020(SessionSourceVoice*);
float __fastcall source_nonmono_position_004f26c0(SessionSourceVoice*);
std::uint32_t __fastcall source_mono_width_004f3030(SessionSourceVoice*);
std::uint32_t __fastcall source_nonmono_width_004f26d0(SessionSourceVoice*);
std::uint32_t __fastcall source_mono_format_004f3040(SessionSourceVoice*);
std::uint32_t __fastcall source_nonmono_format_004f26e0(SessionSourceVoice*);
bool __fastcall source_nonmono_stereo_004f26f0(SessionSourceVoice*);
SessionSourceVoice* __fastcall delete_source_mono_004f3050(SessionSourceVoice*, void*, std::uint32_t);
SessionSourceVoice* __fastcall delete_source_nonmono_004f2700(SessionSourceVoice*, void*, std::uint32_t);
void __fastcall dispose_source_5512_004f2750(SessionSourceVoice*);
SessionSourceVoice* __fastcall clone_source_5512_004f2780(SessionSourceVoice*);
void* __fastcall attach_source_5512_004f2820(SessionSourceVoice*, void*, void*);
std::uint32_t __fastcall source_5512_length_004f2840(SessionSourceVoice*);
void __cdecl free_source_5512_004f2880(SessionSourceVoice*, std::uint32_t);
std::uint32_t __fastcall read_source_5512_004f28a0(SessionSourceVoice*, void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall skip_source_5512_004f2d20(SessionSourceVoice*, void*, std::uint32_t);
void __fastcall seek_source_5512_004f2db0(SessionSourceVoice*, void*, std::uint32_t);
float __fastcall source_5512_position_004f2dc0(SessionSourceVoice*);
std::uint32_t __fastcall source_5512_width_004f2dd0(SessionSourceVoice*);
std::uint32_t __fastcall source_5512_format_004f2de0(SessionSourceVoice*);
SessionSourceVoice* __fastcall delete_source_5512_004f2df0(SessionSourceVoice*, void*, std::uint32_t);

}
