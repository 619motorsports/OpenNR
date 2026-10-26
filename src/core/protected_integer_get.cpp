#include "protected_integer_lifecycle.h"
#include "network/context_protocol.h"

namespace nr2003::core {
// Main 005A57F0, 38 bytes. Capture the complete decoded word before unlocking.
__declspec(noinline) std::uint32_t __fastcall load_integer_record_005a57f0(void* record) {
    auto* view=static_cast<volatile std::uint32_t*>(record);
    auto* lock_address=static_cast<std::uint8_t*>(record)+12;
    network::lock_protected_005f5890(lock_address);
    auto* key=reinterpret_cast<const volatile std::uint32_t*>(view[2]);
    auto* encoded=reinterpret_cast<const volatile std::uint32_t*>(view[0]);
    const auto encoded_word=*encoded;
    const auto key_word=*key;
    const auto decoded=encoded_word^key_word;
    network::unlock_protected_005f58a0(lock_address);
    return decoded;
}
}
