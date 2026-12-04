#include "audio_tick.h"

namespace nr2003::menus {

namespace {

template<auto Reconcile>
void update_audio_channel_mode(const volatile std::int32_t& requestedMode, volatile std::int32_t& listenerMode,
    volatile std::int32_t& capacity, volatile std::uint8_t& markFirst) {
    const auto requested = requestedMode;
    if (listenerMode == requested) return;
    const auto savedCapacity = capacity;
    listenerMode = requested;
    capacity = 0;
    Reconcile(0);
    capacity = savedCapacity;
    markFirst = 1;
    Reconcile(0);
}

template<auto Reconcile, auto UpdateChannelMode, auto CreateOne, auto CreateTwo, auto CreateThree>
void update_audio_backend_mode(volatile std::int32_t& requestedMode, volatile std::int32_t& currentMode,
    volatile std::int32_t& liveCapacity, AudioBackend* volatile& liveBackend) {
    const auto requested = requestedMode;
    if (currentMode == requested) return;
    auto capacity = liveCapacity;
    liveCapacity = 0;
    Reconcile(requested == 0);
    auto* backend = liveBackend;
    if (backend) {
        using Dispose = void (__fastcall*)(AudioBackend*);
        reinterpret_cast<Dispose>((*reinterpret_cast<void***>(backend))[0])(backend);
    }
    const auto next = requestedMode;
    liveBackend = nullptr;
    AudioBackend* created = nullptr;
    switch (next) {
    case 1: created = CreateOne(); break;
    case 2: created = CreateTwo(); break;
    case 3: created = CreateThree(); break;
    default: capacity = 0; break;
    }
    liveBackend = created;
    if (!created && requestedMode != 0) {
        currentMode = 0;
        requestedMode = 0;
    } else {
        currentMode = requestedMode;
    }
    UpdateChannelMode();
    liveCapacity = capacity;
    Reconcile(0);
}

} // namespace

#if !defined(NR2003_SERVER_AUDIO)
void __cdecl update_audio_channel_mode_004efd30() {
    update_audio_channel_mode<reconcile_audio_channel_buffers_004efc90>(audio_channel_mode_00748434,
        listener_mode_00748430, audio_voice_capacity_00a6c254, audio_mark_first_buffer_0074842a);
}

void __cdecl update_audio_backend_mode_004ef780() {
    update_audio_backend_mode<reconcile_audio_channel_buffers_004efc90, update_audio_channel_mode_004efd30,
        create_audio_backend_004f4c80, create_audio_backend_004f3ca0, create_audio_backend_004f4400>(
        audio_requested_mode_00a6c250, audio_mode_00a6c24c, audio_voice_capacity_00a6c254, audio_backend_00a6c244);
}
#endif

}

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {

extern std::int32_t audio_requested_mode_00a6b2c0, audio_mode_00a6b2bc;
menus::AudioBackend* __cdecl create_audio_backend_004f4790();
menus::AudioBackend* __cdecl create_audio_backend_004f37b0();
menus::AudioBackend* __cdecl create_audio_backend_004f3f10();

void __cdecl update_audio_channel_mode_004ef840() {
    menus::update_audio_channel_mode<reconcile_audio_channel_buffers_004ef7a0>(audio_channel_mode_0074749c,
        listener_mode_00747498, audio_voice_capacity_00a6b2c4, audio_mark_first_buffer_00747492);
}

void __cdecl update_audio_backend_mode_004ef290() {
    menus::update_audio_backend_mode<reconcile_audio_channel_buffers_004ef7a0, update_audio_channel_mode_004ef840,
        create_audio_backend_004f4790, create_audio_backend_004f37b0, create_audio_backend_004f3f10>(
        audio_requested_mode_00a6b2c0, audio_mode_00a6b2bc, audio_voice_capacity_00a6b2c4, audio_backend_00a6b2b4);
}

}
#endif
