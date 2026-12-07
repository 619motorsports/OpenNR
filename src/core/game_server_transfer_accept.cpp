#include "../platform/ptr32.h"
#if defined(NR2003_SERVER_FOREGROUND)
#include "../network/server_context_lifecycle.h"
#else
#include "game_server_phases.h"
#endif
#include "../network/session_transfer_accept.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {
constexpr auto context_index = context_index_005c2920;
constexpr auto *row_base = server_zero_state_00760000;
constexpr auto *reset_base = server_zero_state_00760000;
constexpr auto row_offset = 0x00BE02ECu - 0x00760000u;
constexpr auto reset_offset = 0x00BEAEBAu - 0x00760000u;
} // namespace

// NR2003 Server.exe 005A6DA0.
std::uint32_t __cdecl accept_race_transfer_005a6da0(std::uint8_t *context,
#else
namespace nr2003::core {

namespace {
constexpr auto context_index = network::context_index_005c2e10;
constexpr auto *row_base = game_server_records_00be11a7;
constexpr auto *reset_base = game_server_reset_00bebe46;
constexpr auto row_offset = 0xD5u;
constexpr auto reset_offset = 4u;
} // namespace

// NR2003.exe 005A7290.
std::uint32_t __cdecl accept_server_transfer_005a7290(std::uint8_t *context,
#endif
                                                    std::uint32_t identifier,
                                                    std::uint32_t) {
  std::uint8_t *result;
  const auto identifier_word =
      *reinterpret_cast<volatile std::uint32_t *>(&identifier);
  switch (static_cast<std::uint8_t>(identifier_word)) {
  case 0:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 0xD:
  case 0xE:
  case 0x40:
  case 0x41:
  case 0x42:
  case 0x45:
  case 0xCF:
  case 0xD0:
  case 0xD1: {
    const auto index = static_cast<std::uint32_t>(context_index(context));
    auto *destination =
        reinterpret_cast<void *>(reinterpret_cast<std::uintptr_t>(row_base) +
                                 row_offset + index * 0x3ECu);
    result = network::accept_context_transfer_005c3ab0(context, destination);
    break;
  }
  case 1:
  case 7:
  case 8:
  case 9:
  case 0xA:
  case 0xCC:
  case 0xCD:
  case 0xCE:
    result = network::accept_context_transfer_005c3ab0(context, nullptr);
    break;
  case 0xB:
    result = network::accept_context_transfer_005c3ab0(
        context, reset_base + reset_offset);
    break;
  case 0xC:
    return 1;
  case 0x43:
  case 0x44:
    result = network::reject_context_transfer_005c3ad0(context);
    break;
  default:
    result = network::reject_context_transfer_005c3ad0(context);
    return nr::platform::ptr_to_u32(result) & 0xFFFFFF00u;
  }
  return (nr::platform::ptr_to_u32(result) & 0xFFFFFF00u) | 1;
}
}
