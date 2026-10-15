#include "audio_backend_one.h"
#include "../core/application.h"

namespace nr2003::menus {

AudioBackend* __cdecl create_audio_backend_004f4c80() {
    auto& current = *static_cast<AudioBackend* volatile*>(&backend_one_current_00acca14);
    auto& references = *static_cast<volatile std::uint32_t*>(&backend_one_references_00acca18);
    auto* existing = current;
    if (existing) {
        references = references + 1;
        return existing;
    }
    if (open_backend_one_004f4f80(nr2003::core::main_window_005f50b0(), 1, 1, 22050, 16)) {
        auto* backend = allocate_backend_one_004f4d50(4);
        if (backend) {
            initialize_audio_backend_base_006c3970(backend);
            static_cast<volatile AudioBackend*>(backend)->table = const_cast<void**>(backend_one_table_006f3d34);
            current = backend;
            references = 1;
            return backend;
        }
        close_backend_one_004f5130();
    }
    return current;
}

}
