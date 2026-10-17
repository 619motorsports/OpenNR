#pragma once

extern "C" __declspec(dllimport) void** __cdecl ogl_loading_head_import();
#pragma comment(linker, "/alternatename:__imp__ogl_loading_head_import=__imp_?getHead@PersistentLoadingInfo@@KAPAPAV1@XZ")

namespace nr::graphics {
void** __cdecl ogl_loading_info_head_10057d14();
}
