#include "audio_buffer_layout.h"

namespace nr2003::menus {

void __fastcall restore_native_audio_buffer_006c4200(void* storage) {
    auto* buffer = static_cast<volatile AudioBuffer*>(storage);
    if (buffer->flag_1d) {
        auto* native = buffer->native;
        if (native) {
            native->Release();
            buffer->native = nullptr;
        }
        auto* spatial = buffer->spatial;
        if (spatial) {
            spatial->Release();
            buffer->spatial = nullptr;
        }
        open_native_audio_buffer_006c3ca0(storage, nullptr, 0, buffer->channels == 1);
        const auto volume = buffer->volume;
        auto** table = buffer->table;
        buffer->flag_1d = 0;
        using SetScalar = std::uint8_t (__fastcall*)(void*, void*, float);
        reinterpret_cast<SetScalar>(table[8])(storage, nullptr, volume);
        if (buffer->mode != 2) {
            const auto pan = buffer->pan;
            table = buffer->table;
            reinterpret_cast<SetScalar>(table[10])(storage, nullptr, pan);
        }
    }
}

}
