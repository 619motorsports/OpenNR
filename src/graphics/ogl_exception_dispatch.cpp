#include "ogl_exception_runtime.h"
#include "core/crt_seh.h"

namespace nr::graphics {

// rend_ogl.dll 0x10061aa8. Portable SEH handler placeholder.
int __cdecl ogl_exception_handler_10061aa8(EXCEPTION_RECORD*, void*, CONTEXT*, void*) {
    return 1; // ExceptionContinueSearch
}

}
