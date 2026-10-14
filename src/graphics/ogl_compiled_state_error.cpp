#include "ogl_compiled_state.h"

namespace nr::graphics {

// rend_ogl.dll 1005954C..10059554; actual module error path, not a host abort.
void __cdecl ogl_purecall_1005954c() { ogl_amsg_exit_1005a5ba(25); }

}
