#include "task_feedback.h"

namespace nr2003::core {

// NR2003.exe 005F8A20..005F8A25.
LONG __cdecl foreground_request_mode_005f8a20() {
    return foreground_request_mode_00755a1c;
}

// NR2003.exe 005F8A30..005F8A39.
void __cdecl set_foreground_request_mode_005f8a30(LONG mode) {
    foreground_request_mode_00755a1c = mode;
}

}
