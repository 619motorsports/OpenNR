#include "menu_voice_lifecycle.h"
#include "../network/session_transition.h"
#include <intrin.h>

namespace nr2003::menus {
using network::release_session_object_holder_004ed160;

// 00619CC0 uses the incoming gain word as the temporary voice holder.
std::uint32_t __fastcall play_menu_resource_sound_00619cc0(void* receiver, void*, std::uint32_t gain) {
    auto** const temporary = static_cast<void**>(_AddressOfReturnAddress()) + 1;
    const auto source = *reinterpret_cast<const std::uint32_t*>(static_cast<const std::uint8_t*>(receiver) + 0xc);
    auto** const result = create_menu_voice_holder_004ed0d0(temporary, nullptr, source, 0, 0, 0, gain, 0x3f, 0, 0, 0, 0);
    return release_session_object_holder_004ed160(temporary, reinterpret_cast<std::uintptr_t>(result));
}
}
