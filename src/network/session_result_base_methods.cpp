#include "session_result_native_construction.h"
namespace nr2003::network {
// Main 00539830.
__declspec(naked) void __cdecl empty_result_phase_00539830() {
    __asm {
        _emit 0c3h
    }
}

}
