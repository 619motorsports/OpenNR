#pragma once
#include "../platform/msvc_alias.h"

#include "sound_bank_resource.h"
#include "sound_curves.h"

namespace nr2003::menus {

struct SoundBankParent {
    void** table;
    SoundBankResource* volatile owner;
    SoundBankResource* volatile children[4];
    volatile std::int32_t childCount;
    volatile std::uint32_t mode;
    std::uint32_t firstFrames;
    std::uint32_t secondFrames;
    volatile double lastTransition;
};
NR_ASSERT_LAYOUT_32((sizeof(SoundBankParent) == 0x30 && offsetof(SoundBankParent, mode) == 0x1c &&
              offsetof(SoundBankParent, lastTransition) == 0x28), "");

extern const std::uint32_t sound_bank_weight_epsilon_006ea480;
extern std::uint8_t sound_bank_clock_00a6c238[];

std::uint8_t __fastcall evaluate_sound_buffer_curve_004e9ce0(
    SoundBuffer*, void*, SoundCurvePoint*, std::uint32_t inputBits, std::uint32_t options);
double __cdecl sound_bank_time_004eebf0();
void __fastcall transition_sound_bank_parent_004f02d0(void*, void*, std::uint32_t, double);
void __fastcall transition_sound_bank_children_004eaea0(SoundBankResource*, void*, std::uint32_t, std::uint32_t);

}

namespace nr2003::server {
std::uint8_t __fastcall evaluate_sound_buffer_curve_004e97f0(
    menus::SoundBuffer*, void*, menus::SoundCurvePoint*, std::uint32_t inputBits, std::uint32_t options);
double __cdecl sound_bank_time_004ee700();
void __fastcall transition_sound_bank_parent_004efde0(void*, void*, std::uint32_t, double);
void __fastcall transition_sound_bank_children_004ea9b0(
    menus::SoundBankResource*, void*, std::uint32_t, std::uint32_t);
}
