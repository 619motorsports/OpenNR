#include "rts_native_crt_startup.h"

// The native CRT initializer ignores the existing RTS provider's EAX result.
#pragma comment(linker, "/alternatename:?rts_initializer_10014860@physics@nr@@YAXXZ=?start_product_version_jump_10014860@network@nr2003@@YAPAXXZ")

namespace nr::physics {

// Exact zero/BSS owners and original initializer-pointer tables; no replacement callbacks.
std::int32_t rts_dll_process_attach_count{};
char* rts_environment_block{};
std::uint32_t rts_osver{};
std::uint32_t rts_winver{};
std::uint32_t rts_winmajor{};
std::uint32_t rts_winminor{};
std::int32_t rts_argc{};
char** rts_argv{};
char** rts_environ{};
char* rts_pgmptr{};
char rts_module_filename[260]{};
std::int32_t rts_environment_api{};
std::uint8_t rts_mbctype[257]{};
std::int32_t rts_environment_initialized{};
std::int32_t rts_mbctable_initialized{};
char* rts_acmdln{};

void __cdecl rts_initializer_10002450();
void __cdecl rts_initializer_10003050();
void __cdecl rts_initializer_10005200();
void __cdecl rts_initializer_10005250();
void __cdecl rts_initializer_10007b70();
void __cdecl rts_initializer_1000a4b0();
void __cdecl rts_initializer_1000af00();
void __cdecl rts_initializer_1000af70();
void __cdecl rts_initializer_1000aff0();
void __cdecl rts_initializer_1000b070();
void __cdecl rts_initializer_1000b0f0();
void __cdecl rts_initializer_1000b170();
void __cdecl rts_initializer_1000d800();
void __cdecl rts_initializer_1000e270();
void __cdecl rts_initializer_1000e4e0();
void __cdecl rts_initializer_1000e520();
void __cdecl rts_initializer_1000e5b0();
void __cdecl rts_initializer_1000e640();
void __cdecl rts_initializer_1000e6d0();
void __cdecl rts_initializer_1000e760();
void __cdecl rts_initializer_1000e7f0();
void __cdecl rts_initializer_1000e880();
void __cdecl rts_initializer_1000e910();
void __cdecl rts_initializer_1000e9a0();
void __cdecl rts_initializer_1000ea30();
void __cdecl rts_initializer_1000eac0();
void __cdecl rts_initializer_1000eb50();
void __cdecl rts_initializer_1000ebe0();
void __cdecl rts_initializer_1000ec70();
void __cdecl rts_initializer_1000ed00();
void __cdecl rts_initializer_1000ed90();
void __cdecl rts_initializer_1000eec0();
void __cdecl rts_initializer_1000f120();
void __cdecl rts_initializer_1000f160();
void __cdecl rts_initializer_1000f1f0();
void __cdecl rts_initializer_1000f280();
void __cdecl rts_initializer_1000f310();
void __cdecl rts_initializer_1000f3a0();
void __cdecl rts_initializer_1000f430();
void __cdecl rts_initializer_1000f4c0();
void __cdecl rts_initializer_1000f550();
void __cdecl rts_initializer_1000f5e0();
void __cdecl rts_initializer_1000f670();
void __cdecl rts_initializer_1000f700();
void __cdecl rts_initializer_1000f790();
void __cdecl rts_initializer_1000f820();
void __cdecl rts_initializer_1000f8b0();
void __cdecl rts_initializer_1000f940();
void __cdecl rts_initializer_1000f9d0();
void __cdecl rts_initializer_10013360();
void __cdecl rts_initializer_100133e0();
void __cdecl rts_initializer_10013af0();
void __cdecl rts_initializer_10013b70();
void __cdecl rts_initializer_10014860();
void __cdecl rts_initialize_onexit_100167cb();
void __cdecl rts_initialize_floating_point_10016bff();

RtsTermFunction rts_cpp_initializers[55] = {
    nullptr,
    rts_initializer_10002450,
    rts_initializer_10003050,
    rts_initializer_10005200,
    rts_initializer_10005250,
    rts_initializer_10007b70,
    rts_initializer_1000a4b0,
    rts_initializer_1000af00,
    rts_initializer_1000af70,
    rts_initializer_1000aff0,
    rts_initializer_1000b070,
    rts_initializer_1000b0f0,
    rts_initializer_1000b170,
    rts_initializer_1000d800,
    rts_initializer_1000e270,
    rts_initializer_1000e4e0,
    rts_initializer_1000e520,
    rts_initializer_1000e5b0,
    rts_initializer_1000e640,
    rts_initializer_1000e6d0,
    rts_initializer_1000e760,
    rts_initializer_1000e7f0,
    rts_initializer_1000e880,
    rts_initializer_1000e910,
    rts_initializer_1000e9a0,
    rts_initializer_1000ea30,
    rts_initializer_1000eac0,
    rts_initializer_1000eb50,
    rts_initializer_1000ebe0,
    rts_initializer_1000ec70,
    rts_initializer_1000ed00,
    rts_initializer_1000ed90,
    rts_initializer_1000eec0,
    rts_initializer_1000f120,
    rts_initializer_1000f160,
    rts_initializer_1000f1f0,
    rts_initializer_1000f280,
    rts_initializer_1000f310,
    rts_initializer_1000f3a0,
    rts_initializer_1000f430,
    rts_initializer_1000f4c0,
    rts_initializer_1000f550,
    rts_initializer_1000f5e0,
    rts_initializer_1000f670,
    rts_initializer_1000f700,
    rts_initializer_1000f790,
    rts_initializer_1000f820,
    rts_initializer_1000f8b0,
    rts_initializer_1000f940,
    rts_initializer_1000f9d0,
    rts_initializer_10013360,
    rts_initializer_100133e0,
    rts_initializer_10013af0,
    rts_initializer_10013b70,
    rts_initializer_10014860
};
RtsTermFunction rts_crt_initializers[4] = {
    nullptr, rts_initialize_onexit_100167cb, rts_initstdio, rts_initmbctable
};
RtsTermFunction rts_fp_initialization = rts_initialize_floating_point_10016bff;

}
