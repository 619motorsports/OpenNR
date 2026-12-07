#include "../platform/msvc_alias.h"
#include "rts_pdevice.h"

namespace nr2003::network {

// COFF import cells for rts.dll PDevice exports (1000CF60..1000D030).
// Compiled with Clang i686-pc-windows-msvc so __asm__ emits literal __imp_?... symbols.
extern "C" {
decltype(&RtsPDevice::construct_1000cf60) pdevice_construct
    NR_MSVC_ALIAS("__imp_??0PDevice@@QAE@XZ") = &RtsPDevice::construct_1000cf60;
decltype(&RtsPDevice::destroy_1000cfa0) pdevice_destroy
    NR_MSVC_ALIAS("__imp_??1PDevice@@QAE@XZ") = &RtsPDevice::destroy_1000cfa0;
decltype(&RtsPDevice::close_1000cfc0) pdevice_close
    NR_MSVC_ALIAS("__imp_?CloseHandle@PDevice@@QAE_NXZ") = &RtsPDevice::close_1000cfc0;
decltype(&RtsPDevice::open_1000cfd0) pdevice_open
    NR_MSVC_ALIAS("__imp_?CreateFileA@PDevice@@QAE_NPBD@Z") = &RtsPDevice::open_1000cfd0;
decltype(&RtsPDevice::control_1000d030) pdevice_control
    NR_MSVC_ALIAS("__imp_?DeviceIoControl@PDevice@@QAE_NKPAXK0KPAK@Z") = &RtsPDevice::control_1000d030;
}

NR_ASSERT_LAYOUT_32((sizeof(pdevice_construct) == 4 && sizeof(pdevice_destroy) == 4 &&
              sizeof(pdevice_close) == 4 && sizeof(pdevice_open) == 4 &&
              sizeof(pdevice_control) == 4), "");

} // namespace nr2003::network
