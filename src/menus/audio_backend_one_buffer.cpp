#include "audio_backend_one.h"

namespace nr2003::menus {

void* __cdecl allocate_backend_one_buffer_004f5290(std::uint32_t) {
    auto* pool = *static_cast<AudioBufferPool* volatile*>(&audio_buffer_pool_00f9ddf0);
    auto* state = static_cast<volatile AudioBufferPool*>(pool);
    auto* first = state->first;
    auto* last = state->last;
    if (first == last) return nullptr;
    state->first = *static_cast<void* const volatile*>(first);
    return first;
}

void __cdecl free_backend_one_buffer_004f52b0(void* buffer, std::uint32_t) {
    auto* pool = *static_cast<AudioBufferPool* volatile*>(&audio_buffer_pool_00f9ddf0);
    auto* state = static_cast<volatile AudioBufferPool*>(pool);
    auto* last = state->last;
    state->last = buffer;
    *static_cast<void* volatile*>(last) = buffer;
}

void* __fastcall initialize_backend_one_buffer_004f5250(void* storage, void*, IDirectSound* device,
    std::uint32_t mode, std::uint32_t looping, std::uint32_t ticks, std::uint32_t value_40,
    std::uint32_t value_44, std::uint32_t spatial) {
    initialize_native_audio_buffer_006c3ee0(storage, nullptr, device, mode,
        static_cast<std::uint8_t>(looping), ticks, value_40, value_44, static_cast<std::uint8_t>(spatial));
    static_cast<volatile AudioBuffer*>(storage)->table = const_cast<void**>(backend_one_buffer_table_006f3d48);
    return storage;
}

void* __fastcall destroy_backend_one_buffer_004f52d0(void* buffer, void*, std::uint8_t flags) {
    dispose_native_audio_buffer_006c3f60(buffer);
    if (flags & 1) free_backend_one_buffer_004f52b0(buffer, 79);
    return buffer;
}

void* __fastcall create_backend_one_buffer_004f4d90(AudioBackend*, void*, std::uint32_t arg0,
    std::uint32_t arg1, std::uint32_t arg2, std::uint32_t arg3, std::uint32_t arg4, std::uint32_t arg5) {
    auto* storage = allocate_backend_one_buffer_004f5290(79);
    if (!storage) return nullptr;
    auto* sound = *static_cast<IDirectSound* volatile*>(&backend_one_sound_00acca08);
    auto* buffer = initialize_backend_one_buffer_004f5250(storage, nullptr, sound, arg0, arg1, arg2, arg3, arg4, arg5);
    if (!buffer) return nullptr;
    const auto native = *reinterpret_cast<const volatile std::uint32_t*>(static_cast<std::uint8_t*>(buffer) + 0x27);
    if (native) return buffer;
    auto** table = *static_cast<void** const volatile*>(buffer);
    using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
    reinterpret_cast<Destroy>(table[0])(buffer, nullptr, 1);
    return nullptr;
}

}
