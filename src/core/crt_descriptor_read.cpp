#include "crt_descriptor_read.h"
#include "crt_scan.h"

namespace nr2003::core {

// NR2003.exe 006D44BC..006D4520, recovered _read.
std::int32_t __cdecl crt_read_descriptor_006d44bc(std::uint32_t descriptor,
                                                  void *output,
                                                  std::uint32_t count) {
  if (descriptor >= crt_descriptor_count_00faec80 ||
      (crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31].flags &
       1) == 0) {
    *thread_errno_006d0586() = 9;
    *thread_dos_errno_006d058f() = 0;
    return -1;
  }
  crt_lock_descriptor_006d7d28(descriptor);
  const auto result =
      crt_read_descriptor_locked_006d4521(descriptor, output, count);
  crt_unlock_descriptor_006d7d87(descriptor);
  return result;
}

// NR2003.exe 006D4521..006D46F9, recovered _read_lk.
__declspec(noinline) std::int32_t __cdecl
crt_read_descriptor_locked_006d4521(std::uint32_t descriptor, void *output,
                                    std::uint32_t count) {
  return descriptor_io::read_locked<
      thread_errno_006d0586, thread_dos_errno_006d058f,
      map_thread_error_006d0513, crt_seek_descriptor_locked_006d475f>(
      crt_descriptor_blocks_00faeb80, static_cast<std::int32_t>(descriptor),
      output, count,
      [](CrtDescriptor &row) -> std::uint8_t & { return row.unknown_05[0]; });
}

} // namespace nr2003::core
