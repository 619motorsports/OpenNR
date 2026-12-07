#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "short_model_decode.h"
#include "game_server_session_control.h"

#if defined(_WIN32) && (!defined(NR2003_EXTENDED_X87) || !defined(__clang__) || !defined(__i386__))
#error Packet fields require their Clang i386 compiler rule.
#endif
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

namespace nr2003::core {
namespace {
using Word = std::uint32_t;
}

// Main 005A19A0..005A19A6.
__declspec(noinline) Word __fastcall ServerSessionControlModel::tick_005a19a0() {
    return track_reset_field<Word>(this, 0x5bf);
}

// Main 005A2F30..005A2FBF. Capture every output address before the first store.
__declspec(noinline) Word __cdecl decode_short_packet_flags_005a2f30(
    volatile Word*, volatile Word*, volatile Word*, Word) {
    const auto* homes = reinterpret_cast<const volatile Word*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const Word mode = homes[3];
    if (mode > 3u) return mode;
    auto* const first = reinterpret_cast<volatile Word*>(homes[0]);
    auto* const second = reinterpret_cast<volatile Word*>(homes[1]);
    auto* const third = reinterpret_cast<volatile Word*>(homes[2]);
    switch (mode) {
    case 0:
        *first = 0;
        *second = 0;
        *third = 0;
        break;
    case 1:
        *first = 0;
        *second = 0;
        *third = 1;
        break;
    case 2:
        *first = 1;
        *second = 0;
        *third = 0;
        break;
    case 3:
        *first = 1;
        *second = 1;
        *third = 0;
        break;
    }
    return nr::platform::ptr_to_u32(first);
}
}
