#include "sound_bank_resource.h"

namespace nr2003::menus {

SoundBankResource* __fastcall clone_sound_bank_zero_004ecc00(SoundBankResource* resource, void*) {
    const auto key = resource->key;
    auto* bank = resource->bank;
    return static_cast<SoundBankResource*>(create_sound_bank_resource_004ea990(bank, 0, key));
}

SoundBankResource* __fastcall clone_sound_bank_one_004ece80(SoundBankResource* resource, void*) {
    const auto key = resource->key;
    auto* bank = resource->bank;
    return static_cast<SoundBankResource*>(create_sound_bank_resource_004ea990(bank, 1, key));
}

}
