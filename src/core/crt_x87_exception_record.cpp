#include "crt_x87_error.h"

#include <Windows.h>
#include <cstdint>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr2003::core {
#endif

// Main 006CCFBF / Server 006CCACF: populate _FPIEEE_RECORD, raise SEH exception, and apply updates.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl crt_x87_raise_record_006ccacf(
#else
void __cdecl crt_x87_raise_record_006ccfbf(
#endif
    void* record_ptr,
    std::uint32_t* control_ptr,
    std::uint32_t cause_flags,
    std::uint32_t operation,
    const double* arg1,
    double* result) {
    auto* const rec = static_cast<std::uint32_t*>(record_ptr);
    auto* const rec_bytes = static_cast<std::uint8_t*>(record_ptr);

    rec[1] = 0; // Cause
    rec[2] = 0; // Enable
    rec[3] = 0; // Status

    DWORD exception_code = cause_flags;
    if (cause_flags & 0x10u) {
        exception_code = STATUS_FLOAT_INEXACT_RESULT;
        rec[1] |= 0x01u;
    }
    if (cause_flags & 0x02u) {
        exception_code = STATUS_FLOAT_UNDERFLOW;
        rec[1] |= 0x02u;
    }
    if (cause_flags & 0x01u) {
        exception_code = STATUS_FLOAT_OVERFLOW;
        rec[1] |= 0x04u;
    }
    if (cause_flags & 0x04u) {
        exception_code = STATUS_FLOAT_DIVIDE_BY_ZERO;
        rec[1] |= 0x08u;
    }
    if (cause_flags & 0x08u) {
        exception_code = STATUS_FLOAT_INVALID_OPERATION;
        rec[1] |= 0x10u;
    }

    const std::uint32_t unmasked = ~(*control_ptr);
    if (unmasked & 0x01u) rec[2] |= 0x10u;
    if (unmasked & 0x04u) rec[2] |= 0x08u;
    if (unmasked & 0x08u) rec[2] |= 0x04u;
    if (unmasked & 0x10u) rec[2] |= 0x02u;
    if (unmasked & 0x20u) rec[2] |= 0x01u;

#if defined(NR2003_SERVER_FOREGROUND)
    const auto status = static_cast<std::uint32_t>(crt_x87_status_006cd255());
#else
    const auto status = static_cast<std::uint32_t>(crt_x87_status_006cd745());
#endif
    if (status & 0x01u) rec[3] |= 0x10u;
    if (status & 0x04u) rec[3] |= 0x08u;
    if (status & 0x08u) rec[3] |= 0x04u;
    if (status & 0x10u) rec[3] |= 0x02u;
    if (status & 0x20u) rec[3] |= 0x01u;

    switch (*control_ptr & 0x0c00u) {
    case 0x0000u:
        rec[0] &= ~0x3u;
        break;
    case 0x0400u:
        rec[0] = (rec[0] & ~0x3u) | 0x1u;
        break;
    case 0x0800u:
        rec[0] = (rec[0] & ~0x3u) | 0x2u;
        break;
    case 0x0c00u:
        rec[0] |= 0x3u;
        break;
    default:
        break;
    }

    switch (*control_ptr & 0x0300u) {
    case 0x0300u:
        rec[0] &= ~0x1cu;
        break;
    case 0x0200u:
        rec[0] = (rec[0] & ~0x1cu) | 0x04u;
        break;
    case 0x0000u:
        rec[0] = (rec[0] & ~0x1cu) | 0x08u;
        break;
    default:
        break;
    }

    rec[0] = (rec[0] & 0xfffe001fu) | ((operation & 0xfffu) << 5);

    // Operand 1: valid binary64 at +0x10, flags at +0x20.
    rec[8] = (rec[8] & 0xffffffe3u) | 0x03u;
    std::memcpy(rec_bytes + 0x10, arg1, sizeof(double));

    // Result: valid binary64 at +0x40, flags at +0x50.
    rec[20] = (rec[20] & 0xffffffe3u) | 0x03u;
    std::memcpy(rec_bytes + 0x40, result, sizeof(double));

#if defined(NR2003_SERVER_FOREGROUND)
    crt_x87_clear_status_006cd263();
#else
    crt_x87_clear_status_006cd753();
#endif

    const auto exc_arg = reinterpret_cast<ULONG_PTR>(record_ptr);
    RaiseException(exception_code, 0, 1, &exc_arg);

    // Propagate any handler-modified enable mask, rounding mode, precision, and result.
    if (rec[2] & 0x10u) *control_ptr &= ~0x01u;
    if (rec[2] & 0x08u) *control_ptr &= ~0x04u;
    if (rec[2] & 0x04u) *control_ptr &= ~0x08u;
    if (rec[2] & 0x02u) *control_ptr &= ~0x10u;
    if (rec[2] & 0x01u) *control_ptr &= ~0x20u;

    switch (rec[0] & 0x3u) {
    case 0:
        *control_ptr &= ~0x0c00u;
        break;
    case 1:
        *control_ptr = (*control_ptr & ~0x0c00u) | 0x0400u;
        break;
    case 2:
        *control_ptr = (*control_ptr & ~0x0c00u) | 0x0800u;
        break;
    case 3:
        *control_ptr |= 0x0c00u;
        break;
    default:
        break;
    }

    switch ((rec[0] >> 2) & 0x7u) {
    case 0:
        *control_ptr = (*control_ptr & ~0x0300u) | 0x0300u;
        break;
    case 1:
        *control_ptr = (*control_ptr & ~0x0300u) | 0x0200u;
        break;
    case 2:
        *control_ptr &= ~0x0300u;
        break;
    default:
        break;
    }

    std::memcpy(result, rec_bytes + 0x40, sizeof(double));
}

} // namespace
