#include "window_dialog_events.h"

namespace nr2003::menus {

// Main 0060B1D0..0060B1F2 retains the caller home and virtual tail transfer.
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
__declspec(noinline) void __fastcall set_layout_child_state_0060b1d0(
    void* object, void*, std::uint32_t volatile argument) {
    using Word = std::uint32_t;
    using Apply = void (__fastcall*)(void*, void*, Word);
    const Word state = argument;
    const Word address = reinterpret_cast<Word>(object);
    if (*reinterpret_cast<const volatile Word*>(address + 0x1aeu) == state) return;
    const Word table = *reinterpret_cast<const volatile Word*>(address);
    *reinterpret_cast<volatile Word*>(address + 0x1aeu) = state;
    reinterpret_cast<Apply*>(table)[0x80u / 4u](object, reinterpret_cast<void*>(table), state);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
