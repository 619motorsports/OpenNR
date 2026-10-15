#include "audio_backend_three.h"

namespace nr2003::menus {

void* __cdecl allocate_backend_three_buffer_004f4aa0(std::uint32_t) {
    auto* pool = *static_cast<AudioBufferPool* volatile*>(&audio_buffer_pool_00f9ddf0);
    auto* state = static_cast<volatile AudioBufferPool*>(pool);
    auto* first = state->first;
    auto* last = state->last;
    if (first == last) return nullptr;
    state->first = *static_cast<void* const volatile*>(first);
    return first;
}

void __cdecl free_backend_three_buffer_004f4ac0(void* buffer, std::uint32_t) {
    auto* pool = *static_cast<AudioBufferPool* volatile*>(&audio_buffer_pool_00f9ddf0);
    auto* state = static_cast<volatile AudioBufferPool*>(pool);
    auto* last = state->last;
    state->last = buffer;
    *static_cast<void* volatile*>(last) = buffer;
}

void* __fastcall initialize_backend_three_buffer_004f4a10(void* storage, void*, IDirectSound* device,
    std::uint32_t mode, std::uint32_t looping, std::uint32_t ticks, std::uint32_t value_40,
    std::uint32_t value_44, std::uint32_t spatial) {
    initialize_native_audio_buffer_006c3ee0(storage, nullptr, device, mode,
        static_cast<std::uint8_t>(looping), ticks, value_40, value_44, static_cast<std::uint8_t>(spatial));
    auto* buffer = static_cast<volatile AudioBuffer*>(storage);
    auto* native = buffer->native;
    buffer->table = const_cast<void**>(backend_three_buffer_table_006f3ce8);
    if (native) native->QueryInterface(audio_property_iid_006fb1b0,
        const_cast<void**>(reinterpret_cast<void* volatile*>(&buffer->property)));
    auto* property = buffer->property;
    buffer->flag_4e = 0;
    if (property) {
        DWORD support = 0;
        using QuerySupport = HRESULT (__stdcall*)(IUnknown*, const GUID&, DWORD, DWORD*);
        auto** table = *reinterpret_cast<void** const volatile*>(property);
        const auto result = reinterpret_cast<QuerySupport>(table[5])(property,
            backend_three_buffer_properties_006faab0, 4, &support);
        if (result >= 0 && (support & 2)) buffer->flag_4e = 1;
    }
    set_backend_three_gain_004f4ae0(storage, nullptr, buffer->gain);
    return storage;
}

void* __fastcall destroy_backend_three_buffer_004f4be0(void* buffer, void*, std::uint8_t flags) {
    dispose_native_audio_buffer_006c3f60(buffer);
    if (flags & 1) free_backend_three_buffer_004f4ac0(buffer, 79);
    return buffer;
}

void* __fastcall create_backend_three_buffer_004f4510(AudioBackend*, void*, std::uint32_t arg0,
    std::uint32_t arg1, std::uint32_t arg2, std::uint32_t arg3, std::uint32_t arg4, std::uint32_t arg5) {
    auto* storage = allocate_backend_three_buffer_004f4aa0(79);
    if (!storage) return nullptr;
    auto* sound = *static_cast<IDirectSound* volatile*>(&backend_three_sound_00acc9d8);
    auto* buffer = initialize_backend_three_buffer_004f4a10(storage, nullptr, sound, arg0, arg1, arg2, arg3, arg4, arg5);
    if (!buffer) return nullptr;
    const auto native = *reinterpret_cast<const volatile std::uint32_t*>(static_cast<std::uint8_t*>(buffer) + 0x27);
    if (native) return buffer;
    auto** table = *static_cast<void** const volatile*>(buffer);
    using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
    reinterpret_cast<Destroy>(table[0])(buffer, nullptr, 1);
    return nullptr;
}

}
