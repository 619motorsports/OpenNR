#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_configure.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "network/context_protected.h"
namespace nr2003::server {
#define LOAD_SESSION_FLOAT load_session_float_0054f660
constexpr auto enter_record = lock_protected_005f53a0;
constexpr auto leave_record = unlock_protected_005f53b0;
#else
namespace nr2003::core {
#define LOAD_SESSION_FLOAT load_session_float_0054fb50
constexpr auto enter_record = network::lock_protected_005f5890;
constexpr auto leave_record = network::unlock_protected_005f58a0;
#endif

// Main 0054FB50 and Server 0054F660 load the decoded word after unlocking.
__declspec(noinline) double __fastcall LOAD_SESSION_FLOAT(void* record) {
    auto* view=static_cast<volatile std::uint32_t*>(record);
    auto* lock_address=static_cast<std::uint8_t*>(record)+12;
    enter_record(lock_address);
    auto* key=reinterpret_cast<const volatile std::uint32_t*>(view[2]);
    auto* encoded=reinterpret_cast<const volatile std::uint32_t*>(view[0]);
    const auto encoded_word=*encoded;
    const auto key_word=*key;
    volatile std::uint32_t decoded=encoded_word^key_word;
    leave_record(lock_address);
    return *reinterpret_cast<const volatile float*>(&decoded);
}
}
