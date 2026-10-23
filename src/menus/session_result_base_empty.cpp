#include "session_result_base_empty.h"
namespace nr2003::menus {
// These complete native empty methods preserve every register.
// Main 0041B370.
__declspec(naked) void __thiscall BaseResultSink::empty_0041b370(std::uint32_t) {
    __asm {
        ret	04h
    }
}

// Main 0041B380.
__declspec(naked) void __thiscall BaseResultSink::empty_0041b380(std::uint32_t) {
    __asm {
        ret	04h
    }
}

// Main 0041B390.
__declspec(naked) void __thiscall BaseResultSink::empty_0041b390(std::uint32_t) {
    __asm {
        ret	04h
    }
}

// Main 0041B3A0.
__declspec(naked) void __thiscall BaseResultSink::empty_0041b3a0(std::uint32_t) {
    __asm {
        ret	04h
    }
}

// Main 0041B3B0.
__declspec(naked) void __thiscall BaseResultSink::empty_0041b3b0() {
    __asm {
        _emit 0c3h
    }
}

// Main 0041B3C0.
__declspec(naked) void __thiscall BaseResultSink::empty_0041b3c0() {
    __asm {
        _emit 0c3h
    }
}

}
