#include "rts_directory_state.h"
#include "../network/rts_runtime_startup.h"

namespace nr::physics {

// rts.dll 10005880, 25 bytes.
std::uint32_t __cdecl rts_file_get_directory_direct_10005880(char *output) {
  return nr2003::network::rts_runtime_getcwd_10017f78(output, 0x403) != nullptr
             ? 1u
             : 0u;
}

// rts.dll 10005A40, 18 bytes. The output argument reload follows the CRT call.
std::uint32_t __cdecl
rts_file_get_drive_direct_10005a40(std::uint32_t *output) {
  const auto drive = rts_get_drive_10017128();
  **reinterpret_cast<std::uint32_t *volatile *>(&output) = drive - 1u;
  return 1;
}

// rts.dll 10005B00, 20 bytes.
std::uint32_t __cdecl rts_file_set_drive_direct_10005b00(std::uint32_t drive) {
  return rts_set_drive_1001716b(drive + 1u) == 0 ? 1u : 0u;
}

// rts.dll 10007E60, 61 bytes. Failure decrements the live counter, not its
// captured value.
std::uint32_t __cdecl rts_file_push_directory_direct_10007e60() {
  const auto depth = rts_directory_depth_1002b3c4;
  if (depth >= 7)
    return 0;
  const auto next = static_cast<std::uint32_t>(depth) + 1u;
  rts_directory_depth_1002b3c4 = static_cast<std::int32_t>(next);
  auto *output = reinterpret_cast<char *>(
      reinterpret_cast<std::uintptr_t>(rts_directory_stack_1003ced8) +
      next * 0x201u);
  if (nr2003::network::rts_runtime_getcwd_10017f78(output, 0x200) != nullptr)
    return 1;
  rts_directory_depth_1002b3c4 = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(rts_directory_depth_1002b3c4) - 1u);
  return 0;
}

// rts.dll 10007EA0, 47 bytes. The callback can change the live counter.
std::uint32_t __cdecl rts_file_pop_directory_direct_10007ea0() {
  const auto depth = rts_directory_depth_1002b3c4;
  if (depth < 0)
    return 0;
  const auto path = reinterpret_cast<const char *>(
      reinterpret_cast<std::uintptr_t>(rts_directory_stack_1003ced8) +
      static_cast<std::uint32_t>(depth) * 0x201u);
  const auto result = rts_change_directory_direct_10007bb0(path);
  rts_directory_depth_1002b3c4 = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(rts_directory_depth_1002b3c4) - 1u);
  return static_cast<std::uint32_t>(result);
}

} // namespace nr::physics
