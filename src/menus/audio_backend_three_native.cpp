#include "audio_backend_three.h"

namespace nr2003::menus {

std::uint8_t __cdecl set_backend_three_format_004f4950(IDirectSoundBuffer* buffer,
    std::uint16_t tag, std::uint16_t channels, std::uint32_t rate, std::uint16_t bits) {
    if (!buffer) return 0;
    WAVEFORMATEX format{};
    format.wFormatTag = tag;
    format.nChannels = channels;
    format.wBitsPerSample = bits;
    const auto product = static_cast<std::int32_t>(static_cast<std::uint32_t>(channels) * bits);
    format.nBlockAlign = static_cast<std::uint16_t>(product / 8);
    format.nSamplesPerSec = rate;
    format.nAvgBytesPerSec = static_cast<std::uint32_t>(format.nBlockAlign) * rate;
    return buffer->SetFormat(&format) >= 0;
}

std::uint8_t __cdecl open_backend_three_004f4700(HWND window, std::uint32_t tag,
    std::uint32_t channels, std::uint32_t rate, std::uint32_t bits) {
    auto& global_sound = *static_cast<IDirectSound* volatile*>(&backend_three_sound_00acc9d8);
    auto& global_primary = *static_cast<IDirectSoundBuffer* volatile*>(&backend_three_primary_00acc9dc);
    auto& global_listener = *static_cast<IDirectSound3DListener* volatile*>(&backend_three_listener_00acc9e0);
    if (global_sound && global_primary) return 1;
    IDirectSound* volatile sound = nullptr;
    ::CoInitialize(nullptr);
    auto creation_result = ::CoCreateInstance(backend_three_class_006faae0, nullptr, 1,
        direct_sound_iid_006fb220, reinterpret_cast<void**>(const_cast<IDirectSound**>(&sound)));
    if (creation_result < 0) {
        creation_result = ::CoCreateInstance(backend_three_fallback_class_006fb240, nullptr, 1,
            direct_sound_iid_006fb220, reinterpret_cast<void**>(const_cast<IDirectSound**>(&sound)));
        if (creation_result < 0) return 0;
    }
    if (sound->Initialize(nullptr) != 0) {
        sound->Release();
        return 0;
    }
    if (creation_result < 0) return 0;
    DSCAPS caps{};
    caps.dwSize = sizeof(caps);
    if (sound->GetCaps(&caps) >= 0 && !(caps.dwFlags & 0x20) && sound->SetCooperativeLevel(window, 2) >= 0) {
        struct LegacyDescription {
            DWORD dwSize;
            DWORD dwFlags;
            DWORD dwBufferBytes;
            DWORD dwReserved;
            WAVEFORMATEX* lpwfxFormat;
        };
        static_assert(sizeof(LegacyDescription) == 20);
        LegacyDescription description{};
        description.dwSize = sizeof(description);
        description.dwFlags = 0x91;
        IDirectSoundBuffer* volatile primary = nullptr;
        if (sound->CreateSoundBuffer(reinterpret_cast<const DSBUFFERDESC*>(&description),
            const_cast<IDirectSoundBuffer**>(&primary), nullptr) >= 0) {
            set_backend_three_format_004f4950(primary, static_cast<std::uint16_t>(tag),
                static_cast<std::uint16_t>(channels), rate, static_cast<std::uint16_t>(bits));
            if (primary->Play(0, 0, 1) >= 0) {
                global_primary = primary;
                const auto minimum = caps.dwMinSecondarySampleRate;
                global_sound = sound;
                if (!minimum) caps.dwMinSecondarySampleRate = 6000;
                if (!caps.dwMaxSecondarySampleRate) caps.dwMaxSecondarySampleRate = 100000;
                set_audio_rate_limits_006c3b10(caps.dwMinSecondarySampleRate, caps.dwMaxSecondarySampleRate);
                primary->QueryInterface(listener_iid_006fb200, reinterpret_cast<void**>(&backend_three_listener_00acc9e0));
                global_listener->SetRolloffFactor(0.5f, 0);
                return 1;
            }
            primary->Release();
        }
    }
    sound->Release();
    return 0;
}

void __cdecl close_backend_three_004f48f0() {
    auto& listener = *static_cast<IDirectSound3DListener* volatile*>(&backend_three_listener_00acc9e0);
    auto& primary = *static_cast<IDirectSoundBuffer* volatile*>(&backend_three_primary_00acc9dc);
    auto& sound = *static_cast<IDirectSound* volatile*>(&backend_three_sound_00acc9d8);
    auto* listener_receiver = listener;
    if (listener_receiver) {
        listener_receiver->Release();
        listener = nullptr;
    }
    auto* primary_receiver = primary;
    if (primary_receiver) {
        primary_receiver->Stop();
        primary->Release();
        primary = nullptr;
    }
    auto* sound_receiver = sound;
    if (sound_receiver) {
        sound_receiver->Release();
        sound = nullptr;
    }
    ::CoUninitialize();
}

}
