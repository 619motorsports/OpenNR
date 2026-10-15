#include "socket_service.h"

#include <cassert>
#include <cstring>

namespace nr2003::network {

// Unlinked until the complete native empty-string owners are proven.
void check_network_message_format() {
    char message[128];
    format_network_message_00619640(message, 128, 0x40E, nullptr);
    assert(std::strcmp(message, "@#1038") == 0);
    format_network_message_00619640(message, 128, 0x40E, "10035");
    assert(std::strcmp(message, "@#1038 10035") == 0);
    format_network_message_00619640(message, 128, 0x40E, "recv failed");
    assert(std::strcmp(message, "@#1038recv failed") == 0);
    format_network_message_00619640(message, 128, -1, "-10035");
    assert(std::strcmp(message, "@#-1-10035") == 0);
}

}
