#include "session_result_empty_slot.h"
namespace nr2003::menus {
// The complete native operation is RET4; EAX remains untouched.
// Main 0041B3D0.
__declspec(naked) void __thiscall DefaultResultSink::accept_0041b3d0(std::uint32_t) {
    __asm {
        ret	04h
    }
}

}
