#pragma once
#include "menus/sound_bank_resource.h"
#include "core/parent_record_pool_publish.h"

namespace nr2003::menus {
struct SoundBankParent;
extern void* const model_bank_parent_table_006f3a28[1];
bool __cdecl select_model_sound_banks_004eaa60(SoundBankResource**, std::int32_t, std::int32_t);
void __fastcall activate_model_sound_bank_004eabf0(SoundBankResource*, void*);
void __fastcall attach_model_sound_bank_004eac10(SoundBankResource*, void*, SoundBankParent*);
void __fastcall update_model_sound_bank_004eac30(SoundBankResource*, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
SoundBankParent* __cdecl create_model_bank_parent_004f01d0(SoundBankResource*);
SoundBankParent* __fastcall initialize_model_bank_parent_004f01f0(SoundBankParent*, void*, SoundBankResource*);
void __fastcall destroy_model_bank_parent_004f0220(SoundBankParent*, void*);
void __fastcall append_model_bank_parent_child_004f0250(SoundBankParent*, void*, SoundBankResource*);
SoundBankParent* __cdecl allocate_model_bank_parent_004f04f0(std::uint32_t);
SoundBankParent* __fastcall delete_model_bank_parent_004f0530(SoundBankParent*, void*, std::uint32_t);
std::int32_t __cdecl start_model_bank_parent_pool_004f0130();
void __cdecl initialize_model_bank_parent_pool_004f0140();
std::int32_t __cdecl register_model_bank_parent_exit_004f0190();
void __cdecl finalize_model_bank_parent_pool_004f01a0();
void __cdecl publish_model_bank_parent_pool_004f01b0();
}
namespace nr2003::core {
extern const std::uint8_t track_child_update_power_scale_006ed740[];
}

namespace nr2003::server {
bool __cdecl select_model_sound_banks_004ea570(menus::SoundBankResource**, std::int32_t, std::int32_t);
void __fastcall activate_model_sound_bank_004ea700(menus::SoundBankResource*, void*);
void __fastcall attach_model_sound_bank_004ea720(menus::SoundBankResource*, void*, menus::SoundBankParent*);
void __fastcall update_model_sound_bank_004ea740(menus::SoundBankResource*, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
menus::SoundBankParent* __cdecl create_model_bank_parent_004efce0(menus::SoundBankResource*);
void __fastcall append_model_bank_parent_child_004efd60(menus::SoundBankParent*, void*, menus::SoundBankResource*);
}
