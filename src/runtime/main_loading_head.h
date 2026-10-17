#pragma once

extern "C" __declspec(dllimport) void** __cdecl root_loading_head_import();
#pragma comment(linker, "/alternatename:__imp__root_loading_head_import=__imp_?getHead@PersistentLoadingInfo@@KAPAPAV1@XZ")

namespace nr2003::core {
void** __cdecl loading_info_head_005cfcea();
}
