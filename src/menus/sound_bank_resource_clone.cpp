#include "sound_bank_resource.h"

#if !defined(NR2003_SERVER_AUDIO)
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
#else

namespace nr2003::server {
using menus::SoundBankResource;
void* __cdecl create_sound_bank_resource_004ea4a0(void*, std::int32_t, std::uint32_t);

SoundBankResource* __fastcall clone_sound_bank_zero_004ec710(SoundBankResource* resource, void*) {
    const auto key = resource->key;
    return static_cast<SoundBankResource*>(create_sound_bank_resource_004ea4a0(resource->bank, 0, key));
}

SoundBankResource* __fastcall clone_sound_bank_one_004ec990(SoundBankResource* resource, void*) {
    const auto key = resource->key;
    return static_cast<SoundBankResource*>(create_sound_bank_resource_004ea4a0(resource->bank, 1, key));
}
}
#endif
