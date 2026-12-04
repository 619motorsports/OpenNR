#include "audio_tick.h"
#include <intrin.h>

namespace nr2003::menus {

void __fastcall retain_audio_voice_reference_00483be0(void** slot) {
    auto* value = *static_cast<void* volatile*>(slot);
    if (value) _InterlockedIncrement(reinterpret_cast<volatile long*>(value) + 1);
}

void __fastcall retain_audio_root_reference_004f0120(void** slot) {
    auto* value = *static_cast<void* volatile*>(slot);
    if (value) _InterlockedIncrement(reinterpret_cast<volatile long*>(value) + 1);
}

void __fastcall release_audio_root_reference_004f0080(void** slot) {
    auto* value = *static_cast<void* volatile*>(slot);
    if (value && _InterlockedDecrement(reinterpret_cast<volatile long*>(value) + 1) == 0) {
        using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
        auto* method = (*reinterpret_cast<void***>(value))[0];
        reinterpret_cast<Destroy>(method)(value, nullptr, 1);
    }
}

void** __fastcall assign_audio_voice_reference_004f0000(void** slot, void*, void* const* input) {
    auto* next = *static_cast<void* const volatile*>(input);
    auto* old = *static_cast<void* volatile*>(slot);
    if (old != next) {
        if (next) _InterlockedIncrement(reinterpret_cast<volatile long*>(next) + 1);
        *static_cast<void* volatile*>(slot) = next;
        if (old && _InterlockedDecrement(reinterpret_cast<volatile long*>(old) + 1) == 0) {
            using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
            auto* method = (*reinterpret_cast<void***>(old))[0];
            reinterpret_cast<Destroy>(method)(old, nullptr, 1);
        }
    }
    return slot;
}

void** __fastcall initialize_audio_voice_reference_004effe0(void** slot, void*, void* value) {
    *static_cast<void* volatile*>(slot) = value;
    if (value) _InterlockedIncrement(reinterpret_cast<volatile long*>(value) + 1);
    return slot;
}

void** __fastcall initialize_audio_priority_reference_004f3be0(void** slot, void*, void* const* input) {
    auto* value = *static_cast<void* const volatile*>(input);
    *static_cast<void* volatile*>(slot) = value;
    if (value) _InterlockedIncrement(reinterpret_cast<volatile long*>(value) + 1);
    return slot;
}

void** __fastcall store_audio_priority_cursor_004f3b30(void* value, void*, void** output) {
    *static_cast<void* volatile*>(output) = value;
    return output;
}

}
