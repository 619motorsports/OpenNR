#pragma once

#include <windows.h>

namespace nr2003::menus {
struct EventHandleView {
    unsigned char unknown_00[0x0c];
    HANDLE volatile event;
    BOOL __thiscall signal_stop_006562d0();
};
}
