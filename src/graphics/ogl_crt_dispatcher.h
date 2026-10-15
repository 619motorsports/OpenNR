#pragma once
#include "ogl_arguments.h"
#include "ogl_heap_producers.h"

namespace nr::graphics {
extern volatile std::uint32_t ogl_os_build_1017a984;
extern volatile std::uint32_t ogl_os_version_1017a988;
extern volatile std::uint32_t ogl_os_major_1017a98c;
extern volatile std::uint32_t ogl_os_minor_1017a990;
extern volatile std::int32_t ogl_runtime_attaches_1017a9c8;
extern OglExitCallback ogl_fp_initializer_100724a8;
extern OglExitCallback ogl_cpp_initializers_1006a000[];
extern OglExitCallback ogl_c_initializers_1006a2fc[];
BOOL WINAPI dispatch_ogl_crt_1005a444(HINSTANCE, DWORD, LPVOID);
void __cdecl initialize_ogl_crt_callbacks_1005992b();
void __cdecl terminate_ogl_crt_callbacks_1005997a();
void __cdecl initialize_ogl_exit_list_100595e5();
void __cdecl initialize_ogl_streams_10059a96();
}
