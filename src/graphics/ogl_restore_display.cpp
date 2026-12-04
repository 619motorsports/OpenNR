#include "ogl_restore_display.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr::graphics {
void __cdecl restore_ogl_display_1000a170() {
    reinterpret_cast<OglDisplayRestoreView*>(ogl_renderer_interface_10079e64)->restore_display_10009e90();
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
