#include "audio_buffer_layout.h"

namespace nr2003::menus {

void* __fastcall initialize_audio_buffer_base_006c45f0(void* storage, void*, std::uint32_t mode, std::uint8_t looping) {
    auto* buffer = static_cast<volatile AudioBuffer*>(storage);
    buffer->voice = nullptr;
    buffer->volume = 0;
    buffer->rate = 1;
    buffer->actual_rate = 1;
    buffer->pan = 0;
    buffer->blend = 1;
    buffer->flag_1c = 0;
    buffer->flag_1d = 0;
    buffer->gain = 0;
    buffer->looping = looping;
    buffer->mode = mode;
    buffer->table = const_cast<void**>(audio_buffer_base_table_006ffa20);
    return storage;
}

void* __fastcall initialize_native_audio_buffer_006c3ee0(void* storage, void*, IDirectSound* device,
    std::uint32_t mode, std::uint8_t looping, std::uint32_t ticks, std::uint32_t value_40,
    std::uint32_t value_44, std::uint8_t spatial) {
    if (!spatial && mode == 2) mode = 1;
    initialize_audio_buffer_base_006c45f0(storage, nullptr, mode, looping);
    auto* buffer = static_cast<volatile AudioBuffer*>(storage);
    buffer->ticks = ticks;
    buffer->device = device;
    buffer->value_40 = value_40;
    buffer->native = nullptr;
    buffer->spatial = nullptr;
    buffer->bytes = 0;
    buffer->cursor = 0;
    buffer->flag_3b = 0;
    buffer->value_44 = value_44;
    buffer->channels = 1;
    buffer->property = nullptr;
    buffer->flag_4e = 0;
    buffer->table = const_cast<void**>(native_audio_buffer_table_006ff9d0);
    open_native_audio_buffer_006c3ca0(storage, nullptr, 1, spatial);
    return storage;
}

void* __fastcall initialize_backend_two_buffer_004f4270(void* storage, void*, IDirectSound* device,
    std::uint32_t mode, std::uint32_t looping, std::uint32_t ticks, std::uint32_t value_40,
    std::uint32_t value_44, std::uint32_t spatial) {
    initialize_native_audio_buffer_006c3ee0(storage, nullptr, device, mode,
        static_cast<std::uint8_t>(looping), ticks, value_40, value_44, static_cast<std::uint8_t>(spatial));
    static_cast<volatile AudioBuffer*>(storage)->table = const_cast<void**>(backend_two_buffer_table_006f3c88);
    return storage;
}

}
