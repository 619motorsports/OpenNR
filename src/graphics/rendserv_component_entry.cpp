#ifdef _WIN32
#include <windows.h>

namespace nr::graphics {
using Initializer = void (__cdecl*)();
extern "C" void __cdecl rendserv_initialize_full_module();
extern "C" BOOL __cdecl rendserv_dispatch_dll_event_10029e43(HINSTANCE, DWORD, LPVOID, Initializer);
}

extern "C" void __cdecl __security_init_cookie();

#pragma runtime_checks("", off)
extern "C" BOOL WINAPI rendserv_component_entry(HINSTANCE module, DWORD reason, LPVOID reserved) {
    if (reason == DLL_PROCESS_ATTACH) __security_init_cookie();
    return nr::graphics::rendserv_dispatch_dll_event_10029e43(
        module, reason, reserved, nr::graphics::rendserv_initialize_full_module);
}
#pragma runtime_checks("", restore)
#else
#include <windows.h>

namespace nr::graphics {
using Initializer = void (__cdecl*)();
extern "C" void __cdecl rendserv_initialize_full_module();
extern "C" BOOL __cdecl rendserv_dispatch_dll_event_10029e43(HINSTANCE, DWORD, LPVOID, Initializer);
}

__attribute__((constructor)) static void rendserv_unix_module_init() {
    nr::graphics::rendserv_dispatch_dll_event_10029e43(
        nullptr, DLL_PROCESS_ATTACH, nullptr, nr::graphics::rendserv_initialize_full_module);
}
#endif
