#include "crt_error_text.h"

namespace nr2003::core {

const char crt_error_text_00700280[37] = "R6002\r\n- floating point not loaded\r\n";
const char crt_error_text_00700254[42] = "R6008\r\n- not enough space for arguments\r\n";
const char crt_error_text_00700228[44] = "R6009\r\n- not enough space for environment\r\n";
const char crt_error_text_00700204[33] = "\r\nabnormal program termination\r\n";
const char crt_error_text_007001d8[44] = "R6016\r\n- not enough space for thread data\r\n";
const char crt_error_text_007001a8[45] = "R6017\r\n- unexpected multithread lock error\r\n";
const char crt_error_text_00700184[33] = "R6018\r\n- unexpected heap error\r\n";
const char crt_error_text_00700158[41] = "R6019\r\n- unable to open console device\r\n";
const char crt_error_text_00700120[53] = "R6024\r\n- not enough space for _onexit/atexit table\r\n";
const char crt_error_text_007000f8[38] = "R6025\r\n- pure virtual function call\r\n";
const char crt_error_text_007000c0[53] = "R6026\r\n- not enough space for stdio initialization\r\n";
const char crt_error_text_00700088[53] = "R6027\r\n- not enough space for lowio initialization\r\n";
const char crt_error_text_00700060[37] = "R6028\r\n- unable to initialize heap\r\n";
const char crt_error_text_00700050[15] = "DOMAIN error\r\n";
const char crt_error_text_00700040[13] = "SING error\r\n";
const char crt_error_text_00700030[14] = "TLOSS error\r\n";
const char crt_error_text_00758d60[3] = "\r\n";
const char crt_error_text_00700020[15] = "runtime error ";
const char crt_error_text_007002a8[37] = "Microsoft Visual C++ Runtime Library";
const char crt_error_text_007002d0[3] = "\n\n";
const char crt_error_text_007002d4[26] = "Runtime Error!\n\nProgram: ";
const char crt_error_text_007002f0[4] = "...";
const char crt_error_text_007002f4[23] = "<program name unknown>";
const char crt_error_text_00700a64[19] = "GetLastActivePopup";
const char crt_error_text_00700a78[16] = "GetActiveWindow";
const char crt_error_text_00700a88[12] = "MessageBoxA";
const char crt_error_text_00700a94[11] = "user32.dll";

FARPROC crt_message_box_api_00f9f55c{};
FARPROC crt_active_window_api_00f9f560{};
FARPROC crt_last_popup_api_00f9f564{};

}
