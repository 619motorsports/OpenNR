#pragma once

#include <cstdint>

namespace nr2003::core {

extern std::int32_t crt_x87_fast_mode_00f9f1cc;
extern const std::uint32_t crt_x87_one_006fff80[2];
extern const std::uint16_t crt_x87_control_006fff88;
extern const std::uint8_t crt_x87_period_006fff8a[10];
extern std::uint8_t crt_x87_nan_0075d5a0[10];
extern char crt_x87_name_sin_0075cc40[16];
extern char crt_x87_name_cos_0075cc50[16];
extern char crt_x87_name_sqrt_0075cc60[16];

std::uint32_t __cdecl crt_x87_classify_006cff08(double);
void check_crt_x87_classifier();

// Internal entries use incoming EFLAGS, EAX, ST0, and an existing math stack
// frame.
void __cdecl crt_x87_sqrt_006c6ebd();
void __cdecl crt_x87_cos_006c6e0d();
void __cdecl crt_x87_sin_006c6d5d();
// Private stack ABI: the incoming DWORD at [ESP + 4] also holds the
// control-word scratch.
void __cdecl crt_x87_set_precision_006cfe95();
void __cdecl crt_x87_nan_006cfeac();
// Tail entry with a saved control DWORD above the inherited return address.
void __cdecl crt_x87_control_exit_006cff1e();
void __cdecl crt_x87_math_exit_006cff2b();
void __cdecl crt_x87_error_frame_006cfe37();

// Genuine original dependency. No host matherr or exception substitution.
void __cdecl crt_x87_error_dispatch_006d7209(std::int32_t, void *,
                                             std::uint16_t *);

} // namespace nr2003::core

namespace nr2003::server {

extern volatile std::int32_t crt_fast_math_00f9e23c;
extern std::uint8_t crt_x87_nan_0075c610[10];
extern const std::uint32_t crt_x87_one_006fef80[2];

// Private stack ABI: the incoming DWORD at [ESP + 4] also holds the
// control-word scratch.
void __cdecl crt_x87_set_precision_006cf9a5();
void __cdecl crt_x87_nan_006cf9bc();
// Tail entry with a saved control DWORD above the inherited return address.
void __cdecl crt_x87_control_exit_006cfa2e();
void __cdecl crt_x87_math_exit_006cfa3b();
void __cdecl crt_x87_error_frame_006cf947();

} // namespace nr2003::server
