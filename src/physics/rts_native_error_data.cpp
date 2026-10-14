#include "rts_profile_native_error.h"

namespace nr::physics {

std::int32_t rts_error_mode_10058b54{};
std::int32_t rts_application_type_10058b58{};
std::uint8_t rts_callable_exit_10058b94{};
std::int32_t rts_exit_in_progress_10058b98{};
std::int32_t rts_process_exit_10058b9c{};
RtsTermFunction rts_error_banner_callback_10058d48{};
RtsTermFunction* rts_onexit_end_1005a38c{};
RtsTermFunction* rts_onexit_begin_1005a390{};
FARPROC rts_message_box_10058dc8{};
FARPROC rts_active_window_10058dcc{};
FARPROC rts_last_active_popup_10058dd0{};
RtsExitFunction rts_error_exit_1002c600 = rts_exit;
RtsTermFunction rts_preterm_1002b0f4[3] = {
    nullptr, reinterpret_cast<RtsTermFunction>(rts_flushall_1001a41c), nullptr
};
RtsTermFunction rts_term_1002b100[1] = {nullptr};

RtsRuntimeMessage rts_runtime_messages_1002ce90[18] = {
    {2, "R6002\r\n- floating point not loaded\r\n"},
    {8, "R6008\r\n- not enough space for arguments\r\n"},
    {9, "R6009\r\n- not enough space for environment\r\n"},
    {10, "\r\nabnormal program termination\r\n"},
    {16, "R6016\r\n- not enough space for thread data\r\n"},
    {17, "R6017\r\n- unexpected multithread lock error\r\n"},
    {18, "R6018\r\n- unexpected heap error\r\n"},
    {19, "R6019\r\n- unable to open console device\r\n"},
    {24, "R6024\r\n- not enough space for _onexit/atexit table\r\n"},
    {25, "R6025\r\n- pure virtual function call\r\n"},
    {26, "R6026\r\n- not enough space for stdio initialization\r\n"},
    {27, "R6027\r\n- not enough space for lowio initialization\r\n"},
    {28, "R6028\r\n- unable to initialize heap\r\n"},
    {120, "DOMAIN error\r\n"},
    {121, "SING error\r\n"},
    {122, "TLOSS error\r\n"},
    {252, "\r\n"},
    {255, "runtime error "}
};

const char rts_runtime_title_1002594c[37] = "Microsoft Visual C++ Runtime Library";
const char rts_runtime_separator_10025974[3] = "\n\n";
const char rts_runtime_prefix_10025978[26] = "Runtime Error!\n\nProgram: ";
const char rts_runtime_ellipsis_10025994[4] = "...";
const char rts_runtime_unknown_program_10025998[23] = "<program name unknown>";
const char rts_popup_api_name_10026060[19] = "GetLastActivePopup";
const char rts_active_api_name_10026074[16] = "GetActiveWindow";
const char rts_message_api_name_10026084[12] = "MessageBoxA";
const char rts_user_library_10026090[11] = "user32.dll";

}
