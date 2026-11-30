#include "game_server_view_selection.h"
#include "menus/lap_time_class_crt.h"

namespace nr2003::core {
namespace {
std::uint16_t chat_prefix_007566cc[]{'N', '5', '_', 'R', 'A', 'C', 'E', '_', 'C', 'H', 'A', 'T', '_', 0};
}
const std::uint16_t* volatile game_view_chat_prefix_007566e8 = chat_prefix_007566cc;
}

namespace nr2003::server {
namespace {
std::uint16_t chat_prefix_00755734[]{'N', '5', '_', 'R', 'A', 'C', 'E', '_', 'C', 'H', 'A', 'T', '_', 0};
}
const std::uint16_t* volatile game_view_chat_prefix_00755750 = chat_prefix_00755734;
}

namespace nr2003::menus {
// Main 006C5C1A / Server 006C572A, 29 bytes each.
std::uint32_t __cdecl lap_crt_wide_length_006c5c1a(std::uint32_t start) {
    std::uint32_t cursor = start;
    std::uint16_t word;
    do {
        word = *reinterpret_cast<const volatile std::uint16_t*>(cursor);
        cursor += 2u;
    } while (word != 0);

    // The wrapped byte difference is even, so signed division matches SAR.
    const auto bytes = static_cast<std::int32_t>(cursor - start);
    return static_cast<std::uint32_t>(bytes / 2 - 1);
}
}
