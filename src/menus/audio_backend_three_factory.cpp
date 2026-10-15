#include "audio_backend_three.h"
#include "../core/application.h"

namespace nr2003::menus {

AudioBackend* __cdecl create_audio_backend_004f4400() {
    auto& current = *static_cast<AudioBackend* volatile*>(&backend_three_current_00acc9e4);
    auto& references = *static_cast<volatile std::uint32_t*>(&backend_three_references_00acc9e8);
    auto* existing = current;
    if (existing) {
        references = references + 1;
        return existing;
    }
    if (open_backend_three_004f4700(nr2003::core::main_window_005f50b0(), 1, 1, 22050, 16)) {
        auto* backend = allocate_backend_three_004f44d0(4);
        if (backend) {
            initialize_audio_backend_base_006c3970(backend);
            static_cast<volatile AudioBackend*>(backend)->table = const_cast<void**>(backend_three_table_006f3cd4);
            current = backend;
            references = 1;
            return backend;
        }
        close_backend_three_004f48f0();
    }
    return current;
}

}
