#include <cstdint>

namespace nr2003::server {
struct StartupSession;

// server.exe 0053B060, 15 bytes. The store leaves the lane in EAX.
std::uint32_t __fastcall mark_session_lane_0053b060(StartupSession* session, void*, std::uint32_t lane) {
    const auto address = reinterpret_cast<std::uintptr_t>(session) + lane + 0x278u;
    *reinterpret_cast<volatile std::uint8_t*>(address) = 1;
    return lane;
}

// server.exe 0053B1B0, 14 bytes. The lane occupies EAX before AL is replaced.
std::uint32_t __fastcall query_session_lane_0053b1b0(StartupSession* session, void*, std::uint32_t lane) {
    const auto address = reinterpret_cast<std::uintptr_t>(session) + lane + 0x308u;
    const auto byte = *reinterpret_cast<volatile std::uint8_t*>(address);
    return (lane & 0xFFFFFF00u) | byte;
}
}
