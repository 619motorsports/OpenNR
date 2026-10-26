#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_configure.h"

namespace nr2003::core {
// Main 0054FB50, 46 bytes. Load the decoded FLOAT32 word after unlocking.
__declspec(noinline) double __fastcall load_session_float_0054fb50(void* record) {
    auto* view=static_cast<volatile std::uint32_t*>(record);
    auto* lock_address=static_cast<std::uint8_t*>(record)+12;
    network::lock_protected_005f5890(lock_address);
    auto* key=reinterpret_cast<const volatile std::uint32_t*>(view[2]);
    auto* encoded=reinterpret_cast<const volatile std::uint32_t*>(view[0]);
    const auto encoded_word=*encoded;
    const auto key_word=*key;
    volatile std::uint32_t decoded=encoded_word^key_word;
    network::unlock_protected_005f58a0(lock_address);
    return *reinterpret_cast<const volatile float*>(&decoded);
}
}
