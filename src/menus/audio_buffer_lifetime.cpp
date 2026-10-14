#include "audio_buffer_layout.h"

namespace nr2003::menus {

void __fastcall dispose_audio_buffer_base_006c4630(void* storage) {
    auto* buffer = static_cast<AudioBuffer*>(storage);
    buffer->table = const_cast<void**>(audio_buffer_base_table_006ffa20);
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
    }
}

void __fastcall dispose_native_audio_buffer_006c3f60(void* storage) {
    auto* buffer = static_cast<AudioBuffer*>(storage);
    auto* native = buffer->native;
    buffer->table = const_cast<void**>(native_audio_buffer_table_006ff9d0);
    if (native) {
        native->Release();
        buffer->native = nullptr;
    }
    auto* spatial = buffer->spatial;
    if (spatial) {
        spatial->Release();
        buffer->spatial = nullptr;
    }
    auto* property = buffer->property;
    if (property) property->Release();
    dispose_audio_buffer_base_006c4630(buffer);
}

void* __fastcall destroy_backend_two_buffer_004f4360(void* buffer, void*, std::uint8_t flags) {
    dispose_native_audio_buffer_006c3f60(buffer);
    if (flags & 1) free_backend_two_buffer_004f42d0(buffer, 79);
    return buffer;
}

void* __fastcall destroy_native_audio_buffer_006c45d0(void* buffer, void*, std::uint8_t flags) {
    dispose_native_audio_buffer_006c3f60(buffer);
    if (flags & 1) free_native_audio_buffer_006c3fd0(buffer, 79);
    return buffer;
}

void* __fastcall destroy_audio_buffer_base_006c4960(void* buffer, void*, std::uint8_t flags) {
    dispose_audio_buffer_base_006c4630(buffer);
    if (flags & 1) delete_no_track_object_00401cf0(buffer);
    return buffer;
}

}
