#include "audio_buffer_layout.h"

namespace nr2003::menus {

std::uint8_t __fastcall attach_audio_buffer_voice_006c4650(void* storage, void*, void** input) {
    auto* buffer = static_cast<volatile AudioBuffer*>(storage);
    if (buffer->voice) {
        auto** table = buffer->table;
        using Detach = void (__fastcall*)(void*);
        reinterpret_cast<Detach>(table[2])(storage);
    }
    auto* old = static_cast<std::uint8_t*>(buffer->voice);
    auto* next = *static_cast<void* const volatile*>(input);
    if (old != next) {
        if (old) {
            auto* count = reinterpret_cast<volatile std::uint32_t*>(old + 4);
            const auto remaining = *count - 1;
            *count = remaining;
            if (!remaining) {
                auto** table = *reinterpret_cast<void** const volatile*>(old);
                using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
                reinterpret_cast<Destroy>(table[0])(old, nullptr, 1);
            }
        }
        buffer->voice = next;
        if (next) {
            auto* count = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(next) + 4);
            *count = *count + 1;
        }
    }
    return 1;
}

void __fastcall detach_audio_buffer_voice_006c46a0(void* storage) {
    auto* buffer = static_cast<volatile AudioBuffer*>(storage);
    auto* voice = static_cast<std::uint8_t*>(buffer->voice);
    if (voice) {
        auto* count = reinterpret_cast<volatile std::uint32_t*>(voice + 4);
        const auto remaining = *count - 1;
        *count = remaining;
        if (!remaining) {
            auto** table = *reinterpret_cast<void** const volatile*>(voice);
            using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
            reinterpret_cast<Destroy>(table[0])(voice, nullptr, 1);
        }
        buffer->voice = nullptr;
    }
}

}

namespace nr2003::server {

// 006C4160 and 006C41B0 are byte-identical to the Main leaves.
std::uint8_t __fastcall attach_audio_buffer_voice_006c4160(menus::AudioBuffer* buffer, void*, void** voice) {
    return menus::attach_audio_buffer_voice_006c4650(buffer, nullptr, voice);
}

void __fastcall detach_audio_buffer_voice_006c41b0(menus::AudioBuffer* buffer) {
    menus::detach_audio_buffer_voice_006c46a0(buffer);
}

}
