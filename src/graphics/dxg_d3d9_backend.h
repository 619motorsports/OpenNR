#pragma once

#include <windows.h>
#include <cstdint>

namespace nr::graphics {

// Creates the Direct3D 9 backend object (Direct3DCreate9(D3D_SDK_VERSION))
// behind the internal D3D8-compatible COM interface used by rend_dxg.
void* WINAPI dxg_create_d3d9();

// Configures a game window for borderless fullscreen on its current monitor
// (WS_POPUP | WS_VISIBLE positioned across rcMonitor) without an exclusive
// display mode switch.
void dxg_configure_borderless_fullscreen_window(HWND hwnd, RECT* outMonitorRect);

} // namespace nr::graphics
