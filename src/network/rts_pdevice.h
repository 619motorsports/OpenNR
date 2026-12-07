#pragma once
#include "../platform/msvc_alias.h"
#include <cstdint>
namespace nr2003::network {
struct RtsDeviceHandle {
    std::uint32_t invalid;
    void* handle;
    RtsDeviceHandle* __thiscall construct_10014c00();
    std::uint32_t __thiscall open_10014c10(const char*, std::uint32_t, void*, std::uint32_t);
    std::uint32_t __thiscall control_10014c60(std::uint32_t, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t*, void*);
    std::uint32_t __thiscall close_10014e00();
};
struct RtsPDevice {
    RtsDeviceHandle* implementation;
    RtsPDevice* __thiscall construct_1000cf60();
    void __thiscall destroy_1000cfa0();
    std::uint32_t __thiscall close_1000cfc0();
    std::uint32_t __thiscall open_1000cfd0(const char*);
    std::uint32_t __thiscall control_1000d030(std::uint32_t, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t*);
};
NR_ASSERT_LAYOUT_32((sizeof(RtsPDevice) == 4 && sizeof(RtsDeviceHandle) == 8), "");
}
