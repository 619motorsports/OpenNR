#include "audio_backend_three.h"

namespace nr2003::menus {

void __fastcall dispose_backend_three_004f44c0(AudioBackend* backend) {
    static_cast<volatile AudioBackend*>(backend)->table = const_cast<void**>(backend_three_table_006f3cd4);
    dispose_audio_backend_base_006c3980(backend);
}

AudioBackend* __fastcall destroy_backend_three_004f49f0(AudioBackend* backend, void*, std::uint8_t flags) {
    dispose_backend_three_004f44c0(backend);
    if (flags & 1) free_backend_three_004f44f0(backend, 4);
    return backend;
}

void __fastcall release_backend_three_004f4480(AudioBackend* backend) {
    auto& current = *static_cast<AudioBackend* volatile*>(&backend_three_current_00acc9e4);
    auto& references = *static_cast<volatile std::uint32_t*>(&backend_three_references_00acc9e8);
    if (backend == current) {
        const auto remaining = references - 1;
        references = remaining;
        if (!remaining) {
            close_backend_three_004f48f0();
            auto* receiver = current;
            if (receiver) {
                auto** table = static_cast<volatile AudioBackend*>(receiver)->table;
                using Destroy = AudioBackend* (__fastcall*)(AudioBackend*, void*, std::uint8_t);
                reinterpret_cast<Destroy>(table[4])(receiver, nullptr, 1);
            }
            current = nullptr;
        }
    }
}

}
