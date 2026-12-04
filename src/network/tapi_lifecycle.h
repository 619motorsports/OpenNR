#pragma once

#include <windows.h>
#include <cstdint>

namespace nr2003::network {

extern std::uint8_t tapi_initialized_00f57599;
extern std::uint32_t tapi_application_00f5759c;
extern std::uint32_t tapi_device_count_00f575a0;
extern std::uint8_t tapi_disabled_00f575ac;
using TapiCallback = void (__stdcall*)(std::uint32_t, std::uint32_t, std::uint32_t,
                                      std::uint32_t, std::uint32_t, std::uint32_t);
void __stdcall tapi_callback_005c95e0(std::uint32_t, std::uint32_t, std::uint32_t,
                                     std::uint32_t, std::uint32_t, std::uint32_t);
std::int32_t __stdcall tapi_initialize_006c0fd2(std::uint32_t*, HINSTANCE, TapiCallback,
                                              const char*, std::uint32_t*);
std::int32_t __stdcall tapi_shutdown_006c2325(std::uint32_t);

}

namespace nr2003::core {
void __cdecl begin_005c8730(const char*);
void __cdecl end_005c8770();
}
