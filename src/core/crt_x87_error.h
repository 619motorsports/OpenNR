#pragma once

#include "crt_x87.h"

namespace nr2003::core {

extern const std::uint32_t crt_x87_zero_006ffab8[2];
extern std::uint32_t crt_x87_infinity_0075d560[2];
extern std::uint32_t crt_x87_maximum_0075d570[2];
extern std::uint8_t crt_x87_large_0075d588[10];
extern std::uint8_t crt_x87_tiny_0075d594[10];
extern std::int32_t crt_x87_matherr_selector_00760470;

void __cdecl crt_x87_raise_record_006ccfbf(void *, std::uint32_t *,
                                           std::uint32_t, std::uint32_t,
                                           const double *, double *);
std::uint8_t __cdecl crt_x87_handle_masked_006cd272(std::uint32_t, double *,
                                                    std::uint32_t);
void __cdecl crt_x87_set_errno_006cd511(std::int32_t);
std::int32_t __cdecl crt_x87_control_006cd762(std::uint32_t, std::uint32_t);
std::int32_t __cdecl crt_x87_default_matherr_006d7206(void *);
void __cdecl crt_x87_raise_flags_006cd785(std::uint32_t);
// Private x87 results remain in ST0. Callers capture them through assembly.
void __cdecl crt_x87_decompose_006cd684(double, std::int32_t *);
std::int32_t __cdecl crt_x87_status_006cd745();
std::int32_t __cdecl crt_x87_clear_status_006cd753();
double __cdecl crt_x87_set_exponent_006cd59d(double, std::int32_t);
void check_crt_x87_error_primitives();

} // namespace nr2003::core

namespace nr2003::server {
extern const std::uint32_t crt_x87_zero_006feab8[2];
extern std::uint32_t crt_x87_infinity_0075c5d0[2];
extern std::uint32_t crt_x87_maximum_0075c5e0[2];
extern std::uint8_t crt_x87_large_0075c5f8[10];
extern std::uint8_t crt_x87_tiny_0075c604[10];
extern const double crt_fdiv_limit_006fea70;
extern double crt_modf_nan_0075c5d8;
extern volatile std::int32_t crt_matherr_selector_0075f4e0;

void __cdecl crt_x87_raise_record_006ccacf(void *, std::uint32_t *,
                                           std::uint32_t, std::uint32_t,
                                           const double *, double *);
std::uint8_t __cdecl crt_x87_handle_masked_006ccd82(std::uint32_t, double *,
                                                    std::uint32_t);
void __cdecl crt_x87_set_errno_006cd021(std::int32_t);
std::int32_t __cdecl crt_x87_default_matherr_006d6d16(void *);
void __cdecl crt_x87_raise_flags_006cd295(std::uint32_t);
void __cdecl crt_x87_error_dispatch_006d6d19(std::int32_t, void *,
                                             std::uint16_t *);

double __cdecl crt_x87_set_exponent_006cd0ad(double, std::int32_t);
// The mantissa stays in ST0 for assembly callers.
void __cdecl crt_x87_decompose_006cd194(double, std::int32_t *);
std::int32_t __cdecl crt_x87_control_006cd272(std::uint32_t, std::uint32_t);
std::int32_t __cdecl crt_x87_status_006cd255();
std::int32_t __cdecl crt_x87_clear_status_006cd263();
} // namespace nr2003::server
