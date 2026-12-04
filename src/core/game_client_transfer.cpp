#include "network/session_transfer_queries.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
struct StartupBackground;
extern StartupBackground* volatile background_interface_00bdfeb0;
void __cdecl dispatch_client_transfer_005b5ca0(std::uint8_t*, std::uint8_t, std::uint32_t, void*);
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
void* __cdecl server_background_interface_00538b20();
void __cdecl dispatch_client_transfer_005b6190(std::uint8_t*, std::uint8_t, std::uint32_t, void*);
#endif

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
auto* const summary_packet = server_zero_state_00760000 + (0x00c06848 - 0x00760000);
auto* const weekend_packet = server_zero_state_00760000 + (0x00c06168 - 0x00760000);
std::uint8_t* recorder() { return reinterpret_cast<std::uint8_t*>(background_interface_00bdfeb0); }
constexpr auto dispatch = dispatch_client_transfer_005b5ca0;
#else
auto* const summary_packet = main_zero_state_00761000 + (0x00c077d8 - 0x00761000);
auto* const weekend_packet = main_zero_state_00761000 + (0x00c070f8 - 0x00761000);
std::uint8_t* recorder() { return static_cast<std::uint8_t*>(server_background_interface_00538b20()); }
constexpr auto dispatch = dispatch_client_transfer_005b6190;
#endif

#pragma pack(push, 1)
template<class T> struct Packed { T value; };
#pragma pack(pop)

template<class T> volatile T& field(std::uint8_t* base, unsigned offset) {
    return reinterpret_cast<volatile Packed<T>*>(base + offset)->value;
}

// Main 005C3AB0 / 005C3AD0; Server 005C35C0 / 005C35E0.
void admit_payload(std::uint8_t* current, void* buffer) {
    field<void*>(current, 0x5e7) = buffer;
    field<std::uint8_t>(current, 0x5eb) = 1;
}
void reject_payload(std::uint8_t* current) { field<std::uint8_t>(current, 0x5ec) = 1; }

// Main 005B5D30 / Server 005B5840 advance the pump even after a bad size.
bool accept_client_transfer(std::uint8_t* current, std::uint8_t kind, std::uint32_t size) {
    switch (kind) {
    case 0x44:
        admit_payload(current, recorder() + 0x24);
        return true;
    case 0x82:
        if (size > 0x804) break;
        [[fallthrough]];
    case 0x40: case 0x41: case 0x42: case 0x43: case 0x45:
    case 0x80: case 0x81: case 0x83: case 0x86: case 0x87: case 0x89:
    case 0xc0: case 0xc1: case 0xc2: case 0xc3: case 0xc4: case 0xc5:
    case 0xc6: case 0xc7: case 0xc9: case 0xca: case 0xcb: case 0xd1:
        admit_payload(current, summary_packet);
        return true;
    case 0x84:
        if (size > 0xda) break;
        admit_payload(current, weekend_packet);
        return true;
    case 0x85:
        if (size > 0x1a) break;
        admit_payload(current, recorder() + 0x46d);
        return true;
    case 0x88:
        if (size > 0x4b0) break;
        admit_payload(current, recorder() + 0x48d);
        field<std::uint32_t>(recorder(), 0x487) = size / 12;
        return true;
    case 0xc8: case 0xd3:
        admit_payload(current, nullptr);
        return true;
    default:
        reject_payload(current);
        return false;
    }
    reject_payload(current);
    return true;
}
}

// Keep the call in this file: the dispatcher rereads its public stack words.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl update_client_transfer_005b57c0(void* socket_context) {
#else
void __cdecl update_client_transfer_005b5cb0(void* socket_context) {
#endif
    auto* const current = static_cast<std::uint8_t*>(socket_context);
    std::uint8_t kind;
    std::uint32_t size, data;
    if ((network::context_transfer_pending_005c39b0(current) & 0xffu) == 0 &&
        ((network::query_context_transfer_005c3a60(current, &kind, &size) & 0xffu) == 0 ||
         !accept_client_transfer(current, kind, size))) return;
    if ((network::take_context_transfer_005c3ae0(current, &kind, &size, &data) & 0xffu) == 0) return;
    dispatch(current, kind, size, reinterpret_cast<void*>(data));
}

}
