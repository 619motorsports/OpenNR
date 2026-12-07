#include "../platform/ptr32.h"
#include "socket_handshake.h"

namespace nr2003::network {

// NR2003.exe 005C7330, 83 bytes. The count publication precedes the address stores.
int __cdecl queue_socket_handshake_005c7330() {
    using Word = std::uint32_t;
    const Word count = static_cast<volatile Word&>(reinterpret_cast<Word&>(network_counter_00f48e98));
    if (static_cast<std::int32_t>(count) < 4) {
        const Word output = nr::platform::ptr_to_u32(pending_socket_addresses_00f48418) + count * 20u;
        const Word index = static_cast<volatile Word&>(reinterpret_cast<Word&>(current_socket_index_00f48b94));
        *reinterpret_cast<volatile Word*>(output) = index;
        const Word input = nr::platform::ptr_to_u32(&socket_received_address_00f48b80);
        const Word first = *reinterpret_cast<const volatile Word*>(input);
        static_cast<volatile Word&>(reinterpret_cast<Word&>(network_counter_00f48e98)) = count + 1u;
        *reinterpret_cast<volatile Word*>(output + 4u) = first;
        for (Word offset = 4; offset != 16; offset += 4u) {
            const Word value = *reinterpret_cast<const volatile Word*>(input + offset);
            *reinterpret_cast<volatile Word*>(output + 4u + offset) = value;
        }
    }
    return 1;
}

}
