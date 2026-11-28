#include "audio_buffer_layout.h"

namespace nr2003::menus {

std::uint8_t __fastcall set_audio_buffer_volume_006c3ff0(void* storage, void*, float volume) {
    auto* native = static_cast<volatile AudioBuffer*>(storage)->native;
    HRESULT result = 0;
    if (native) {
        auto** table = *reinterpret_cast<void** const volatile*>(native);
        const auto converted = convert_audio_volume_006c3b70(volume);
        using SetVolume = HRESULT (__stdcall*)(IDirectSoundBuffer*, LONG);
        result = reinterpret_cast<SetVolume>(table[15])(native, converted);
    }
    return result >= 0;
}

std::uint8_t __fastcall set_audio_buffer_rate_006c4020(void* storage, void*, float rate) {
    auto* native = static_cast<volatile AudioBuffer*>(storage)->native;
    HRESULT result = 0;
    if (native) {
        auto** table = *reinterpret_cast<void** const volatile*>(native);
        const auto converted = convert_audio_rate_006c3b30(rate);
        using SetFrequency = HRESULT (__stdcall*)(IDirectSoundBuffer*, DWORD);
        result = reinterpret_cast<SetFrequency>(table[17])(native, converted);
    }
    return result >= 0;
}

std::uint8_t __fastcall set_audio_buffer_pan_006c4050(void* storage, void*, float pan) {
    auto* native = static_cast<volatile AudioBuffer*>(storage)->native;
    HRESULT result = 0;
    if (native) {
        auto** table = *reinterpret_cast<void** const volatile*>(native);
        const auto converted = convert_audio_pan_006c3bb0(pan);
        using SetPan = HRESULT (__stdcall*)(IDirectSoundBuffer*, LONG);
        result = reinterpret_cast<SetPan>(table[16])(native, converted);
    }
    return result >= 0;
}

}

namespace nr2003::server {

// 006C3B00 shares Main's volume conversion and DirectSound slot.
std::uint8_t __fastcall set_audio_buffer_volume_006c3b00(menus::AudioBuffer* buffer, void*, float volume) {
    return menus::set_audio_buffer_volume_006c3ff0(buffer, nullptr, volume);
}

// 006C3B60 uses the same clamp, scale and DirectSound slot as Main.
std::uint8_t __fastcall set_audio_buffer_pan_006c3b60(menus::AudioBuffer* buffer, void*, float pan) {
    return menus::set_audio_buffer_pan_006c4050(buffer, nullptr, pan);
}

}
