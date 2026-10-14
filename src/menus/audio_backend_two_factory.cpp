#include "audio_backend_two.h"
#include "../core/application.h"

namespace nr2003::menus {

AudioBackend* __cdecl create_audio_backend_004f3ca0() {
    if (backend_two_current_00acc9b4) {
        ++backend_two_references_00acc9b8;
        return backend_two_current_00acc9b4;
    }
    if (open_backend_two_004f3fa0(nr2003::core::main_window_005f50b0(), 1, 1, 22050, 16)) {
        auto* backend = allocate_backend_two_004f3d70(4);
        if (backend) {
            initialize_audio_backend_base_006c3970(backend);
            backend->table = const_cast<void**>(backend_two_table_006f3c70);
            backend_two_current_00acc9b4 = backend;
            backend_two_references_00acc9b8 = 1;
            return backend;
        }
        close_backend_two_004f4150();
    }
    return backend_two_current_00acc9b4;
}

}
