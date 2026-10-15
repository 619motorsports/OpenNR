#include "audio_backend_one.h"

namespace nr2003::menus {

void __fastcall dispose_backend_one_004f4d40(AudioBackend* backend) {
    static_cast<volatile AudioBackend*>(backend)->table = const_cast<void**>(backend_one_table_006f3d34);
    dispose_audio_backend_base_006c3980(backend);
}

AudioBackend* __fastcall destroy_backend_one_004f5230(AudioBackend* backend, void*, std::uint8_t flags) {
    dispose_backend_one_004f4d40(backend);
    if (flags & 1) free_backend_one_004f4d70(backend, 4);
    return backend;
}

void __fastcall release_backend_one_004f4d00(AudioBackend* backend) {
    auto& current = *static_cast<AudioBackend* volatile*>(&backend_one_current_00acca14);
    auto& references = *static_cast<volatile std::uint32_t*>(&backend_one_references_00acca18);
    if (backend == current) {
        const auto remaining = references - 1;
        references = remaining;
        if (!remaining) {
            close_backend_one_004f5130();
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
