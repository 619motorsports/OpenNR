#include "ogl_session_resource.h"

namespace nr::graphics {

// rend_ogl.dll 10065800..10065813, two adjacent native interface tables.
void* ogl_session_resource_table_10065800[3] = {
    reinterpret_cast<void*>(retain_ogl_session_reference_1000d260),
    reinterpret_cast<void*>(release_ogl_session_reference_1000d270),
    reinterpret_cast<void*>(delete_ogl_session_reference_1000cce0)
};
void* ogl_session_resource_table_1006580c[2] = {
    reinterpret_cast<void*>(retain_ogl_session_resource_1000ccc0),
    reinterpret_cast<void*>(release_ogl_session_resource_1000ccd0)
};

// Native loader-zero scalar at 10079DC4; the factory reads and increments this word.
std::uint32_t ogl_session_resource_serial_10079dc4 = 0;

}
