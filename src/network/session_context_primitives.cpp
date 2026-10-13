#include "session_contexts.h"
#include "context_protocol_internal.h"

namespace nr2003::network {

void __cdecl release_primary_context_005c28c0(std::uint8_t* context) {
    context[0] = 0;
    context_store(context, 9, std::uint32_t{0});
}

void __cdecl release_alternative_context_005c29d0(std::uint8_t* context) {
    context[0] = 0;
    context_store(context, 9, std::uint32_t{0});
}

void __cdecl request_context_close_005c2ce0(std::uint8_t* context) {
    context[0x24] = 1;
}

}
