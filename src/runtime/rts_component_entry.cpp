#ifdef _WIN32
#include "physics/rts_native_crt_startup.h"

extern "C" void __cdecl __security_init_cookie();

#pragma runtime_checks("", off)
// Set the compiler's stack cookie before calling the native loader.
extern "C" BOOL WINAPI rts_component_entry(HINSTANCE module, DWORD reason, void* reserved) {
    if (reason == DLL_PROCESS_ATTACH) __security_init_cookie();
    return nr::physics::rts_DllMainCRTStartup_10017d08(module, reason, reserved);
}
#pragma runtime_checks("", restore)
#else
#include "physics/rts_native_crt_startup.h"

__attribute__((constructor)) static void rts_unix_module_init() {
    nr::physics::rts_DllMainCRTStartup_10017d08(nullptr, DLL_PROCESS_ATTACH, nullptr);
}
#endif
