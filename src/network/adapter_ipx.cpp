#include "adapter_discovery.h"
#include "core/task_thread.h"

#include <cstring>

namespace nr2003::network {

int __cdecl enumerate_ipx_005c7b90() {
    int result = 0;
    if (ipx_ready_00f542d4 != 0) return 1;
    if (port_disabled_00f542e2 == 0 && ipx_disabled_00f542e4 == 0) {
        const auto socket_handle = ::socket(6, 2, 1000);
        if (socket_handle != INVALID_SOCKET) {
            sockaddr address;
            // The original initializes and passes only the first fourteen bytes.
            std::memset(&address, 0, 14);
            address.sa_family = 6;
            if (::bind(socket_handle, &address, 14) == 0) {
#ifdef _WIN32
                int length = 14;
#else
                socklen_t length = 14;
#endif
                if (::getsockname(socket_handle, &address, &length) != SOCKET_ERROR) {
                    auto& record = ipx_records_00f48b98[0];
                    record.ras = 0;
                    std::memcpy(record.address, address.sa_data, 10);
                    core::copy_n_006c4b00(record.name, "<lan>", 257);
                    if (format_ipx_005c8320(record.network_text, record.node_text, record.address) != 0) {
                        ipx_ready_00f542d4 = 1;
                        ipx_count_00f542d8 = 1;
                        result = 1;
                    }
                }
            }
            ::closesocket(socket_handle);
            if (result == 1) return 1;
        }
    }
    ipx_count_00f542d8 = 0;
    return result;
}

}
