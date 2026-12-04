#pragma once

#include <windows.h>
#include <cstdint>

namespace nr::graphics {

// Creates the Direct3D 12 backend object behind the internal D3D8-compatible
// COM interface used by rend_dx12.dll (reusing the full dxg_*.cpp renderer).
void* WINAPI dxg_create_dx12();

// Drop-in symbol matching dxg_d3d9_backend.h so all dxg_*.cpp translation units
// in nr2003_recovered seamlessly instantiate the Direct3D 12 backend when
// linked into rend_dx12.dll.
void* WINAPI dxg_create_d3d9();

// Configures a game window for borderless fullscreen on its current monitor
// (WS_POPUP | WS_VISIBLE positioned across rcMonitor) without an exclusive
// display mode switch.
void dxg_configure_borderless_fullscreen_window(HWND hwnd, RECT* outMonitorRect);

} // namespace nr::graphics
