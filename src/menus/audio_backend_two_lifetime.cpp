#include "audio_backend_two.h"

namespace nr2003::menus {

AudioBackend* __fastcall initialize_audio_backend_base_006c3970(AudioBackend* backend) {
    backend->table = const_cast<void**>(audio_backend_base_table_006ff9b4);
    return backend;
}

void __fastcall dispose_audio_backend_base_006c3980(AudioBackend* backend) {
    backend->table = const_cast<void**>(audio_backend_base_table_006ff9b4);
}

AudioBackend* __fastcall destroy_audio_backend_base_006c3990(AudioBackend* backend, void*, std::uint8_t flags) {
    dispose_audio_backend_base_006c3980(backend);
    if (flags & 1) delete_no_track_object_00401cf0(backend);
    return backend;
}

void __fastcall dispose_backend_two_004f3d60(AudioBackend* backend) {
    backend->table = const_cast<void**>(backend_two_table_006f3c70);
    dispose_audio_backend_base_006c3980(backend);
}

AudioBackend* __fastcall destroy_backend_two_004f4250(AudioBackend* backend, void*, std::uint8_t flags) {
    dispose_backend_two_004f3d60(backend);
    if (flags & 1) free_backend_two_004f3d90(backend, 4);
    return backend;
}

void __fastcall release_backend_two_004f3d20(AudioBackend* backend) {
    if (backend == backend_two_current_00acc9b4 && --backend_two_references_00acc9b8 == 0) {
        close_backend_two_004f4150();
        auto* current = backend_two_current_00acc9b4;
        using Destroy = AudioBackend* (__fastcall*)(AudioBackend*, void*, std::uint8_t);
        if (current) reinterpret_cast<Destroy>(current->table[4])(current, nullptr, 1);
        backend_two_current_00acc9b4 = nullptr;
    }
}

}
