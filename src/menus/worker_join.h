#pragma once

#include <windows.h>

namespace nr2003::menus {
struct WorkerHandleView {
    unsigned char unknown_00[0x14];
    HANDLE volatile thread;
    DWORD __thiscall join_006592d0();
};
}
