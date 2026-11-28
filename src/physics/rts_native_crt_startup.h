#pragma once

#include "rts_native_tls_startup.h"
#include "rts_native_io_startup.h"
#include "rts_profile_native_error.h"

namespace nr::physics {

extern std::int32_t rts_dll_process_attach_count;
extern char* rts_environment_block;
extern std::uint32_t rts_osver;
extern std::uint32_t rts_winver;
extern std::uint32_t rts_winmajor;
extern std::uint32_t rts_winminor;
extern std::int32_t rts_argc;
extern char** rts_argv;
extern char** rts_environ;
extern char* rts_pgmptr;
extern char rts_module_filename[260];
extern std::int32_t rts_environment_api;
extern std::uint8_t rts_mbctype[257];
extern std::int32_t rts_environment_initialized;
extern std::int32_t rts_mbctable_initialized;
extern char* rts_acmdln;
extern RtsTermFunction rts_cpp_initializers[55];
extern RtsTermFunction rts_crt_initializers[4];
extern RtsTermFunction rts_fp_initialization;
using RtsDllEntry = std::int32_t (__stdcall *)(HINSTANCE, std::uint32_t, void*);
extern RtsDllEntry rts_raw_dll_main_1005a398;

std::int32_t __stdcall rts_DllMain_1001c837(HINSTANCE, std::uint32_t, void*);
std::int32_t __stdcall rts_DllMainCRTStartup_10017d08(HINSTANCE, std::uint32_t, void*);


std::int32_t __stdcall rts_CRT_INIT(HINSTANCE, std::uint32_t, void*);
char* __cdecl rts_crtGetEnvironmentStringsA();
void __cdecl rts_setenvp();
void __cdecl rts_setargv();
void __cdecl rts_parse_cmdline(const std::uint8_t*, char**, char*, std::int32_t*, std::int32_t*);
void __cdecl rts_cinit();
void __cdecl rts_cexit();
void __cdecl rts_initmbctable();

// Actual native CRT providers.
std::int32_t __cdecl rts_setmbcp_1002162d(std::int32_t);
void* __cdecl rts_memcpy_1001b3f0(void*, const void*, std::uint32_t);
void check_rts_native_copy();

}
