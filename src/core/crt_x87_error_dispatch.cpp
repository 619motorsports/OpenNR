#include "crt_x87_error.h"

#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#define NR2003_X87_DISPATCH crt_x87_error_dispatch_006d6d19
#define NR2003_X87_HANDLE_MASKED crt_x87_handle_masked_006ccd82
#define NR2003_X87_RAISE_RECORD crt_x87_raise_record_006ccacf
#define NR2003_X87_CONTROL crt_x87_control_006cd272
#define NR2003_X87_MATHERR_SELECTOR crt_matherr_selector_0075f4e0
#define NR2003_X87_DEFAULT_MATHERR crt_x87_default_matherr_006d6d16
#define NR2003_X87_SET_ERRNO crt_x87_set_errno_006cd021
namespace nr2003::server {
#else
#define NR2003_X87_DISPATCH crt_x87_error_dispatch_006d7209
#define NR2003_X87_HANDLE_MASKED crt_x87_handle_masked_006cd272
#define NR2003_X87_RAISE_RECORD crt_x87_raise_record_006ccfbf
#define NR2003_X87_CONTROL crt_x87_control_006cd762
#define NR2003_X87_MATHERR_SELECTOR crt_x87_matherr_selector_00760470
#define NR2003_X87_DEFAULT_MATHERR crt_x87_default_matherr_006d7206
#define NR2003_X87_SET_ERRNO crt_x87_set_errno_006cd511
namespace nr2003::core {
#endif

// Main 0x006D7209 / Server 0x006D6D19 (_handle_exc / math error dispatch).
void __cdecl NR2003_X87_DISPATCH(std::int32_t operation, void *error_ptr,
                                 std::uint16_t *control_word_ptr) {
  auto *const err_bytes = static_cast<std::uint8_t *>(error_ptr);
  auto &err_type = *reinterpret_cast<std::int32_t *>(err_bytes);
  std::uint32_t control = *control_word_ptr;

  std::uint32_t mask_flags = 0;
  bool handle_exc = true;
  switch (err_type) {
  case 1:
  case 5:
    mask_flags = 0x08U;
    break;
  case 2:
    mask_flags = 0x04U;
    break;
  case 3:
    mask_flags = 0x11U;
    break;
  case 4:
    mask_flags = 0x12U;
    break;
  case 7:
    err_type = 1;
    handle_exc = false;
    break;
  case 8:
    mask_flags = 0x10U;
    break;
  default:
    handle_exc = false;
    break;
  }

  if (handle_exc) {
    auto *const result_ptr = reinterpret_cast<double *>(err_bytes + 0x18);
    if (NR2003_X87_HANDLE_MASKED(mask_flags, result_ptr, control) == 0) {
      alignas(4) std::uint8_t record[0x58]{};
      auto &rec_flags = *reinterpret_cast<std::uint32_t *>(record + 0x38);
      if (operation == 0x10 || operation == 0x16 || operation == 0x1d) {
        std::memcpy(record + 0x28, err_bytes + 0x10, sizeof(double));
        rec_flags = (rec_flags & 0xffffffe3u) | 0x3u;
      } else {
        rec_flags &= 0xfffffffeu;
      }
      NR2003_X87_RAISE_RECORD(record, &control, mask_flags, operation,
                              reinterpret_cast<double *>(err_bytes + 0x08),
                              result_ptr);
    }
  }

  NR2003_X87_CONTROL(control, 0xFFFFU);
  if (err_type == 8 || NR2003_X87_MATHERR_SELECTOR != 0 ||
      NR2003_X87_DEFAULT_MATHERR(error_ptr) == 0) {
    NR2003_X87_SET_ERRNO(err_type);
  }
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 0x006D6D16..0x006D6D18.
std::int32_t __cdecl crt_x87_default_matherr_006d6d16(void *) { return 0; }
#else
// NR2003.exe 0x006D7206.
std::int32_t __cdecl crt_x87_default_matherr_006d7206(void *) { return 0; }
#endif

} // namespace
