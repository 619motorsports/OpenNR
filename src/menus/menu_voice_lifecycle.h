#pragma once

#include "layout_controls.h"
#include "../network/session_reference_pool_publish.h"

namespace nr2003::menus {
extern void* const menu_voice_table_006f3a30[1];
extern void* const menu_voice_base_table_006f3a34[1];

void* __fastcall construct_menu_voice_004f05f0(void*, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void** __fastcall create_menu_voice_holder_004ed0d0(void**, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void* __cdecl allocate_menu_voice_004f0710(std::uint32_t);
void* __cdecl recycle_menu_voice_004f0730(void*, std::uint32_t);
std::uint32_t __fastcall set_menu_voice_gain_004f0790(void*, void*, std::uint32_t);
void __fastcall dispose_menu_voice_004f06f0(void*, void*);
void* __fastcall delete_menu_voice_004f0ab0(void*, void*, std::uint32_t);
void* __fastcall delete_menu_voice_base_004f0ae0(void*, void*, std::uint32_t);
std::uint32_t __fastcall play_menu_resource_sound_00619cc0(void*, void*, std::uint32_t);
std::int32_t __cdecl start_menu_voice_pool_004f0550();
void __cdecl initialize_menu_voice_pool_004f0560();
std::int32_t __cdecl register_menu_voice_pool_exit_004f05b0();
void __cdecl finalize_menu_voice_pool_004f05c0();
void __cdecl publish_menu_voice_pool_004f05d0();
}
