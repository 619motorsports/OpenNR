#include "session_transfer_accept.h"

namespace nr2003::network {

// NR2003.exe 005C3AB0, 22 bytes. EAX retains the captured context pointer.
std::uint8_t* __cdecl accept_context_transfer_005c3ab0(std::uint8_t* context, void* destination) {
    *reinterpret_cast<void* volatile*>(context + 0x5E7) = destination;
    *reinterpret_cast<volatile std::uint8_t*>(context + 0x5EB) = 1;
    return context;
}

// NR2003.exe 005C3AD0, 12 bytes.
std::uint8_t* __cdecl reject_context_transfer_005c3ad0(std::uint8_t* context) {
    *reinterpret_cast<volatile std::uint8_t*>(context + 0x5EC) = 1;
    return context;
}

}
