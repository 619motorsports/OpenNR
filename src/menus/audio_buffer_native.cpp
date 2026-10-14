#include "audio_buffer_layout.h"
#include "../network/socket_service.h"

namespace nr2003::menus {

void __fastcall open_native_audio_buffer_006c3ca0(void* storage, void*, std::uint8_t start, std::uint8_t spatial) {
    auto* buffer = static_cast<AudioBuffer*>(storage);
    auto* device = buffer->device;
    buffer->cursor = 0;
    buffer->flag_3b = 0;
    if (!device) return;
    WAVEFORMATEX format{};
    format.wFormatTag = 1;
    format.nChannels = static_cast<WORD>(2 - (spatial != 0));
    format.nSamplesPerSec = 22050;
    format.wBitsPerSample = 16;
    format.nBlockAlign = static_cast<WORD>((format.nChannels * 16) / 8);
    buffer->channels = format.nChannels;
    format.nAvgBytesPerSec = format.nBlockAlign * 22050;
    DSBUFFERDESC descriptor{};
    descriptor.dwSize = 36;
    descriptor.dwFlags = 0x100a0;
    if (!spatial || buffer->mode == 1) descriptor.dwFlags = 0x100e0;
    else if (buffer->mode == 2) descriptor.dwFlags = 0x300b0;
    const auto channels = static_cast<std::uint32_t>(format.nChannels);
    const auto rate = static_cast<std::uint32_t>(nr2003::network::task_rate_005f7c50());
    const auto bytes = (buffer->ticks * channels * 44100 / rate + 1) & ~(channels * 2 - 1);
    descriptor.dwBufferBytes = bytes;
    descriptor.lpwfxFormat = &format;
    if (device->CreateSoundBuffer(&descriptor, &buffer->native, nullptr) < 0) return;
    using SetScalar = std::uint8_t (__fastcall*)(void*, void*, float);
    if (buffer->looping) {
        auto** table = *reinterpret_cast<void** const volatile*>(buffer);
        reinterpret_cast<SetScalar>(table[8])(buffer, nullptr, 0);
        buffer->volume = 0;
    }
    const auto gain = buffer->gain;
    auto** table = *reinterpret_cast<void** const volatile*>(buffer);
    reinterpret_cast<SetScalar>(table[14])(buffer, nullptr, gain);
    buffer->bytes = bytes;
    if (start) {
        auto* native = buffer->native;
        void* blocks[2];
        DWORD sizes[2];
        auto result = native->Lock(0, bytes, &blocks[0], &sizes[0], &blocks[1], &sizes[1], 0);
        if (result == static_cast<HRESULT>(0x88780096)) {
            native->Restore();
            result = native->Lock(0, bytes, &blocks[0], &sizes[0], &blocks[1], &sizes[1], 0);
        }
        if (result >= 0) {
            for (std::uint32_t index = 0; index < 2; ++index) {
                if (blocks[index] && sizes[index]) zero_audio_words_004ed030(blocks[index], sizes[index] >> 1);
            }
            native->Unlock(blocks[0], sizes[0], blocks[1], sizes[1]);
        }
    }
    if (spatial && buffer->mode == 2) {
        buffer->native->QueryInterface(spatial_buffer_iid_006fb1f0, reinterpret_cast<void**>(&buffer->spatial));
    }
    if (start) buffer->native->Play(0, 0, 1);
}

}
