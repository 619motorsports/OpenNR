#pragma once

#ifdef _WIN32
#include <windows.h>
#else
#include "d3d8_portable_types.h"
#endif
#include <cstdint>

namespace nr::graphics {

// Creates the Vulkan 1.2 backend object behind the internal D3D8-compatible COM
// interface used by rend_vk.dll (swapped in for dxg_d3d9_backend.cpp).
void* WINAPI dxg_create_vk();

// Exported under the same internal symbol name as dxg_d3d9_backend.h so all
// shared dxg_*.cpp translation units link cleanly into rend_vk.dll without edits.
void* WINAPI dxg_create_d3d9();

// Configures a game window for borderless fullscreen on its current monitor
// (WS_POPUP | WS_VISIBLE positioned across rcMonitor) without an exclusive
// display mode switch.
void dxg_configure_borderless_fullscreen_window(HWND hwnd, RECT* outMonitorRect);

} // namespace nr::graphics
