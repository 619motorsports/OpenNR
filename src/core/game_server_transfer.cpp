#include "game_server_phases.h"

namespace nr2003::core {

using network::context_transfer_pending_005c39b0;
using network::query_context_transfer_005c3a60;
using network::take_context_transfer_005c3ae0;

// NR2003.exe 005A7210, 124 bytes.
void __cdecl update_server_transfer_005a7210(std::uint8_t* context) {
    std::uint8_t transfer_kind = 0;
    std::uint32_t transfer_size = 0;
    std::uint32_t transfer_id = 0;
    if ((context_transfer_pending_005c39b0(context) & 0xffu) == 0) {
        if ((query_context_transfer_005c3a60(context, &transfer_kind, &transfer_size) & 0xffu) == 0) {
            return;
        }
        if ((accept_server_transfer_005a7290(context, transfer_kind, transfer_size) & 0xffu) == 0) {
            return;
        }
    }
    if ((take_context_transfer_005c3ae0(context, &transfer_kind, &transfer_size, &transfer_id) & 0xffu) == 0) {
        return;
    }
    dispatch_server_transfer_005a74f0(context, transfer_kind, transfer_size, transfer_id);
}

}
