#include "../platform/msvc_alias.h"
#include "sound_bank_playback_control.h"

NR_ASSERT_X87_80();

namespace nr2003 {
namespace {
using menus::SoundBankParent;

template<auto Transition>
void change_sound_bank_parent(SoundBankParent& parent, std::uint32_t requested, double now) {
    const auto previous = parent.mode;
    if (requested > 3) return;
    if (requested < 2) {
        if (requested == previous) return;
        if (!(now < 0.0) &&
            !(now > static_cast<long double>(parent.lastTransition) + 0.5L)) return;
        parent.lastTransition = now;
        parent.mode = requested;
    } else {
        parent.mode = requested;
        parent.lastTransition = -1000.0;
    }

    if (auto* owner = parent.owner) Transition(owner, nullptr, previous, parent.mode);
    const auto count = parent.childCount;
    if (count > 0) {
        const auto mode = parent.mode;
        for (std::int32_t index = 0; index < count; ++index)
            Transition(parent.children[index], nullptr, previous, mode);
    }
}
}

#if !defined(NR2003_SERVER_AUDIO)
namespace menus {
void __fastcall transition_sound_bank_parent_004f02d0(void* parent, void*, std::uint32_t mode, double now) {
    change_sound_bank_parent<transition_sound_bank_children_004eaea0>(
        *static_cast<SoundBankParent*>(parent), mode, now);
}
}

#else
namespace server {
void __fastcall transition_sound_bank_parent_004efde0(void* parent, void*, std::uint32_t mode, double now) {
    change_sound_bank_parent<transition_sound_bank_children_004ea9b0>(
        *static_cast<SoundBankParent*>(parent), mode, now);
}
}
#endif
}
