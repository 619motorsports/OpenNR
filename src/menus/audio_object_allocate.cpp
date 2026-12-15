#include "network/protocol_buffer_reader.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "menus/audio_backend_two.h"
#include "menus/layout_button_shared.h"
#include "menus/view_object_initialize.h"
#include "core/crt_memory.h"
#include "core/crt_error_text.h"
#include <windows.h>
#include <intrin.h>

using namespace nr2003::core;
using namespace nr2003::network;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::menus {
// Main 00401D10..00401D2C publishes the actual caller home to the allocator.
__declspec(noinline) void* __cdecl allocate_no_track_object_00401d10(std::uint32_t size) {
#ifndef _WIN32
    void* allocation = nullptr;
    const auto status = mem_allocate_005cfce4(&allocation, size);
    return status != 0 ? allocation : nullptr;
#else
    (void)size;
    using Word = std::uint32_t;
    auto* home = static_cast<void**>(_AddressOfReturnAddress()) + 1;
    const Word requested = *reinterpret_cast<const volatile Word*>(home);
    const auto status = mem_allocate_005cfce4(home, requested);
    const Word updated = *reinterpret_cast<const volatile Word*>(home);
    return reinterpret_cast<void*>(status != 0 ? updated : 0u);
#endif
}

}
#pragma runtime_checks("", restore)
