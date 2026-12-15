#include "../core/scope_exit.h"
#include "../platform/msvc_alias.h"
#include "../platform/ptr32.h"
#include "game_server_view_selection.h"
#include "menus/audio_backend_two.h"
#include <cstddef>
#include <cstdint>
#include <windows.h>
#include "menus/lap_time_class_crt.h"
#include "game_view_pending.h"

// === src/core/game_view_address_lifetime.cpp ===
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG __stdcall InterlockedDecrement(volatile LONG*);

#pragma runtime_checks("", off)

namespace nr2003::core {
namespace {
template<class T = std::uint32_t>
volatile T& view_field(std::uintptr_t address, std::uint32_t offset = 0) {
    return *reinterpret_cast<volatile T*>(address + offset);
}

struct RemoteAddressChild {
    using Delete = void* (__thiscall*)(RemoteAddressChild*, std::uint32_t);
    const Delete* methods;
    volatile LONG count;
};
NR_ASSERT_LAYOUT_32((offsetof(RemoteAddressChild, count) == 4), "");

#pragma pack(push, 1)
struct RemoteAddressChildHome {
    RemoteAddressChild* volatile value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(RemoteAddressChildHome) == 4 && alignof(RemoteAddressChildHome) == 1), "");

RemoteAddressChildHome& remote_address_child_home(void* receiver) {
    return *reinterpret_cast<RemoteAddressChildHome*>(static_cast<std::uint8_t*>(receiver) + 0xe9u);
}
}

// Main 00638770, Server 00638280 (46 bytes). The allocator byte comes from the saved ECX high byte.
void __fastcall construct_game_view_address_00638770(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_field<std::uint8_t>(self, 4) = static_cast<std::uint8_t>(self >> 24u);
    view_field(self, 8) = 0;
    view_field(self, 12) = 0;
    view_field(self, 16) = 0;
    view_field(self, 20) = 0;
    view_field(self, 24) = 0;
    view_field(self, 28) = 0;
    view_field(self, 32) = 0;
    view_field<std::uint8_t>(self, 36) = 0;
    view_field<std::uint8_t>(self) = 0;
}

// Main 0062B4C0, Server 0062AFD0 (56 bytes). The char allocation header is one byte before data.
void __fastcall clear_game_view_record_text_0062b4c0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto data = view_field(self, 8);
    if (data != 0) {
        const auto references = view_field<std::uint8_t>(data - 1u);
        if (references == 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(data - 1u));
        else view_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
    }
    view_field(self, 8) = 0;
    view_field(self, 0xc) = 0;
    view_field(self, 0x10) = 0;
}

// Main 0062B810, Server 0062B320.
void* __fastcall construct_game_view_remote_address_0062b810(void* receiver, void*) {
    construct_game_view_address_00638770(receiver, nullptr);
    remote_address_child_home(receiver).value = nullptr;
    return receiver;
}

// Main 0062B780, Server 0062B290. State 0 covers both releases without clearing the child home.
void __fastcall destroy_game_view_remote_address_0062b780(void* receiver, void*) {
    auto* const child = remote_address_child_home(receiver).value;
    auto _nr_finally = ::nr::make_scope_exit([&]() {
        clear_game_view_record_text_0062b4c0(receiver, nullptr);
    });
    if (child && InterlockedDecrement(&child->count) <= 0)
        child->methods[0](child, 1);
}
}
#pragma runtime_checks("", restore)

// === src/core/game_view_chat_prefix.cpp ===
namespace nr2003::core {
namespace {
std::uint16_t chat_prefix_007566cc[]{'N', '5', '_', 'R', 'A', 'C', 'E', '_', 'C', 'H', 'A', 'T', '_', 0};
}
const std::uint16_t* volatile game_view_chat_prefix_007566e8 = chat_prefix_007566cc;
}

namespace nr2003::server {
namespace {
std::uint16_t chat_prefix_00755734[]{'N', '5', '_', 'R', 'A', 'C', 'E', '_', 'C', 'H', 'A', 'T', '_', 0};
}
const std::uint16_t* volatile game_view_chat_prefix_00755750 = chat_prefix_00755734;
}

namespace nr2003::menus {
// Main 006C5C1A / Server 006C572A, 29 bytes each.
std::uint32_t __cdecl lap_crt_wide_length_006c5c1a(std::uint32_t start) {
#ifndef _WIN32
    const auto* cursor = nr::platform::u32_to_ptr<const volatile std::uint16_t>(start);
    std::uint32_t count = 0;
    while (cursor[count] != 0) ++count;
    return count;
#else
    std::uint32_t cursor = start;
    std::uint16_t word;
    do {
        word = *reinterpret_cast<const volatile std::uint16_t*>(cursor);
        cursor += 2u;
    } while (word != 0);

    // The wrapped byte difference is even, so signed division matches SAR.
    const auto bytes = static_cast<std::int32_t>(cursor - start);
    return static_cast<std::uint32_t>(bytes / 2 - 1);
#endif
}
}

// === src/core/game_view_pending.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
namespace nr2003::core {
// NR2003.exe 00624770..00624775. The storage owner remains unresolved.
std::uint8_t __cdecl game_server_view_pending_00624770() {
    return *static_cast<const volatile std::uint8_t*>(&game_view_pending_00f9cd7d);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)
