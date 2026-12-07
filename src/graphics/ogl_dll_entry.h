#pragma once
#include "../platform/msvc_alias.h"
#include "ogl_crt_dispatcher.h"
#include "ogl_renderer_module.h"

namespace nr::graphics {
using OglDllHook = BOOL (WINAPI*)(HINSTANCE, DWORD, LPVOID);
NR_ASSERT_LAYOUT_32((sizeof(OglDllHook) == 4), "");
extern OglDllHook volatile ogl_dll_hook_10194508;
BOOL WINAPI enter_ogl_dll_1005a51d(HINSTANCE, DWORD, LPVOID);
BOOL WINAPI dispatch_ogl_renderer_dll_10011e90(HINSTANCE, DWORD, LPVOID);
}
