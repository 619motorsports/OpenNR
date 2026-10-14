#include "audio_backend_two.h"

namespace nr2003::menus {

std::uint8_t __cdecl set_backend_two_format_004f41b0(IDirectSoundBuffer* buffer,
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

std::uint8_t __cdecl open_backend_two_004f3fa0(HWND window, std::uint32_t tag,
    std::uint32_t channels, std::uint32_t rate, std::uint32_t bits) {
    if (backend_two_sound_00acc9a8 && backend_two_primary_00acc9ac) return 1;
    IDirectSound* sound = nullptr;
    if (create_direct_sound_0061bb40(nullptr, &sound, nullptr) < 0) return 0;
    DSCAPS caps{};
    caps.dwSize = sizeof(caps);
    if (sound->GetCaps(&caps) >= 0 && !(caps.dwFlags & 0x20) && sound->SetCooperativeLevel(window, 2) >= 0) {
        DSBUFFERDESC description{};
        description.dwSize = sizeof(description);
        description.dwFlags = 0x91;
        IDirectSoundBuffer* primary = nullptr;
        if (sound->CreateSoundBuffer(&description, &primary, nullptr) >= 0) {
            set_backend_two_format_004f41b0(primary, static_cast<std::uint16_t>(tag),
                static_cast<std::uint16_t>(channels), rate, static_cast<std::uint16_t>(bits));
            if (primary->Play(0, 0, 1) >= 0) {
                backend_two_primary_00acc9ac = primary;
                backend_two_sound_00acc9a8 = sound;
                if (!caps.dwMinSecondarySampleRate) caps.dwMinSecondarySampleRate = 6000;
                if (!caps.dwMaxSecondarySampleRate) caps.dwMaxSecondarySampleRate = 100000;
                set_audio_rate_limits_006c3b10(caps.dwMinSecondarySampleRate, caps.dwMaxSecondarySampleRate);
                primary->QueryInterface(listener_iid_006fb200, reinterpret_cast<void**>(&backend_two_listener_00acc9b0));
                backend_two_listener_00acc9b0->SetRolloffFactor(0.5f, 0);
                return 1;
            }
            primary->Release();
        }
    }
    sound->Release();
    return 0;
}

void __cdecl close_backend_two_004f4150() {
    if (backend_two_listener_00acc9b0) {
        backend_two_listener_00acc9b0->Release();
        backend_two_listener_00acc9b0 = nullptr;
    }
    if (backend_two_primary_00acc9ac) {
        backend_two_primary_00acc9ac->Stop();
        backend_two_primary_00acc9ac->Release();
        backend_two_primary_00acc9ac = nullptr;
    }
    if (backend_two_sound_00acc9a8) {
        backend_two_sound_00acc9a8->Release();
        backend_two_sound_00acc9a8 = nullptr;
    }
}

}
