#include "application_view_session.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FB050..005FB05D.
__declspec(noinline) void __fastcall set_previous_application_view_005fb050(void* view, void*, void* previous) {
    if (previous != view) field<void*>(view, 0x24) = previous;
}

// NR2003.exe 005FAFA0..005FAFC3.
__declspec(noinline) void __fastcall push_application_view_005fafa0(void* view, void*) {
    struct Capture { void* view; void* previous; };
    volatile Capture saved;
    saved.previous = *application_view_00f727b0;
    saved.view = view;
    set_previous_application_view_005fb050(saved.view, nullptr, saved.previous);
    *application_view_00f727b0 = saved.view;
    *reinterpret_cast<volatile std::uint32_t*>(application_view_mode_00f727b4) = 0;
    request_view_exit_0060e930();
}

// NR2003.exe 005FAFD0..005FAFFA.
__declspec(noinline) void __fastcall replace_application_view_005fafd0(void* view, void*) {
    struct Capture { void* view; void* previous; };
    volatile Capture saved;
    auto* current = *application_view_00f727b0;
    saved.view = view;
    if (current) {
        saved.previous = field<void*>(current, 0x24);
        set_previous_application_view_005fb050(saved.view, nullptr, saved.previous);
    }
    *application_view_00f727b0 = saved.view;
    *reinterpret_cast<volatile std::uint32_t*>(application_view_mode_00f727b4) = 2;
    request_view_exit_0060e930();
}

// NR2003.exe 005FB000..005FB016.
__declspec(noinline) void __fastcall pop_application_view_005fb000(void* view, void*) {
    auto* previous = field<void*>(view, 0x24);
    *reinterpret_cast<volatile std::uint32_t*>(application_view_mode_00f727b4) = 1;
    *application_view_00f727b0 = previous;
    request_view_exit_0060e930();
}

// NR2003.exe 005FB020..005FB038.
__declspec(noinline) void __cdecl clear_application_view_005fb020() {
    *application_view_00f727b0 = nullptr;
    *reinterpret_cast<volatile std::uint32_t*>(application_view_mode_00f727b4) = 1;
    request_view_exit_0060e930();
}

// NR2003.exe 0060E930..0060E945.
__declspec(noinline) void __cdecl request_view_exit_0060e930() {
    if (get_view_manager_0060ebc0()) mark_view_dirty_0060eee0(get_view_manager_0060ebc0(), nullptr);
}

// NR2003.exe 0060E910..0060E925.
__declspec(noinline) void __cdecl run_view_manager_0060e910() {
    if (get_view_manager_0060ebc0()) pump_view_manager_0060efc0(get_view_manager_0060ebc0(), nullptr);
}
}
