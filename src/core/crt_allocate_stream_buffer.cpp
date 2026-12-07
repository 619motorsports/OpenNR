#include "../platform/ptr32.h"
#include "crt_formatted_output.h"

namespace nr2003::core {
namespace {
#pragma pack(push, 1)
struct StreamBufferWords {
    volatile std::uint32_t current, remaining, buffer, flags, descriptor, small, capacity;
};
#pragma pack(pop)
}

// Main 006D646F. Capture the stream home only after allocation returns.
void __cdecl crt_allocate_stream_buffer_006d646f(CrtStream* volatile stream) {
    auto& requests = static_cast<volatile std::uint32_t&>(crt_stream_buffer_requests_00f9f240);
    requests = requests + 1u;
    const auto allocation = nr::platform::ptr_to_u32(crt_allocate_006c683a(0x1000));
    auto* const state = reinterpret_cast<StreamBufferWords*>(stream);
    state->buffer = allocation;
    if (allocation != 0) {
        state->flags |= 8u;
        state->capacity = 0x1000;
    } else {
        state->flags |= 4u;
        state->buffer = nr::platform::ptr_to_u32(state) + 0x14u;
        state->capacity = 2;
    }
    const auto buffer = state->buffer;
    state->remaining &= 0u;
    state->current = buffer;
}

}
