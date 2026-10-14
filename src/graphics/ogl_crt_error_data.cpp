#include "ogl_crt_error.h"

namespace nr::graphics {

extern const char ogl_error_10067904[37] = "R6002\r\n- floating point not loaded\r\n";
extern const char ogl_error_100678d8[42] = "R6008\r\n- not enough space for arguments\r\n";
extern const char ogl_error_100678ac[44] = "R6009\r\n- not enough space for environment\r\n";
extern const char ogl_error_10067888[33] = "\r\nabnormal program termination\r\n";
extern const char ogl_error_1006785c[44] = "R6016\r\n- not enough space for thread data\r\n";
extern const char ogl_error_1006782c[45] = "R6017\r\n- unexpected multithread lock error\r\n";
extern const char ogl_error_10067808[33] = "R6018\r\n- unexpected heap error\r\n";
extern const char ogl_error_100677dc[41] = "R6019\r\n- unable to open console device\r\n";
extern const char ogl_error_100677a4[53] = "R6024\r\n- not enough space for _onexit/atexit table\r\n";
extern const char ogl_error_1006777c[38] = "R6025\r\n- pure virtual function call\r\n";
extern const char ogl_error_10067744[53] = "R6026\r\n- not enough space for stdio initialization\r\n";
extern const char ogl_error_1006770c[53] = "R6027\r\n- not enough space for lowio initialization\r\n";
extern const char ogl_error_100676e4[37] = "R6028\r\n- unable to initialize heap\r\n";
extern const char ogl_error_100676d4[15] = "DOMAIN error\r\n";
extern const char ogl_error_100676c4[13] = "SING error\r\n";
extern const char ogl_error_100676b4[14] = "TLOSS error\r\n";
extern const char ogl_error_100676b0[3] = "\r\n";
extern const char ogl_error_100676a0[15] = "runtime error ";
volatile OglRuntimeError ogl_error_messages_10072e38[18] = {
    {2, ogl_error_10067904}, {8, ogl_error_100678d8}, {9, ogl_error_100678ac},
    {10, ogl_error_10067888}, {16, ogl_error_1006785c}, {17, ogl_error_1006782c},
    {18, ogl_error_10067808}, {19, ogl_error_100677dc}, {24, ogl_error_100677a4},
    {25, ogl_error_1006777c}, {26, ogl_error_10067744}, {27, ogl_error_1006770c},
    {28, ogl_error_100676e4}, {120, ogl_error_100676d4}, {121, ogl_error_100676c4},
    {122, ogl_error_100676b4}, {252, ogl_error_100676b0}, {255, ogl_error_100676a0}
};
volatile std::uint32_t ogl_error_adjacent_code_10072ec8 = 1024;
volatile std::uint32_t ogl_error_adjacent_word_10072ecc = 0xfffffc01u;
const char ogl_runtime_title_1006792c[37] = "Microsoft Visual C++ Runtime Library";
const char ogl_error_separator_10067954[3] = "\n\n";
const char ogl_error_prefix_10067958[26] = "Runtime Error!\n\nProgram: ";
const char ogl_ellipsis_10067974[4] = "...";
const char ogl_unknown_program_10067978[23] = "<program name unknown>";
const char ogl_popup_name_100679bc[19] = "GetLastActivePopup";
const char ogl_window_name_100679d0[16] = "GetActiveWindow";
const char ogl_message_box_name_100679e0[12] = "MessageBoxA";
const char ogl_user32_name_100679ec[11] = "user32.dll";
static_assert(sizeof(OglRuntimeError) == 8);

}
