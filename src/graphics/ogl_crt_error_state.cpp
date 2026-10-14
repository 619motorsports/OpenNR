#include "ogl_crt_error.h"

namespace nr::graphics {

std::int32_t ogl_error_mode_1017a9d4;
std::int32_t ogl_application_type_1017a9d8;
OglExitCallback ogl_error_hook_1017ab50;
void (__cdecl* ogl_error_exit_100727f0)(std::uint32_t) = ogl_quick_exit_10059969;
std::uint8_t ogl_exit_returns_1017a9b8;
std::int32_t ogl_exit_in_progress_1017a9bc;
std::int32_t ogl_exit_complete_1017a9c0;
OglExitCallback* ogl_exit_list_begin_10195530;
OglExitCallback* ogl_exit_list_current_1019552c;
OglExitCallback ogl_preterminators_1006a310[2] = {
    nullptr, reinterpret_cast<OglExitCallback>(ogl_stdio_termination_10059b3e)
};
OglExitCallback ogl_terminators_1006a31c[1] = { nullptr };
OglMessageBox ogl_message_box_1017ab68;
OglActiveWindow ogl_active_window_1017ab6c;
OglActivePopup ogl_active_popup_1017ab70;

}
