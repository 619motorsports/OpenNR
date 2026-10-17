#include "ogl_reset_window.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr::graphics {
void __cdecl reset_ogl_window_1000a1d0() {
    reinterpret_cast<OglWindowResetView*>(ogl_renderer_interface_10079e64)->reset_10009db0();
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
