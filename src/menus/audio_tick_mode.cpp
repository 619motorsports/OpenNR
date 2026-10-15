#include "audio_tick.h"

namespace nr2003::menus {

void __cdecl update_audio_channel_mode_004efd30() {
    const auto requested = *static_cast<volatile std::int32_t*>(&audio_channel_mode_00748434);
    if (*static_cast<volatile std::int32_t*>(&listener_mode_00748430) == requested) return;
    const auto capacity = *static_cast<volatile std::int32_t*>(&audio_voice_capacity_00a6c254);
    *static_cast<volatile std::int32_t*>(&listener_mode_00748430) = requested;
    *static_cast<volatile std::int32_t*>(&audio_voice_capacity_00a6c254) = 0;
    reconcile_audio_channel_buffers_004efc90(0);
    *static_cast<volatile std::int32_t*>(&audio_voice_capacity_00a6c254) = capacity;
    *static_cast<volatile std::uint8_t*>(&audio_mark_first_buffer_0074842a) = 1;
    reconcile_audio_channel_buffers_004efc90(0);
}

void __cdecl update_audio_backend_mode_004ef780() {
    const auto requested = *static_cast<volatile std::int32_t*>(&audio_requested_mode_00a6c250);
    if (*static_cast<volatile std::int32_t*>(&audio_mode_00a6c24c) == requested) return;
    auto capacity = *static_cast<volatile std::int32_t*>(&audio_voice_capacity_00a6c254);
    *static_cast<volatile std::int32_t*>(&audio_voice_capacity_00a6c254) = 0;
    // The native callee consumes only AL from the partially changed DWORD.
    reconcile_audio_channel_buffers_004efc90(requested == 0);
    auto* backend = *static_cast<AudioBackend* volatile*>(&audio_backend_00a6c244);
    if (backend) {
        using Dispose = void (__fastcall*)(AudioBackend*);
        reinterpret_cast<Dispose>((*reinterpret_cast<void***>(backend))[0])(backend);
    }
    const auto next = *static_cast<volatile std::int32_t*>(&audio_requested_mode_00a6c250);
    *static_cast<AudioBackend* volatile*>(&audio_backend_00a6c244) = nullptr;
    AudioBackend* created = nullptr;
    switch (next) {
    case 1: created = create_audio_backend_004f4c80(); break;
    case 2: created = create_audio_backend_004f3ca0(); break;
    case 3: created = create_audio_backend_004f4400(); break;
    default: capacity = 0; break;
    }
    *static_cast<AudioBackend* volatile*>(&audio_backend_00a6c244) = created;
    if (!created && *static_cast<volatile std::int32_t*>(&audio_requested_mode_00a6c250) != 0) {
        *static_cast<volatile std::int32_t*>(&audio_mode_00a6c24c) = 0;
        *static_cast<volatile std::int32_t*>(&audio_requested_mode_00a6c250) = 0;
    } else {
        *static_cast<volatile std::int32_t*>(&audio_mode_00a6c24c) =
            *static_cast<volatile std::int32_t*>(&audio_requested_mode_00a6c250);
    }
    update_audio_channel_mode_004efd30();
    *static_cast<volatile std::int32_t*>(&audio_voice_capacity_00a6c254) = capacity;
    reconcile_audio_channel_buffers_004efc90(0);
}

}
