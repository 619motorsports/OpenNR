#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "game_server_view_selection.h"
#include "game_server_view_queries.h"
#include "game_server_view_transfer.h"
#include "game_server_discovery_storage.h"
#include "network/socket_startup.h"
#include "network/session_activation.h"
#include "network/protocol_stream.h"
#include "menus/audio_backend_two.h"
#include "menus/audio_object_allocate.h"
#include "menus/worker_stop_event.h"
#include "native_protocol_strings.h"
#include "network/address_enumeration.h"
#include "network/socket_service.h"
#include "network/worker_backend_frames.h"
#include "network/worker_reference_lifetime.h"
#include "network/worker_packet_protocol_dependencies.h"
#include "crt_c_initializers.h"
#include "crt_formatted_output.h"
#include "crt_memory.h"
#include "crt_locks.h"
#include "game_server_receive.h"
#include "game_server_status_packets.h"
#include "network/protocol_buffer_reader.h"
#include "menus/race_result_submission.h"
#include "runtime/rts.h"
#include "crt_strings.h"
#include "crt_locale.h"
#include "game_startup_text.h"
#include "game_main.h"
#include "menus/diagnostic_configuration.h"
#include "menus/lap_time_class.h"
#include "menus/worker_join.h"
#include "network/crt_thread.h"
#include "crt_diagnostic_output.h"
#include "crt_error.h"
#include "crt_startup.h"
#include "crt_stream_open.h"
#include <cstdarg>
#include <cstddef>
#include <intrin.h>
#include <windows.h>
#include <dbghelp.h>
#undef InterlockedIncrement
extern "C" __declspec(dllimport) LONG __stdcall InterlockedIncrement(volatile LONG*);
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG __stdcall InterlockedDecrement(volatile LONG*);
// Original wsock32.dll IAT cells:006E9438 ordinal10,006E9434 ordinal11,006E945C ordinal52.
extern "C" unsigned long (WSAAPI* volatile game_view_inet_addr_import)(const char*);
extern "C" char* (WSAAPI* volatile game_view_inet_ntoa_import)(in_addr);
extern "C" hostent* (WSAAPI* volatile game_view_gethostbyname_import)(const char*);
#pragma comment(linker, "/alternatename:_game_view_inet_addr_import=__imp__inet_addr@4")
#pragma comment(linker, "/alternatename:_game_view_inet_ntoa_import=__imp__inet_ntoa@4")
#pragma comment(linker, "/alternatename:_game_view_gethostbyname_import=__imp__gethostbyname@4")
#pragma intrinsic(_AddressOfReturnAddress)

namespace nr2003::core {
alignas(4) std::uint8_t server_selection_wait_0074ee8c[4]{10};
alignas(2) std::uint8_t game_view_default_port_00756698[2]{0xff, 0xff};
alignas(4) std::uint8_t game_view_countdown_007566ec[4]{0xff, 0xff, 0xff, 0xff};
std::uint32_t game_view_interrupt_007566f4 = 0x7fffffff;

std::uint16_t game_view_suffix_00756808[]{'/', 0};
alignas(2) std::uint8_t game_view_discovery_suffix_007569bc[]{'/', 0, 0, 0};
alignas(2) std::uint8_t game_view_discovery_prefix_007569c0[]{'p', 0, 'r', 0, 'o', 0, 'b', 0, 'e', 0, '_', 0, 0, 0};
std::uint8_t game_view_discovery_format_007569d0[] = "%S";
alignas(2) std::uint8_t game_view_initial_suffix_007569d4[]{'/', 0, 0, 0};
std::uint8_t game_view_histories_obtained_00756c2c[] = "...Obtained all user histories.  Processing race results.";
alignas(2) std::uint8_t game_view_refresh_suffix_00756de8[]{'/', 0, 0, 0};
alignas(2) std::uint8_t game_view_pending_name_format_00756dec[]{
    '%', 0, 's', 0, '%', 0, '0', 0, '8', 0, 'x', 0, '_', 0, '%', 0, 'S', 0, 0, 0
};
std::uint8_t game_view_address_format_007570a8[] = "%s:%d";

// Main 0056E170, 17 bytes. Only negative values reset.
std::int32_t __cdecl server_selection_wait_0056e170() {
    auto& field = *reinterpret_cast<volatile std::int32_t*>(server_selection_wait_0074ee8c);
    const auto value = field;
    if (value >= 0) return value;
    field = 0;
    return 0;
}

#pragma runtime_checks("", off)
namespace {
using ViewWord = std::uint32_t;
template<class T = ViewWord>
volatile T& view_field(std::uintptr_t address, ViewWord offset = 0) {
    return *reinterpret_cast<volatile T*>(address + offset);
}

void invoke_view_method(std::uintptr_t object, ViewWord offset) {
    const auto table = view_field(object);
    const auto method = view_field(table, offset);
    reinterpret_cast<void(__thiscall*)(void*)>(method)(reinterpret_cast<void*>(object));
}

struct ViewLockScope {
    volatile ViewWord section;
    volatile ViewWord depth;
    explicit ViewLockScope(std::uintptr_t address) : section(static_cast<ViewWord>(address)) {
        EnterCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(address));
        depth = 1;
    }
    ~ViewLockScope() noexcept(false) { release_game_view_lock_006357a0(this, nullptr); }
    void release() { release_game_view_lock_006357a0(this, nullptr); }
};

void complete_view_timer(std::uintptr_t self, const volatile ViewWord* status_home) {
    ViewLockScope lock(self + 8u);
    if (view_field(self, 0x34) != 100000u) return;
    const auto status = *status_home;
    view_field(self, 0x34) = status;
    view_field<std::uint8_t>(self, 0x38) = 1;
    lock.release();
    if (view_field(self, 0x30) == 1)
        queue_game_view_timer_0064c400(reinterpret_cast<void*>(self), nullptr);
}

struct ViewRecordTextScope {
    std::uintptr_t receiver;
    bool armed = true;
    ~ViewRecordTextScope() noexcept(false) {
        if (armed) clear_game_view_record_text_0062b4c0(reinterpret_cast<void*>(receiver), nullptr);
    }
};

struct ViewClientBaseScope {
    void* receiver;
    bool armed = true;
    ~ViewClientBaseScope() noexcept(false) {
        if (armed) destroy_game_view_client_base_0067c7f0(receiver, nullptr);
    }
};

struct ViewClientSlotScope {
    void* receiver;
    bool armed = true;
    ~ViewClientSlotScope() noexcept(false) {
        if (armed) release_game_view_client_slot_006473d0(receiver, nullptr);
    }
};

struct ViewArrayScope {
    volatile ViewWord* homes;
    bool completed = false;
    ~ViewArrayScope() noexcept(false) {
        if (!completed) {
            const auto destructor = homes[4];
            const auto count = homes[3];
            const auto stride = homes[2];
            const auto cursor = homes[1];
            unwind_game_view_array_006c81a6(reinterpret_cast<void*>(cursor), stride, count,
                reinterpret_cast<void*>(destructor));
        }
    }
};

struct ViewReferenceScope {
    volatile ViewWord value;
    bool armed = true;
    ~ViewReferenceScope() noexcept(false) {
        if (armed) {
            release_game_view_reference_00637000(const_cast<ViewWord*>(&value), nullptr);
        }
    }
    void release() {
        const auto object = value;
        armed = false;
        if (object != 0) reinterpret_cast<GameViewChannel*>(object)->release_0062bf50();
    }
};

struct ViewReferenceHomeScope {
    volatile ViewWord* home;
    bool armed = true;
    ~ViewReferenceHomeScope() noexcept(false) {
        if (armed) release_game_view_reference_0062bf00(const_cast<ViewWord*>(home), nullptr);
    }
};

struct ViewTimerValueScope {
    void* value;
    bool armed = true;
    ~ViewTimerValueScope() noexcept(false) {
        if (armed) destroy_game_view_timer_value_0064c330(value, nullptr);
    }
};
}

// Main 00623660,14 bytes. The full DWORD is tested, not its low byte.
std::uint8_t __cdecl game_view_discovery_blocked_00623660() {
    return view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74)) != 0;
}

// Main 00639790,32 bytes. Only the three words at offset 16h are compared.
std::uint8_t __fastcall equal_game_view_address_00639790(void* receiver, void*, const void* key) {
    const auto left = reinterpret_cast<std::uintptr_t>(receiver) + 0x16u;
    const auto right = reinterpret_cast<std::uintptr_t>(key) + 0x16u;
    for (ViewWord index = 0; index != 3; ++index) {
        const auto other = view_field<std::uint16_t>(right, index * 2u);
        if (view_field<std::uint16_t>(left, index * 2u) != other) return 0;
    }
    return 1;
}

// Main 00623670,68 bytes. Port and deadline reads follow the address query.
std::uint8_t __cdecl game_view_discovery_ready_00623670() {
    if (game_view_discovery_blocked_00623660() != 0) return 0;
    if (equal_game_view_address_00639790(game_view_local_address_00f99a34, nullptr,
            game_view_remote_address_00f78970) != 0) {
        const auto port = view_field<std::uint16_t>(
            reinterpret_cast<std::uintptr_t>(game_view_local_port_00f9cae4));
        if (port == view_field<std::uint16_t>(
                reinterpret_cast<std::uintptr_t>(game_view_remote_port_00f78a5d))) {
            const auto tick = network::interrupt_count_005f7cd0();
            const auto deadline = static_cast<std::int32_t>(view_field(
                reinterpret_cast<std::uintptr_t>(game_view_discovery_deadline_00f99a70)));
            if (tick < deadline) return 0;
        }
    }
    return 1;
}

// Main 00623F40,27 bytes; Main00624580,6 bytes.
std::uint8_t __cdecl game_view_initial_connection_00623f40() {
    if (view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f9caf8)) != 0) return 0;
    return *static_cast<volatile std::uint8_t*>(server_discovery_initial_00f9cd8d) != 0;
}
std::uint8_t __cdecl game_view_connection_pending_00624580() {
    return *static_cast<volatile std::uint8_t*>(game_view_connection_pending_00f9cd8f);
}

// Main 00624280,40 bytes. The unaligned deadline is read after the clock call.
std::uint8_t __cdecl game_view_reset_pending_00624280() {
    if (*static_cast<volatile std::uint8_t*>(server_discovery_pending_00f9cd8e) == 0) return 0;
    const auto tick = network::interrupt_count_005f7cd0();
    const auto deadline = static_cast<std::int32_t>(view_field(
        reinterpret_cast<std::uintptr_t>(game_view_reset_deadline_00f78a5f)));
    if (deadline > tick) return 0;
    return *static_cast<volatile std::uint8_t*>(server_discovery_mode_00f9cd8c) == 0;
}

// Main 00669DD0,11 bytes.
void __thiscall GameViewWorker::reset_00669dd0() {
    view_field(reinterpret_cast<std::uintptr_t>(this), 0x217c) = 0;
}

// Main 0062F230,81 bytes. Capture the real input home after the old slot read.
__declspec(noinline) void* __thiscall GameViewClientSlot::replace_0062f230(void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto previous = view_field(self);
    const auto incoming = homes[1];
    if (previous != incoming) {
        if (previous != 0) reinterpret_cast<GameViewChannel*>(previous)->release_0062bf50();
        if (incoming != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(incoming + 4u));
        view_field(self) = incoming;
    }
    return reinterpret_cast<void*>(incoming);
}

// Main 0064DD90,75 bytes. Both differences use native DWORD wrap.
std::uint32_t __thiscall GameViewTimer::remaining_0064dd90() {
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    auto* const section = reinterpret_cast<LPCRITICAL_SECTION>(self + 0x1cu);
    EnterCriticalSection(section);
    const auto elapsed = view_field(self, 0x5c);
    const auto active = view_field(self, 0x44);
    ViewWord remaining = 9u - elapsed;
    if (active != 0) {
        const auto cursor = view_field(self, 0x38);
        const auto item = view_field(cursor);
        const auto limit = view_field(item, 0xcu);
        remaining = limit > elapsed ? limit - elapsed : 0;
    }
    LeaveCriticalSection(section);
    return remaining;
}

// Main 006357A0,34 bytes. The depth is reloaded after each real leave call.
void __fastcall release_game_view_lock_006357a0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    auto remaining = view_field(self, 4);
    while (remaining != 0) {
        const auto section = view_field(self);
        LeaveCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(section));
        remaining = view_field(self, 4) - 1u;
        view_field(self, 4) = remaining;
    }
}

// Main 00635A10,12 bytes; Main006359E0,35 bytes.
std::uint8_t __fastcall game_view_socket_open_00635a10(void* receiver, void*) {
    return view_field(reinterpret_cast<std::uintptr_t>(receiver), 0x20) != 0xffffffffu;
}
std::int32_t __fastcall game_view_socket_error_006359e0(void* receiver, void*) {
    const auto error = WSAGetLastError();
    if (error == 0x2733 || error == 0x2734) return 100001;
    view_field(reinterpret_cast<std::uintptr_t>(receiver), 0x54) = static_cast<ViewWord>(error);
    return error;
}

// Main 00636C20,182 bytes. Socket and statistics fields retain their late reads.
void __fastcall close_game_view_socket_00636c20(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    if (game_view_socket_open_00635a10(receiver, nullptr) != 0) {
        shutdown(static_cast<SOCKET>(view_field(self, 0x20)), 1);
        const auto closed = closesocket(static_cast<SOCKET>(view_field(self, 0x20)));
        if (closed != 0 && game_view_socket_error_006359e0(receiver, nullptr) == 100001) {
            const ViewWord linger = 1;
            setsockopt(static_cast<SOCKET>(view_field(self, 0x20)), 0xffff, 0x80,
                reinterpret_cast<const char*>(&linger), 4);
            closesocket(static_cast<SOCKET>(view_field(self, 0x20)));
        }
        view_field(self, 0x20) = 0xffffffffu;
        if (*static_cast<volatile std::uint8_t*>(game_view_socket_statistics_enabled_00f9ce2d) != 0) {
            auto* const section = reinterpret_cast<LPCRITICAL_SECTION>(game_view_socket_statistics_lock_00f9cdf4);
            EnterCriticalSection(section);
            auto& live = view_field(reinterpret_cast<std::uintptr_t>(game_view_socket_live_count_00f9ce34));
            live = live - 1u;
            LeaveCriticalSection(section);
        }
    }
    view_field<std::uint8_t>(self, 0x51) = 0;
    view_field<std::uint8_t>(self, 0x52) = 0;
}

// Main 00636D60,124 bytes. The optional real callback has one cdecl stack word.
void __thiscall GameViewModelService::stop_00636d60() {
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    const auto callback = view_field(self, 0x6c);
    if (callback != 0) reinterpret_cast<void(__cdecl*)(void*)>(callback)(this);
    ViewLockScope lock(self + 8u);
    invoke_view_method(self, 8);
    invoke_view_method(self, 0xc);
    close_game_view_socket_00636c20(this, nullptr);
}

// Main 006613E0,144 bytes. Reload the slot after its cancellation callback.
void __fastcall clear_game_view_worker_006613e0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    ViewLockScope lock(self + 8u);
    const auto pending = view_field(self, 0x38);
    if (pending != 0) {
        cancel_game_view_timer_0064c3e0(reinterpret_cast<void*>(pending), nullptr, 1);
        const auto current = view_field(self, 0x38);
        if (current != 0) {
            reinterpret_cast<GameViewChannel*>(current)->release_0062bf50();
            view_field(self, 0x38) = 0;
        }
    }
}

// Main 00661CD0,110 bytes. The nested reset takes the same recursive lock.
void __thiscall GameViewWorkerManager::stop_00661cd0() {
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    ViewLockScope lock(self + 8u);
    const auto timer = view_field(self, 0x34);
    if (timer != 0) cancel_game_view_timer_0064c3e0(reinterpret_cast<void*>(timer), nullptr, 1);
    clear_game_view_worker_006613e0(this, nullptr);
}

// Main 0064C420,156 bytes. The status home is read only after the lock and gate.
__declspec(noinline) void __fastcall complete_game_view_timer_0064c420(void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    complete_view_timer(reinterpret_cast<std::uintptr_t>(receiver), homes + 1);
}

// Main 0064C3E0,28 bytes. Its tail passes the overwritten original status home.
__declspec(noinline) void __fastcall cancel_game_view_timer_0064c3e0(void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto enabled = *reinterpret_cast<volatile std::uint8_t*>(homes + 1);
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_field<std::uint8_t>(self, 0x39) = 1;
    if (enabled != 0) {
        homes[1] = 100002;
        complete_view_timer(self, homes + 1);
    }
}

// Main 0064C400,23 bytes. Owner dispatch is thiscall; the default is cdecl.
void __fastcall queue_game_view_timer_0064c400(void* receiver, void*) {
    const auto owner = view_field(reinterpret_cast<std::uintptr_t>(receiver), 0x24);
    if (owner != 0) enqueue_game_view_timer_0064cb90(reinterpret_cast<void*>(owner), nullptr, receiver);
    else enqueue_default_game_view_timer_0065ed00(receiver);
}

// Main 0064C690,55 bytes. The callback precedes both status and duration reads.
void __fastcall signal_game_view_timer_0064c690(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    invoke_view_method(self, 4);
    if (view_field(self, 0x34) == 100000u) {
        const auto duration = view_field(self, 0x2c);
        if (duration == 0) complete_game_view_timer_0064c420(receiver, nullptr, 100001);
        else if (duration != 0xffffffffu) arm_default_game_view_timer_0065ed40(receiver, duration);
    }
}

// Main 0064C6D0,257 bytes. Parameter homes are consumed after the tick store.
__declspec(noinline) std::uint32_t __fastcall schedule_game_view_timer_0064c6d0(
    void* receiver, void*, ViewWord, ViewWord) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    ViewLockScope lock(self + 8u);
    if (view_field(self, 0x34) == 100000u) return 100000;
    if (view_field<std::uint8_t>(self, 0x38) != 0) return 100005;
    view_field(self, 0x34) = 100000;
    view_field<std::uint8_t>(self, 0x39) = 0;
    lock.release();
    const auto tick = GetTickCount();
    view_field(self, 0x28) = tick;
    const auto duration = homes[2];
    view_field(self, 0x2c) = duration;
    const auto mode = homes[1];
    view_field(self, 0x30) = mode;
    if (mode == 1) {
        if (view_field<std::uint8_t>(self, 0x3a) == 0) queue_game_view_timer_0064c400(receiver, nullptr);
        else signal_game_view_timer_0064c690(receiver, nullptr);
    } else {
        invoke_view_method(self, 4);
        update_game_view_timer_0064c570(receiver, nullptr);
    }
    return view_field(self, 0x34);
}

// Main 0064C8A0,15 bytes. This is a call, not a tail alias of the input home.
void __thiscall GameViewClient::timeout_0064c8a0(std::uint32_t duration) {
    schedule_game_view_timer_0064c6d0(this, nullptr, 1, duration);
}

// Main 0062D1F0,142 bytes. Its text remains armed through the normal release.
void __fastcall destroy_game_view_record_0062d1f0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto service = view_field(self, 0xec);
    ViewRecordTextScope text{self + 0xc4u};
    if (service != 0) reinterpret_cast<GameViewChannel*>(service)->release_0062bf50();
    clear_game_view_record_text_0062b4c0(reinterpret_cast<void*>(self + 0xc4u), nullptr);
    text.armed = false;
}

// Main 006473D0,35 bytes. This cleanup does not clear its stored pointer.
void __fastcall release_game_view_client_slot_006473d0(void* receiver, void*) {
    const auto value = view_field(reinterpret_cast<std::uintptr_t>(receiver));
    if (value != 0) reinterpret_cast<GameViewChannel*>(value)->release_0062bf50();
}

// Main 00647350,89 bytes. Member cleanup precedes the completed base cleanup.
void* __thiscall GameViewClient::construct_00647350(void* context) {
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    construct_game_view_client_base_0067c650(this, nullptr, context);
    ViewClientBaseScope base{this};
    view_field(self, 0x104) = 0;
    ViewClientSlotScope member{reinterpret_cast<void*>(self + 0x104u)};
    view_field(self) = nr::platform::ptr_to_u32(game_view_client_table_006fca08);
    initialize_game_view_client_00647220(this, nullptr);
    member.armed = false;
    base.armed = false;
    return this;
}

// Main 006C8126,104 bytes. Cursor and count updates use the real caller homes.
__declspec(noinline) void __stdcall destroy_game_view_array_006c8126(
    void*, std::uint32_t, std::uint32_t, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto stride = homes[2];
    const auto count = homes[3];
    const auto begin = homes[1];
    homes[1] = begin + stride * count;
    ViewArrayScope cleanup{homes};
    for (;;) {
        const auto remaining = homes[3] - 1u;
        homes[3] = remaining;
        if (static_cast<std::int32_t>(remaining) < 0) break;
        homes[1] = homes[1] - stride;
        const auto object = homes[1];
        const auto destructor = homes[4];
        reinterpret_cast<void(__thiscall*)(void*)>(destructor)(reinterpret_cast<void*>(object));
    }
    cleanup.completed = true;
}

// Main 006C81A6..006C8203,94 bytes, including the retained epilogue.
__declspec(noinline) void __stdcall unwind_game_view_array_006c81a6(
    void*, std::uint32_t, std::uint32_t, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    try {
        for (;;) {
            const auto remaining = homes[3] - 1u;
            homes[3] = remaining;
            if (static_cast<std::int32_t>(remaining) < 0) break;
            const auto cursor = homes[1];
            const auto stride = homes[2];
            const auto object = cursor - stride;
            homes[1] = object;
            const auto destructor = homes[4];
            reinterpret_cast<void(__thiscall*)(void*)>(destructor)(reinterpret_cast<void*>(object));
        }
    } catch (...) {
        // The real adjacent filter006C8204 terminates only C++ exceptions.
        crt_cpp_unhandled_006d38bc();
    }
}

// Main 00640850,3 bytes. The return value is the receiver's first word.
std::uint32_t __fastcall game_view_reference_00640850(const void* receiver, void*) {
    return view_field(reinterpret_cast<std::uintptr_t>(receiver));
}

// Main 0064C570,273 bytes. The callback receives an owned self reference.
void __fastcall update_game_view_timer_0064c570(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    ViewLockScope lock(self + 8u);
    if (view_field<std::uint8_t>(self, 0x38) == 0) return;
    const auto registered = view_field(self, 0x3c);
    view_field<std::uint8_t>(self, 0x38) = 0;
    lock.release();
    if (registered != 0) remove_default_game_view_timer_0065ed70(receiver);
    invoke_view_method(self, 8);
    const auto callback = view_field(self, 0x20);
    using Increment = LONG(__stdcall*)(volatile LONG*);
    Increment const volatile increment = &InterlockedIncrement;
    if (callback != 0) increment(reinterpret_cast<volatile LONG*>(callback + 4u));
    ViewReferenceScope held{callback};
    if (callback != 0) {
        increment(reinterpret_cast<volatile LONG*>(self + 4u));
        ViewReferenceScope argument{static_cast<ViewWord>(self)};
        const auto target = game_view_reference_00640850(const_cast<ViewWord*>(&held.value), nullptr);
        argument.armed = false;
        const auto table = view_field(target);
        const auto method = view_field(table, 4);
        reinterpret_cast<void(__thiscall*)(void*, ViewWord)>(method)(
            reinterpret_cast<void*>(target), static_cast<ViewWord>(self));
    }
    held.release();
}

// Main 0062DDE0,128 bytes. The raw handler owns the extra reference passed to it.
__declspec(noinline) void __fastcall invoke_game_view_callback_0062dde0(void* receiver, void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto argument = homes[1];
    ViewReferenceHomeScope incoming{homes + 1};
    if (argument != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(argument + 4u));
    const auto handler = view_field(reinterpret_cast<std::uintptr_t>(receiver), 8);
    reinterpret_cast<void(__cdecl*)(void*)>(handler)(reinterpret_cast<void*>(argument));
    incoming.armed = false;
    if (argument != 0) reinterpret_cast<GameViewChannel*>(argument)->release_0062bf50();
}

// Main 0062E030,7 bytes. Reuse the established shared-reference base table.
void __fastcall reset_game_view_callback_0062e030(void* receiver, void*) {
    view_field(reinterpret_cast<std::uintptr_t>(receiver)) =
        nr::platform::ptr_to_u32(network::protocol_stream_view_006fc674);
}

// Main 0062E010,30 bytes. The low flag byte is read after the base-table store.
__declspec(noinline) void* __fastcall delete_game_view_callback_0062e010(void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    reset_game_view_callback_0062e030(receiver, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(homes + 1) & 1u) != 0)
        menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

// Main 0062BF00 and 00637000,35 bytes each. These destruct a reference slot.
void __fastcall release_game_view_reference_0062bf00(void* receiver, void*) {
    const auto object = view_field(reinterpret_cast<std::uintptr_t>(receiver));
    if (object != 0) reinterpret_cast<GameViewChannel*>(object)->release_0062bf50();
}
void __fastcall release_game_view_reference_00637000(void* receiver, void*) {
    const auto object = view_field(reinterpret_cast<std::uintptr_t>(receiver));
    if (object != 0) reinterpret_cast<GameViewChannel*>(object)->release_0062bf50();
}

// Main 0065EBA0,19 bytes. The native caller tests AL without normalizing it.
std::uint8_t __cdecl default_game_view_scheduler_active_0065eba0() {
    const auto scheduler = view_field(reinterpret_cast<std::uintptr_t>(game_view_default_scheduler_00f9cf4c));
    return scheduler != 0 ? view_field<std::uint8_t>(scheduler, 0xa0) : 0;
}

// Main 0065ED00,56 bytes. The scheduler is loaded again after the predicate.
__declspec(noinline) void __cdecl enqueue_default_game_view_timer_0065ed00(void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto active = default_game_view_scheduler_active_0065eba0();
    const auto scheduler = view_field(reinterpret_cast<std::uintptr_t>(game_view_default_scheduler_00f9cf4c));
    if (active != 0) {
        const auto timer = homes[1];
        enqueue_game_view_timer_0064cb90(reinterpret_cast<void*>(scheduler + 4u), nullptr,
            reinterpret_cast<void*>(timer));
    } else if (scheduler != 0) {
        const auto timer = homes[1];
        if (view_field(timer, 0x34) != 100000u)
            enqueue_game_view_timer_0064cb90(reinterpret_cast<void*>(scheduler + 4u), nullptr,
                reinterpret_cast<void*>(timer));
    }
}

// Main 0065ED40,42 bytes.
__declspec(noinline) void __cdecl arm_default_game_view_timer_0065ed40(void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto active = default_game_view_scheduler_active_0065eba0();
    const auto timer = homes[1];
    if (active != 0) {
        const auto duration = homes[2];
        const auto scheduler = view_field(reinterpret_cast<std::uintptr_t>(game_view_default_scheduler_00f9cf4c));
        arm_game_view_timer_0064db20(reinterpret_cast<void*>(scheduler + 0x3cu), nullptr,
            reinterpret_cast<void*>(timer), duration);
    } else {
        cancel_game_view_timer_0064c3e0(reinterpret_cast<void*>(timer), nullptr, 1);
    }
}

// Main 0065ED70,29 bytes.
__declspec(noinline) void __cdecl remove_default_game_view_timer_0065ed70(void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    if (default_game_view_scheduler_active_0065eba0() != 0) {
        const auto timer = homes[1];
        const auto scheduler = view_field(reinterpret_cast<std::uintptr_t>(game_view_default_scheduler_00f9cf4c));
        remove_game_view_timer_0064dbb0(reinterpret_cast<void*>(scheduler + 0x3cu), nullptr,
            reinterpret_cast<void*>(timer));
    }
}

// Main 0065A290,42 bytes. ECX is not read; RET8 consumes the two link words.
__declspec(noinline) void* __stdcall allocate_game_view_queue_node_0065a290(void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto node = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(12));
    const auto next = homes[1];
    view_field(node) = next != 0 ? next : node;
    const auto previous = homes[2];
    view_field(node, 4) = previous != 0 ? previous : node;
    return reinterpret_cast<void*>(node);
}

// Main 0065DA20,42 bytes. A null output does not read the source argument.
__declspec(noinline) void __cdecl copy_game_view_reference_0065da20(void*, const void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto output = homes[1];
    if (output == 0) return;
    const auto source = homes[2];
    const auto object = view_field(source);
    if (object != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(object + 4u));
    view_field(output) = object;
}

// Main 0064CB90,280 bytes. The temporary reference occupies the actual input home.
__declspec(noinline) void __fastcall enqueue_game_view_timer_0064cb90(void* receiver, void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    ViewLockScope lock(self + 4u);
    const auto current = view_field(self, 0x30);
    const auto timer = homes[1];
    if (timer == current && (view_field(timer, 0x34) != 100000u ||
        view_field<std::uint8_t>(self, 0x34) != 0)) return;
    if (timer != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(timer + 4u));
    homes[1] = timer;
    ViewReferenceHomeScope temporary{homes + 1};
    const auto head = view_field(self, 0x28);
    const auto previous = view_field(head, 4);
    const auto node = nr::platform::ptr_to_u32(allocate_game_view_queue_node_0065a290(
        reinterpret_cast<void*>(head), reinterpret_cast<void*>(previous)));
    view_field(head, 4) = node;
    const auto before = view_field(node, 4);
    view_field(before) = node;
    copy_game_view_reference_0065da20(reinterpret_cast<void*>(node + 8u),
        const_cast<ViewWord*>(homes + 1));
    const auto count = view_field(self, 0x2c);
    const auto object = homes[1];
    view_field(self, 0x2c) = count + 1u;
    temporary.armed = false;
    if (object != 0) reinterpret_cast<GameViewChannel*>(object)->release_0062bf50();
    if (view_field(self, 0x2c) == 1u)
        SetEvent(reinterpret_cast<HANDLE>(view_field(self, 0x20)));
}

// Main 0064DB20,143 bytes. Overflow deadlines use the second bucket and add one.
__declspec(noinline) void __fastcall arm_game_view_timer_0064db20(void* receiver, void*, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    ViewLockScope lock(self + 0x1cu);
    const auto now = GetTickCount();
    const auto duration = homes[2];
    const auto before_wrap = ~now;
    const auto bucket = duration > before_wrap ? self + 0x48u : self + 0x34u;
    const auto deadline = duration > before_wrap ? duration - before_wrap : now + duration;
    const auto timer = homes[1];
    insert_game_view_timer_0064c260(reinterpret_cast<void*>(timer), nullptr,
        reinterpret_cast<void*>(bucket), deadline);
    invoke_view_method(self, 0x18);
}

// Main 0064DBB0,100 bytes.
__declspec(noinline) void __fastcall remove_game_view_timer_0064dbb0(void* receiver, void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    ViewLockScope lock(self + 0x1cu);
    const auto timer = homes[1];
    unlink_game_view_timer_0064c360(reinterpret_cast<void*>(timer), nullptr, 1);
}

// Main 0064C260,197 bytes. The first input home becomes an owned self reference.
__declspec(noinline) void __fastcall insert_game_view_timer_0064c260(void* receiver, void*, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    unlink_game_view_timer_0064c360(receiver, nullptr, 1);
    const auto bucket = homes[1];
    using Increment = LONG(__stdcall*)(volatile LONG*);
    Increment const volatile increment = &InterlockedIncrement;
    view_field(self, 0x3c) = bucket;
    increment(reinterpret_cast<volatile LONG*>(self + 4u));
    homes[1] = static_cast<ViewWord>(self);
    ViewReferenceHomeScope held{homes + 1};
    struct {
        volatile ViewWord deadline;
        volatile ViewWord object;
    } value;
    value.deadline = homes[2];
    increment(reinterpret_cast<volatile LONG*>(self + 4u));
    value.object = static_cast<ViewWord>(self);
    ViewTimerValueScope temporary{const_cast<ViewWord*>(&value.deadline)};
    ViewWord result[2];
    const auto inserted = reinterpret_cast<std::uintptr_t>(insert_game_view_timer_bucket_00659b60(
        reinterpret_cast<void*>(bucket), nullptr, result, const_cast<ViewWord*>(&value.deadline)));
    const auto node = view_field(inserted);
    view_field(self, 0x40) = node;
    const auto object = value.object;
    temporary.armed = false;
    if (object != 0) reinterpret_cast<GameViewChannel*>(object)->release_0062bf50();
    held.armed = false;
    reinterpret_cast<GameViewChannel*>(self)->release_0062bf50();
}

// Main 0064C360,43 bytes. Erasure writes the result into the original flag home.
__declspec(noinline) void __fastcall unlink_game_view_timer_0064c360(void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto bucket = view_field(self, 0x3c);
    if (bucket != 0) {
        if (*reinterpret_cast<volatile std::uint8_t*>(homes + 1) != 0) {
            const auto node = view_field(self, 0x40);
            erase_game_view_timer_bucket_00659d70(reinterpret_cast<void*>(bucket), nullptr,
                const_cast<ViewWord*>(homes + 1), node);
        }
        view_field(self, 0x3c) = 0;
    }
}

// Main 0062EE60,42 bytes. The unused receiver does not form part of the input.
__declspec(noinline) void* __stdcall allocate_game_view_record_node_0062ee60(void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto node = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(12));
    const auto next = homes[1];
    view_field(node) = next != 0 ? next : node;
    const auto previous = homes[2];
    view_field(node, 4) = previous != 0 ? previous : node;
    return reinterpret_cast<void*>(node);
}

// Main 0062DA30/0062DA40,14 bytes each. EAX returns the actual output pointer.
__declspec(noinline) void* __fastcall game_view_record_begin_0062da30(void* receiver, void*, void* output_ptr) {
    const auto head = view_field(reinterpret_cast<std::uintptr_t>(receiver), 4);
    const auto first = view_field(head);
    view_field(reinterpret_cast<std::uintptr_t>(output_ptr)) = first;
    return output_ptr;
}
__declspec(noinline) void* __fastcall game_view_record_begin_0062da40(void* receiver, void*, void* output_ptr) {
    const auto head = view_field(reinterpret_cast<std::uintptr_t>(receiver), 4);
    const auto first = view_field(head);
    view_field(reinterpret_cast<std::uintptr_t>(output_ptr)) = first;
    return output_ptr;
}

// Main 00634E90,42 bytes.
__declspec(noinline) void __cdecl copy_game_view_record_reference_00634e90(void* output_ptr, const void* source_ptr) {
    if (output_ptr == nullptr) return;
    const auto object = view_field(reinterpret_cast<std::uintptr_t>(source_ptr));
    if (object != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(object + 4u));
    view_field(reinterpret_cast<std::uintptr_t>(output_ptr)) = object;
}

// Main 0062EDE0,115 bytes. The second input home is reused as the running count.
__declspec(noinline) void __fastcall copy_game_view_record_range_0062ede0(
    void* receiver, void*, ViewWord, ViewWord, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto end = homes[3];
    auto source = homes[2];
    if (source == end) return;
    const auto count = view_field(self, 8);
    const auto insertion = homes[1];
    homes[2] = count;
    do {
        auto previous = view_field(insertion, 4);
        const auto source_reference = source + 8u;
        const auto node = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(12));
        view_field(node) = insertion;
        if (previous == 0) previous = node;
        view_field(node, 4) = previous;
        view_field(insertion, 4) = node;
        view_field(previous) = node;
        copy_game_view_record_reference_00634e90(reinterpret_cast<void*>(node + 8u),
            reinterpret_cast<const void*>(source_reference));
        const auto current_count = homes[2];
        source = view_field(source);
        const auto current_end = homes[3];
        homes[2] = current_count + 1u;
        if (source == current_end) break;
    } while (true);
    view_field(self, 8) = homes[2];
}

// Main 0062D9C0,97 bytes. The count is committed after the last node is removed.
void __fastcall destroy_game_view_record_list_0062d9c0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto head = view_field(self, 4);
    auto node = view_field(head);
    if (node != head) {
        auto count = view_field(self, 8);
        do {
            const auto old = node;
            node = view_field(node);
            const auto previous = view_field(old, 4);
            const auto next = view_field(old);
            view_field(previous) = next;
            view_field(next, 4) = previous;
            const auto object = view_field(old, 8);
            if (object != 0) reinterpret_cast<GameViewChannel*>(object)->release_0062bf50();
            menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(old));
            count -= 1u;
        } while (node != head);
        view_field(self, 8) = count;
    }
    menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(head));
    view_field(self, 4) = 0;
    view_field(self, 8) = 0;
}

// Main 00635100,59 bytes. Neither branch clears the original reference word.
__declspec(noinline) void* __fastcall delete_game_view_record_reference_00635100(
    void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto object = view_field(reinterpret_cast<std::uintptr_t>(receiver));
    if (object != 0) reinterpret_cast<GameViewChannel*>(object)->release_0062bf50();
    if ((*reinterpret_cast<volatile std::uint8_t*>(homes + 1) & 1u) != 0)
        menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

// Main 0062D470,56 bytes. Its pointer is at offset4, unlike 0062B4C0.
void __fastcall clear_game_view_character_text_0062d470(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto data = view_field(self, 4);
    if (data != 0) {
        const auto references = view_field<std::uint8_t>(data - 1u);
        if (references == 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(data - 1u));
        else view_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
    }
    view_field(self, 4) = 0;
    view_field(self, 8) = 0;
    view_field(self, 12) = 0;
}

// Main 006351D0,80 bytes. Compare unsigned bytes, then unsigned lengths.
std::int32_t __fastcall compare_game_view_character_text_006351d0(
    const void* receiver, void*, const void* other) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto right = reinterpret_cast<std::uintptr_t>(other);
    const auto right_length = view_field(right, 8);
    auto right_data = view_field(right, 4);
    if (right_data == 0) right_data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
    const auto left_length = view_field(self, 8);
    const auto count = left_length < right_length ? left_length : right_length;
    const auto left_data = view_field(self, 4);
    for (ViewWord index = 0; index < count; ++index) {
        const auto left = view_field<std::uint8_t>(left_data + index);
        const auto right_byte = view_field<std::uint8_t>(right_data + index);
        if (left != right_byte) return left < right_byte ? -1 : 1;
    }
    return left_length < right_length ? -1 : static_cast<std::int32_t>(left_length != right_length);
}

// Main 00635220,102 bytes. A mismatching UTF16 pair is read a second time.
std::int32_t __fastcall compare_game_view_wide_text_00635220(
    const void* receiver, void*, const void* other) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto right = reinterpret_cast<std::uintptr_t>(other);
    const auto right_length = view_field(right, 8);
    auto right_data = view_field(right, 4);
    if (right_data == 0) right_data = nr::platform::ptr_to_u32(game_view_empty_wide_text_006fc614);
    const auto left_length = view_field(self, 8);
    const auto count = left_length < right_length ? left_length : right_length;
    const auto left_data = view_field(self, 4);
    for (ViewWord index = 0; index < count; ++index) {
        const auto left = view_field<std::uint16_t>(left_data + index * 2u);
        const auto right_word = view_field<std::uint16_t>(right_data + index * 2u);
        if (left != right_word) {
            const auto repeated_left = view_field<std::uint16_t>(left_data + index * 2u);
            const auto repeated_right = view_field<std::uint16_t>(right_data + index * 2u);
            return repeated_left < repeated_right ? -1 : 1;
        }
    }
    return left_length < right_length ? -1 : static_cast<std::int32_t>(left_length != right_length);
}

// Main 00635290,109 bytes. The position is captured before the length exception.
__declspec(noinline) std::int32_t __fastcall compare_game_view_character_span_00635290(
    const void* receiver, void*, ViewWord, ViewWord, const void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto position = homes[1];
    const auto length = view_field(self, 8);
    if (length < position) throw_native_string_position_006d9f3c();
    const auto requested = homes[2];
    const auto available = length - position;
    const auto span = available < requested ? available : requested;
    const auto right_length = homes[4];
    const auto count = span < right_length ? span : right_length;
    const auto data = view_field(self, 4);
    const auto left_data = data != 0 ? data + position : 0;
    const auto right_data = homes[3];
    for (ViewWord index = 0; index < count; ++index) {
        const auto left = view_field<std::uint8_t>(left_data + index);
        const auto right = view_field<std::uint8_t>(right_data + index);
        if (left != right) return left < right ? -1 : 1;
    }
    return span < right_length ? -1 : static_cast<std::int32_t>(span != right_length);
}

// Main 00623600,88 bytes. The output slot is read before the object's offset.
ViewWord __cdecl game_view_clock_adjustment_00623600() {
    if (!game_server_view_active_0061f420()) return 0;
    const auto manager = view_field(reinterpret_cast<std::uintptr_t>(network::worker_record_view_00f95228));
    if (manager == 0) return 0;
    volatile ViewWord slot;
    const auto result = reinterpret_cast<std::uintptr_t>(
        reinterpret_cast<network::WorkerChannelManagerView*>(manager)
            ->acquire_worker_channel_00664af0(const_cast<ViewWord*>(&slot)));
    const auto object = view_field(result);
    const auto held = slot;
    const auto offset = view_field(object, 0x1c0);
    const auto adjustment = 0u - offset;
    if (held != 0) reinterpret_cast<GameViewChannel*>(held)->release_0062bf50();
    return adjustment;
}

namespace {
struct ViewResultListScope {
    void* value;
    bool armed = false;
    ~ViewResultListScope() noexcept(false) {
        if (armed) destroy_game_view_record_list_0062d9c0(value, nullptr);
    }
};
struct ViewCharacterTextScope {
    void* value;
    bool armed = true;
    ~ViewCharacterTextScope() noexcept(false) {
        if (armed) clear_game_view_character_text_0062d470(value, nullptr);
    }
};
void copy_view_blocks(std::uintptr_t destination, std::uintptr_t source, ViewWord bytes) {
    const auto words = bytes >> 2u;
    for (ViewWord index = 0; index < words; ++index) {
        const auto value = view_field(source);
        view_field(destination) = value;
        source += 4u;
        destination += 4u;
    }
    for (ViewWord remaining = bytes & 3u; remaining != 0; --remaining) {
        const auto value = view_field<std::uint8_t>(source++);
        view_field<std::uint8_t>(destination++) = value;
    }
}
void copy_view_text(std::uintptr_t destination, std::uintptr_t source) {
    for (;;) {
        const auto value = view_field<std::uint8_t>(source++);
        view_field<std::uint8_t>(destination++) = value;
        if (value == 0) break;
    }
}
}

// Main 0061D040,1282 bytes. The cdecl argument is owned, including unwind.
__declspec(noinline) void __cdecl game_view_transition_complete_0061d040(void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    auto argument = homes[1];
    auto gate = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997c8));
    const auto status = view_field(argument, 0x34);
    ViewReferenceHomeScope incoming{homes + 1};
    if (gate != 0) {
        if (status == 0) {
            const auto nested = view_field(gate, 0x104);
            const auto source_list = nested + 0x30u;
            alignas(4) std::uint8_t list[12];
            const auto list_address = reinterpret_cast<std::uintptr_t>(list);
            view_field<std::uint8_t>(list_address) = view_field<std::uint8_t>(source_list);
            const auto allocated = nr::platform::ptr_to_u32(allocate_game_view_record_node_0062ee60(nullptr, nullptr));
            view_field(list_address, 4) = allocated;
            view_field(list_address, 8) = 0;
            const auto source_end = view_field(source_list, 4);
            ViewWord source_begin, destination_begin;
            const auto source_result = reinterpret_cast<std::uintptr_t>(game_view_record_begin_0062da40(
                reinterpret_cast<void*>(source_list), nullptr, &source_begin));
            const auto destination_result = reinterpret_cast<std::uintptr_t>(game_view_record_begin_0062da30(
                list, nullptr, &destination_begin));
            const auto first = view_field(source_result);
            const auto insertion = view_field(destination_result);
            copy_game_view_record_range_0062ede0(list, nullptr, insertion, first, source_end);
            ViewResultListScope collection{list};
            collection.armed = true;
            view_field(reinterpret_cast<std::uintptr_t>(game_view_results_count_00f9cdbd)) = 0;
            const auto head = view_field(list_address, 4);
            for (auto node = view_field(head); node != head; node = view_field(node)) {
                const auto record = view_field(node, 8);
                const auto filter = view_field(reinterpret_cast<std::uintptr_t>(game_view_discovery_filter_00f9cd54));
                if (compare_game_view_wide_text_00635220(reinterpret_cast<void*>(record + 0x1cu),
                    nullptr, reinterpret_cast<void*>(filter)) != 0) continue;
                const auto property_head = view_field(record, 0x68);
                ViewWord name = 0, payload = 0, endpoint = 0;
                for (auto property = view_field(property_head); property != property_head;
                    property = view_field(property)) {
                    const auto key = property + 8u;
                    if (compare_game_view_character_text_006351d0(reinterpret_cast<void*>(key), nullptr,
                        game_view_second_key_00f78158) == 0) {
                        name = key;
                    } else {
                        auto text = view_field(reinterpret_cast<std::uintptr_t>(game_view_first_key_00f78534), 4);
                        if (text == 0) text = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
                        const auto length = view_field(reinterpret_cast<std::uintptr_t>(game_view_first_key_00f78534), 8);
                        const auto span = view_field(key, 8);
                        if (compare_game_view_character_span_00635290(reinterpret_cast<void*>(key), nullptr,
                            0, span, reinterpret_cast<void*>(text), length) == 0) {
                            payload = key;
                        } else {
                            text = view_field(reinterpret_cast<std::uintptr_t>(game_view_third_key_00f99a5c), 4);
                            if (text == 0) text = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
                            const auto endpoint_length = view_field(reinterpret_cast<std::uintptr_t>(game_view_third_key_00f99a5c), 8);
                            const auto endpoint_span = view_field(key, 8);
                            if (compare_game_view_character_span_00635290(reinterpret_cast<void*>(key), nullptr,
                                0, endpoint_span, reinterpret_cast<void*>(text), endpoint_length) == 0)
                                endpoint = key;
                        }
                    }
                }
                if (name == 0) continue;
                const auto name_data = view_field(name, 0x10);
                if (name_data != 0 && view_field(name_data, 12) > 0x44u) continue;
                if (payload == 0) continue;
                const auto payload_data = view_field(payload, 0x10);
                if (payload_data != 0 && view_field(payload_data, 12) > 0x100u) continue;
                auto count = view_field(reinterpret_cast<std::uintptr_t>(game_view_results_count_00f9cdbd));
                const auto capacity = view_field(reinterpret_cast<std::uintptr_t>(game_view_results_capacity_00f9cdc8));
                if (static_cast<std::int32_t>(count) >= static_cast<std::int32_t>(capacity)) {
                    const auto requested = (capacity + 0x20u) * 0x17eu;
                    const auto buffer = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(requested));
                    if (buffer == 0) break;
                    const auto old_capacity = view_field(reinterpret_cast<std::uintptr_t>(game_view_results_capacity_00f9cdc8));
                    const auto old_buffer = view_field(reinterpret_cast<std::uintptr_t>(game_view_results_buffer_00f9cdc1));
                    if (static_cast<std::int32_t>(old_capacity) > 0)
                        copy_view_blocks(buffer, old_buffer, old_capacity * 0x17eu);
                    menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(old_buffer));
                    const auto new_capacity = view_field(reinterpret_cast<std::uintptr_t>(game_view_results_capacity_00f9cdc8)) + 0x20u;
                    view_field(reinterpret_cast<std::uintptr_t>(game_view_results_buffer_00f9cdc1)) = buffer;
                    view_field(reinterpret_cast<std::uintptr_t>(game_view_results_capacity_00f9cdc8)) = new_capacity;
                    count = view_field(reinterpret_cast<std::uintptr_t>(game_view_results_count_00f9cdbd));
                }
                const auto buffer = view_field(reinterpret_cast<std::uintptr_t>(game_view_results_buffer_00f9cdc1));
                const auto row = buffer + count * 0x17eu;
                view_field(row) = 0;
                for (ViewWord offset = 0; offset < 32u; offset += 4u) view_field(row + 0x158u, offset) = 0;
                const auto endpoint_key = endpoint;
                view_field<std::uint16_t>(row, 0x178) = 0xffff;
                if (endpoint_key != 0) {
                    const auto data = view_field(endpoint_key, 0x10);
                    if (data != 0 && view_field(data, 12) == 8u) {
                        alignas(4) std::uint8_t address[40], text[16];
                        construct_game_view_address_00638770(address, nullptr);
                        ViewRecordTextScope address_text{reinterpret_cast<std::uintptr_t>(address)};
                        const auto port_data = view_field(data, 8);
                        const auto port = view_field<std::uint16_t>(port_data);
                        const auto address_data = view_field(data, 8);
                        set_game_view_address_00638ea0(address, nullptr,
                            reinterpret_cast<void*>(address_data + 2u));
                        const auto formatted = reinterpret_cast<std::uintptr_t>(
                            format_game_view_address_00639570(address, nullptr, text, 1));
                        auto text_data = view_field(formatted, 4);
                        if (text_data == 0) text_data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
                        copy_view_text(row + 0x158u, text_data);
                        reset_native_string_0062e250(text, nullptr, 1);
                        view_field<std::uint16_t>(row, 0x178) = port;
                        address_text.armed = false;
                        reset_native_string_0062e250(address + 4, nullptr, 1);
                    }
                }
                alignas(4) std::uint8_t peer[40], text[16];
                const auto peer_record = view_field(node, 8);
                const auto address = game_view_peer_address_00644430(
                    reinterpret_cast<void*>(peer_record), nullptr, peer);
                ViewRecordTextScope peer_text{reinterpret_cast<std::uintptr_t>(peer)};
                const auto formatted = reinterpret_cast<std::uintptr_t>(
                    format_game_view_address_00639570(address, nullptr, text, 1));
                ViewCharacterTextScope formatted_text{text};
                auto text_data = view_field(formatted, 4);
                if (text_data == 0) text_data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
                network::parse_ipv4_005c8050(reinterpret_cast<ViewWord*>(row + 4u),
                    reinterpret_cast<const char*>(text_data), reinterpret_cast<std::uint16_t*>(row + 14u));
                formatted_text.armed = false;
                reset_native_string_0062e250(text, nullptr, 1);
                peer_text.armed = false;
                reset_native_string_0062e250(peer + 4, nullptr, 1);
                const auto data = view_field(payload, 0x10);
                const auto length = data != 0 ? view_field(data, 12) : 0;
                view_field(row, 16) = length;
                const auto bytes = data != 0 ? view_field(data, 12) : 0;
                const auto bytes_data = data != 0 ? view_field(data, 8) : 0;
                copy_view_blocks(row + 20u, bytes_data, bytes);
                const auto selected_name = view_field(name, 0x10);
                const auto name_bytes = selected_name != 0 ? view_field(selected_name, 8) : 0;
                copy_view_text(row + 0x114u, name_bytes);
                const auto now = network::worker_clock_006c5825(nullptr);
                const auto current_record = view_field(node, 8);
                const auto elapsed = now - view_field(current_record, 0x50);
                const auto adjustment = game_view_clock_adjustment_00623600();
                const auto age = elapsed - adjustment;
                view_field(row, 0x17a) = age;
                if (static_cast<std::int32_t>(age) < 0) view_field(row, 0x17a) = 0;
                const auto current_count = view_field(reinterpret_cast<std::uintptr_t>(game_view_results_count_00f9cdbd));
                view_field(reinterpret_cast<std::uintptr_t>(game_view_results_count_00f9cdbd)) = current_count + 1u;
            }
            const auto generation = view_field(reinterpret_cast<std::uintptr_t>(game_view_results_generation_00f9cdb8));
            view_field(reinterpret_cast<std::uintptr_t>(game_view_results_generation_00f9cdb8)) = generation + 1u;
            const auto short_rate = static_cast<ViewWord>(network::task_rate_005f7c50());
            const auto short_tick = static_cast<ViewWord>(network::interrupt_count_005f7cd0());
            view_field(reinterpret_cast<std::uintptr_t>(game_view_results_deadline_00f7852c)) = short_tick + short_rate * 20u;
            const auto long_rate = static_cast<ViewWord>(network::task_rate_005f7c50());
            const auto long_tick = static_cast<ViewWord>(network::interrupt_count_005f7cd0());
            collection.armed = false;
            *static_cast<volatile ViewWord*>(&game_view_deadline_00f99a7c) = long_tick + long_rate * 120u;
            const auto cleanup_head = view_field(list_address, 4);
            for (auto node = view_field(cleanup_head); node != cleanup_head;) {
                const auto old = node;
                node = view_field(node);
                const auto previous = view_field(old, 4);
                const auto next = view_field(old);
                view_field(previous) = next;
                view_field(next, 4) = previous;
                delete_game_view_record_reference_00635100(reinterpret_cast<void*>(old + 8u), nullptr, 0);
                menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(old));
                const auto remaining = view_field(list_address, 8);
                view_field(list_address, 8) = remaining - 1u;
            }
            menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(cleanup_head));
            gate = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997c8));
            argument = homes[1];
            view_field(list_address, 4) = 0;
            view_field(list_address, 8) = 0;
        }
        if (gate != 0) {
            reinterpret_cast<GameViewChannel*>(gate)->release_0062bf50();
            view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997c8)) = 0;
        }
    }
    incoming.armed = false;
    reinterpret_cast<GameViewChannel*>(argument)->release_0062bf50();
}

// Main 00638EA0,258 bytes. Clear the text only after the six address bytes land.
__declspec(noinline) void __fastcall set_game_view_address_00638ea0(void* receiver, void*, const void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_field(self, 20) = 0;
    view_field(self, 24) = 0;
    view_field(self, 28) = 0;
    view_field(self, 32) = 0;
    const auto source = homes[1];
    view_field<std::uint16_t>(self, 20) = 2;
    const auto address = view_field(source);
    view_field(self, 22) = address;
    const auto port = view_field<std::uint16_t>(source, 4);
    view_field<std::uint16_t>(self, 26) = port;
    const auto initial_length = view_field(self, 12);
    const auto removed = initial_length;
    if (removed == 0) {
        view_field<std::uint8_t>(self, 36) = 1;
        return;
    }
    const auto initial_data = view_field(self, 8);
    if (initial_data != 0 && view_field<std::uint8_t>(initial_data - 1u) != 0)
        reserve_native_string_00630f30(reinterpret_cast<void*>(self + 4u), nullptr, initial_length, 0);
    const auto writable_data = view_field(self, 8);
    if (writable_data != 0) view_field<std::uint8_t>(writable_data - 1u) = 0;
    const auto data = view_field(self, 8);
    const auto length = view_field(self, 12);
    crt_move_006c5390(reinterpret_cast<void*>(data), reinterpret_cast<void*>(data + removed), length - removed);
    const auto current_length = view_field(self, 12);
    const auto remaining = current_length - removed;
    if (remaining > 0xfffffffdu) throw_native_string_length_006d9d10();
    if (remaining < view_field(self, 12)) view_field(self, 12) = remaining;
    const auto current_data = view_field(self, 8);
    if (current_data != 0) {
        const auto references = view_field<std::uint8_t>(current_data - 1u);
        if (references != 0) {
            if (remaining == 0) {
                view_field<std::uint8_t>(current_data - 1u) = static_cast<std::uint8_t>(references - 1u);
                view_field(self, 8) = 0;
                view_field(self, 12) = 0;
                view_field(self, 16) = 0;
                view_field<std::uint8_t>(self, 36) = 1;
                return;
            }
            grow_native_string_006335d0(reinterpret_cast<void*>(self + 4u), nullptr, remaining);
        } else {
            if (remaining == 0) {
                terminate_native_string_00630f10(reinterpret_cast<void*>(self + 4u), nullptr, 0);
                view_field<std::uint8_t>(self, 36) = 1;
                return;
            }
            if (view_field(self, 16) < remaining)
                grow_native_string_006335d0(reinterpret_cast<void*>(self + 4u), nullptr, remaining);
        }
    } else {
        if (remaining == 0) {
            view_field<std::uint8_t>(self, 36) = 1;
            return;
        }
        if (view_field(self, 16) < remaining)
            grow_native_string_006335d0(reinterpret_cast<void*>(self + 4u), nullptr, remaining);
    }
    const auto final_data = view_field(self, 8);
    view_field(self, 12) = remaining;
    view_field<std::uint8_t>(final_data + remaining) = 0;
    view_field<std::uint8_t>(self, 36) = 1;
}

// Main 00644430,212 bytes. A failed final free re-enters the real local cleanup.
__declspec(noinline) void* __fastcall game_view_peer_address_00644430(void* receiver, void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    alignas(4) std::uint8_t local[40];
    const auto local_address = reinterpret_cast<std::uintptr_t>(local);
    construct_game_view_address_00638770(local, nullptr);
    const auto data = view_field(self, 0x60);
    ViewRecordTextScope cleanup{local_address};
    if (data != 0 && view_field(data, 12) >= 6u) {
        const auto bytes = view_field(data, 8);
        set_game_view_address_00638ea0(local, nullptr, reinterpret_cast<void*>(bytes));
    }
    const auto output = homes[1];
    const auto kind = view_field<std::uint8_t>(local_address);
    const auto allocator = view_field<std::uint8_t>(local_address, 4);
    view_field<std::uint8_t>(output) = kind;
    view_field<std::uint8_t>(output, 4) = allocator;
    view_field(output, 8) = 0;
    view_field(output, 12) = 0;
    view_field(output, 16) = 0;
    assign_native_substring_0062e040(reinterpret_cast<void*>(output + 4u), nullptr, local + 4, 0, 0xffffffffu);
    const auto first = view_field(local_address, 20);
    const auto second = view_field(local_address, 24);
    view_field(output, 20) = first;
    const auto third = view_field(local_address, 28);
    view_field(output, 24) = second;
    const auto fourth = view_field(local_address, 32);
    view_field(output, 28) = third;
    view_field(output, 32) = fourth;
    const auto text = view_field(local_address, 8);
    const auto present = view_field<std::uint8_t>(local_address, 36);
    view_field<std::uint8_t>(output, 36) = present;
    if (text != 0) {
        const auto references = view_field<std::uint8_t>(text - 1u);
        if (references == 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(text - 1u));
        else view_field<std::uint8_t>(text - 1u) = static_cast<std::uint8_t>(references - 1u);
    }
    cleanup.armed = false;
    return reinterpret_cast<void*>(output);
}

// Main 00639400,11 bytes; 006396A0,12 bytes. Winsock consumes the named widths.
ViewWord __fastcall game_view_address_host_00639400(const void* receiver, void*) {
    return ntohl(view_field(reinterpret_cast<std::uintptr_t>(receiver), 24));
}
std::uint16_t __fastcall game_view_address_port_006396a0(const void* receiver, void*) {
    return ntohs(view_field<std::uint16_t>(reinterpret_cast<std::uintptr_t>(receiver), 22));
}

namespace {
ViewWord game_view_text_length(std::uintptr_t text) {
    ViewWord remaining = 0xffffffffu;
    while (remaining != 0) {
        --remaining;
        if (view_field<std::uint8_t>(text++) == 0) break;
    }
    return ~remaining - 1u;
}
}

// Main 00639410,352 bytes. The zero-extended reference-byte sharing test is dead.
__declspec(noinline) void* __fastcall game_view_address_host_text_00639410(
    void* receiver, void*, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto use_name = *reinterpret_cast<volatile std::uint8_t*>(homes + 2);
    if (use_name != 0 && view_field(self, 12) != 0) {
        const auto output = homes[1];
        const auto allocator = view_field<std::uint8_t>(self, 4);
        const auto source_string = self + 4u;
        view_field<std::uint8_t>(output) = allocator;
        view_field(output, 4) = 0;
        view_field(output, 8) = 0;
        view_field(output, 12) = 0;
        const auto length = view_field(source_string, 8);
        if (output == source_string) {
            erase_native_character_span_00630e20(reinterpret_cast<void*>(output), nullptr, length, 0xffffffffu);
            erase_native_character_span_00630e20(reinterpret_cast<void*>(output), nullptr, 0, 0);
            return reinterpret_cast<void*>(output);
        }
        if (length != 0) {
            auto source_data = view_field(source_string, 4);
            if (source_data == 0) source_data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
            (void)view_field<std::uint8_t>(source_data - 1u);
        }
        if ((reserve_native_string_00630f30(reinterpret_cast<void*>(output), nullptr, length, 1) & 0xffu) != 0) {
            auto source_data = view_field(source_string, 4);
            if (source_data == 0) source_data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
            const auto destination = view_field(output, 4);
            copy_view_blocks(destination, source_data, length);
            terminate_native_string_00630f10(reinterpret_cast<void*>(output), nullptr, length);
        }
        return reinterpret_cast<void*>(output);
    }
    in_addr address;
#ifdef _WIN32
    address.S_un.S_addr = view_field(self, 24);
#else
    address.s_addr = view_field(self, 24);
#endif
    const auto dotted = reinterpret_cast<std::uintptr_t>(game_view_inet_ntoa_import(address));
    const auto output = homes[1];
    const auto allocator = *reinterpret_cast<volatile std::uint8_t*>(homes + 2);
    view_field<std::uint8_t>(output) = allocator;
    view_field(output, 4) = 0;
    view_field(output, 8) = 0;
    view_field(output, 12) = 0;
    const auto length = game_view_text_length(dotted);
    if ((reserve_native_string_00630f30(reinterpret_cast<void*>(output), nullptr, length, 1) & 0xffu) != 0) {
        const auto destination = view_field(output, 4);
        copy_view_blocks(destination, dotted, length);
        const auto current_data = view_field(output, 4);
        view_field(output, 8) = length;
        view_field<std::uint8_t>(current_data + length) = 0;
    }
    return reinterpret_cast<void*>(output);
}

// Main 00639570,289 bytes. Both ntohl calls and the original mode-home write remain.
__declspec(noinline) void* __fastcall format_game_view_address_00639570(
    void* receiver, void*, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto host = game_view_address_host_00639400(receiver, nullptr);
    ntohl(host);
    alignas(4) std::uint8_t unused[16], temporary[16];
    const auto unused_address = reinterpret_cast<std::uintptr_t>(unused);
    const auto allocator = *reinterpret_cast<volatile std::uint8_t*>(homes + 2);
    view_field(unused_address, 4) = 0;
    view_field<std::uint8_t>(unused_address) = allocator;
    view_field(unused_address, 8) = 0;
    view_field(unused_address, 12) = 0;
    const auto mode = homes[2];
    ViewCharacterTextScope unused_cleanup{unused};
    const auto result = reinterpret_cast<std::uintptr_t>(
        game_view_address_host_text_00639410(receiver, nullptr, temporary, mode));
    ViewCharacterTextScope temporary_cleanup{temporary};
    auto text = view_field(result, 4);
    if (text == 0) text = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
    const auto port = game_view_address_port_006396a0(receiver, nullptr);
    char formatted[52];
    format_006c4f81(formatted, reinterpret_cast<const char*>(game_view_address_format_007570a8),
        reinterpret_cast<const char*>(text), static_cast<ViewWord>(port));
    const auto temporary_data = view_field(reinterpret_cast<std::uintptr_t>(temporary), 4);
    temporary_cleanup.armed = false;
    if (temporary_data != 0) {
        const auto references = view_field<std::uint8_t>(temporary_data - 1u);
        if (references == 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(temporary_data - 1u));
        else view_field<std::uint8_t>(temporary_data - 1u) = static_cast<std::uint8_t>(references - 1u);
    }
    const auto output = homes[1];
    const auto output_allocator = *reinterpret_cast<volatile std::uint8_t*>(homes + 2);
    view_field<std::uint8_t>(output) = output_allocator;
    const auto length = game_view_text_length(reinterpret_cast<std::uintptr_t>(formatted));
    view_field(output, 4) = 0;
    view_field(output, 8) = 0;
    view_field(output, 12) = 0;
    homes[2] = length;
    if ((reserve_native_string_00630f30(reinterpret_cast<void*>(output), nullptr, length, 1) & 0xffu) != 0) {
        const auto destination = view_field(output, 4);
        copy_view_blocks(destination, reinterpret_cast<std::uintptr_t>(formatted), length);
        const auto current_data = view_field(output, 4);
        view_field(output, 8) = length;
        view_field<std::uint8_t>(current_data + length) = 0;
    }
    unused_cleanup.armed = false;
    return reinterpret_cast<void*>(output);
}

// Main 0064C330,36 bytes. The timed value keeps its reference after the key word.
void __fastcall destroy_game_view_timer_value_0064c330(void* receiver, void*) {
    const auto object = view_field(reinterpret_cast<std::uintptr_t>(receiver), 4);
    if (object != 0) reinterpret_cast<GameViewChannel*>(object)->release_0062bf50();
}

// Main 00640EF0,81 bytes. Capture the new reference once, after the old word.
__declspec(noinline) void* __fastcall replace_game_view_queue_reference_00640ef0(void* receiver, void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto old = view_field(self);
    const auto object = homes[1];
    if (old != object) {
        if (old != 0) reinterpret_cast<GameViewChannel*>(old)->release_0062bf50();
        if (object != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(object + 4u));
        view_field(self) = object;
    }
    return reinterpret_cast<void*>(object);
}

// Main 0065A250,62 bytes. Link words are reloaded after the first link store.
__declspec(noinline) void* __fastcall erase_game_view_queue_node_0065a250(void* receiver, void*, void* output_ptr, void* node_ptr) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto node = reinterpret_cast<std::uintptr_t>(node_ptr);
    const auto previous = view_field(node, 4);
    const auto next = view_field(node);
    const auto result = view_field(node);
    view_field(previous) = next;
    const auto current_next = view_field(node);
    const auto current_previous = view_field(node, 4);
    view_field(current_next, 4) = current_previous;
    release_game_view_reference_0062bf00(reinterpret_cast<void*>(node + 8u), nullptr);
    menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(node));
    const auto count = view_field(self, 8);
    view_field(self, 8) = count - 1u;
    view_field(reinterpret_cast<std::uintptr_t>(output_ptr)) = result;
    return output_ptr;
}

// Main 0065A200,70 bytes. This advances an iterator; it does not erase a node.
void __fastcall advance_game_view_timer_iterator_0065a200(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto node = view_field(self);
    auto right = view_field(node, 8);
    if (view_field<std::uint8_t>(right, 0x15) == 0) {
        auto left = view_field(right);
        while (view_field<std::uint8_t>(left, 0x15) == 0) {
            right = left;
            left = view_field(right);
        }
        view_field(self) = right;
        return;
    }
    auto parent = view_field(node, 4);
    auto current = view_field(self);
    while (current == view_field(parent, 8)) {
        view_field(self) = parent;
        parent = view_field(parent, 4);
        current = view_field(self);
    }
    current = view_field(self);
    if (view_field(current, 8) != parent) view_field(self) = parent;
}

namespace {
struct ViewTimerValue {
    ViewWord deadline;
    GameViewChannel* channel;
};

struct ViewTimerNode {
    ViewTimerNode* left;
    ViewTimerNode* parent;
    ViewTimerNode* right;
    ViewTimerValue value;
    std::uint8_t color;
    std::uint8_t is_nil;
};

struct ViewTimerBucket {
    std::uint8_t allocator_state;
    std::uint8_t compare_state;
    ViewTimerNode* head; // leftmost, root, rightmost
    ViewTimerNode* nil;  // separate black leaf, shared by every node in this bucket
    std::uint8_t allow_duplicates;
    ViewWord size;
};

NR_ASSERT_LAYOUT_32((offsetof(ViewTimerValue, channel) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(ViewTimerNode) == 0x18 && offsetof(ViewTimerNode, value) == 0x0c &&
    offsetof(ViewTimerNode, color) == 0x14 && offsetof(ViewTimerNode, is_nil) == 0x15), "");
NR_ASSERT_LAYOUT_32((sizeof(ViewTimerBucket) == 0x14 && offsetof(ViewTimerBucket, head) == 4 &&
    offsetof(ViewTimerBucket, nil) == 8 && offsetof(ViewTimerBucket, allow_duplicates) == 0x0c &&
    offsetof(ViewTimerBucket, size) == 0x10), "");

constexpr std::uint8_t view_timer_red = 0;
constexpr std::uint8_t view_timer_black = 1;

// Main 0065C130 and 0065DA50. Allocate raw storage and retain the copied value.
ViewTimerNode* allocate_view_timer_node(ViewTimerNode* parent, std::uint8_t color) {
    auto* const node = static_cast<ViewTimerNode*>(menus::allocate_no_track_object_00401d10(sizeof(ViewTimerNode)));
    node->parent = parent;
    node->color = color;
    node->is_nil = 0;
    return node;
}

void copy_view_timer_value(ViewTimerValue& destination, const volatile ViewTimerValue& source) {
    destination.deadline = source.deadline;
    auto* const channel = source.channel;
    if (channel != nullptr)
        InterlockedIncrement(reinterpret_cast<volatile LONG*>(reinterpret_cast<std::uintptr_t>(channel) + 4u));
    destination.channel = channel;
}

void delete_view_timer_node(ViewTimerNode* node) {
    destroy_game_view_timer_value_0064c330(&node->value, nullptr);
    menus::delete_no_track_object_00401cf0(node);
}

ViewTimerNode* first_view_timer_node(ViewTimerNode* node) {
    while (node->left->is_nil == 0) node = node->left;
    return node;
}

ViewTimerNode* last_view_timer_node(ViewTimerNode* node) {
    while (node->right->is_nil == 0) node = node->right;
    return node;
}

ViewTimerNode* next_view_timer_node(ViewTimerNode* node) {
    auto cursor = nr::platform::ptr_to_u32(node);
    advance_game_view_timer_iterator_0065a200(&cursor, nullptr);
    return reinterpret_cast<ViewTimerNode*>(cursor);
}

// Main 0065C150. The insertion search only decrements a non-first node.
ViewTimerNode* previous_view_timer_node(ViewTimerNode* node) {
    if (node->left->is_nil == 0) return last_view_timer_node(node->left);
    auto* parent = node->parent;
    while (node == parent->left) {
        node = parent;
        parent = node->parent;
    }
    return parent;
}

void replace_view_timer_link(ViewTimerBucket& bucket, ViewTimerNode* node, ViewTimerNode* replacement) {
    if (node == bucket.head->parent) bucket.head->parent = replacement;
    else if (node == node->parent->left) node->parent->left = replacement;
    else node->parent->right = replacement;
}

// Main 0065B4C0 and 0065B510. Rotations leave the shared nil parent alone.
void rotate_view_timer_left(ViewTimerBucket& bucket, ViewTimerNode* node) {
    auto* const pivot = node->right;
    node->right = pivot->left;
    if (pivot->left != bucket.nil) pivot->left->parent = node;
    pivot->parent = node->parent;
    replace_view_timer_link(bucket, node, pivot);
    pivot->left = node;
    node->parent = pivot;
}

void rotate_view_timer_right(ViewTimerBucket& bucket, ViewTimerNode* node) {
    auto* const pivot = node->left;
    node->left = pivot->right;
    if (pivot->right != bucket.nil) pivot->right->parent = node;
    pivot->parent = node->parent;
    replace_view_timer_link(bucket, node, pivot);
    pivot->right = node;
    node->parent = pivot;
}

void rebalance_view_timer_insert(ViewTimerBucket& bucket, ViewTimerNode* node) {
    while (node != bucket.head->parent && node->parent->color == view_timer_red) {
        auto* parent = node->parent;
        auto* const grandparent = parent->parent;
        const bool on_left = parent == grandparent->left;
        auto* const uncle = on_left ? grandparent->right : grandparent->left;
        if (uncle->color == view_timer_red) {
            parent->color = view_timer_black;
            uncle->color = view_timer_black;
            grandparent->color = view_timer_red;
            node = grandparent;
        } else {
            if (on_left && node == parent->right) {
                node = parent;
                rotate_view_timer_left(bucket, node);
                parent = node->parent;
            } else if (!on_left && node == parent->left) {
                node = parent;
                rotate_view_timer_right(bucket, node);
                parent = node->parent;
            }
            parent->color = view_timer_black;
            grandparent->color = view_timer_red;
            if (on_left) rotate_view_timer_right(bucket, grandparent);
            else rotate_view_timer_left(bucket, grandparent);
        }
    }
    bucket.head->parent->color = view_timer_black;
}

void rebalance_view_timer_erase(ViewTimerBucket& bucket, ViewTimerNode* node) {
    while (node != bucket.head->parent && node->color == view_timer_black) {
        auto* const parent = node->parent;
        const bool on_left = node == parent->left;
        auto* sibling = on_left ? parent->right : parent->left;
        if (sibling->color == view_timer_red) {
            sibling->color = view_timer_black;
            parent->color = view_timer_red;
            if (on_left) rotate_view_timer_left(bucket, parent);
            else rotate_view_timer_right(bucket, parent);
            sibling = on_left ? parent->right : parent->left;
        }
        auto* const near_child = on_left ? sibling->left : sibling->right;
        auto* const far_child = on_left ? sibling->right : sibling->left;
        if (near_child->color == view_timer_black && far_child->color == view_timer_black) {
            sibling->color = view_timer_red;
            node = parent;
            continue;
        }
        if (far_child->color == view_timer_black) {
            near_child->color = view_timer_black;
            sibling->color = view_timer_red;
            if (on_left) rotate_view_timer_right(bucket, sibling);
            else rotate_view_timer_left(bucket, sibling);
            sibling = on_left ? parent->right : parent->left;
        }
        sibling->color = parent->color;
        parent->color = view_timer_black;
        (on_left ? sibling->right : sibling->left)->color = view_timer_black;
        if (on_left) rotate_view_timer_left(bucket, parent);
        else rotate_view_timer_right(bucket, parent);
        break;
    }
    node->color = view_timer_black;
}

// The timer and both transport indexes share the same native link layout.
ViewTimerNode* unlink_view_tree_node(ViewTimerBucket& bucket, ViewTimerNode* node) {
    auto* const next = next_view_timer_node(node);
    ViewTimerNode* replacement;
    if (node->left == bucket.nil || node->right == bucket.nil) {
        replacement = node->left == bucket.nil ? node->right : node->left;
        replacement->parent = node->parent; // also needed when the replacement is nil
        replace_view_timer_link(bucket, node, replacement);
        if (bucket.head->left == node)
            bucket.head->left = node->right == bucket.nil ? node->parent : first_view_timer_node(replacement);
        if (bucket.head->right == node)
            bucket.head->right = node->left == bucket.nil ? node->parent : last_view_timer_node(replacement);
    } else {
        // Move the successor node itself, not its timer value: callers retain node addresses.
        replacement = next->right;
        node->left->parent = next;
        next->left = node->left;
        if (next == node->right) replacement->parent = next;
        else {
            replacement->parent = next->parent;
            next->parent->left = replacement;
            next->right = node->right;
            node->right->parent = next;
        }
        replace_view_timer_link(bucket, node, next);
        next->parent = node->parent;
        const auto erased_color = next->color;
        next->color = node->color;
        node->color = erased_color;
    }

    if (node->color == view_timer_black) rebalance_view_timer_erase(bucket, replacement);
    return next;
}

ViewTimerNode* erase_view_timer_node(ViewTimerBucket& bucket, ViewTimerNode* node) {
    auto* const next = unlink_view_tree_node(bucket, node);
    delete_view_timer_node(node);
    --bucket.size;
    return next;
}

// Main 0065B230. A full clear destroys right subtree, node, then left subtree.
void clear_view_timer_subtree(ViewTimerBucket& bucket, ViewTimerNode* node) {
    while (node != bucket.nil) {
        clear_view_timer_subtree(bucket, node->right);
        auto* const left = node->left;
        delete_view_timer_node(node);
        node = left;
    }
}

ViewTimerNode* erase_view_timer_nodes(ViewTimerBucket& bucket, ViewTimerNode* first, ViewTimerNode* end) {
    if (bucket.size != 0 && first == bucket.head->left && end == bucket.head) {
        clear_view_timer_subtree(bucket, bucket.head->parent);
        bucket.head->parent = bucket.nil;
        bucket.size = 0;
        bucket.head->left = bucket.head;
        bucket.head->right = bucket.head;
        return bucket.head->left;
    }
    while (first != end) first = erase_view_timer_node(bucket, first);
    return first;
}

// Main 0065B1B0. Clone in node/left/right order with the destination's nil.
ViewTimerNode* clone_view_timer_subtree(ViewTimerBucket& bucket, const ViewTimerNode* source,
    ViewTimerNode* parent) {
    if (source->is_nil != 0) return bucket.nil;
    auto* const node = allocate_view_timer_node(parent, source->color);
    copy_view_timer_value(node->value, source->value);
    node->left = bucket.nil;
    node->right = bucket.nil;
    node->left = clone_view_timer_subtree(bucket, source->left, node);
    node->right = clone_view_timer_subtree(bucket, source->right, node);
    return node;
}

void store_view_timer_iterator(void* output, ViewTimerNode* node) {
    view_field(reinterpret_cast<std::uintptr_t>(output)) = nr::platform::ptr_to_u32(node);
}
}

// Main 00659B50. Begin writes the leftmost node (the head for an empty tree).
void* __fastcall game_view_timer_bucket_begin_00659b50(void* receiver, void*, void* output) {
    store_view_timer_iterator(output, static_cast<ViewTimerBucket*>(receiver)->head->left);
    return output;
}

// Main 00659B60, including the unique-key path at 0065B270.
void* __fastcall insert_game_view_timer_bucket_00659b60(void* receiver, void*, void* output, const void* input) {
    auto& bucket = *static_cast<ViewTimerBucket*>(receiver);
    const auto& value = *static_cast<const volatile ViewTimerValue*>(input);
    auto* parent = bucket.head;
    auto* cursor = parent->parent;
    bool left = true;
    while (cursor != bucket.nil) {
        parent = cursor;
        left = value.deadline < cursor->value.deadline;
        cursor = left ? cursor->left : cursor->right;
    }

    const bool allow_duplicates = bucket.allow_duplicates != 0;
    auto& inserted = view_field<std::uint8_t>(reinterpret_cast<std::uintptr_t>(output), 4);
    if (!allow_duplicates && (!left || parent != bucket.head->left)) {
        auto* const previous = left ? previous_view_timer_node(parent) : parent;
        if (previous->value.deadline >= value.deadline) {
            inserted = 0;
            store_view_timer_iterator(output, previous);
            return output;
        }
    }

    auto* const node = allocate_view_timer_node(parent, view_timer_red);
    node->left = bucket.nil;
    node->right = bucket.nil;
    copy_view_timer_value(node->value, value);
    ++bucket.size;
    if (parent != bucket.head && cursor == bucket.nil && value.deadline >= parent->value.deadline) {
        parent->right = node;
        if (parent == bucket.head->right) bucket.head->right = node;
    } else {
        parent->left = node;
        if (parent == bucket.head) {
            bucket.head->parent = node;
            bucket.head->right = node;
        } else if (parent == bucket.head->left) {
            bucket.head->left = node;
        }
    }
    rebalance_view_timer_insert(bucket, node);
    if (allow_duplicates) {
        store_view_timer_iterator(output, node);
        inserted = 1;
    } else {
        inserted = 1;
        store_view_timer_iterator(output, node);
    }
    return output;
}

// Main 00659D70. Only the erased node and its owned reference are destroyed.
void* __fastcall erase_game_view_timer_bucket_00659d70(void* receiver, void*, void* output, ViewWord node) {
    auto& bucket = *static_cast<ViewTimerBucket*>(receiver);
    store_view_timer_iterator(output, erase_view_timer_node(bucket, reinterpret_cast<ViewTimerNode*>(node)));
    return output;
}

// Main 00659440. Assignment preserves the destination allocator, sentinels and duplicate flag.
void* __fastcall copy_game_view_timer_bucket_00659440(void* receiver, void*, const void* input) {
    if (receiver == input) return receiver;
    auto& bucket = *static_cast<ViewTimerBucket*>(receiver);
    const auto& source = *static_cast<const ViewTimerBucket*>(input);
    erase_view_timer_nodes(bucket, bucket.head->left, bucket.head);
    bucket.compare_state = source.compare_state;
    auto* const root = clone_view_timer_subtree(bucket, source.head->parent, bucket.head);
    bucket.head->parent = root;
    bucket.size = source.size;
    if (root == bucket.nil) {
        bucket.head->left = bucket.head;
        bucket.head->right = bucket.head;
    } else {
        bucket.head->left = first_view_timer_node(root);
        bucket.head->right = last_view_timer_node(root);
    }
    return receiver;
}

// Main 0065A150. Erase the half-open range and write its surviving end iterator.
void* __fastcall erase_game_view_timer_range_0065a150(void* receiver, void*, void* output, ViewWord first, ViewWord end) {
    auto& bucket = *static_cast<ViewTimerBucket*>(receiver);
    auto* const next = erase_view_timer_nodes(bucket, reinterpret_cast<ViewTimerNode*>(first),
        reinterpret_cast<ViewTimerNode*>(end));
    store_view_timer_iterator(output, next);
    return output;
}

// Main 0064CD10,425 bytes. Queue callbacks run outside the recursive lock.
__declspec(noinline) void __thiscall GameViewQueue::process_0064cd10(ViewWord, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    ViewLockScope lock(self + 4u);
    const auto started = GetTickCount();
    const auto requested_count = homes[2];
    homes[2] = requested_count;
    if (static_cast<std::int32_t>(requested_count) < 0) homes[2] = view_field(self, 0x2c);
    auto pending = view_field(self, 0x2c);
    if (pending == 0) {
        const auto timeout = homes[1];
        if (timeout != 0) {
            // Native depth stays one while the alertable wait has released the CS.
            LeaveCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(lock.section));
            const auto current_timeout = homes[1];
            const auto event = view_field(self, 0x20);
            WaitForSingleObjectEx(reinterpret_cast<HANDLE>(event), current_timeout, TRUE);
            EnterCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(lock.section));
            lock.depth = 1;
        }
        pending = view_field(self, 0x2c);
    }
    if (pending != 0) {
        for (;;) {
            const auto head = view_field(self, 0x28);
            const auto first = view_field(head);
            const auto timer = view_field(first, 8);
            replace_game_view_queue_reference_00640ef0(reinterpret_cast<void*>(self + 0x30u), nullptr,
                reinterpret_cast<void*>(timer));
            const auto current_head = view_field(self, 0x28);
            ViewWord next;
            const auto current_first = view_field(current_head);
            erase_game_view_queue_node_0065a250(reinterpret_cast<void*>(self + 0x24u), nullptr,
                &next, reinterpret_cast<void*>(current_first));
            if (lock.depth != 0) {
                LeaveCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(lock.section));
                lock.depth = lock.depth - 1u;
            }
            auto current = view_field(self, 0x30);
            if (view_field(current, 0x34) == 100000u)
                signal_game_view_timer_0064c690(reinterpret_cast<void*>(current), nullptr);
            current = view_field(self, 0x30);
            if (view_field<std::uint8_t>(current, 0x38) != 0)
                update_game_view_timer_0064c570(reinterpret_cast<void*>(current), nullptr);
            current = view_field(self, 0x30);
            if (current != 0) {
                reinterpret_cast<GameViewChannel*>(current)->release_0062bf50();
                view_field(self, 0x30) = 0;
            }
            EnterCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(lock.section));
            const auto maximum = homes[2];
            lock.depth = lock.depth + 1u;
            if (static_cast<std::int32_t>(maximum) > 0) {
                const auto remaining = maximum - 1u;
                homes[2] = remaining;
                if (remaining == 0) break;
            }
            const auto timeout = homes[1];
            if (timeout != 0) {
                const auto now = GetTickCount();
                if (now - started >= timeout) break;
            }
            if (view_field(self, 0x2c) == 0) break;
        }
    }
    const auto current = view_field(self, 0x30);
    if (current != 0) {
        reinterpret_cast<GameViewChannel*>(current)->release_0062bf50();
        view_field(self, 0x30) = 0;
    }
    lock.release();
}

// Main 0064DC20,359 bytes. Rollover copies the second bucket, then clears it.
void __thiscall GameViewTimer::advance_0064dc20() {
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    ViewLockScope lock(self + 0x1cu);
    const auto now = GetTickCount();
    const auto previous = view_field(self, 0x5c);
    volatile ViewWord iterator;
    ViewWord output;
    if (now < previous) {
        const auto head = view_field(self, 0x38);
        iterator = view_field(head);
        while (iterator != view_field(self, 0x38)) {
            const auto node = iterator;
            const auto timer = view_field(node, 0x10);
            unlink_game_view_timer_0064c360(reinterpret_cast<void*>(timer), nullptr, 0);
            complete_game_view_timer_0064c420(reinterpret_cast<void*>(timer), nullptr, 100001);
            advance_game_view_timer_iterator_0065a200(const_cast<ViewWord*>(&iterator), nullptr);
        }
        const auto second = self + 0x48u;
        copy_game_view_timer_bucket_00659440(reinterpret_cast<void*>(self + 0x34u), nullptr,
            reinterpret_cast<void*>(second));
        const auto end = view_field(second, 4);
        ViewWord begin;
        const auto result = reinterpret_cast<std::uintptr_t>(game_view_timer_bucket_begin_00659b50(
            reinterpret_cast<void*>(second), nullptr, &begin));
        const auto first = view_field(result);
        erase_game_view_timer_range_0065a150(reinterpret_cast<void*>(second), nullptr, &output, first, end);
    }
    auto head = view_field(self, 0x38);
    view_field(self, 0x5c) = now;
    iterator = view_field(head);
    while (iterator != head) {
        const auto node = iterator;
        const auto deadline = view_field(node, 12);
        const auto current_tick = view_field(self, 0x5c);
        if (deadline > current_tick) break;
        const auto timer = view_field(node, 0x10);
        unlink_game_view_timer_0064c360(reinterpret_cast<void*>(timer), nullptr, 0);
        complete_game_view_timer_0064c420(reinterpret_cast<void*>(timer), nullptr, 100001);
        auto current = iterator;
        const auto erased = current;
        auto right = view_field(current, 8);
        if (view_field<std::uint8_t>(right, 0x15) == 0) {
            auto left = view_field(right);
            while (view_field<std::uint8_t>(left, 0x15) == 0) {
                right = left;
                left = view_field(right);
            }
            iterator = right;
        } else {
            auto parent = view_field(current, 4);
            while (current == view_field(parent, 8)) {
                current = parent;
                iterator = current;
                parent = view_field(parent, 4);
            }
            if (view_field(current, 8) != parent) iterator = parent;
        }
        erase_game_view_timer_bucket_00659d70(reinterpret_cast<void*>(self + 0x34u), nullptr, &output, erased);
        head = view_field(self, 0x38);
    }
    lock.release();
}

// Main 0066AA00,277 bytes. Both DWORD reads happen before magic validation.
__declspec(noinline) ViewWord __thiscall GameViewWorker::send_0066aa00(const void*, ViewWord, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    const auto output = homes[3];
    const auto old = view_field(output);
    if (old != 0) {
        reinterpret_cast<GameViewChannel*>(old)->release_0062bf50();
        view_field(output) = 0;
    }
    const auto length = homes[2];
    const auto bytes = homes[1];
    alignas(4) std::uint8_t reader[16];
    network::construct_protocol_reader_006514b0(reader, nullptr, reinterpret_cast<void*>(bytes), length);
    const auto magic = network::read_protocol_dword_00651650(reader, nullptr);
    const auto command = network::read_protocol_dword_00651650(reader, nullptr);
    if (magic != 0xcbu) return 100035;
    if (command == 0x35u) return consume_game_view_worker_response_0066a360(this, nullptr, reader);
    if (command == 0x33u) {
        if (view_field(self, 0x217c) != 1u) return 100036;
        return consume_game_view_worker_payload_00669de0(this, nullptr, reader, reinterpret_cast<void*>(output));
    }
    return 100037;
}

// Main 0061CE00,67 bytes. The detail word is captured before the error-code call.
__declspec(noinline) void __cdecl report_game_view_status_0061ce00(std::int32_t, const char*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto detail = homes[2];
    const auto status = homes[1];
    char text[256];
    const auto code = server_error_code_0061cdf0(static_cast<std::int32_t>(status));
    network::format_network_message_00619640(text, 256, code, reinterpret_cast<const char*>(detail));
    reinterpret_cast<messageQueue*>(menus::race_result_queue_00f78594)->write(1ul, text);
}

// Main 00625B00,354 bytes. Keep state changes after their real report callbacks.
void __cdecl process_game_view_discovery_00625b00() {
    const auto state_address = reinterpret_cast<std::uintptr_t>(server_messages_blocked_00f95238);
    const auto packet = reinterpret_cast<std::uintptr_t>(menus::race_result_packet_00f95254);
    const auto previous = view_field(state_address, 4);
    const auto current = view_field(packet);
    if (previous == current) return;
    const auto state = view_field(state_address);
    switch (state) {
    case 1: {
        const auto completed = view_field(reinterpret_cast<std::uintptr_t>(menus::race_result_result_00f95248));
        const auto expected = view_field(packet, 16);
        if (completed == expected) {
            if (view_field<std::uint8_t>(reinterpret_cast<std::uintptr_t>(game_view_verbose_00f9cd50)) != 0)
                menus::write_race_result_report_0061ce50(reinterpret_cast<const char*>(game_view_histories_obtained_00756c2c));
            build_game_view_results_006249e0(game_view_history_results_00f955a8, menus::race_result_packet_00f95254);
            view_field(state_address, 20) = 0;
            view_field(state_address) = 4;
            return;
        }
        if (view_field(reinterpret_cast<std::uintptr_t>(menus::race_result_progress_00f95240)) == 8u) {
            report_game_view_status_0061ce00(0x20, nullptr);
            const auto id = view_field(packet);
            view_field(state_address, 4) = id;
            view_field(state_address) = 0;
            return;
        }
        request_game_view_histories_00624fa0();
        return;
    }
    case 2: {
        const auto tick = network::interrupt_count_005f7cd0();
        const auto deadline = view_field(state_address, 12);
        if (static_cast<std::int32_t>(deadline) < tick) view_field(state_address) = 1;
        return;
    }
    case 4: {
        const auto completed = view_field(state_address, 20);
        const auto expected = view_field(packet, 16);
        if (completed == expected) {
            report_game_view_status_0061ce00(0x23, nullptr);
            const auto id = view_field(packet);
            const auto count = view_field(packet, 16);
            view_field(state_address) = 0;
            view_field(state_address, 4) = id;
            view_field<std::uint8_t>(reinterpret_cast<std::uintptr_t>(server_messages_pending_00f96ea8)) = 1;
            view_field(reinterpret_cast<std::uintptr_t>(server_phase_messages_00f96ea9)) = count;
            return;
        }
        if (view_field(reinterpret_cast<std::uintptr_t>(menus::race_result_progress_00f95240)) == 8u) {
            report_game_view_status_0061ce00(0x21, nullptr);
            const auto id = view_field(packet);
            view_field(state_address, 4) = id;
            view_field(state_address) = 0;
            return;
        }
        request_game_view_summaries_00625710();
        return;
    }
    case 5: {
        const auto tick = network::interrupt_count_005f7cd0();
        const auto deadline = view_field(state_address, 12);
        if (static_cast<std::int32_t>(deadline) < tick) view_field(state_address) = 4;
        return;
    }
    case 7:
        if (view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997ad)) == 0)
            view_field(state_address) = 0;
        return;
    default:
        return;
    }
}

namespace {
struct ViewStreamResultScope {
    volatile ViewWord* homes;
    void* stream;
    bool stream_owned = true;
    bool result_owned = false;
    ~ViewStreamResultScope() noexcept(false) {
        if (stream_owned) {
            stream_owned = false;
            network::lower_protocol_00658c60(stream, nullptr);
        }
        if (result_owned) {
            result_owned = false;
            const auto output = homes[1];
            release_game_view_reference_0062bf00(reinterpret_cast<void*>(output), nullptr);
        }
    }
};
}

// Main 0066A860,408 bytes. Returns the captured output pointer, not a scratch EAX.
__declspec(noinline) void* __thiscall GameViewWorker::receive_0066a860(
    void*, void*, ViewWord, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto channel = homes[2];
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    const auto old = view_field(self);
    view_field(self, 0x217c) = 1;
    if (old != channel) {
        if (old != 0) reinterpret_cast<GameViewChannel*>(old)->release_0062bf50();
        if (channel != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(channel + 4u));
        view_field(self) = channel;
    }
    const auto mode = homes[3];
    const auto option = homes[4];
    const bool first_mode = mode == 1u;
    view_field(self, 4) = mode;
    view_field<std::uint8_t>(self, 0x2170) = static_cast<std::uint8_t>(option);
    *reinterpret_cast<volatile std::uint8_t*>(homes + 2) = static_cast<std::uint8_t>(first_mode || mode == 2u);
    alignas(4) std::uint8_t stream[28];
    network::lower_protocol_00658c10(stream, nullptr, option, 1);
    ViewStreamResultScope cleanup{homes, stream};
    network::lower_protocol_00658e80(stream, nullptr, 0xcb);
    network::lower_protocol_00658e80(stream, nullptr, 0x32);
    network::write_protocol_stream_byte_00658e40(stream, nullptr, first_mode ? 2 : 1);
    const auto channel_mode = *reinterpret_cast<volatile std::uint8_t*>(homes + 2);
    network::write_protocol_stream_byte_00658e40(stream, nullptr, channel_mode != 0 ? 1 : 0);
    ViewWord flags = first_mode ? 0 : 1;
    if (view_field<std::uint8_t>(self, 0x2171) != 0) flags |= 0x8000u;
    network::lower_protocol_00658e70(stream, nullptr, flags);
    const auto current_channel = view_field(self);
    auto source = view_field(current_channel, 12);
    if (source == 0 || view_field<std::uint8_t>(self, 0x2173) == 0) {
        view_field<std::uint8_t>(self, 0x2173) = 0;
        source = view_field(current_channel, 8);
    }
    const auto reference = view_field(source, 8);
    const auto length = reference != 0 ? view_field<std::uint16_t>(reference, 12) : 0;
    network::lower_protocol_00658e70(stream, nullptr, length);
    const auto current_reference = view_field(source, 8);
    const auto data = current_reference != 0 ? view_field(current_reference, 8) : 0;
    network::lower_protocol_00658db0(stream, nullptr, data, length);
    const auto output = homes[1];
    network::lower_protocol_00659070(stream, nullptr, output, 1);
    cleanup.result_owned = true;
    cleanup.stream_owned = false;
    network::lower_protocol_00658c60(stream, nullptr);
    cleanup.result_owned = false;
    return reinterpret_cast<void*>(output);
}

// Main 006341B0,31 bytes. Both argument homes are read after allocation.
__declspec(noinline) void* __stdcall allocate_game_view_lookup_node_006341b0(ViewWord, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto node = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(32));
    const auto parent = homes[1];
    const auto color = *reinterpret_cast<volatile std::uint8_t*>(homes + 2);
    view_field(node, 4) = parent;
    view_field<std::uint8_t>(node, 0x1c) = color;
    view_field<std::uint8_t>(node, 0x1d) = 0;
    return reinterpret_cast<void*>(node);
}

// Main 006340F0,85 bytes. Reload the moved child's link after the first store.
__declspec(noinline) void __fastcall rotate_game_view_lookup_left_006340f0(void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto node = homes[1];
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto nil = view_field(self, 8);
    const auto right = view_field(node, 8);
    const auto left = view_field(right);
    view_field(node, 8) = left;
    const auto current_left = view_field(right);
    if (current_left != nil) view_field(current_left, 4) = node;
    const auto parent = view_field(node, 4);
    const auto head = view_field(self, 4);
    view_field(right, 4) = parent;
    if (node == view_field(head, 4)) {
        view_field(right) = node;
        view_field(head, 4) = right;
        view_field(node, 4) = right;
        return;
    }
    const auto current_parent = view_field(node, 4);
    if (node == view_field(current_parent)) view_field(current_parent) = right;
    else view_field(current_parent, 8) = right;
    view_field(right) = node;
    view_field(node, 4) = right;
}

// Main 00634150,89 bytes.
__declspec(noinline) void __fastcall rotate_game_view_lookup_right_00634150(void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto node = homes[1];
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto nil = view_field(self, 8);
    const auto left = view_field(node);
    const auto right = view_field(left, 8);
    view_field(node) = right;
    const auto current_right = view_field(left, 8);
    if (current_right != nil) view_field(current_right, 4) = node;
    const auto parent = view_field(node, 4);
    const auto head = view_field(self, 4);
    view_field(left, 4) = parent;
    if (node == view_field(head, 4)) {
        view_field(left, 8) = node;
        view_field(head, 4) = left;
        view_field(node, 4) = left;
        return;
    }
    const auto current_parent = view_field(node, 4);
    if (node == view_field(current_parent, 8)) view_field(current_parent, 8) = left;
    else view_field(current_parent) = left;
    view_field(left, 8) = node;
    view_field(node, 4) = left;
}

// Main 006341D0,84 bytes. Keep the intermediate iterator store before ascent ends.
void __fastcall previous_game_view_lookup_iterator_006341d0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto node = view_field(self);
    if (view_field<std::uint8_t>(node, 0x1c) == 0) {
        const auto parent = view_field(node, 4);
        if (view_field(parent, 4) == node) {
            view_field(self) = view_field(node, 8);
            return;
        }
    }
    auto left = view_field(node);
    if (view_field<std::uint8_t>(left, 0x1d) == 0) {
        auto right = view_field(left, 8);
        while (view_field<std::uint8_t>(right, 0x1d) == 0) {
            left = right;
            right = view_field(left, 8);
        }
        view_field(self) = left;
        return;
    }
    auto parent = view_field(node, 4);
    auto current = view_field(self);
    if (current == view_field(parent)) {
        do {
            current = parent;
            parent = view_field(parent, 4);
        } while (current == view_field(parent));
        view_field(self) = current;
    }
    view_field(self) = parent;
}

// Main 006335A0,22 bytes. Read the flag after writing the node result.
__declspec(noinline) void* __fastcall construct_game_view_lookup_result_006335a0(
    void* receiver, void*, const void*, const void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto node_pointer = homes[1];
    const auto node = view_field(node_pointer);
    const auto flag_pointer = homes[2];
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_field(self) = node;
    const auto flag = view_field<std::uint8_t>(flag_pointer);
    view_field<std::uint8_t>(self, 4) = flag;
    return receiver;
}

namespace {
void rotate_lookup_inline_left(ViewWord head, ViewWord nil, ViewWord node, ViewWord root, bool cached_root) {
    const auto right = view_field(node, 8);
    const auto left = view_field(right);
    view_field(node, 8) = left;
    const auto current_left = view_field(right);
    if (current_left != nil) view_field(current_left, 4) = node;
    const auto parent = view_field(node, 4);
    view_field(right, 4) = parent;
    const auto current_root = cached_root ? root : view_field(head, 4);
    if (node == current_root) view_field(head, 4) = right;
    else {
        const auto current_parent = view_field(node, 4);
        if (node == view_field(current_parent)) view_field(current_parent) = right;
        else view_field(current_parent, 8) = right;
    }
    view_field(right) = node;
    view_field(node, 4) = right;
}
void rotate_lookup_inline_right(ViewWord head, ViewWord nil, ViewWord node, ViewWord root, bool cached_root) {
    const auto left = view_field(node);
    const auto right = view_field(left, 8);
    view_field(node) = right;
    const auto current_right = view_field(left, 8);
    if (current_right != nil) view_field(current_right, 4) = node;
    const auto parent = view_field(node, 4);
    view_field(left, 4) = parent;
    const auto current_root = cached_root ? root : view_field(head, 4);
    if (node == current_root) view_field(head, 4) = left;
    else {
        const auto current_parent = view_field(node, 4);
        if (node == view_field(current_parent, 8)) view_field(current_parent, 8) = left;
        else view_field(current_parent) = left;
    }
    view_field(left, 8) = node;
    view_field(node, 4) = left;
}

// 00631920 caches its nil/head and inlines rotations; 0062EB70 calls the providers.
template<bool InlineRotations>
void rebalance_lookup(std::uintptr_t self, ViewWord head, ViewWord nil, ViewWord node) {
    auto current = node;
    auto root = view_field(head, 4);
    auto rotate_left = [&](ViewWord value, bool cached_root) {
        if constexpr (InlineRotations) rotate_lookup_inline_left(head, nil, value, root, cached_root);
        else rotate_game_view_lookup_left_006340f0(reinterpret_cast<void*>(self), nullptr, value);
    };
    auto rotate_right = [&](ViewWord value, bool cached_root) {
        if constexpr (InlineRotations) rotate_lookup_inline_right(head, nil, value, root, cached_root);
        else rotate_game_view_lookup_right_00634150(reinterpret_cast<void*>(self), nullptr, value);
    };
    while (current != root) {
        const auto parent = view_field(current, 4);
        if (view_field<std::uint8_t>(parent, 0x1c) != 0) break;
        const auto grandparent = view_field(parent, 4);
        if (parent == view_field(grandparent)) {
            const auto uncle = view_field(grandparent, 8);
            if (view_field<std::uint8_t>(uncle, 0x1c) == 0) {
                view_field<std::uint8_t>(parent, 0x1c) = 1;
                view_field<std::uint8_t>(uncle, 0x1c) = 1;
                const auto current_parent = view_field(current, 4);
                const auto current_grandparent = view_field(current_parent, 4);
                view_field<std::uint8_t>(current_grandparent, 0x1c) = 0;
                const auto next_parent = view_field(current, 4);
                current = view_field(next_parent, 4);
            } else {
                if (current == view_field(parent, 8)) {
                    current = parent;
                    rotate_left(current, true);
                }
                const auto current_parent = view_field(current, 4);
                view_field<std::uint8_t>(current_parent, 0x1c) = 1;
                const auto next_parent = view_field(current, 4);
                const auto current_grandparent = view_field(next_parent, 4);
                view_field<std::uint8_t>(current_grandparent, 0x1c) = 0;
                const auto final_parent = view_field(current, 4);
                const auto final_grandparent = view_field(final_parent, 4);
                rotate_right(final_grandparent, false);
            }
        } else {
            const auto uncle = view_field(grandparent);
            if (view_field<std::uint8_t>(uncle, 0x1c) == 0) {
                view_field<std::uint8_t>(parent, 0x1c) = 1;
                view_field<std::uint8_t>(uncle, 0x1c) = 1;
                const auto current_parent = view_field(current, 4);
                const auto current_grandparent = view_field(current_parent, 4);
                view_field<std::uint8_t>(current_grandparent, 0x1c) = 0;
                const auto next_parent = view_field(current, 4);
                current = view_field(next_parent, 4);
            } else {
                if (current == view_field(parent)) {
                    current = parent;
                    rotate_right(current, true);
                }
                const auto current_parent = view_field(current, 4);
                view_field<std::uint8_t>(current_parent, 0x1c) = 1;
                const auto next_parent = view_field(current, 4);
                const auto current_grandparent = view_field(next_parent, 4);
                view_field<std::uint8_t>(current_grandparent, 0x1c) = 0;
                const auto final_parent = view_field(current, 4);
                const auto final_grandparent = view_field(final_parent, 4);
                rotate_left(final_grandparent, false);
            }
        }
        if constexpr (InlineRotations) root = view_field(head, 4);
        else {
            const auto current_head = view_field(self, 4);
            root = view_field(current_head, 4);
        }
    }
}
}

// Main 00631920,576 bytes. A failed key constructor does not delete the node.
__declspec(noinline) void* __fastcall insert_game_view_lookup_node_00631920(
    void* receiver, void*, void*, ViewWord, ViewWord, const void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto node = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(32));
    const auto parent = homes[3];
    const auto nil = view_field(self, 8);
    const auto key = homes[4];
    view_field(node, 4) = parent;
    view_field<std::uint8_t>(node, 0x1c) = 0;
    view_field<std::uint8_t>(node, 0x1d) = 0;
    view_field(node) = nil;
    view_field(node, 8) = nil;
    construct_native_character_copy_00634d20(reinterpret_cast<void*>(node + 12u), reinterpret_cast<void*>(key));
    const auto count = view_field(self, 16);
    view_field(self, 16) = count + 1u;
    const auto head = view_field(self, 4);
    bool insert_right = false;
    if (parent != head && homes[2] == nil)
        insert_right = compare_game_view_character_text_006351d0(reinterpret_cast<void*>(key), nullptr,
            reinterpret_cast<void*>(parent + 12u)) >= 0;
    if (insert_right) {
        const auto rightmost = view_field(head, 8);
        view_field(parent, 8) = node;
        if (parent == rightmost) view_field(head, 8) = node;
    } else {
        view_field(parent) = node;
        if (parent == head) {
            view_field(head, 4) = node;
            view_field(head, 8) = node;
        } else if (parent == view_field(head)) {
            view_field(head) = node;
        }
    }
    rebalance_lookup<true>(self, head, nil, node);
    const auto root = view_field(head, 4);
    view_field<std::uint8_t>(root, 0x1c) = 1;
    const auto output = homes[1];
    view_field(output) = node;
    return reinterpret_cast<void*>(output);
}

// Main 0062EB70,622 bytes. The key home becomes a node result or a low-byte flag.
__declspec(noinline) void* __thiscall GameViewLookup::find_0062eb70(void*, const void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    const auto initial_head = view_field(self, 4);
    auto nil = view_field(self, 8);
    auto parent = initial_head;
    auto child = view_field(initial_head, 4);
    bool less = true;
    while (child != nil) {
        auto data = view_field(child, 16);
        const auto right_length = view_field(child, 20);
        parent = child;
        if (data == 0) data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
        const auto key = homes[2];
        const auto length = view_field(key, 8);
        less = compare_game_view_character_span_00635290(reinterpret_cast<void*>(key), nullptr,
            0, length, reinterpret_cast<void*>(data), right_length) < 0;
        child = less ? view_field(child) : view_field(child, 8);
        nil = view_field(self, 8);
    }
    if (view_field<std::uint8_t>(self, 12) == 0) {
        volatile ViewWord candidate = parent;
        bool insert = false;
        if (less) {
            if (parent == view_field(initial_head)) insert = true;
            else previous_game_view_lookup_iterator_006341d0(const_cast<ViewWord*>(&candidate), nullptr);
        }
        if (!insert) {
            const auto current_candidate = candidate;
            const auto key = homes[2];
            insert = compare_game_view_character_text_006351d0(
                reinterpret_cast<void*>(current_candidate + 12u), nullptr, reinterpret_cast<void*>(key)) < 0;
        }
        if (insert) {
            const auto key = homes[2];
            const auto result = reinterpret_cast<std::uintptr_t>(insert_game_view_lookup_node_00631920(
                this, nullptr, const_cast<ViewWord*>(homes + 2), child, parent, reinterpret_cast<void*>(key)));
            const auto node = view_field(result);
            const auto output = homes[1];
            view_field(output) = node;
            view_field<std::uint8_t>(output, 4) = 1;
            return reinterpret_cast<void*>(output);
        }
        const auto output = homes[1];
        *reinterpret_cast<volatile std::uint8_t*>(homes + 2) = 0;
        construct_game_view_lookup_result_006335a0(reinterpret_cast<void*>(output), nullptr,
            const_cast<ViewWord*>(&candidate), const_cast<ViewWord*>(homes + 2));
        return reinterpret_cast<void*>(output);
    }
    const auto node = nr::platform::ptr_to_u32(allocate_game_view_lookup_node_006341b0(parent, 0));
    const auto current_nil = view_field(self, 8);
    view_field(node) = current_nil;
    view_field(node, 8) = current_nil;
    const auto key = homes[2];
    construct_native_character_copy_00634d20(reinterpret_cast<void*>(node + 12u), reinterpret_cast<void*>(key));
    const auto count = view_field(self, 16);
    const auto head = view_field(self, 4);
    view_field(self, 16) = count + 1u;
    bool insert_right = false;
    if (parent != head && child == view_field(self, 8)) {
        const auto current_key = homes[2];
        insert_right = compare_game_view_character_text_006351d0(reinterpret_cast<void*>(current_key), nullptr,
            reinterpret_cast<void*>(parent + 12u)) >= 0;
    }
    if (insert_right) {
        view_field(parent, 8) = node;
        const auto rightmost = view_field(head, 8);
        if (parent == rightmost) view_field(head, 8) = node;
    } else {
        view_field(parent) = node;
        if (parent == head) {
            view_field(head, 4) = node;
            view_field(head, 8) = node;
        } else if (parent == view_field(head)) {
            view_field(head) = node;
        }
    }
    rebalance_lookup<false>(self, head, 0, node);
    const auto final_head = view_field(self, 4);
    const auto root = view_field(final_head, 4);
    const auto output = homes[1];
    view_field<std::uint8_t>(root, 0x1c) = 1;
    view_field(output) = node;
    view_field<std::uint8_t>(output, 4) = 1;
    return reinterpret_cast<void*>(output);
}

// Main 00624590,289 bytes. The parser never reads the private allocator byte.
void __cdecl stop_game_view_pending_connection_00624590() {
    const auto pending = view_field(reinterpret_cast<std::uintptr_t>(game_view_pending_model_00f78a59));
    if (pending != 0) {
        reinterpret_cast<GameViewModelService*>(pending)->stop_00636d60();
        const auto current = view_field(reinterpret_cast<std::uintptr_t>(game_view_pending_model_00f78a59));
        if (current != 0) {
            reinterpret_cast<GameViewChannel*>(current)->release_0062bf50();
            view_field(reinterpret_cast<std::uintptr_t>(game_view_pending_model_00f78a59)) = 0;
        }
        alignas(4) std::uint8_t text[16];
        const auto self = reinterpret_cast<std::uintptr_t>(text);
        const auto source = reinterpret_cast<std::uintptr_t>(game_view_pending_text_00f9cdcd);
        const auto length = game_view_text_length(source);
        view_field(self, 4) = 0;
        view_field(self, 8) = 0;
        view_field(self, 12) = 0;
        if ((reserve_native_string_00630f30(text, nullptr, length, 1) & 0xffu) != 0) {
            const auto output = view_field(self, 4);
            copy_view_blocks(output, source, length);
            const auto current_data = view_field(self, 4);
            view_field(self, 8) = length;
            view_field<std::uint8_t>(current_data + length) = 0;
        }
        ViewCharacterTextScope cleanup{text};
        parse_game_view_endpoint_00638d80(game_view_remote_address_00f78970, nullptr, text);
        const auto data = view_field(self, 4);
        if (data != 0) {
            const auto references = view_field<std::uint8_t>(data - 1u);
            if (references == 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(data - 1u));
            else view_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
        }
        cleanup.armed = false;
        const auto port = view_field<std::uint16_t>(reinterpret_cast<std::uintptr_t>(game_view_default_port_00756698));
        const auto scratch = reinterpret_cast<std::uintptr_t>(game_view_pending_scratch_00f78998);
        for (ViewWord offset = 0; offset < 0xc0u; offset += 4u) view_field(scratch, offset) = 0;
        view_field<std::uint8_t>(reinterpret_cast<std::uintptr_t>(game_view_pending_active_00f78a58)) = 0;
        view_field<std::uint16_t>(reinterpret_cast<std::uintptr_t>(game_view_remote_port_00f78a5d)) = port;
    }
    view_field<std::uint8_t>(reinterpret_cast<std::uintptr_t>(game_view_connection_pending_00f9cd8f)) = 0;
}

// Main 0062EF00,81 bytes.
__declspec(noinline) void* __fastcall replace_game_view_cache_reference_0062ef00(void* receiver, void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto old = view_field(self);
    const auto object = homes[1];
    if (old != object) {
        if (old != 0) reinterpret_cast<GameViewChannel*>(old)->release_0062bf50();
        if (object != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(object + 4u));
        view_field(self) = object;
    }
    return reinterpret_cast<void*>(object);
}

// Main 0062F530,0062FC30,00630800,00630410;14 bytes each.
__declspec(noinline) void* __fastcall game_view_cache_begin_0062f530(void* receiver, void*, void* output_ptr) {
    const auto head = view_field(reinterpret_cast<std::uintptr_t>(receiver), 4);
    const auto first = view_field(head);
    view_field(reinterpret_cast<std::uintptr_t>(output_ptr)) = first;
    return output_ptr;
}
__declspec(noinline) void* __fastcall game_view_cache_begin_0062fc30(void* receiver, void*, void* output_ptr) {
    const auto head = view_field(reinterpret_cast<std::uintptr_t>(receiver), 4);
    const auto first = view_field(head);
    view_field(reinterpret_cast<std::uintptr_t>(output_ptr)) = first;
    return output_ptr;
}
__declspec(noinline) void* __fastcall game_view_cache_begin_00630800(void* receiver, void*, void* output_ptr) {
    const auto head = view_field(reinterpret_cast<std::uintptr_t>(receiver), 4);
    const auto first = view_field(head);
    view_field(reinterpret_cast<std::uintptr_t>(output_ptr)) = first;
    return output_ptr;
}
__declspec(noinline) void* __fastcall game_view_cache_begin_00630410(void* receiver, void*, void* output_ptr) {
    const auto head = view_field(reinterpret_cast<std::uintptr_t>(receiver), 4);
    const auto first = view_field(head);
    view_field(reinterpret_cast<std::uintptr_t>(output_ptr)) = first;
    return output_ptr;
}

// Main 00629B10,524 bytes. Reset the five real caches in their original order.
void __cdecl reset_game_view_state_00629b10() {
    alignas(4) std::uint8_t text[16];
    reset_native_string_0062e250(text, nullptr, 0);
    const auto source = reinterpret_cast<std::uintptr_t>(game_view_default_text_00f9cde4);
    const auto length = game_view_text_length(source);
    assign_native_text_00630d80(text, nullptr, reinterpret_cast<const char*>(source), length);
    ViewCharacterTextScope cleanup{text};
    parse_game_view_endpoint_00638d80(game_view_default_address_00f997d0, nullptr, text);
    cleanup.armed = false;
    reset_native_string_0062e250(text, nullptr, 1);
    const auto port = view_field<std::uint16_t>(reinterpret_cast<std::uintptr_t>(game_view_default_port_00756698));
    const auto first_text = reinterpret_cast<std::uintptr_t>(game_view_first_text_00f997f8);
    const auto second_text = reinterpret_cast<std::uintptr_t>(game_view_second_text_00f998ba);
    for (ViewWord offset = 0; offset < 0xc0u; offset += 4u) view_field(first_text, offset) = 0;
    for (ViewWord offset = 0; offset < 0xc0u; offset += 4u) view_field(second_text, offset) = 0;
    view_field<std::uint16_t>(reinterpret_cast<std::uintptr_t>(game_view_value_00f9997a)) = port;
    replace_game_view_cache_reference_0062ef00(game_view_connection_00f999b3, nullptr, nullptr);
    ViewWord begin, output;
    const auto first_cache = reinterpret_cast<std::uintptr_t>(game_view_cache_first_00f999b7);
    const auto first_end = view_field(first_cache, 4);
    auto result = reinterpret_cast<std::uintptr_t>(game_view_cache_begin_0062f530(
        game_view_cache_first_00f999b7, nullptr, &begin));
    erase_game_view_cache_range_0062f940(game_view_cache_first_00f999b7, nullptr, &output, view_field(result), first_end);
    const auto second_cache = reinterpret_cast<std::uintptr_t>(game_view_cache_second_00f999cb);
    const auto second_end = view_field(second_cache, 4);
    result = reinterpret_cast<std::uintptr_t>(game_view_cache_begin_0062fc30(
        game_view_cache_second_00f999cb, nullptr, &begin));
    erase_game_view_cache_range_00630270(game_view_cache_second_00f999cb, nullptr, &output, view_field(result), second_end);
    const auto third_cache = reinterpret_cast<std::uintptr_t>(game_view_cache_third_00f999f3);
    const auto third_end = view_field(third_cache, 4);
    result = reinterpret_cast<std::uintptr_t>(game_view_cache_begin_00630800(
        game_view_cache_third_00f999f3, nullptr, &begin));
    erase_game_view_cache_range_00630a70(game_view_cache_third_00f999f3, nullptr, &output, view_field(result), third_end);
    const auto fourth_cache = reinterpret_cast<std::uintptr_t>(game_view_cache_fourth_00f999df);
    const auto fourth_end = view_field(fourth_cache, 4);
    result = reinterpret_cast<std::uintptr_t>(game_view_cache_begin_00630410(
        game_view_cache_fourth_00f999df, nullptr, &begin));
    erase_game_view_cache_range_00630660(game_view_cache_fourth_00f999df, nullptr, &output, view_field(result), fourth_end);
    const auto fifth_cache = reinterpret_cast<std::uintptr_t>(game_view_cache_fifth_00f99a07);
    const auto fifth_end = view_field(fifth_cache, 4);
    view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_index_00f99a1f)) = 0xffffffffu;
    view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_cursor_00f99a1b)) = fifth_end;
    const auto fifth_begin = view_field(fifth_end);
    erase_game_view_cache_range_0062f940(game_view_cache_fifth_00f99a07, nullptr, &output, fifth_begin, fifth_end);
    const auto epoch = view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23));
    view_field<std::uint8_t>(reinterpret_cast<std::uintptr_t>(game_view_ready_00f99a27)) = 0;
    view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) = epoch + 1u;
    const auto timer_address = reinterpret_cast<std::uintptr_t>(game_view_cache_timer_00f99a29);
    const auto timer = view_field(timer_address);
    if (timer != 0) {
        cancel_game_view_timer_0064c3e0(reinterpret_cast<void*>(timer), nullptr, 1);
        const auto current = view_field(timer_address);
        if (current != 0) {
            reinterpret_cast<GameViewChannel*>(current)->release_0062bf50();
            view_field(timer_address) = 0;
        }
    }
    const auto transition_address = reinterpret_cast<std::uintptr_t>(game_view_transition_00f99a2d);
    const auto transition = view_field(transition_address);
    if (transition != 0) {
        cancel_game_view_timer_0064c3e0(reinterpret_cast<void*>(transition), nullptr, 1);
        const auto current = view_field(transition_address);
        if (current != 0) {
            reinterpret_cast<GameViewChannel*>(current)->release_0062bf50();
            view_field(transition_address) = 0;
        }
    }
    view_field<std::uint8_t>(reinterpret_cast<std::uintptr_t>(game_view_state_00f999b1)) = 0;
}

// Main 006C5E5D,139 bytes;006C5EE8,11 bytes. Preserve DWORD decimal wrap.
std::int32_t __cdecl parse_game_view_decimal_006c5e5d(const char* text) {
    auto cursor = reinterpret_cast<std::uintptr_t>(text);
    const auto classify = [](ViewWord character, ViewWord mask) {
        if (static_cast<volatile std::int32_t&>(multibyte_width_0075d45c) > 1)
            return classify_character_006cbb7b(static_cast<std::int32_t>(character), mask);
        auto* const table = static_cast<std::uint16_t* volatile&>(ctype_table_0075d250);
        const auto address = reinterpret_cast<std::uintptr_t>(table) + character * 2u;
        return static_cast<ViewWord>(view_field<std::uint8_t>(address)) & mask;
    };
    for (;;) {
        ViewWord space;
        if (static_cast<volatile std::int32_t&>(multibyte_width_0075d45c) > 1) {
            const auto character = view_field<std::uint8_t>(cursor);
            space = classify_character_006cbb7b(character, 8);
        } else {
            const auto character = view_field<std::uint8_t>(cursor);
            auto* const table = static_cast<std::uint16_t* volatile&>(ctype_table_0075d250);
            const auto address = reinterpret_cast<std::uintptr_t>(table) + static_cast<ViewWord>(character) * 2u;
            space = view_field<std::uint8_t>(address) & 8u;
        }
        if (space == 0) break;
        ++cursor;
    }
    const ViewWord first = view_field<std::uint8_t>(cursor++);
    ViewWord character = first;
    if (first == '-' || first == '+') character = view_field<std::uint8_t>(cursor++);
    ViewWord value = 0;
    while (classify(character, 4) != 0) {
        value = value * 10u + character - 0x30u;
        character = view_field<std::uint8_t>(cursor++);
    }
    return static_cast<std::int32_t>(first == '-' ? 0u - value : value);
}
std::int32_t __cdecl game_view_decimal_006c5ee8(const char* text) {
    return parse_game_view_decimal_006c5e5d(text);
}

// Main 00640E40,163 bytes. Re-read search/count homes after each byte-finder call.
__declspec(noinline) std::uint32_t __fastcall find_game_view_character_span_00640e40(
    const void* receiver, void*, const char*, ViewWord, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto position = homes[2];
    const auto count = homes[3];
    if (count == 0 && position <= view_field(self, 8)) return position;
    const auto length = view_field(self, 8);
    if (position >= length || count > length - position) return 0xffffffffu;
    auto buffer = view_field(self, 4) + position;
    ViewWord maximum = length - position + 1u - count;
    auto pattern = homes[1];
    auto found = reinterpret_cast<std::uintptr_t>(find_byte_006c7500(reinterpret_cast<void*>(buffer),
        view_field<std::int8_t>(pattern), maximum));
    auto compare_count = count;
    while (found != 0) {
        pattern = homes[1];
        bool equal = true;
        for (ViewWord offset = 0; offset < compare_count; ++offset) {
            const auto left = view_field<std::uint8_t>(found + offset);
            const auto right = view_field<std::uint8_t>(pattern + offset);
            if (left != right) { equal = false; break; }
        }
        if (equal) return static_cast<ViewWord>(found - view_field(self, 4));
        maximum = static_cast<ViewWord>(buffer - found + maximum - 1u);
        buffer = found + 1u;
        pattern = homes[1];
        found = reinterpret_cast<std::uintptr_t>(find_byte_006c7500(reinterpret_cast<void*>(buffer),
            view_field<std::int8_t>(pattern), maximum));
        compare_count = homes[3];
    }
    return 0xffffffffu;
}

// Main 00638B50,545 bytes. Native writes the resolved host into its first home.
__declspec(noinline) std::uint8_t __fastcall resolve_game_view_endpoint_00638b50(
    void* receiver, void*, const void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto source = homes[1];
    for (ViewWord offset = 0x14; offset != 0x24; offset += 4u) view_field(self, offset) = 0;
    view_field<std::uint8_t>(self, 0x24) = 0;
    auto data = view_field(source, 4);
    if (data == 0) data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
    auto host = game_view_inet_addr_import(reinterpret_cast<const char*>(data));
    homes[1] = host;
    if (host == 0xffffffffu) {
        data = view_field(source, 4);
        if (data == 0) data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
        auto* const entry = game_view_gethostbyname_import(reinterpret_cast<const char*>(data));
        if (entry == nullptr) return 0;
        const auto list = view_field(reinterpret_cast<std::uintptr_t>(entry), 12);
        const auto address = view_field(list);
        host = view_field(address);
        homes[1] = host;
    }
    const auto target = self + 4u;
    if (view_field<std::uint8_t>(self) != 0) {
        const auto count = view_field(source, 8);
        if (target == source) {
            if (view_field(target, 8) < count) throw_native_string_position_006d9f3c();
            const auto removed = view_field(target, 8) - count;
            if (removed != 0) {
                detach_native_string_006336c0(reinterpret_cast<void*>(target), nullptr);
                const auto text = view_field(target, 4);
                const auto length = view_field(target, 8);
                crt_move_006c5390(reinterpret_cast<void*>(text + count),
                    reinterpret_cast<void*>(text + count + removed), (length - removed) - count);
                const auto remaining = view_field(target, 8) - removed;
                if ((reserve_native_string_00630f30(reinterpret_cast<void*>(target), nullptr, remaining, 0) & 0xffu) != 0)
                    terminate_native_string_00630f10(reinterpret_cast<void*>(target), nullptr, remaining);
            }
            erase_native_character_span_00630e20(reinterpret_cast<void*>(target), nullptr, 0, 0);
        } else {
            if (count != 0) {
                auto text = view_field(source, 4);
                if (text == 0) text = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
                (void)view_field<std::uint8_t>(text - 1u);
            }
            if ((reserve_native_string_00630f30(reinterpret_cast<void*>(target), nullptr, count, 1) & 0xffu) != 0) {
                auto text = view_field(source, 4);
                if (text == 0) text = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
                const auto output = view_field(target, 4);
                copy_view_blocks(output, text, count);
                terminate_native_string_00630f10(reinterpret_cast<void*>(target), nullptr, count);
            }
        }
    } else {
        const auto removed = view_field(self, 12);
        if (removed != 0) {
            const auto text = view_field(target, 4);
            if (text != 0 && view_field<std::uint8_t>(text - 1u) != 0)
                reserve_native_string_00630f30(reinterpret_cast<void*>(target), nullptr, removed, 0);
            const auto writable = view_field(target, 4);
            if (writable != 0) view_field<std::uint8_t>(writable - 1u) = 0;
            const auto current = view_field(target, 4);
            const auto length = view_field(target, 8);
            crt_move_006c5390(reinterpret_cast<void*>(current), reinterpret_cast<void*>(current + removed), length - removed);
            const auto remaining = view_field(target, 8) - removed;
            if ((reserve_native_string_00630f30(reinterpret_cast<void*>(target), nullptr, remaining, 0) & 0xffu) != 0) {
                const auto output = view_field(target, 4);
                view_field(target, 8) = remaining;
                view_field<std::uint8_t>(output + remaining) = 0;
            }
        }
    }
    const auto port = homes[2];
    const auto resolved = homes[1];
    view_field<std::uint16_t>(self, 20) = 2;
    view_field(self, 24) = resolved;
    const auto network_port = htons(static_cast<u_short>(port));
    view_field<std::uint16_t>(self, 22) = network_port;
    view_field<std::uint8_t>(self, 36) = 1;
    return 1;
}

// Main 00638D80,269 bytes. State1 owns both temporaries through normal frees.
__declspec(noinline) std::uint8_t __fastcall parse_game_view_endpoint_00638d80(void* receiver, void*, const void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto text = reinterpret_cast<const void*>(homes[1]);
    const char separator = ':';
    const auto position = find_game_view_character_span_00640e40(text, nullptr, &separator, 0, 1);
    if (position == 0xffffffffu) {
        view_field<std::uint8_t>(reinterpret_cast<std::uintptr_t>(receiver), 36) = 0;
        return 0;
    }
    alignas(4) std::uint8_t port_text[16], host_text[16];
    const auto port_string = reinterpret_cast<std::uintptr_t>(
        construct_native_character_substring_00640680(text, nullptr, port_text, position + 1u, 0xffffffffu));
    ViewCharacterTextScope port_cleanup{port_text};
    auto port_data = view_field(port_string, 4);
    if (port_data == 0) port_data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
    const auto host_string = construct_native_character_substring_00640680(text, nullptr, host_text, 0, position);
    ViewCharacterTextScope host_cleanup{host_text};
    const auto port = game_view_decimal_006c5ee8(reinterpret_cast<const char*>(port_data));
    const auto result = resolve_game_view_endpoint_00638b50(receiver, nullptr, host_string, static_cast<ViewWord>(port));
    const auto host_address = reinterpret_cast<std::uintptr_t>(host_text);
    const auto host_data = view_field(host_address, 4);
    if (host_data != 0) {
        const auto references = view_field<std::uint8_t>(host_data - 1u);
        if (references == 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(host_data - 1u));
        else view_field<std::uint8_t>(host_data - 1u) = static_cast<std::uint8_t>(references - 1u);
    }
    const auto port_address = reinterpret_cast<std::uintptr_t>(port_text);
    const auto current_port_data = view_field(port_address, 4);
    view_field(host_address, 4) = 0;
    view_field(host_address, 8) = 0;
    view_field(host_address, 12) = 0;
    if (current_port_data != 0) {
        const auto references = view_field<std::uint8_t>(current_port_data - 1u);
        if (references == 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(current_port_data - 1u));
        else view_field<std::uint8_t>(current_port_data - 1u) = static_cast<std::uint8_t>(references - 1u);
    }
    host_cleanup.armed = false;
    port_cleanup.armed = false;
    return result;
}

// Undefined original method-table, configuration, and literal views.
extern std::uint8_t game_view_initial_base_table_006fcaa8[];
extern std::uint8_t game_view_initial_table_006fc638[];
extern std::uint8_t game_view_discovery_base_table_006fc958[];
extern std::uint8_t game_view_discovery_table_006fc61c[];
extern std::uint8_t game_view_discovery_full_00f9cd53[];
extern std::uint8_t game_view_configuration_00f7856c[];

void __fastcall reset_game_view_value_base_0062bf40(void*, void*);
namespace {
struct ViewPendingAllocation {
    void* value;
    bool armed = true;
    ~ViewPendingAllocation() noexcept(false) {
        if (armed) menus::delete_no_track_object_00401cf0(value);
    }
};
struct ViewOwnedWideText {
    alignas(4) std::uint8_t bytes[16];
    bool armed = false;
    ~ViewOwnedWideText() noexcept(false) {
        if (armed) reinterpret_cast<GameViewWideString*>(bytes)->destroy_0062d780();
    }
    void release() {
        armed = false;
        network::lower_protocol_0062e820(bytes, nullptr, 1);
    }
};
struct ViewValueBaseScope {
    void* value;
    bool armed = true;
    ~ViewValueBaseScope() noexcept(false) {
        if (armed) reset_game_view_value_base_0062bf40(value, nullptr);
    }
};
void delete_view_reference(std::uintptr_t object) {
    const auto count = InterlockedDecrement(reinterpret_cast<volatile LONG*>(object + 4u));
    if (count <= 0) {
        const auto table = view_field(object);
        const auto destroy = view_field(table);
        reinterpret_cast<void(__thiscall*)(void*, ViewWord)>(destroy)(reinterpret_cast<void*>(object), 1);
    }
}
}

// Main 0062BF40,7 bytes. This is the real binary-value constructor unwind action.
void __fastcall reset_game_view_value_base_0062bf40(void* receiver, void*) {
    view_field(reinterpret_cast<std::uintptr_t>(receiver)) =
        nr::platform::ptr_to_u32(network::protocol_stream_view_006fc674);
}

// Main 00649630,8 bytes;00638E90,4 bytes.
void __fastcall reset_game_view_initial_client_00649630(void* receiver, void*) {
    view_field<std::uint8_t>(reinterpret_cast<std::uintptr_t>(receiver), 0x94) = 4;
}
const void* __fastcall game_view_address_bytes_00638e90(const void* receiver, void*) {
    return reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(receiver) + 0x16u);
}

// Main 00649640,106 bytes. The flag home is read again after the string stores.
__declspec(noinline) void* __fastcall construct_game_view_initial_client_00649640(void* receiver, void*, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto context = homes[1];
    construct_game_view_client_base_0067c650(receiver, nullptr, reinterpret_cast<void*>(context));
    const auto first = static_cast<std::uint8_t>(homes[2]);
    const auto second = static_cast<std::uint8_t>(homes[2]);
    view_field<std::uint8_t>(self, 0x104) = first;
    view_field(self, 0x108) = 0;
    view_field(self, 0x10c) = 0;
    view_field(self, 0x110) = 0;
    view_field<std::uint8_t>(self, 0x114) = second;
    view_field(self, 0x118) = 0;
    view_field(self, 0x11c) = 0;
    view_field(self, 0x120) = 0;
    view_field(self, 0x124) = 0;
    const auto third = static_cast<std::uint8_t>(homes[2]);
    view_field(self) = nr::platform::ptr_to_u32(game_view_initial_base_table_006fcaa8);
    view_field<std::uint8_t>(self, 0x128) = third;
    reset_game_view_initial_client_00649630(receiver, nullptr);
    return receiver;
}

// Main 0062F410,81 bytes;0062D540,81 bytes.
__declspec(noinline) void* __fastcall replace_game_view_initial_reference_0062f410(void* receiver, void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto old = view_field(self);
    const auto incoming = homes[1];
    if (old != incoming) {
        if (old != 0) delete_view_reference(old);
        if (incoming != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(incoming + 4u));
        view_field(self) = incoming;
    }
    return reinterpret_cast<void*>(incoming);
}
__declspec(noinline) void* __fastcall replace_game_view_value_reference_0062d540(void* receiver, void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto old = view_field(self);
    const auto incoming = homes[1];
    if (old != incoming) {
        if (old != 0) delete_view_reference(old);
        if (incoming != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(incoming + 4u));
        view_field(self) = incoming;
    }
    return reinterpret_cast<void*>(incoming);
}

// Main 0064DEF0,144 bytes. Capture the data home only after allocation.
__declspec(noinline) void* __fastcall construct_game_view_binary_value_0064def0(
    void* receiver, void*, const void*, ViewWord, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_field(self, 4) = 0;
    const auto borrowed = static_cast<std::uint8_t>(homes[3]);
    ViewValueBaseScope cleanup{receiver};
    view_field(self) = nr::platform::ptr_to_u32(network::protocol_stream_view_006fcb58);
    if (borrowed != 0) {
        const auto data = homes[1];
        const auto length = homes[2];
        view_field(self, 8) = data;
        view_field(self, 12) = length;
    } else {
        const auto length = homes[2];
        const auto data = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(length));
        view_field(self, 8) = data;
        view_field(self, 12) = length;
        if (length != 0) {
            const auto source = homes[1];
            copy_view_blocks(data, source, length);
        }
    }
    cleanup.armed = false;
    return receiver;
}

// Main 006241D0..0062427D,174 bytes. The argument is an owned callback reference.
__declspec(noinline) void __cdecl game_view_initial_complete_006241d0(void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto argument = homes[1];
    ViewReferenceHomeScope cleanup{homes + 1};
    const auto status = view_field(argument, 0x34);
    if (status == 0xfffffb4fu) {
        *static_cast<volatile std::uint8_t*>(server_discovery_initial_00f9cd8d) = 0;
    } else if (status == 0) {
        *static_cast<volatile std::uint8_t*>(server_discovery_initial_00f9cd8d) = 0;
        const auto rate = static_cast<ViewWord>(network::task_rate_005f7c50());
        const auto now = static_cast<ViewWord>(network::interrupt_count_005f7cd0());
        *static_cast<volatile ViewWord*>(&game_view_deadline_00f99a7c) = now + rate * 2u;
    }
    const auto client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f9caf8));
    if (client != 0) {
        delete_view_reference(client);
        view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f9caf8)) = 0;
    }
    cleanup.armed = false;
    delete_view_reference(argument);
}

// Main 00623F60,618 bytes. No private allocator residue becomes a public input.
void __cdecl start_game_view_initial_connection_00623f60() {
    void* const allocated = menus::allocate_no_track_object_00401d10(0x12c);
    ViewPendingAllocation allocation{allocated};
    if (allocated != nullptr) {
        const auto context = view_field(reinterpret_cast<std::uintptr_t>(game_view_context_00f9caf4));
        construct_game_view_initial_client_00649640(allocated, nullptr, reinterpret_cast<void*>(context), 1);
        view_field(reinterpret_cast<std::uintptr_t>(allocated)) = nr::platform::ptr_to_u32(game_view_initial_table_006fc638);
    }
    allocation.armed = false;
    replace_game_view_initial_reference_0062f410(game_view_gate_00f9caf8, nullptr, allocated);
    if (allocated == nullptr) return;
    {
        ViewOwnedWideText name, suffix, joined;
        network::lower_protocol_0062e820(name.bytes, nullptr, 0);
        const auto name_length = menus::lap_crt_wide_length_006c5c1a(nr::platform::ptr_to_u32(startup_log_wide_name_00f85188));
        reinterpret_cast<GameViewWideString*>(name.bytes)->assign_00631250(startup_log_wide_name_00f85188, name_length);
        name.armed = true;
        network::lower_protocol_0062e820(suffix.bytes, nullptr, 0);
        const auto suffix_length = menus::lap_crt_wide_length_006c5c1a(nr::platform::ptr_to_u32(game_view_initial_suffix_007569d4));
        reinterpret_cast<GameViewWideString*>(suffix.bytes)->assign_00631250(game_view_initial_suffix_007569d4, suffix_length);
        suffix.armed = true;
        const auto combined = concatenate_game_view_strings_00634a20(joined.bytes, suffix.bytes, name.bytes);
        joined.armed = true;
        const auto client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f9caf8));
        reinterpret_cast<GameViewWideString*>(client + 0x104u)->substring_0062e600(combined, 0, 0xffffffffu);
        joined.release();
        suffix.release();
        name.release();
    }
    const auto filter = view_field(reinterpret_cast<std::uintptr_t>(game_view_discovery_filter_00f9cd54));
    const auto current_client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f9caf8));
    reinterpret_cast<GameViewWideString*>(current_client + 0x114u)->substring_0062e600(
        reinterpret_cast<void*>(filter), 0, 0xffffffffu);
    const auto value_client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f9caf8));
    void* const value = menus::allocate_no_track_object_00401d10(16);
    ViewPendingAllocation value_allocation{value};
    void* result = nullptr;
    if (value != nullptr) {
        const auto bytes = game_view_address_bytes_00638e90(game_view_configuration_00f7856c, nullptr);
        result = construct_game_view_binary_value_0064def0(value, nullptr, bytes, 6, 0);
    }
    value_allocation.armed = false;
    replace_game_view_value_reference_0062d540(reinterpret_cast<void*>(value_client + 0x124u), nullptr, result);
    const auto client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f9caf8));
    const auto manager = view_field(reinterpret_cast<std::uintptr_t>(network::worker_record_view_00f95228));
    const auto manager_slot = client + 0x8cu;
    view_field(client, 0x90) = 1;
    const auto old_manager = view_field(manager_slot);
    if (old_manager != manager) {
        if (old_manager != 0) reinterpret_cast<GameViewChannel*>(old_manager)->release_0062bf50();
        if (manager != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(manager + 4u));
        view_field(manager_slot) = manager;
    }
    const auto callback = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(12));
    if (callback != 0) {
        view_field(callback, 4) = 0;
        view_field(callback, 8) = nr::platform::ptr_to_u32(&game_view_initial_complete_006241d0);
        view_field(callback) = nr::platform::ptr_to_u32(game_view_completion_table_006fc5fc);
    }
    const auto callback_client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f9caf8));
    const auto callback_slot = callback_client + 0x20u;
    const auto old_callback = view_field(callback_slot);
    if (old_callback != callback) {
        if (old_callback != 0) delete_view_reference(old_callback);
        if (callback != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(callback + 4u));
        view_field(callback_slot) = callback;
    }
    const auto timeout_client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f9caf8));
    reinterpret_cast<GameViewClient*>(timeout_client)->timeout_0064c8a0(15000);
}

void* __fastcall construct_game_view_discovery_client_00643a00(void*, void*, void*, ViewWord);
void* __fastcall replace_game_view_discovery_reference_0062f3b0(void*, void*, void*);
void* __cdecl concatenate_game_view_prefix_00634b40(void*, const void*, const void*);
void* __fastcall construct_game_view_text_value_0064de60(void*, void*, const char*);
void* __fastcall construct_game_view_key_value_0062c8c0(void*, void*, const void*, void*);
void __fastcall destroy_game_view_key_value_0062c9c0(void*, void*);
void* __fastcall construct_game_view_key_0062d340(void*, void*, const void*);
void* __fastcall construct_game_view_value_reference_0062d4e0(void*, void*, void*);
void* __fastcall insert_game_view_key_value_0062e870(void*, void*, void*, ViewWord, const void*);
void __fastcall append_game_view_key_value_0062d7c0(void*, void*, const void*);
void __cdecl game_view_discovery_complete_00623ce0(void*);
void __cdecl game_view_reset_complete_00628fa0(void*);
void __cdecl start_game_view_refresh_00629d80();
std::int32_t __cdecl compare_game_view_wide_case_006da212(const void*, const void*);
std::int32_t __cdecl format_game_view_pending_name_0062a110(void*, const void*);

namespace {
struct ViewKeyValueScope {
    void* value;
    bool armed = true;
    ~ViewKeyValueScope() noexcept(false) {
        if (armed) destroy_game_view_key_value_0062c9c0(value, nullptr);
    }
    void release() {
        armed = false;
        destroy_game_view_key_value_0062c9c0(value, nullptr);
    }
};
}

// Main 006236C0,1564 bytes. The two input homes are read only on the full route.
__declspec(noinline) std::uint8_t __cdecl submit_game_view_discovery_006236c0(void*, std::int32_t) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    if (!game_server_view_active_0061f420()) return 0;
    void* const allocated = menus::allocate_no_track_object_00401d10(0x150);
    ViewPendingAllocation allocation{allocated};
    if (allocated != nullptr) {
        const auto context = view_field(reinterpret_cast<std::uintptr_t>(game_view_context_00f9caf4));
        construct_game_view_discovery_client_00643a00(allocated, nullptr, reinterpret_cast<void*>(context), 1);
        view_field(reinterpret_cast<std::uintptr_t>(allocated)) = nr::platform::ptr_to_u32(game_view_discovery_table_006fc61c);
    }
    allocation.armed = false;
    replace_game_view_discovery_reference_0062f3b0(game_view_gate_00f99a74, nullptr, allocated);
    if (allocated == nullptr) return 0;
    {
        ViewOwnedWideText name, suffix, joined;
        network::lower_protocol_0062e820(name.bytes, nullptr, 0);
        const auto name_length = menus::lap_crt_wide_length_006c5c1a(nr::platform::ptr_to_u32(startup_log_wide_name_00f85188));
        reinterpret_cast<GameViewWideString*>(name.bytes)->assign_00631250(startup_log_wide_name_00f85188, name_length);
        name.armed = true;
        network::lower_protocol_0062e820(suffix.bytes, nullptr, 0);
        const auto suffix_length = menus::lap_crt_wide_length_006c5c1a(nr::platform::ptr_to_u32(game_view_discovery_suffix_007569bc));
        reinterpret_cast<GameViewWideString*>(suffix.bytes)->assign_00631250(game_view_discovery_suffix_007569bc, suffix_length);
        suffix.armed = true;
        const auto combined = concatenate_game_view_strings_00634a20(joined.bytes, suffix.bytes, name.bytes);
        joined.armed = true;
        const auto client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74));
        reinterpret_cast<GameViewWideString*>(client + 0x108u)->substring_0062e600(combined, 0, 0xffffffffu);
        joined.release();
        suffix.release();
        name.release();
    }
    auto client = ViewWord{0};
    const auto full = view_field<std::uint8_t>(reinterpret_cast<std::uintptr_t>(game_view_discovery_full_00f9cd53));
    const auto filter = view_field(reinterpret_cast<std::uintptr_t>(game_view_discovery_filter_00f9cd54));
    if (full == 0) {
        ViewOwnedWideText prefixed;
        const auto text = concatenate_game_view_prefix_00634b40(prefixed.bytes,
            game_view_discovery_prefix_007569c0, reinterpret_cast<void*>(filter));
        prefixed.armed = true;
        const auto receiver = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74));
        reinterpret_cast<GameViewWideString*>(receiver + 0x118u)->substring_0062e600(text, 0, 0xffffffffu);
        prefixed.release();
        client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74));
        view_field(client, 0x104) = 0x18;
        view_field(client, 0x13c) = 4;
    } else {
        const auto receiver = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74));
        reinterpret_cast<GameViewWideString*>(receiver + 0x118u)->substring_0062e600(
            reinterpret_cast<void*>(filter), 0, 0xffffffffu);
        const auto manager = view_field(reinterpret_cast<std::uintptr_t>(network::worker_record_view_00f95228));
        auto name_data = view_field(manager, 0x64);
        if (name_data == 0) name_data = nr::platform::ptr_to_u32(game_view_empty_wide_text_006fc614);
        {
            ViewOwnedWideText name;
            network::lower_protocol_0062e820(name.bytes, nullptr, 0);
            const auto length = menus::lap_crt_wide_length_006c5c1a(name_data);
            reinterpret_cast<GameViewWideString*>(name.bytes)->assign_00631250(reinterpret_cast<void*>(name_data), length);
            name.armed = true;
            const auto name_client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74));
            reinterpret_cast<GameViewWideString*>(name_client + 0x128u)->substring_0062e600(name.bytes, 0, 0xffffffffu);
            name.release();
        }
        const auto value_client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74));
        void* const value = menus::allocate_no_track_object_00401d10(16);
        ViewPendingAllocation value_allocation{value};
        void* result = nullptr;
        if (value != nullptr) {
            const auto bytes = game_view_address_bytes_00638e90(game_view_configuration_00f7856c, nullptr);
            result = construct_game_view_binary_value_0064def0(value, nullptr, bytes, 6, 0);
        }
        value_allocation.armed = false;
        replace_game_view_value_reference_0062d540(reinterpret_cast<void*>(value_client + 0x138u), nullptr, result);
        const auto mode_client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74));
        view_field(mode_client, 0x104) = 8;
        view_field(mode_client, 0x13c) = 600;
        void* const payload = menus::allocate_no_track_object_00401d10(16);
        ViewPendingAllocation payload_allocation{payload};
        void* payload_result = nullptr;
        if (payload != nullptr) {
            const auto length = homes[2];
            const auto bytes = homes[1];
            payload_result = construct_game_view_binary_value_0064def0(payload, nullptr,
                reinterpret_cast<void*>(bytes), length, 0);
        }
        const auto payload_client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74));
        payload_allocation.armed = false;
        alignas(4) std::uint8_t pair[20];
        const auto pair_value = construct_game_view_key_value_0062c8c0(pair, nullptr,
            game_view_first_key_00f78534, payload_result);
        ViewKeyValueScope pair_cleanup{pair};
        ViewWord iterator;
        const auto position = view_field(payload_client, 0x144);
        insert_game_view_key_value_0062e870(reinterpret_cast<void*>(payload_client + 0x140u),
            nullptr, &iterator, position, pair_value);
        pair_cleanup.release();
        const auto text_manager = view_field(reinterpret_cast<std::uintptr_t>(network::worker_record_view_00f95228));
        auto text_name = view_field(text_manager, 0x64);
        if (text_name == 0) text_name = nr::platform::ptr_to_u32(game_view_empty_wide_text_006fc614);
        char formatted[128];
        format_006c4f81(formatted, reinterpret_cast<const char*>(game_view_discovery_format_007569d0),
            reinterpret_cast<void*>(text_name));
        void* const text_value = menus::allocate_no_track_object_00401d10(16);
        ViewPendingAllocation text_allocation{text_value};
        void* text_result = nullptr;
        if (text_value != nullptr) text_result = construct_game_view_text_value_0064de60(text_value, nullptr, formatted);
        const auto text_client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74));
        text_allocation.armed = false;
        alignas(4) std::uint8_t text_pair[20];
        construct_game_view_key_0062d340(text_pair, nullptr, game_view_second_key_00f78158);
        ViewCharacterTextScope text_key_cleanup{text_pair};
        construct_game_view_value_reference_0062d4e0(text_pair + 16, nullptr, text_result);
        text_key_cleanup.armed = false;
        ViewKeyValueScope text_pair_cleanup{text_pair};
        append_game_view_key_value_0062d7c0(reinterpret_cast<void*>(text_client + 0x140u), nullptr, text_pair);
        text_pair_cleanup.release();
        alignas(4) std::uint8_t endpoint[8];
        const auto endpoint_address = reinterpret_cast<std::uintptr_t>(endpoint);
        view_field<std::uint16_t>(endpoint_address) =
            view_field<std::uint16_t>(reinterpret_cast<std::uintptr_t>(game_view_remote_port_00f78a5d));
        const auto address_data = reinterpret_cast<std::uintptr_t>(
            game_view_address_bytes_00638e90(game_view_remote_address_00f78970, nullptr));
        view_field(endpoint_address, 2) = view_field(address_data);
        view_field<std::uint16_t>(endpoint_address, 6) = view_field<std::uint16_t>(address_data, 4);
        void* const endpoint_value = menus::allocate_no_track_object_00401d10(16);
        ViewPendingAllocation endpoint_allocation{endpoint_value};
        void* endpoint_result = nullptr;
        if (endpoint_value != nullptr)
            endpoint_result = construct_game_view_binary_value_0064def0(endpoint_value, nullptr, endpoint, 8, 0);
        const auto endpoint_client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74));
        endpoint_allocation.armed = false;
        alignas(4) std::uint8_t endpoint_pair[20];
        construct_game_view_key_0062d340(endpoint_pair, nullptr, game_view_third_key_00f99a5c);
        ViewCharacterTextScope endpoint_key_cleanup{endpoint_pair};
        construct_game_view_value_reference_0062d4e0(endpoint_pair + 16, nullptr, endpoint_result);
        endpoint_key_cleanup.armed = false;
        ViewKeyValueScope endpoint_pair_cleanup{endpoint_pair};
        append_game_view_key_value_0062d7c0(reinterpret_cast<void*>(endpoint_client + 0x140u), nullptr, endpoint_pair);
        endpoint_pair_cleanup.release();
        const auto source_address = reinterpret_cast<std::uintptr_t>(game_view_remote_address_00f78970);
        const auto destination = reinterpret_cast<std::uintptr_t>(game_view_local_address_00f99a34);
        view_field<std::uint8_t>(destination) = view_field<std::uint8_t>(source_address);
        assign_native_substring_0062e040(reinterpret_cast<void*>(destination + 4u), nullptr,
            reinterpret_cast<void*>(source_address + 4u), 0, 0xffffffffu);
        const auto third_word = view_field(source_address, 28);
        const auto first_word = view_field(source_address, 20);
        const auto second_word = view_field(source_address, 24);
        view_field(destination, 28) = third_word;
        const auto port = view_field<std::uint16_t>(reinterpret_cast<std::uintptr_t>(game_view_remote_port_00f78a5d));
        view_field(destination, 20) = first_word;
        const auto fourth_word = view_field(source_address, 32);
        view_field(destination, 24) = second_word;
        const auto present = view_field<std::uint8_t>(source_address, 36);
        view_field<std::uint16_t>(reinterpret_cast<std::uintptr_t>(game_view_local_port_00f9cae4)) = port;
        client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74));
        view_field(destination, 32) = fourth_word;
        view_field<std::uint8_t>(destination, 36) = present;
    }
    const auto manager = view_field(reinterpret_cast<std::uintptr_t>(network::worker_record_view_00f95228));
    const auto manager_slot = client + 0x8cu;
    view_field(client, 0x90) = 1;
    const auto old_manager = view_field(manager_slot);
    if (old_manager != manager) {
        if (old_manager != 0) reinterpret_cast<GameViewChannel*>(old_manager)->release_0062bf50();
        if (manager != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(manager + 4u));
        view_field(manager_slot) = manager;
    }
    const auto callback = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(12));
    if (callback != 0) {
        view_field(callback, 4) = 0;
        view_field(callback, 8) = nr::platform::ptr_to_u32(&game_view_discovery_complete_00623ce0);
        view_field(callback) = nr::platform::ptr_to_u32(game_view_completion_table_006fc5fc);
    }
    const auto callback_client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74));
    const auto callback_slot = callback_client + 0x20u;
    const auto old_callback = view_field(callback_slot);
    if (old_callback != callback) {
        if (old_callback != 0) delete_view_reference(old_callback);
        if (callback != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(callback + 4u));
        view_field(callback_slot) = callback;
    }
    const auto rate = static_cast<ViewWord>(network::task_rate_005f7c50());
    const auto delay = static_cast<std::int32_t>(rate * 5400u) / 10;
    const auto now = static_cast<ViewWord>(network::interrupt_count_005f7cd0());
    const auto timeout_client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74));
    view_field(reinterpret_cast<std::uintptr_t>(game_view_discovery_deadline_00f99a70)) = now + static_cast<ViewWord>(delay);
    reinterpret_cast<GameViewClient*>(timeout_client)->timeout_0064c8a0(15000);
    return 1;
}

// Actual 40-byte outgoing value. Its receiving provider owns the copied string.
// No implicit destructor adds cleanup to the caller's native ownership boundary.
struct alignas(4) GameViewAddressValue40 {
    std::uint8_t bytes[40];
    __declspec(noinline) GameViewAddressValue40(const GameViewAddressValue40&);
};
NR_ASSERT_LAYOUT_32((sizeof(GameViewAddressValue40) == 40), "");
static_assert(alignof(GameViewAddressValue40) == 4);

// Main 0062CCD0,337 bytes. The source home is reloaded for the final address copy.
GameViewAddressValue40::GameViewAddressValue40(const GameViewAddressValue40&) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    const auto source = homes[1];
    const auto target = self + 4u;
    const auto input = source + 4u;
    view_field<std::uint8_t>(self) = view_field<std::uint8_t>(source);
    view_field(target, 4) = 0;
    const auto length = view_field(input, 8);
    view_field<std::uint8_t>(target) = view_field<std::uint8_t>(input);
    view_field(target, 8) = 0;
    view_field(target, 12) = 0;
    if (target == input) {
        if (length != 0) throw_native_string_position_006d9f3c();
        const auto removed = 0u - length;
        if (removed != 0) {
            detach_native_string_006336c0(reinterpret_cast<void*>(target), nullptr);
            const auto current_length = view_field(target, 8);
            const auto data = view_field(target, 4);
            crt_move_006c5390(reinterpret_cast<void*>(data + length),
                reinterpret_cast<void*>(data + length + removed), (current_length - removed) - length);
            const auto remaining = current_length - removed;
            if ((reserve_native_string_00630f30(reinterpret_cast<void*>(target), nullptr, remaining, 0) & 0xffu) != 0)
                terminate_native_string_00630f10(reinterpret_cast<void*>(target), nullptr, remaining);
        }
    } else {
        if (length != 0) {
            auto data = view_field(input, 4);
            if (data == 0) data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
            (void)view_field<std::uint8_t>(data - 1u);
        }
        if ((reserve_native_string_00630f30(reinterpret_cast<void*>(target), nullptr, length, 1) & 0xffu) != 0) {
            auto data = view_field(input, 4);
            if (data == 0) data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
            const auto output = view_field(target, 4);
            copy_view_blocks(output, data, length);
            view_field(target, 8) = length;
            view_field<std::uint8_t>(output + length) = 0;
        }
    }
    const auto current_source = homes[1];
    const auto present = view_field<std::uint8_t>(current_source, 36);
    const auto first = view_field(current_source, 20);
    view_field<std::uint8_t>(self, 36) = present;
    view_field(self, 20) = first;
    view_field(self, 24) = view_field(current_source, 24);
    view_field(self, 28) = view_field(current_source, 28);
    view_field(self, 32) = view_field(current_source, 32);
}

std::uint8_t __cdecl acquire_game_view_pending_connection_00629870(void*, GameViewAddressValue40, void*);

// Main 00629D20,15 bytes;00629D70,15 bytes. Test the complete state word.
std::uint8_t __cdecl game_view_reset_ready_00629d20() {
    return view_field(reinterpret_cast<std::uintptr_t>(game_view_model_capacity_00f9cda0)) == 3;
}
std::uint8_t __cdecl game_view_reset_active_00629d70() {
    return view_field(reinterpret_cast<std::uintptr_t>(game_view_model_capacity_00f9cda0)) == 1;
}

// Main 006242B0,706 bytes. Preserve signed counts and the real by-value packet.
void __cdecl start_game_view_reset_006242b0() {
    if (view_field(reinterpret_cast<std::uintptr_t>(game_view_pending_model_00f78a59)) != 0) return;
    if (game_view_reset_ready_00629d20() == 0) {
        if (game_view_reset_active_00629d70() == 0) start_game_view_refresh_00629d80();
        return;
    }
    alignas(4) std::uint8_t text[16];
    const auto formatted = reinterpret_cast<std::uintptr_t>(
        format_game_view_address_00639570(game_view_configuration_00f7856c, nullptr, text, 1));
    ViewCharacterTextScope text_cleanup{text};
    auto data = view_field(formatted, 4);
    if (data == 0) data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
    format_game_view_pending_name_0062a110(game_view_pending_scratch_00f78998, reinterpret_cast<void*>(data));
    const auto owned_data = view_field(reinterpret_cast<std::uintptr_t>(text), 4);
    text_cleanup.armed = false;
    if (owned_data != 0) {
        const auto references = view_field<std::uint8_t>(owned_data - 1u);
        if (references == 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(owned_data - 1u));
        else view_field<std::uint8_t>(owned_data - 1u) = static_cast<std::uint8_t>(references - 1u);
    }
    ViewWord index = 0, row_offset = 0;
    auto bank = ViewWord{0};
    if (static_cast<std::int32_t>(view_field(reinterpret_cast<std::uintptr_t>(game_view_model_count_00f9cd98))) > 0) {
        bank = view_field(reinterpret_cast<std::uintptr_t>(game_view_model_bank_00f9cd9c));
        for (;;) {
            ViewWord route = 0, route_offset = 0;
            if (static_cast<std::int32_t>(view_field(bank + row_offset, 0xf0)) > 0) {
                for (;;) {
                    const auto routes = view_field(bank + row_offset, 0xf4);
                    if (compare_game_view_wide_case_006da212(reinterpret_cast<void*>(routes + route_offset),
                            game_view_pending_scratch_00f78998) == 0) {
                        const auto current_bank = view_field(reinterpret_cast<std::uintptr_t>(game_view_model_bank_00f9cd9c));
                        view_field<std::uint8_t>(reinterpret_cast<std::uintptr_t>(game_view_pending_active_00f78a58)) = 1;
                        const auto source = current_bank + row_offset + 0xc4u;
                        const auto destination = reinterpret_cast<std::uintptr_t>(game_view_remote_address_00f78970);
                        view_field<std::uint8_t>(destination) = view_field<std::uint8_t>(source);
                        assign_native_substring_0062e040(reinterpret_cast<void*>(destination + 4u), nullptr,
                            reinterpret_cast<void*>(source + 4u), 0, 0xffffffffu);
                        view_field(destination, 20) = view_field(source, 20);
                        view_field(destination, 24) = view_field(source, 24);
                        view_field(destination, 28) = view_field(source, 28);
                        const auto fourth = view_field(source, 32);
                        const auto present = view_field<std::uint8_t>(source, 36);
                        view_field(destination, 32) = fourth;
                        view_field<std::uint8_t>(destination, 36) = present;
                        bank = view_field(reinterpret_cast<std::uintptr_t>(game_view_model_bank_00f9cd9c));
                        const auto current_routes = view_field(bank + row_offset, 0xf4);
                        const auto port = view_field<std::uint16_t>(current_routes + route * 0xc3u, 0xc0);
                        view_field<std::uint16_t>(reinterpret_cast<std::uintptr_t>(game_view_remote_port_00f78a5d)) = port;
                        break;
                    }
                    bank = view_field(reinterpret_cast<std::uintptr_t>(game_view_model_bank_00f9cd9c));
                    ++route;
                    route_offset += 0xc3u;
                    if (static_cast<std::int32_t>(route) >= static_cast<std::int32_t>(view_field(bank + row_offset, 0xf0))) break;
                }
            }
            if (route != view_field(bank + row_offset, 0xf0)) break;
            ++index;
            row_offset += 0xf8u;
            if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(
                    view_field(reinterpret_cast<std::uintptr_t>(game_view_model_count_00f9cd98)))) break;
        }
    }
    if (index == view_field(reinterpret_cast<std::uintptr_t>(game_view_model_count_00f9cd98))) {
        const auto cycles = rdtsc_005cfcfc();
        const auto count = static_cast<std::int32_t>(view_field(reinterpret_cast<std::uintptr_t>(game_view_model_count_00f9cd98)));
        index = static_cast<ViewWord>(crt_unsigned_remainder64_006c82d0(cycles >> 4u,
            static_cast<std::uint64_t>(static_cast<std::int64_t>(count))));
        bank = view_field(reinterpret_cast<std::uintptr_t>(game_view_model_bank_00f9cd9c));
        const auto source = bank + index * 0xf8u + 0xc4u;
        const auto destination = reinterpret_cast<std::uintptr_t>(game_view_remote_address_00f78970);
        view_field<std::uint8_t>(destination) = view_field<std::uint8_t>(source);
        assign_native_substring_0062e040(reinterpret_cast<void*>(destination + 4u), nullptr,
            reinterpret_cast<void*>(source + 4u), 0, 0xffffffffu);
        view_field<std::uint8_t>(reinterpret_cast<std::uintptr_t>(game_view_pending_active_00f78a58)) = 0;
        view_field<std::uint16_t>(reinterpret_cast<std::uintptr_t>(game_view_remote_port_00f78a5d)) = 0xffffu;
        view_field(destination, 20) = view_field(source, 20);
        view_field(destination, 24) = view_field(source, 24);
        view_field(destination, 28) = view_field(source, 28);
        const auto fourth = view_field(source, 32);
        const auto present = view_field<std::uint8_t>(source, 36);
        view_field(destination, 32) = fourth;
        view_field<std::uint8_t>(destination, 36) = present;
    }
    const auto callback = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(12));
    if (callback != 0) {
        view_field(callback, 4) = 0;
        view_field(callback, 8) = nr::platform::ptr_to_u32(&game_view_reset_complete_00628fa0);
        view_field(callback) = nr::platform::ptr_to_u32(game_view_completion_table_006fc5fc);
    }
    const auto final_bank = view_field(reinterpret_cast<std::uintptr_t>(game_view_model_bank_00f9cd9c));
    const auto& address = *reinterpret_cast<const GameViewAddressValue40*>(final_bank + index * 0xf8u + 0xc4u);
    acquire_game_view_pending_connection_00629870(game_view_pending_model_00f78a59, address,
        reinterpret_cast<void*>(callback));
}

void __fastcall release_game_view_value_slot_0062d510(void* receiver, void*) {
    const auto value = view_field(reinterpret_cast<std::uintptr_t>(receiver));
    if (value != 0) delete_view_reference(value);
}
namespace {
struct ViewWideFieldScope {
    void* value;
    bool armed = true;
    ~ViewWideFieldScope() noexcept(false) {
        if (armed) reinterpret_cast<GameViewWideString*>(value)->destroy_0062d780();
    }
};
struct ViewValueSlotScope {
    void* value;
    bool armed = true;
    ~ViewValueSlotScope() noexcept(false) {
        if (armed) release_game_view_value_slot_0062d510(value, nullptr);
    }
};
}

// Main 006439D0,35 bytes.
void __fastcall reset_game_view_discovery_client_006439d0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_field<std::uint8_t>(self, 0x94) = 4;
    view_field(self, 0x104) = 1;
    view_field(self, 0x13c) = 0;
    view_field<std::uint8_t>(self, 0x14c) = 1;
}

// Main 00643A00,222 bytes. The original allocation failure is not guarded away.
__declspec(noinline) void* __fastcall construct_game_view_discovery_client_00643a00(
    void* receiver, void*, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto context = homes[1];
    construct_game_view_client_base_0067c650(receiver, nullptr, reinterpret_cast<void*>(context));
    const auto first = static_cast<std::uint8_t>(homes[2]);
    ViewClientBaseScope base{receiver};
    view_field<std::uint8_t>(self, 0x108) = first;
    view_field(self, 0x10c) = 0;
    view_field(self, 0x110) = 0;
    view_field(self, 0x114) = 0;
    ViewWideFieldScope first_text{reinterpret_cast<void*>(self + 0x108u)};
    const auto second = static_cast<std::uint8_t>(homes[2]);
    view_field(self, 0x11c) = 0;
    view_field<std::uint8_t>(self, 0x118) = second;
    view_field(self, 0x120) = 0;
    view_field(self, 0x124) = 0;
    ViewWideFieldScope second_text{reinterpret_cast<void*>(self + 0x118u)};
    const auto third = static_cast<std::uint8_t>(homes[2]);
    view_field(self, 0x12c) = 0;
    view_field<std::uint8_t>(self, 0x128) = third;
    view_field(self, 0x130) = 0;
    view_field(self, 0x134) = 0;
    view_field(self, 0x138) = 0;
    ViewWideFieldScope third_text{reinterpret_cast<void*>(self + 0x128u)};
    const auto fourth = static_cast<std::uint8_t>(homes[2]);
    ViewValueSlotScope value{reinterpret_cast<void*>(self + 0x138u)};
    view_field<std::uint8_t>(self, 0x140) = fourth;
    const auto head = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(28));
    view_field(head) = head;
    view_field(head, 4) = head;
    view_field(self, 0x144) = head;
    view_field(self, 0x148) = 0;
    view_field(self) = nr::platform::ptr_to_u32(game_view_discovery_base_table_006fc958);
    reset_game_view_discovery_client_006439d0(receiver, nullptr);
    const auto final = static_cast<std::uint8_t>(homes[2]);
    view_field<std::uint8_t>(self, 0x14c) = final;
    value.armed = third_text.armed = second_text.armed = first_text.armed = base.armed = false;
    return receiver;
}

// Main 0062F3B0,81 bytes.
__declspec(noinline) void* __fastcall replace_game_view_discovery_reference_0062f3b0(void* receiver, void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto previous = view_field(self);
    const auto incoming = homes[1];
    if (previous != incoming) {
        if (previous != 0) delete_view_reference(previous);
        if (incoming != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(incoming + 4u));
        view_field(self) = incoming;
    }
    return reinterpret_cast<void*>(incoming);
}

// Main 0064DE60,131 bytes. Stored size includes the byte terminator.
__declspec(noinline) void* __fastcall construct_game_view_text_value_0064de60(void* receiver, void*, const char*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_field(self, 4) = 0;
    const auto source = homes[1];
    ViewValueBaseScope cleanup{receiver};
    view_field(self) = nr::platform::ptr_to_u32(network::protocol_stream_view_006fcb58);
    if (source == 0) {
        view_field(self, 8) = 0;
        view_field(self, 12) = 0;
    } else {
        const auto size = game_view_text_length(source) + 1u;
        view_field(self, 12) = size;
        const auto output = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(size));
        const auto current_size = view_field(self, 12);
        view_field(self, 8) = output;
        copy_view_blocks(output, source, current_size);
    }
    cleanup.armed = false;
    return receiver;
}

// Main 0062C8C0,240 bytes. Capture the reference home after the text copy.
__declspec(noinline) void* __fastcall construct_game_view_key_value_0062c8c0(void* receiver, void*, const void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto source = homes[1];
    view_field<std::uint8_t>(self) = view_field<std::uint8_t>(source);
    const auto length = view_field(source, 8);
    view_field(self, 4) = 0;
    view_field(self, 8) = 0;
    view_field(self, 12) = 0;
    if (self == source) {
        erase_native_character_span_00630e20(receiver, nullptr, length, 0xffffffffu);
        erase_native_character_span_00630e20(receiver, nullptr, 0, 0);
    } else {
        if (length != 0) {
            auto data = view_field(source, 4);
            if (data == 0) data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
            (void)view_field<std::uint8_t>(data - 1u);
        }
        if ((reserve_native_string_00630f30(receiver, nullptr, length, 1) & 0xffu) != 0) {
            auto data = view_field(source, 4);
            if (data == 0) data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
            const auto output = view_field(self, 4);
            copy_view_blocks(output, data, length);
            terminate_native_string_00630f10(receiver, nullptr, length);
        }
    }
    const auto reference = homes[2];
    if (reference != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(reference + 4u));
    view_field(self, 16) = reference;
    return receiver;
}

// Main 0062D340,293 bytes. Self-copy keeps the original position exception.
__declspec(noinline) void* __fastcall construct_game_view_key_0062d340(void* receiver, void*, const void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto source = homes[1];
    const auto length = view_field(source, 8);
    view_field<std::uint8_t>(self) = view_field<std::uint8_t>(source);
    view_field(self, 4) = 0;
    view_field(self, 8) = 0;
    view_field(self, 12) = 0;
    if (self == source) {
        if (length != 0) throw_native_string_position_006d9f3c();
        const auto removed = 0u - length;
        if (removed != 0) {
            detach_native_string_006336c0(receiver, nullptr);
            const auto current_length = view_field(self, 8);
            const auto data = view_field(self, 4);
            crt_move_006c5390(reinterpret_cast<void*>(data + length),
                reinterpret_cast<void*>(data + length + removed), (current_length - removed) - length);
            const auto remaining = current_length - removed;
            if ((reserve_native_string_00630f30(receiver, nullptr, remaining, 0) & 0xffu) != 0)
                terminate_native_string_00630f10(receiver, nullptr, remaining);
        }
    } else {
        if (length != 0) {
            auto data = view_field(source, 4);
            if (data == 0) data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
            (void)view_field<std::uint8_t>(data - 1u);
        }
        if ((reserve_native_string_00630f30(receiver, nullptr, length, 1) & 0xffu) != 0) {
            auto data = view_field(source, 4);
            if (data == 0) data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
            const auto output = view_field(self, 4);
            copy_view_blocks(output, data, length);
            terminate_native_string_00630f10(receiver, nullptr, length);
        }
    }
    return receiver;
}

// Main 0062D4E0,42 bytes.
__declspec(noinline) void* __fastcall construct_game_view_value_reference_0062d4e0(void* receiver, void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto reference = homes[1];
    if (reference != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(reference + 4u));
    view_field(reinterpret_cast<std::uintptr_t>(receiver)) = reference;
    return receiver;
}

// Main 0062C9C0,127 bytes. Only the string remains owned after reference release.
void __fastcall destroy_game_view_key_value_0062c9c0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto reference = view_field(self, 16);
    ViewCharacterTextScope cleanup{receiver};
    if (reference != 0) delete_view_reference(reference);
    const auto data = view_field(self, 4);
    if (data != 0) {
        const auto references = view_field<std::uint8_t>(data - 1u);
        if (references == 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(data - 1u));
        else view_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
    }
    view_field(self, 4) = 0;
    view_field(self, 8) = 0;
    view_field(self, 12) = 0;
    cleanup.armed = false;
}

// Main 00634C90,113 bytes. Its actual native unwind action reaches the RET at634D10.
__declspec(noinline) void __cdecl copy_game_view_key_value_00634c90(void*, const void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto output = homes[1];
    if (output == 0) return;
    const auto source = homes[2];
    view_field<std::uint8_t>(output) = view_field<std::uint8_t>(source);
    view_field(output, 4) = 0;
    view_field(output, 8) = 0;
    view_field(output, 12) = 0;
    assign_native_substring_0062e040(reinterpret_cast<void*>(output), nullptr,
        reinterpret_cast<void*>(source), 0, 0xffffffffu);
    const auto reference = view_field(source, 16);
    if (reference != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(reference + 4u));
    view_field(output, 16) = reference;
}

// Main 0062D7C0,69 bytes. Publish the links before copying the node value.
__declspec(noinline) void __fastcall append_game_view_key_value_0062d7c0(void* receiver, void*, const void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto head = view_field(self, 4);
    auto previous = view_field(head, 4);
    const auto node = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(28));
    view_field(node) = head;
    if (previous == 0) previous = node;
    view_field(node, 4) = previous;
    view_field(head, 4) = node;
    view_field(previous) = node;
    const auto value = homes[1];
    copy_game_view_key_value_00634c90(reinterpret_cast<void*>(node + 8u), reinterpret_cast<void*>(value));
    view_field(self, 8) = view_field(self, 8) + 1u;
}

// Main 0062E870,80 bytes.
__declspec(noinline) void* __fastcall insert_game_view_key_value_0062e870(void* receiver, void*, void* output_ptr, ViewWord position, const void* value_ptr) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    auto previous = view_field(position, 4);
    const auto node = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(28));
    view_field(node) = position;
    if (previous == 0) previous = node;
    view_field(node, 4) = previous;
    view_field(position, 4) = node;
    view_field(previous) = node;
    copy_game_view_key_value_00634c90(reinterpret_cast<void*>(node + 8u), const_cast<void*>(value_ptr));
    view_field(self, 8) = view_field(self, 8) + 1u;
    view_field(reinterpret_cast<std::uintptr_t>(output_ptr)) = node;
    return output_ptr;
}

// Main 00634B40,330 bytes. The local allocator byte is the third input's low byte.
__declspec(noinline) void* __cdecl concatenate_game_view_prefix_00634b40(void*, const void*, const void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto allocator = static_cast<std::uint8_t>(homes[3]);
    const auto prefix = homes[2];
    ViewOwnedWideText text;
    const auto self = reinterpret_cast<std::uintptr_t>(text.bytes);
    view_field<std::uint8_t>(self) = allocator;
    view_field(self, 4) = 0;
    view_field(self, 8) = 0;
    view_field(self, 12) = 0;
    const auto length = menus::lap_crt_wide_length_006c5c1a(prefix);
    if (reserve_native_wide_string_00631310(text.bytes, nullptr, length, 1) != 0) {
        const auto data = view_field(self, 4);
        copy_native_wide_words_0062c860(reinterpret_cast<void*>(data), reinterpret_cast<void*>(prefix), length);
        terminate_native_wide_string_006312f0(text.bytes, nullptr, length);
    }
    const auto right = homes[3];
    text.armed = true;
    const auto count = view_field(right, 8);
    const auto current_length = view_field(self, 8);
    if (~current_length <= count) throw_native_string_length_006d9d10();
    if (count != 0) {
        const auto total = view_field(self, 8) + count;
        if (reserve_native_wide_string_00631310(text.bytes, nullptr, total, 0) != 0) {
            const auto current_right = homes[3];
            auto source = view_field(current_right, 4);
            if (source == 0) source = nr::platform::ptr_to_u32(game_view_empty_wide_text_006fc614);
            const auto offset = view_field(self, 8);
            const auto data = view_field(self, 4);
            copy_native_wide_words_0062c860(reinterpret_cast<void*>(data + offset * 2u), reinterpret_cast<void*>(source), count);
            const auto current_data = view_field(self, 4);
            view_field(self, 8) = total;
            view_field<std::uint16_t>(current_data + total * 2u) = 0;
        }
    }
    const auto output = homes[1];
    view_field<std::uint8_t>(output) = view_field<std::uint8_t>(self);
    view_field(output, 4) = 0;
    view_field(output, 8) = 0;
    view_field(output, 12) = 0;
    reinterpret_cast<GameViewWideString*>(output)->substring_0062e600(text.bytes, 0, 0xffffffffu);
    const auto data = view_field(self, 4);
    if (data != 0) {
        const auto references = view_field<std::uint8_t>(data - 1u);
        if (references == 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(data - 2u));
        else view_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
    }
    text.armed = false;
    return reinterpret_cast<void*>(output);
}

extern std::uint8_t game_view_pending_callbacks_00756700[];
void* __fastcall construct_game_view_pending_client_006a4f10(void*, void*);
std::uint32_t __fastcall connect_game_view_pending_client_0067add0(void*, void*, const void*, ViewWord);

// Main 0062A110,38 bytes. Keep all six real formatting words, including both cycle words.
__declspec(noinline) std::int32_t __cdecl format_game_view_pending_name_0062a110(void*, const void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto text = homes[2];
    const auto cycles = rdtsc_005cfcfc();
    const auto* prefix = game_view_chat_prefix_007566e8;
    const auto output = homes[1];
    return format_wide_006c5990(reinterpret_cast<std::uint16_t*>(output),
        reinterpret_cast<const std::uint16_t*>(game_view_pending_name_format_00756dec),
        prefix, cycles, reinterpret_cast<void*>(text));
}

// Main 006CAF71,82 bytes. Only the returned classification's low word is consumed.
__declspec(noinline) ViewWord __cdecl classify_game_view_wide_character_006caf71(ViewWord, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    if (static_cast<std::uint16_t>(homes[1]) == 0xffffu) return 0;
    std::uint16_t classification;
    const auto character = static_cast<std::uint16_t>(homes[1]);
    if (character < 0x100u) {
        classification = game_view_wide_types_0075d254[character];
    } else if (classify_game_view_wide_span_006d64b3(1,
            reinterpret_cast<const std::uint16_t*>(const_cast<ViewWord*>(homes + 1)), 1,
            &classification, 0, 0) == 0) {
        return 0;
    }
    const auto mask = static_cast<std::uint16_t>(homes[2]);
    return static_cast<ViewWord>(classification) & mask;
}

// Main 006C98E7,117 bytes. The real callers consume a wide character, not EAX's upper residue.
__declspec(noinline) std::uint16_t __cdecl lower_game_view_wide_character_006c98e7(ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto character = static_cast<std::uint16_t>(homes[1]);
    if (character == 0xffffu) return character;
    if (static_cast<volatile ViewWord&>(locale_identifier_00f9f3a8) == 0) {
        if (character >= 0x41u && character <= 0x5au) return static_cast<std::uint16_t>(character + 0x20u);
        return character;
    }
    if (character < 0x100u && classify_game_view_wide_character_006caf71(homes[1], 1) == 0)
        return static_cast<std::uint16_t>(homes[1]);
    std::uint16_t mapped;
    const auto locale = static_cast<volatile ViewWord&>(locale_identifier_00f9f3a8);
    const auto result = map_game_view_wide_locale_006d5d98(locale, 0x100,
        reinterpret_cast<const std::uint16_t*>(const_cast<ViewWord*>(homes + 1)), 1, &mapped, 1, 0);
    const auto current = static_cast<std::uint16_t>(homes[1]);
    return result != 0 ? mapped : current;
}

// Main 006DA212,223 bytes. Preserve the reader-counter versus lock release route.
__declspec(noinline) std::int32_t __cdecl compare_game_view_wide_case_006da212(const void*, const void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    auto left = static_cast<std::uintptr_t>(homes[1]);
    auto right = static_cast<std::uintptr_t>(homes[2]);
    std::uint16_t first, second;
    if (static_cast<volatile ViewWord&>(locale_identifier_00f9f3a8) == 0) {
        do {
            first = view_field<std::uint16_t>(left);
            if (first >= 0x41u && first <= 0x5au) first = static_cast<std::uint16_t>(first + 0x20u);
            second = view_field<std::uint16_t>(right);
            if (second >= 0x41u && second <= 0x5au) second = static_cast<std::uint16_t>(second + 0x20u);
            left += 2u;
            right += 2u;
        } while (first != 0 && first == second);
    } else {
        InterlockedIncrement(&locale_readers_00faec90);
        const auto unlocked = locale_writers_00faec8c == 0;
        if (!unlocked) {
            InterlockedDecrement(&locale_readers_00faec90);
            crt_lock_006d0236(19);
        }
        do {
            const auto left_character = view_field<std::uint16_t>(left);
            left += 2u;
            first = lower_game_view_wide_character_006c98e7(left_character);
            const auto right_character = view_field<std::uint16_t>(right);
            right += 2u;
            second = lower_game_view_wide_character_006c98e7(right_character);
        } while (first != 0 && first == second);
        if (unlocked) InterlockedDecrement(&locale_readers_00faec90);
        else crt_unlock_006d0297(19);
    }
    return static_cast<std::int32_t>(first) - static_cast<std::int32_t>(second);
}

// Main 0067A6D0,179 bytes. The mode home stays live across both reference callbacks.
__declspec(noinline) void __fastcall set_game_view_pending_manager_0067a6d0(void* receiver, void*, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    ViewLockScope lock(self + 8u);
    const auto previous = view_field(self, 0xa0);
    const auto incoming = homes[1];
    if (previous != incoming) {
        if (previous != 0) delete_view_reference(previous);
        if (incoming != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(incoming + 4u));
        view_field(self, 0xa0) = incoming;
    }
    view_field(self, 0xa4) = homes[2];
}

// Main 0067B0B0,169 bytes;0063A2B0,169 bytes.
__declspec(noinline) void __fastcall set_game_view_pending_completion_0067b0b0(void* receiver, void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    ViewLockScope lock(self + 8u);
    const auto previous = view_field(self, 0xac);
    const auto incoming = homes[1];
    if (previous != incoming) {
        if (previous != 0) delete_view_reference(previous);
        if (incoming != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(incoming + 4u));
        view_field(self, 0xac) = incoming;
    }
}
__declspec(noinline) void __fastcall set_game_view_pending_stream_callback_0063a2b0(void* receiver, void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    ViewLockScope lock(self + 8u);
    const auto previous = view_field(self, 0x80);
    const auto incoming = homes[1];
    if (previous != incoming) {
        if (previous != 0) delete_view_reference(previous);
        if (incoming != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(incoming + 4u));
        view_field(self, 0x80) = incoming;
    }
}

// Main 006291F0,33 bytes;00629220..00629276,87 bytes.
void __cdecl discard_game_view_pending_event_006291f0(void* receiver) {
    const auto object = reinterpret_cast<std::uintptr_t>(receiver);
    if (object != 0) delete_view_reference(object);
}
__declspec(noinline) void __cdecl close_game_view_pending_event_00629220(void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto argument = homes[1];
    ViewReferenceHomeScope cleanup{homes + 1};
    invoke_view_method(argument, 0x14);
    cleanup.armed = false;
    delete_view_reference(argument);
}

// Main 00629870,519 bytes. The copied address is owned here, not in the caller.
__declspec(noinline) std::uint8_t __cdecl acquire_game_view_pending_connection_00629870(
    void*, GameViewAddressValue40 address, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto address_value = reinterpret_cast<std::uintptr_t>(&address);
    ViewRecordTextScope argument{address_value};
    void* const allocated = menus::allocate_no_track_object_00401d10(0x1c0);
    ViewPendingAllocation allocation{allocated};
    void* result = nullptr;
    if (allocated != nullptr) result = construct_game_view_pending_client_006a4f10(allocated, nullptr);
    const auto output = homes[1];
    allocation.armed = false;
    replace_game_view_cache_reference_0062ef00(reinterpret_cast<void*>(output), nullptr, result);
    if (result != nullptr) {
        const auto manager = view_field(reinterpret_cast<std::uintptr_t>(network::worker_record_view_00f95228));
        const auto client = view_field(output);
        set_game_view_pending_manager_0067a6d0(reinterpret_cast<void*>(client), nullptr, reinterpret_cast<void*>(manager), 2);
        const auto completion = homes[12];
        set_game_view_pending_completion_0067b0b0(reinterpret_cast<void*>(client), nullptr, reinterpret_cast<void*>(completion));
        const auto callback = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(12));
        if (callback != 0) {
            view_field(callback, 4) = 0;
            view_field(callback, 8) = nr::platform::ptr_to_u32(&discard_game_view_pending_event_006291f0);
            view_field(callback) = nr::platform::ptr_to_u32(game_view_completion_table_006fc5fc);
        }
        set_game_view_pending_stream_callback_0063a2b0(reinterpret_cast<void*>(client), nullptr, reinterpret_cast<void*>(callback));
        const auto table = reinterpret_cast<std::uintptr_t>(game_view_pending_callbacks_00756700);
        for (ViewWord offset = 0; offset < 0x58u; offset += 8u) {
            const auto item = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(12));
            if (item != 0) {
                const auto target = view_field(table + offset, 4);
                view_field(item, 4) = 0;
                view_field(item, 8) = target;
                view_field(item) = nr::platform::ptr_to_u32(game_view_completion_table_006fc5fc);
            }
            const auto index = view_field(table + offset);
            const auto slot = client + 0xc8u + index * 4u;
            const auto previous = view_field(slot);
            if (previous != item) {
                if (previous != 0) reinterpret_cast<GameViewChannel*>(previous)->release_0062bf50();
                if (item != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(item + 4u));
                view_field(slot) = item;
            }
        }
        const auto final_callback = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(12));
        if (final_callback != 0) {
            view_field(final_callback, 4) = 0;
            view_field(final_callback, 8) = nr::platform::ptr_to_u32(&close_game_view_pending_event_00629220);
            view_field(final_callback) = nr::platform::ptr_to_u32(game_view_completion_table_006fc5fc);
        }
        const auto previous = view_field(client, 0x1bc);
        if (previous != final_callback) {
            if (previous != 0) reinterpret_cast<GameViewChannel*>(previous)->release_0062bf50();
            if (final_callback != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(final_callback + 4u));
            view_field(client, 0x1bc) = final_callback;
        }
        connect_game_view_pending_client_0067add0(reinterpret_cast<void*>(client), nullptr, &address, 0xffffffffu);
    }
    const auto data = view_field(address_value, 8);
    if (data != 0) {
        const auto references = view_field<std::uint8_t>(data - 1u);
        if (references == 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(data - 1u));
        else view_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
    }
    argument.armed = false;
    return result != nullptr;
}

void __cdecl game_view_refresh_complete_00629280(void*);

// Main 00629D80,505 bytes. Re-read the state after the real reset callback.
void __cdecl start_game_view_refresh_00629d80() {
    const auto state_address = reinterpret_cast<std::uintptr_t>(game_view_model_capacity_00f9cda0);
    if (view_field(state_address) == 3) reset_game_server_view_00629f90();
    if (view_field(state_address) != 0) return;
    void* const allocated = menus::allocate_no_track_object_00401d10(0x108);
    ViewPendingAllocation allocation{allocated};
    void* result = nullptr;
    if (allocated != nullptr) {
        const auto context = view_field(reinterpret_cast<std::uintptr_t>(game_view_context_00f9caf4));
        result = reinterpret_cast<GameViewClient*>(allocated)->construct_00647350(reinterpret_cast<void*>(context));
    }
    allocation.armed = false;
    reinterpret_cast<GameViewClientSlot*>(game_view_gate_00f997b4)->replace_0062f230(result);
    if (result == nullptr) return;
    {
        ViewOwnedWideText name, suffix, joined;
        network::lower_protocol_0062e820(name.bytes, nullptr, 0);
        const auto name_length = menus::lap_crt_wide_length_006c5c1a(nr::platform::ptr_to_u32(startup_log_wide_name_00f85188));
        reinterpret_cast<GameViewWideString*>(name.bytes)->assign_00631250(startup_log_wide_name_00f85188, name_length);
        name.armed = true;
        network::lower_protocol_0062e820(suffix.bytes, nullptr, 0);
        const auto suffix_length = menus::lap_crt_wide_length_006c5c1a(nr::platform::ptr_to_u32(game_view_refresh_suffix_00756de8));
        reinterpret_cast<GameViewWideString*>(suffix.bytes)->assign_00631250(game_view_refresh_suffix_00756de8, suffix_length);
        suffix.armed = true;
        const auto combined = concatenate_game_view_strings_00634a20(joined.bytes, suffix.bytes, name.bytes);
        const auto client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997b4));
        joined.armed = true;
        const auto nested = view_field(client, 0x104);
        reinterpret_cast<GameViewWideString*>(nested + 12u)->substring_0062e600(combined, 0, 0xffffffffu);
        joined.release();
        suffix.release();
        name.release();
    }
    const auto client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997b4));
    const auto nested = view_field(client, 0x104);
    view_field(nested, 8) = 0x06000022u;
    const auto callback = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(12));
    if (callback != 0) {
        view_field(callback, 4) = 0;
        view_field(callback, 8) = nr::platform::ptr_to_u32(&game_view_refresh_complete_00629280);
        view_field(callback) = nr::platform::ptr_to_u32(game_view_completion_table_006fc5fc);
    }
    const auto callback_client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997b4));
    const auto callback_slot = callback_client + 0x20u;
    const auto previous = view_field(callback_slot);
    if (previous != callback) {
        if (previous != 0) delete_view_reference(previous);
        if (callback != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(callback + 4u));
        view_field(callback_slot) = callback;
    }
    const auto timeout_client = view_field(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997b4));
    reinterpret_cast<GameViewClient*>(timeout_client)->timeout_0064c8a0(30000);
    view_field(state_address) = 1;
}

// Main 006A55C0,35 bytes. Capture the slot before the atomic release and callback.
void __fastcall release_game_view_routing_reference_006a55c0(void* receiver, void*) {
    const auto object = view_field(reinterpret_cast<std::uintptr_t>(receiver));
    if (object != 0) delete_view_reference(object);
}

// Main 006B8390,88 bytes. The allocator byte at offset zero is not accessed here.
std::uint32_t __fastcall destroy_game_view_routing_list_006b8390(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto head = view_field(self, 4);
    auto cursor = view_field(head);
    while (cursor != head) {
        const auto node = cursor;
        cursor = view_field(cursor);
        const auto previous = view_field(node, 4);
        const auto next = view_field(node);
        view_field(previous) = next;
        const auto current_next = view_field(node);
        const auto current_previous = view_field(node, 4);
        view_field(current_next, 4) = current_previous;
        release_game_view_routing_reference_006a55c0(reinterpret_cast<void*>(node + 8u), nullptr);
        menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(node));
        const auto count = view_field(self, 8);
        view_field(self, 8) = count - 1u;
    }
    menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(view_field(self, 4)));
    view_field(self, 4) = 0;
    view_field(self, 8) = 0;
    return 0;
}

// Main 0063A890,129 bytes. Normal releases use captures; unwinding reads argument homes.
__declspec(noinline) void __cdecl game_view_socket_operation_complete_0063a890(void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto operation = homes[1];
    const auto connection = homes[2];
    ViewReferenceHomeScope connection_cleanup{&homes[2]};
    ViewReferenceHomeScope operation_cleanup{&homes[1]};
    process_game_view_queue_completion_0063a920(reinterpret_cast<void*>(connection), nullptr,
        reinterpret_cast<void*>(operation));
    operation_cleanup.armed = false;
    if (operation != 0) delete_view_reference(operation);
    connection_cleanup.armed = false;
    if (connection != 0) delete_view_reference(connection);
}

// Main 00635BC0,4 bytes. Socket kind is a full DWORD.
std::uint32_t __fastcall game_view_socket_kind_00635bc0(const void* receiver, void*) {
    return view_field(reinterpret_cast<std::uintptr_t>(receiver), 0x24);
}

// Main 0062E2A0,81 bytes. Keep the incoming reference across the old destructor.
__declspec(noinline) void* __fastcall replace_game_view_completion_reference_0062e2a0(
    void* receiver, void*, void* incoming_ptr) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto old = view_field(self);
    const auto incoming = nr::platform::ptr_to_u32(incoming_ptr);
    if (old != incoming) {
        if (old != 0) delete_view_reference(old);
        if (incoming != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(incoming + 4u));
        view_field(self) = incoming;
    }
    return incoming_ptr;
}

// Main 00640FE0,81 bytes. This has the same native bytes as 0062E2A0.
__declspec(noinline) void* __fastcall replace_game_view_socket_operation_reference_00640fe0(
    void* receiver, void*, void* incoming_ptr) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto old = view_field(self);
    const auto incoming = nr::platform::ptr_to_u32(incoming_ptr);
    if (old != incoming) {
        if (old != 0) delete_view_reference(old);
        if (incoming != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(incoming + 4u));
        view_field(self) = incoming;
    }
    return incoming_ptr;
}

namespace {
struct ViewAllocationHomeScope {
    volatile ViewWord* home;
    bool armed = true;
    ~ViewAllocationHomeScope() noexcept(false) {
        if (armed) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(*home));
    }
};
}

// Main 0063A920,744 bytes. The borrowed argument home later holds the close flag and allocation.
__declspec(noinline) void __fastcall process_game_view_queue_completion_0063a920(
    void* receiver, void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    auto& failed = *reinterpret_cast<volatile std::uint8_t*>(homes + 1);
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    ViewLockScope lock(self + 8u);
    const auto operation = homes[1];
    if (view_field(operation, 0x34) == 0 || game_view_socket_kind_00635bc0(receiver, nullptr) == 1) {
        const auto open = game_view_socket_open_00635a10(receiver, nullptr);
        failed = 0;
        if (open == 0) failed = 1;
    } else {
        failed = 1;
    }
    ViewReferenceScope completion{0};
    if (operation == view_field(self, 0x88)) {
        const auto selected = view_field(self, 0x78);
        replace_game_view_completion_reference_0062e2a0(
            const_cast<ViewWord*>(&completion.value), nullptr, reinterpret_cast<void*>(selected));
        replace_game_view_completion_reference_0062e2a0(
            reinterpret_cast<void*>(self + 0x78u), nullptr, nullptr);
        replace_game_view_socket_operation_reference_00640fe0(
            reinterpret_cast<void*>(self + 0x88u), nullptr, nullptr);
        if (failed == 0) {
            if (view_field<std::uint8_t>(self, 0x9c) != 0 && view_field(self, 0x98) == 0) {
                failed = 1;
            } else {
                start_game_view_socket_queue_0063b2b0(receiver, nullptr);
            }
        }
    } else if (operation == view_field(self, 0x84)) {
        const auto selected = view_field(self, 0x7c);
        replace_game_view_completion_reference_0062e2a0(
            const_cast<ViewWord*>(&completion.value), nullptr, reinterpret_cast<void*>(selected));
        const auto killed = view_field<std::uint8_t>(operation, 0x39);
        if (killed != 0) failed = 1;
        if (killed == 0 && failed == 0) {
            const auto receiving = view_field(self, 0x84);
            const auto table = view_field(receiving);
            const auto method = view_field(table, 0x14);
            const auto next = reinterpret_cast<void*(__thiscall*)(void*)>(method)(
                reinterpret_cast<void*>(receiving));
            replace_game_view_socket_operation_reference_00640fe0(
                reinterpret_cast<void*>(self + 0x84u), nullptr, next);
            start_game_view_socket_receive_0063acc0(receiver, nullptr);
        } else {
            if (view_field<std::uint8_t>(self, 0x9c) != 0 && killed != 0) {
                failed = 0;
                replace_game_view_completion_reference_0062e2a0(
                    const_cast<ViewWord*>(&completion.value), nullptr, nullptr);
            }
            replace_game_view_socket_operation_reference_00640fe0(
                reinterpret_cast<void*>(self + 0x84u), nullptr, nullptr);
        }
    } else {
        const auto registered = view_field(operation, 0x20);
        const auto fast = reinterpret_cast<std::uintptr_t>(game_view_dynamic_cast_006c86ec(
            reinterpret_cast<void*>(registered), 0, game_view_completion_base_type_007570d0,
            game_view_queue_fast_completion_type_007571b0, 0));
        if (fast != 0) {
            const auto selected = view_field(fast, 0x10);
            replace_game_view_completion_reference_0062e2a0(
                const_cast<ViewWord*>(&completion.value), nullptr, reinterpret_cast<void*>(selected));
        }
    }
    ViewReferenceScope close_completion{0};
    if (failed != 0) {
        const auto selected = view_field(self, 0x80);
        replace_game_view_completion_reference_0062e2a0(
            const_cast<ViewWord*>(&close_completion.value), nullptr, reinterpret_cast<void*>(selected));
    }
    lock.release();
    if (completion.value != 0) {
        InterlockedIncrement(reinterpret_cast<volatile LONG*>(operation + 4u));
        ViewReferenceScope argument{operation};
        const auto target = game_view_reference_00640850(
            const_cast<ViewWord*>(&completion.value), nullptr);
        const auto table = view_field(target);
        argument.armed = false;
        const auto method = view_field(table, 4);
        reinterpret_cast<void(__thiscall*)(void*, ViewWord)>(method)(
            reinterpret_cast<void*>(target), operation);
    }
    if (failed != 0) {
        close_game_view_connection_00636ce0(receiver, nullptr);
        if (close_completion.value != 0) {
            const auto allocated = nr::platform::ptr_to_u32(
                menus::allocate_no_track_object_00401d10(0x5c));
            homes[1] = allocated;
            ViewAllocationHomeScope allocation{homes + 1};
            auto close_operation = allocated;
            if (allocated != 0) {
                construct_game_view_socket_operation_00637150(
                    reinterpret_cast<void*>(allocated), nullptr, receiver);
                view_field(allocated) = nr::platform::ptr_to_u32(game_view_close_operation_table_006fc7a4);
                InterlockedIncrement(reinterpret_cast<volatile LONG*>(allocated + 4u));
            } else {
                close_operation = 0;
            }
            homes[1] = close_operation;
            allocation.armed = false;
            ViewReferenceHomeScope close_argument{homes + 1};
            const auto selected = close_completion.value;
            const auto old = view_field(close_operation, 0x20);
            if (old != selected) {
                if (old != 0) delete_view_reference(old);
                if (selected != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(selected + 4u));
                view_field(close_operation, 0x20) = selected;
            }
            const auto status = view_field(operation, 0x34);
            finish_game_view_socket_operation_0064c4c0(
                reinterpret_cast<void*>(close_operation), nullptr, status);
            close_argument.armed = false;
            if (close_operation != 0) delete_view_reference(close_operation);
        }
    }
    close_completion.release();
    completion.release();
}

// Main006C821A,41 bytes. The cached name is read only after lock27 returns.
void __fastcall destroy_game_view_type_info_006c821a(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_field(self) = nr::platform::ptr_to_u32(game_view_type_info_table_006ffaf0);
    crt_lock_006d0236(27);
    const auto cached = view_field(self, 4);
    if (cached != 0) crt_free_006c6751(reinterpret_cast<void*>(cached));
    crt_unlock_006d0297(27);
}

// Main006C8243,28 bytes. Read the current low flag byte after destruction.
__declspec(noinline) void* __fastcall delete_game_view_type_info_006c8243(
    void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    destroy_game_view_type_info_006c821a(receiver, nullptr);
    const auto flags = *reinterpret_cast<volatile std::uint8_t*>(homes + 1);
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(self));
    return reinterpret_cast<void*>(self);
}

namespace {
struct ViewDeleteSectionScope {
    std::uintptr_t section;
    bool armed = true;
    ~ViewDeleteSectionScope() noexcept(false) {
        if (armed) DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(section));
    }
};
struct ViewAsyncOperationBaseScope {
    void* receiver;
    bool armed = true;
    ~ViewAsyncOperationBaseScope() noexcept(false) {
        if (armed) destroy_game_view_async_operation_0064c1f0(receiver, nullptr);
    }
};
}

// Main0064C1F0,110 bytes. The critical section precedes the final base-table reset.
void __fastcall destroy_game_view_async_operation_0064c1f0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_field(self) = nr::platform::ptr_to_u32(game_view_async_operation_table_006fcb0c);
    const auto completion = view_field(self, 0x20);
    ViewValueBaseScope base{receiver};
    ViewDeleteSectionScope section{self + 8u};
    if (completion != 0) delete_view_reference(completion);
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(self + 8u));
    section.armed = false;
    base.armed = false;
    reset_game_view_value_base_0062bf40(receiver, nullptr);
}

// Main0064C1D0,30 bytes. Flags are read from their current low-byte home.
__declspec(noinline) void* __fastcall delete_game_view_async_operation_0064c1d0(
    void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    destroy_game_view_async_operation_0064c1f0(receiver, nullptr);
    const auto flags = *reinterpret_cast<volatile std::uint8_t*>(homes + 1);
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(self));
    return reinterpret_cast<void*>(self);
}

// Main0063A7F0,103 bytes. Base destruction also runs if the socket release throws.
void __fastcall destroy_game_view_close_operation_0063a7f0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto connection = view_field(self, 0x54);
    ViewAsyncOperationBaseScope base{receiver};
    if (connection != 0) delete_view_reference(connection);
    base.armed = false;
    destroy_game_view_async_operation_0064c1f0(receiver, nullptr);
}

// Main0063A7D0,30 bytes. Return the captured receiver after optional deletion.
__declspec(noinline) void* __fastcall delete_game_view_close_operation_0063a7d0(
    void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    destroy_game_view_close_operation_0063a7f0(receiver, nullptr);
    const auto flags = *reinterpret_cast<volatile std::uint8_t*>(homes + 1);
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(self));
    return reinterpret_cast<void*>(self);
}

// Main0065EDC0,31 bytes. The borrowed operation home is read after manager lookup.
__declspec(noinline) void __cdecl remove_default_game_view_socket_operation_0065edc0(void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    if (default_game_view_scheduler_active_0065eba0() == 0) return;
    const auto scheduler = view_field(reinterpret_cast<std::uintptr_t>(game_view_default_scheduler_00f9cf4c));
    const auto manager = view_field(scheduler, 0x9c);
    const auto operation = homes[1];
    const auto table = view_field(manager);
    const auto method = view_field(table, 0x20);
    reinterpret_cast<void(__thiscall*)(void*, void*)>(method)(
        reinterpret_cast<void*>(manager), reinterpret_cast<void*>(operation));
}

// Main0063D230,15 bytes. Cleanup delegates only while the registration byte is set.
void __fastcall cleanup_game_view_socket_operation_0063d230(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    if (view_field<std::uint8_t>(self, 0x44) != 0)
        remove_default_game_view_socket_operation_0065edc0(receiver);
}

// Main0065ED90,43 decoded bytes. The inactive path cancels the actual operation.
__declspec(noinline) void __cdecl enqueue_default_game_view_socket_operation_0065ed90(void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    if (default_game_view_scheduler_active_0065eba0() != 0) {
        const auto scheduler = view_field(reinterpret_cast<std::uintptr_t>(game_view_default_scheduler_00f9cf4c));
        const auto manager = view_field(scheduler, 0x9c);
        const auto operation = homes[1];
        const auto table = view_field(manager);
        const auto method = view_field(table, 0x1c);
        reinterpret_cast<void(__thiscall*)(void*, void*)>(method)(
            reinterpret_cast<void*>(manager), reinterpret_cast<void*>(operation));
    } else {
        const auto operation = homes[1];
        cancel_game_view_timer_0064c3e0(reinterpret_cast<void*>(operation), nullptr, 1);
    }
}

// Main0063D1E0,68 bytes. A missing socket does not skip the following virtual step.
void __fastcall run_game_view_socket_operation_0063d1e0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    if (view_field(self, 0x54) == 0)
        complete_game_view_timer_0064c420(receiver, nullptr, 100023);
    const auto table = view_field(self);
    const auto start = view_field(table, 0x0c);
    auto status = reinterpret_cast<ViewWord(__thiscall*)(void*)>(start)(receiver);
    if (status == 100001u) {
        if (view_field(self, 0x30) == 1) {
            enqueue_default_game_view_socket_operation_0065ed90(receiver);
            return;
        }
        const auto current_table = view_field(self);
        const auto step = view_field(current_table, 0x10);
        status = reinterpret_cast<ViewWord(__thiscall*)(void*)>(step)(receiver);
    }
    complete_game_view_timer_0064c420(receiver, nullptr, status);
}

// Main006B83F0,14 bytes. The caller consumes the returned iterator-home address.
void* __fastcall begin_game_view_routing_list_006b83f0(void* receiver, void*, void* iterator_home) {
    const auto head = view_field(reinterpret_cast<std::uintptr_t>(receiver), 4);
    const auto first = view_field(head);
    const auto destination = reinterpret_cast<std::uintptr_t>(iterator_home);
    view_field(destination) = first;
    return reinterpret_cast<void*>(destination);
}

// Main006BD850,42 bytes. Both real callers discard EAX before its next use.
void __cdecl construct_game_view_routing_reference_006bd850(void* receiver, const void* source) {
    const auto destination = reinterpret_cast<std::uintptr_t>(receiver);
    if (destination == 0) return;
    const auto object = view_field(reinterpret_cast<std::uintptr_t>(source));
    if (object != 0)
        InterlockedIncrement(reinterpret_cast<volatile LONG*>(object + 4u));
    view_field(destination) = object;
}

// Main006B8440,35 bytes. Capture the referenced object before its count changes.
void __fastcall release_game_view_routing_slot_006b8440(void* receiver, void*) {
    const auto object = view_field(reinterpret_cast<std::uintptr_t>(receiver));
    if (object != 0) delete_view_reference(object);
}

// Main006BDBB0,30 bytes. Reference cleanup precedes the real public byte flag read.
__declspec(noinline) void* __fastcall delete_game_view_routing_slot_006bdbb0(
    void* receiver, void*, std::uint32_t) {
    auto* const flags = reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    auto* const captured = receiver;
    release_game_view_routing_reference_006a55c0(captured, nullptr);
    if ((*flags & 1u) != 0) menus::delete_no_track_object_00401cf0(captured);
    return captured;
}

// Main006B8400,62 bytes. Reload links after unlinking, then read the current output home.
__declspec(noinline) void* __fastcall erase_game_view_routing_node_006b8400(
    void* receiver, void*, void*, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto node = homes[2];
    const auto previous = view_field(node, 4);
    const auto next = view_field(node);
    const auto result = view_field(node);
    view_field(previous) = next;
    const auto current_next = view_field(node);
    const auto current_previous = view_field(node, 4);
    view_field(current_next, 4) = current_previous;
    release_game_view_routing_reference_006a55c0(reinterpret_cast<void*>(node + 8u), nullptr);
    menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(node));
    const auto count = view_field(self, 8);
    view_field(self, 8) = count - 1u;
    const auto output = homes[1];
    view_field(output) = result;
    return reinterpret_cast<void*>(output);
}

// Main006B94E0,81 bytes. Capture the source home before linking the allocated node.
__declspec(noinline) void* __fastcall insert_game_view_routing_node_006b94e0(
    void* receiver, void*, void*, void*, const void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto position = homes[2];
    auto previous = view_field(position, 4);
    const auto node = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(12));
    view_field(node) = position;
    if (previous == 0) previous = node;
    const auto source = homes[3];
    view_field(node, 4) = previous;
    view_field(position, 4) = node;
    const auto current_previous = view_field(node, 4);
    view_field(current_previous) = node;
    construct_game_view_routing_reference_006bd850(
        reinterpret_cast<void*>(node + 8u), reinterpret_cast<const void*>(source));
    const auto count = view_field(self, 8);
    view_field(self, 8) = count + 1u;
    const auto output = homes[1];
    view_field(output) = node;
    return reinterpret_cast<void*>(output);
}

namespace {
using ViewAddress = std::uintptr_t;

template<class Cleanup>
struct ViewCleanup {
    Cleanup cleanup;
    bool armed = true;
    ~ViewCleanup() noexcept(false) { if (armed) cleanup(); }
};
template<class Cleanup> ViewCleanup(Cleanup) -> ViewCleanup<Cleanup>;

void free_view_storage(ViewAddress address) {
    menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(address));
}

void release_view_client_reference(ViewAddress home) {
    release_game_view_client_slot_006473d0(reinterpret_cast<void*>(home), nullptr);
}

// The empty allocator/comparator bytes in these constructors come from
// uninitialized native stack temporaries. They carry no container state.
void initialize_view_tree(ViewAddress tree, ViewWord node_size, ViewWord color_offset,
    std::uint8_t allow_duplicates) {
    view_field<std::uint8_t>(tree, 0x0c) = allow_duplicates;
    const auto nil = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(node_size));
    view_field(nil, 4) = 0;
    view_field<std::uint8_t>(nil, color_offset) = 1;
    view_field<std::uint8_t>(nil, color_offset + 1) = 0;
    view_field(tree, 8) = nil;
    view_field<std::uint8_t>(nil, color_offset + 1) = 1;
    view_field(nil) = 0;
    view_field(nil, 8) = 0;
    const auto head = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(node_size));
    view_field(head, 4) = nil;
    view_field<std::uint8_t>(head, color_offset) = 0;
    view_field<std::uint8_t>(head, color_offset + 1) = 0;
    view_field(tree, 4) = head;
    view_field(head) = head;
    view_field(head, 8) = head;
    view_field(tree, 0x10) = 0;
}

void free_view_tree_sentinels(ViewAddress tree) {
    free_view_storage(view_field(tree, 4));
    const auto nil = view_field(tree, 8);
    view_field(tree, 4) = 0;
    view_field(tree, 0x10) = 0;
    free_view_storage(nil);
    view_field(tree, 8) = 0;
}

template<class DestroyValue>
void delete_view_tree_subtree(ViewAddress tree, ViewWord node, DestroyValue destroy_value) {
    while (node != view_field(tree, 8)) {
        delete_view_tree_subtree(tree, view_field(node, 8), destroy_value);
        const auto left = view_field(node);
        destroy_value(node + 0x0cu);
        free_view_storage(node);
        node = left;
    }
}

template<class DestroyValue>
void destroy_view_tree(ViewAddress tree, DestroyValue destroy_value) {
    const auto head = view_field(tree, 4);
    if (view_field(tree, 0x10) != 0) {
        delete_view_tree_subtree(tree, view_field(head, 4), destroy_value);
        view_field(head, 4) = view_field(tree, 8);
        view_field(tree, 0x10) = 0;
        view_field(head) = head;
        view_field(head, 8) = head;
    }
    free_view_tree_sentinels(tree);
}

void initialize_view_list(ViewAddress list, ViewWord node_size) {
    const auto head = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(node_size));
    view_field(head) = head;
    view_field(head, 4) = head;
    view_field(list, 4) = head;
    view_field(list, 8) = 0;
}

// 0064B020 decrements the count for each removed node, unlike 0062D9C0.
void destroy_view_client_stream_list_0064b020(ViewAddress list) {
    const auto head = view_field(list, 4);
    for (auto node = view_field(head); node != head;) {
        const auto next = view_field(node);
        const auto previous = view_field(node, 4);
        view_field(previous) = next;
        view_field(view_field(node), 4) = view_field(node, 4);
        release_view_client_reference(node + 8u);
        free_view_storage(node);
        view_field(list, 8) = view_field(list, 8) - 1u;
        node = next;
    }
    free_view_storage(view_field(list, 4));
    view_field(list, 4) = 0;
    view_field(list, 8) = 0;
}

void destroy_view_client_stream_record_00645690(ViewAddress record) {
    ViewCleanup text{[record] {
        reinterpret_cast<GameViewWideString*>(record)->destroy_0062d780();
    }};
    destroy_view_client_stream_list_0064b020(record + 0x10u);
}

void destroy_view_client_stream_text_tree_00645250(ViewAddress tree) {
    destroy_view_tree(tree, [](ViewAddress value) {
        clear_game_view_character_text_0062d470(reinterpret_cast<void*>(value), nullptr);
    });
}

void destroy_view_client_stream_00645100(void* receiver) {
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    view_field(self) = nr::platform::ptr_to_u32(game_view_client_stream_table_006fc980);
    ViewValueBaseScope base{receiver};
    ViewCleanup text{[self] {
        network::lower_protocol_0062e820(reinterpret_cast<void*>(self + 0x0cu), nullptr, 1);
    }};
    ViewCleanup text_tree{[self] { destroy_view_client_stream_text_tree_00645250(self + 0x1cu); }};
    ViewCleanup list{[self] { destroy_view_client_stream_list_0064b020(self + 0x30u); }};
    destroy_view_tree(self + 0x3cu, destroy_view_client_stream_record_00645690);
}

void construct_view_client_async_base_0064c170(void* receiver) {
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    view_field(self, 4) = 0;
    view_field(self) = nr::platform::ptr_to_u32(network::protocol_stream_view_006fc674);
    InitializeCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(self + 8u));
    view_field(self, 0x20) = 0;
    view_field(self) = nr::platform::ptr_to_u32(game_view_async_operation_table_006fcb0c);
    view_field(self, 0x28) = 0;
    view_field(self, 0x2c) = 0xffffffffu;
    view_field(self, 0x30) = 1;
    view_field(self, 0x34) = 0x186a4;
    view_field<std::uint8_t>(self, 0x38) = 0;
    view_field<std::uint8_t>(self, 0x39) = 0;
    view_field<std::uint8_t>(self, 0x3a) = 0;
    view_field(self, 0x3c) = 0;
    view_field(self, 0x24) = 0;
}

void destroy_view_empty_payload_tree(ViewAddress tree) {
    destroy_view_tree(tree, [](ViewAddress) {}); // 00633B00: the nodes carry no owning value.
}

// 0066FF30: Release the first tree's separately allocated values in iterator
// order, then destroy the reference tree before freeing the first tree's nodes.
void destroy_view_client_transport_trees_0066ff30(ViewAddress tree) {
    ViewCleanup entries{[tree] { destroy_view_empty_payload_tree(tree); }};
    ViewCleanup references{[tree] { destroy_view_tree(tree + 0x14u, release_view_client_reference); }};
    for (auto node = view_field(view_field(tree, 4)); node != view_field(tree, 4);
         advance_game_view_timer_iterator_0065a200(&node, nullptr)) {
        const auto value = view_field(node, 0x10);
        if (value != 0) {
            release_view_client_reference(value);
            free_view_storage(value);
        }
    }
}

// Main 0064D3F0. Drain the two indexes while holding their shared lock.
void cancel_view_transport_timers_0064d3f0(ViewAddress connection) {
    ViewLockScope lock(connection);
    auto& entries = *reinterpret_cast<ViewTimerBucket*>(connection + 0x18u);
    auto& references = *reinterpret_cast<ViewTimerBucket*>(connection + 0x2cu);
    auto* node = entries.head->left;
    while (node != entries.head) {
        auto* const entry = node;
        auto timer = view_field(view_field(reinterpret_cast<ViewAddress>(entry), 0x10));
        if (timer != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(timer + 4u));
        ViewCleanup retained{[&timer] {
            release_view_client_reference(reinterpret_cast<ViewAddress>(&timer));
        }};
        const auto record = view_field(reinterpret_cast<ViewAddress>(entry), 0x10);
        node = unlink_view_tree_node(entries, entry);
        free_view_storage(reinterpret_cast<ViewAddress>(entry));
        --entries.size;
        auto* const reference = reinterpret_cast<ViewTimerNode*>(view_field(record, 4));
        unlink_view_tree_node(references, reference);
        release_view_client_reference(reinterpret_cast<ViewAddress>(reference) + 0x0cu);
        free_view_storage(reinterpret_cast<ViewAddress>(reference));
        --references.size;
        release_view_client_reference(record);
        free_view_storage(record);
        cancel_game_view_timer_0064c3e0(reinterpret_cast<void*>(timer), nullptr, 1);
    }
}

void __fastcall cancel_game_view_client_transport_0064d6f0(void* receiver, void*) {
    cancel_view_transport_timers_0064d3f0(reinterpret_cast<ViewAddress>(receiver) + 0x44u);
}

// These are the exact terminal transport virtuals.
void __fastcall notify_view_client_transport_0064c1c0(void*, void*) {}
std::uint8_t __fastcall accept_view_client_transport_0067c300(void*, void*, void*, ViewWord) { return 0; }

void construct_view_client_transport_0067c230(void* receiver) {
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    construct_view_client_async_base_0064c170(receiver);
    ViewAsyncOperationBaseScope base{receiver};
    InitializeCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(self + 0x44u));
    ViewDeleteSectionScope section{self + 0x44u};
    initialize_view_tree(self + 0x5cu, 0x18, 0x14, 1);
    ViewCleanup entries{[self] { destroy_view_empty_payload_tree(self + 0x5cu); }};
    initialize_view_tree(self + 0x70u, 0x18, 0x14, 1);
    view_field<std::uint8_t>(self, 0x84) = 1;
    view_field<std::uint8_t>(self, 0x85) = 0;
    view_field(self, 0x88) = 0;
    view_field(self, 0x8c) = 0;
    view_field(self, 0x98) = 60000;
    view_field(self, 0x9c) = 60000;
    view_field(self, 0xa0) = 60000;
    view_field(self) = nr::platform::ptr_to_u32(game_view_client_transport_table_006fcda0);
    view_field<std::uint8_t>(self, 0x95) = 8;
    view_field<std::uint8_t>(self, 0x96) = 0;
    entries.armed = false;
    section.armed = false;
    base.armed = false;
}

void destroy_view_client_transport_0066acd0(void* receiver) {
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    ViewAsyncOperationBaseScope base{receiver};
    ViewDeleteSectionScope section{self + 0x44u};
    ViewCleanup trees{[self] { destroy_view_client_transport_trees_0066ff30(self + 0x5cu); }};
    ViewCleanup first_reference{[self] { release_view_client_reference(self + 0x88u); }};
    release_view_client_reference(self + 0x8cu);
}

template<bool commit_each_erase>
void destroy_view_client_base_list(ViewAddress list) {
    const auto head = view_field(list, 4);
    auto node = view_field(head);
    [[maybe_unused]] const bool nonempty = node != head;
    [[maybe_unused]] ViewWord count = 0;
    if constexpr (!commit_each_erase) {
        if (nonempty) count = view_field(list, 8);
    }
    while (node != head) {
        const auto previous = view_field(node, 4);
        const auto next = view_field(node);
        view_field(previous) = next;
        view_field(next, 4) = previous;
        clear_game_view_record_text_0062b4c0(reinterpret_cast<void*>(node + 8u), nullptr);
        free_view_storage(node);
        if constexpr (commit_each_erase) view_field(list, 8) = view_field(list, 8) - 1u;
        else --count;
        node = next;
    }
    if constexpr (!commit_each_erase) {
        if (nonempty) view_field(list, 8) = count;
    }
    free_view_storage(head);
    view_field(list, 4) = 0;
    view_field(list, 8) = 0;
}

void destroy_view_client_base_string(ViewAddress self) {
    reset_native_string_0062e250(reinterpret_cast<void*>(self + 0xc4u), nullptr, 1);
}

void replace_view_client_reference(ViewAddress home, ViewWord value) {
    if (view_field(home) == value) return;
    release_view_client_reference(home);
    if (value != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(value + 4u));
    view_field(home) = value;
}

// 006396D0: Compare the six endpoint bytes in wire order, not as host words.
bool view_address_less(ViewAddress left, ViewAddress right) {
    for (ViewWord offset = 0x16; offset != 0x1c; ++offset) {
        const auto lhs = view_field<std::uint8_t>(left, offset);
        const auto rhs = view_field<std::uint8_t>(right, offset);
        if (lhs != rhs) return lhs < rhs;
    }
    return false;
}

// 0067E4A0: The endpoint tree maps addresses to nodes in the pending list.
ViewAddress find_view_cached_address_0067e4a0(ViewAddress tree, ViewAddress address) {
    const auto head = view_field(tree, 4);
    const auto nil = view_field(tree, 8);
    auto result = head;
    for (auto node = view_field(head, 4); node != nil;) {
        if (view_address_less(node + 0x0cu, address)) node = view_field(node, 8);
        else {
            result = node;
            node = view_field(node);
        }
    }
    return result == head || view_address_less(address, result + 0x0cu) ? head : result;
}

// 006813A0: Placement-copy into a newly allocated list node. The stock
// comparison of the zero-extended refcount against -1 never shares the string.
void copy_view_cached_address_006813a0(ViewAddress destination, ViewAddress source) {
    view_field<std::uint8_t>(destination) = view_field<std::uint8_t>(source);
    view_field<std::uint8_t>(destination, 4) = view_field<std::uint8_t>(source, 4);
    view_field(destination, 8) = 0;
    view_field(destination, 0x0c) = 0;
    view_field(destination, 0x10) = 0;
    const auto length = view_field(source, 0x0c);
    auto* const text = reinterpret_cast<void*>(destination + 4u);
    if ((reserve_native_string_00630f30(text, nullptr, length, 1) & 0xffu) != 0) {
        auto data = view_field(source, 8);
        if (data == 0) data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
        copy_view_blocks(view_field(destination, 8), data, length);
        terminate_native_string_00630f10(text, nullptr, length);
    }
    for (ViewWord offset = 0x14; offset != 0x24; offset += 4u)
        view_field(destination, offset) = view_field(source, offset);
    view_field<std::uint8_t>(destination, 0x24) = view_field<std::uint8_t>(source, 0x24);
}

// 0067BDC0: Replace an existing endpoint's pending-list node under the cache lock.
void requeue_view_cached_address_0067bdc0(ViewAddress context, ViewAddress address) {
    ViewLockScope lock(context + 0x0cu);
    const auto entry = find_view_cached_address_0067e4a0(context + 0x24u, address);
    if (entry == view_field(context, 0x28)) return;

    const auto previous_node = view_field(entry, 0x34);
    const auto previous = view_field(previous_node, 4);
    const auto next = view_field(previous_node);
    view_field(previous) = next;
    view_field(next, 4) = previous;
    clear_game_view_record_text_0062b4c0(reinterpret_cast<void*>(previous_node + 8u), nullptr);
    free_view_storage(previous_node);
    view_field(context, 0x40) = view_field(context, 0x40) - 1u;

    const auto head = view_field(context, 0x3c);
    auto tail = view_field(head, 4);
    const auto node = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(0x30));
    view_field(node) = head;
    if (tail == 0) tail = node;
    view_field(node, 4) = tail;
    view_field(head, 4) = node;
    view_field(view_field(node, 4)) = node;
    copy_view_cached_address_006813a0(node + 8u, address);
    view_field(context, 0x40) = view_field(context, 0x40) + 1u;
    view_field(entry, 0x34) = node;
}

void clear_view_client_reference(ViewAddress home) {
    const auto reference = view_field(home);
    if (reference == 0) return;
    delete_view_reference(reference);
    view_field(home) = 0;
}

// 006561C0 / 00656260. The event at +0x08 is an embedded handle owner.
void construct_view_timer_worker_base_006561c0(ViewAddress self) {
    view_field(self, 8) = nr::platform::ptr_to_u32(game_view_worker_event_table_006fcb24);
    view_field(self, 0x0c) = nr::platform::ptr_to_u32(CreateEventA(nullptr, FALSE, FALSE, nullptr));
    view_field(self) = nr::platform::ptr_to_u32(game_view_worker_base_table_006fcb9c);
    view_field<std::uint8_t>(self, 4) = 1;
    view_field<std::uint8_t>(self, 5) = 0;
    view_field<std::uint8_t>(self, 6) = 0;
    view_field(self, 0x10) = 2;
}

void destroy_view_timer_worker_base_00656260(ViewAddress self) {
    view_field(self) = nr::platform::ptr_to_u32(game_view_worker_base_table_006fcb9c);
    const auto event = view_field(self, 0x0c);
    view_field(self, 8) = nr::platform::ptr_to_u32(game_view_worker_event_table_006fcb24);
    CloseHandle(reinterpret_cast<HANDLE>(event));
}

void clear_view_timer_bucket(ViewAddress tree) {
    const auto head = view_field(tree, 4);
    ViewWord output;
    erase_game_view_timer_range_0065a150(reinterpret_cast<void*>(tree), nullptr, &output,
        view_field(head), head);
}

void destroy_view_timer_bucket_0064d840(ViewAddress tree) {
    clear_view_timer_bucket(tree);
    free_view_tree_sentinels(tree);
}

void cancel_view_timer_bucket(ViewAddress tree) {
    for (auto node = view_field(view_field(tree, 4)); node != view_field(tree, 4);
         advance_game_view_timer_iterator_0065a200(&node, nullptr)) {
        auto* const timer = reinterpret_cast<void*>(view_field(node, 0x10));
        unlink_game_view_timer_0064c360(timer, nullptr, 0);
        cancel_game_view_timer_0064c3e0(timer, nullptr, 1);
    }
}

// Main 0064D9F0. Detach and cancel both buckets before releasing their references.
void stop_view_timer_0064d9f0(ViewAddress self) {
    ViewLockScope lock(self + 0x1cu);
    cancel_view_timer_bucket(self + 0x34u);
    cancel_view_timer_bucket(self + 0x48u);
    clear_view_timer_bucket(self + 0x34u);
    clear_view_timer_bucket(self + 0x48u);
    view_field(self, 0x5c) = 0;
}
}

// Main 0067C650. The context is retained after all the base/member defaults are installed.
void* __fastcall construct_game_view_client_base_0067c650(void* receiver, void*, void* context) {
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    construct_view_client_transport_0067c230(receiver);
    ViewCleanup transport{[receiver] { destroy_view_client_transport_0066acd0(receiver); }};
    const auto reference = nr::platform::ptr_to_u32(context);
    view_field<std::uint8_t>(self, 0xa4) = static_cast<std::uint8_t>(reference);
    initialize_view_list(self + 0xa4u, 0x30);
    ViewCleanup list{[self] { destroy_view_client_base_list<false>(self + 0xa4u); }};
    view_field(self, 0xb4) = 0;
    ViewCleanup pending{[self] { release_view_client_reference(self + 0xb4u); }};
    view_field(self, 0xb8) = 0;
    ViewCleanup ready{[self] { release_view_client_reference(self + 0xb8u); }};
    construct_game_view_address_00638770(reinterpret_cast<void*>(self + 0xc0u), nullptr);
    ViewCleanup text{[self] { destroy_view_client_base_string(self); }};
    view_field(self, 0xf8) = 0;
    ViewCleanup retained_context{[self] { release_view_client_reference(self + 0xf8u); }};
    view_field(self, 0xfc) = 0;
    ViewCleanup first_reference{[self] { release_view_client_reference(self + 0xfcu); }};
    view_field(self, 0x100) = 0;
    ViewCleanup second_reference{[self] { release_view_client_reference(self + 0x100u); }};
    view_field(self) = nr::platform::ptr_to_u32(game_view_client_base_table_006fcdb4);
    view_field(self, 0x98) = 20000;
    view_field(self, 0x9c) = 20000;
    view_field(self, 0xa0) = 20000;
    view_field(self, 0xec) = 0x186a4;
    view_field(self, 0xf4) = 0x186a4;
    view_field<std::uint8_t>(self, 0x94) = 4;
    view_field(self, 0x90) = 0;
    view_field<std::uint8_t>(self, 0xe8) = 1;
    view_field<std::uint8_t>(self, 0xf0) = 0;
    view_field<std::uint8_t>(self, 0xe9) = 1;
    replace_view_client_reference(self + 0xf8u, reference);
    second_reference.armed = false;
    first_reference.armed = false;
    retained_context.armed = false;
    text.armed = false;
    ready.armed = false;
    pending.armed = false;
    list.armed = false;
    transport.armed = false;
    return receiver;
}

// Main 0067C7F0. The stream at +0x104 is owned by the derived client.
void __fastcall destroy_game_view_client_base_0067c7f0(void* receiver, void*) {
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    view_field(self) = nr::platform::ptr_to_u32(game_view_client_base_table_006fcdb4);
    ViewCleanup transport{[receiver] { destroy_view_client_transport_0066acd0(receiver); }};
    ViewCleanup list{[self] { destroy_view_client_base_list<false>(self + 0xa4u); }};
    ViewCleanup pending{[self] { release_view_client_reference(self + 0xb4u); }};
    ViewCleanup ready{[self] { release_view_client_reference(self + 0xb8u); }};
    ViewCleanup text{[self] { destroy_view_client_base_string(self); }};
    ViewCleanup context{[self] { release_view_client_reference(self + 0xf8u); }};
    ViewCleanup first_reference{[self] { release_view_client_reference(self + 0xfcu); }};
    release_view_client_reference(self + 0x100u);
    first_reference.armed = false;
    release_view_client_reference(self + 0xfcu);
    context.armed = false;
    release_view_client_reference(self + 0xf8u);
    text.armed = false;
    destroy_view_client_base_string(self);
    ready.armed = false;
    release_view_client_reference(self + 0xb8u);
    pending.armed = false;
    release_view_client_reference(self + 0xb4u);
    list.armed = false;
    destroy_view_client_base_list<true>(self + 0xa4u);
}

// 0067DAA0: Cancel registered operations first, then requeue the endpoint
// when needed and drop the connection/authentication references in order.
void __fastcall finish_game_view_client_0067daa0(void* receiver, void*) {
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    cancel_game_view_client_transport_0064d6f0(receiver, nullptr);
    const auto status = view_field(self, 0x34);
    if (status != 0 && (status == 0x186a1 || view_field<std::uint8_t>(self, 0x39) != 0)) {
        const auto context = view_field(self, 0xf8);
        if (context != 0) requeue_view_cached_address_0067bdc0(context, self + 0xc0u);
    }
    const auto connection = view_field(self, 0x88);
    if (connection != 0 && (view_field<std::uint8_t>(self, 0xe9) != 0 ||
        view_field(self, 0x34) != 0 || view_field<std::uint8_t>(self, 0x39) != 0)) {
        close_game_view_connection_00636ce0(reinterpret_cast<void*>(connection), nullptr);
        clear_view_client_reference(self + 0x88u);
    }
    clear_view_client_reference(self + 0xb4u);
}

std::uint32_t __fastcall game_view_client_default_handshake_0067c700(void*, void*) { return 0x186dc; }
std::uint32_t __fastcall game_view_client_default_reply_0067c710(void*, void*) { return 0; }
void __fastcall game_view_client_default_cleanup_0062c9b0(void*, void*) {}

// Main 00647220. Publish the new stream only after every subobject is initialized.
void __fastcall initialize_game_view_client_00647220(void* receiver, void*) {
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    view_field<std::uint8_t>(self, 0x94) = 4;
    const auto stream = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(0x54));
    if (stream != 0) {
        ViewCleanup storage{[stream] { free_view_storage(stream); }};
        view_field(stream, 4) = 0;
        view_field(stream) = nr::platform::ptr_to_u32(network::protocol_stream_view_006fc674);
        ViewValueBaseScope base{reinterpret_cast<void*>(stream)};
        network::lower_protocol_0062e820(reinterpret_cast<void*>(stream + 0x0cu), nullptr, 0);
        ViewCleanup text{[stream] {
            network::lower_protocol_0062e820(reinterpret_cast<void*>(stream + 0x0cu), nullptr, 1);
        }};
        initialize_view_tree(stream + 0x1cu, 0x20, 0x1c, 0);
        ViewCleanup text_tree{[stream] { destroy_view_client_stream_text_tree_00645250(stream + 0x1cu); }};
        initialize_view_list(stream + 0x30u, 0x0c);
        ViewCleanup list{[stream] {
            destroy_game_view_record_list_0062d9c0(reinterpret_cast<void*>(stream + 0x30u), nullptr);
        }};
        initialize_view_tree(stream + 0x3cu, 0x2c, 0x28, 0);
        view_field(stream) = nr::platform::ptr_to_u32(game_view_client_stream_table_006fc980);
        view_field(stream, 8) = 0x06020837;
        list.armed = false;
        text_tree.armed = false;
        text.armed = false;
        base.armed = false;
        storage.armed = false;
    }
    replace_view_client_reference(self + 0x104u, stream);
}

__declspec(noinline) void* __fastcall delete_game_view_client_stream_00645230(void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    destroy_view_client_stream_00645100(receiver);
    if ((*reinterpret_cast<volatile std::uint8_t*>(homes + 1) & 1u) != 0)
        menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

__declspec(noinline) void* __fastcall delete_game_view_client_base_0067c720(void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    destroy_game_view_client_base_0067c7f0(receiver, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(homes + 1) & 1u) != 0)
        menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

__declspec(noinline) void* __fastcall delete_game_view_client_transport_0067c310(
    void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    destroy_view_client_transport_0066acd0(receiver);
    if ((*reinterpret_cast<volatile std::uint8_t*>(homes + 1) & 1u) != 0)
        menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

__declspec(noinline) void* __fastcall delete_game_view_client_006473b0(void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    {
        ViewClientBaseScope base{receiver};
        release_view_client_reference(reinterpret_cast<ViewAddress>(receiver) + 0x104u);
    }
    if ((*reinterpret_cast<volatile std::uint8_t*>(homes + 1) & 1u) != 0)
        menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

// Main 0064D700. Both timer trees own separate head and nil nodes.
void* __fastcall construct_game_view_timer_0064d700(void* receiver, void*) {
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    construct_view_timer_worker_base_006561c0(self);
    ViewCleanup worker{[self] { destroy_view_timer_worker_base_00656260(self); }};
    view_field(self) = nr::platform::ptr_to_u32(game_view_timer_worker_base_table_006fc89c);
    InitializeCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(self + 0x1cu));
    ViewDeleteSectionScope section{self + 0x1cu};
    initialize_view_tree(self + 0x34u, sizeof(ViewTimerNode), offsetof(ViewTimerNode, color), 1);
    ViewCleanup current{[self] { destroy_view_timer_bucket_0064d840(self + 0x34u); }};
    initialize_view_tree(self + 0x48u, sizeof(ViewTimerNode), offsetof(ViewTimerNode, color), 1);
    view_field(self) = nr::platform::ptr_to_u32(game_view_timer_worker_table_006fcb38);
    view_field(self, 0x5c) = 0;
    current.armed = false;
    section.armed = false;
    worker.armed = false;
    return receiver;
}

// Main 0064D910. Stop under the lock; free the overflow tree before the current tree.
void __fastcall destroy_game_view_timer_0064d910(void* receiver, void*) {
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    view_field(self) = nr::platform::ptr_to_u32(game_view_timer_worker_table_006fcb38);
    ViewCleanup worker{[self] { destroy_view_timer_worker_base_00656260(self); }};
    ViewDeleteSectionScope section{self + 0x1cu};
    ViewCleanup current{[self] { destroy_view_timer_bucket_0064d840(self + 0x34u); }};
    ViewCleanup overflow{[self] { destroy_view_timer_bucket_0064d840(self + 0x48u); }};
    stop_view_timer_0064d9f0(self);
}

__declspec(noinline) void* __fastcall delete_game_view_timer_0064d820(void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    destroy_game_view_timer_0064d910(receiver, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(homes + 1) & 1u) != 0)
        menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

__declspec(noinline) void* __fastcall delete_game_view_worker_event_0064c9d0(
    void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    const auto event = view_field(self, 4);
    view_field(self) = nr::platform::ptr_to_u32(game_view_worker_event_table_006fcb24);
    CloseHandle(reinterpret_cast<HANDLE>(event));
    if ((*reinterpret_cast<volatile std::uint8_t*>(homes + 1) & 1u) != 0)
        menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

void __fastcall run_game_view_timer_worker_0064dde0(void* receiver, void*) {
    auto* const timer = static_cast<GameViewTimer*>(receiver);
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    view_field(self, 0x5c) = GetTickCount();
    for (;;) {
        const auto remaining = timer->remaining_0064dd90();
        WaitForSingleObjectEx(reinterpret_cast<HANDLE>(view_field(self, 0x0c)), remaining, TRUE);
        if (view_field<std::uint8_t>(self, 4) != 0) return;
        timer->advance_0064dc20();
    }
}

namespace {
#ifdef _WIN32
// Main 00657400: resolve the original 32-bit DbgHelp exports in order.
struct ViewWorkerSymbols {
    HMODULE library;
    decltype(&StackWalk) walk;
    decltype(&SymLoadModule) load_module;
    decltype(&SymSetOptions) set_options;
    decltype(&SymGetOptions) get_options;
    decltype(&SymInitialize) initialize;
    decltype(&SymFunctionTableAccess) function_table;
    decltype(&SymGetModuleInfo) module_info;
    decltype(&SymUnDName) undecorate_symbol;
    decltype(&UnDecorateSymbolName) undecorate_name;
    decltype(&SymGetSymFromAddr) symbol_from_address;
};

ViewWorkerSymbols view_worker_symbols;
std::uint8_t view_worker_symbols_guard_00f9ce68;
volatile std::uint8_t view_worker_symbols_cached_00f9cf2c;
std::uint8_t view_worker_symbols_available_00f9cf2d;

void __cdecl release_view_worker_symbols_00657530() {
    if (view_worker_symbols.library != nullptr) FreeLibrary(view_worker_symbols.library);
}

template<class Entry>
bool load_view_worker_symbol(Entry& entry, const char* name) {
    entry = reinterpret_cast<Entry>(GetProcAddress(view_worker_symbols.library, name));
    return entry != nullptr;
}

bool load_view_worker_symbols_00657400() {
    auto& symbols = view_worker_symbols;
    if ((view_worker_symbols_guard_00f9ce68 & 1u) == 0) {
        view_worker_symbols_guard_00f9ce68 |= 1u;
        symbols.library = nullptr;
        register_exit_006c4f40(release_view_worker_symbols_00657530);
    }
    symbols.library = LoadLibraryA("DbgHelp.dll");
    return symbols.library != nullptr &&
        load_view_worker_symbol(symbols.walk, "StackWalk") &&
        load_view_worker_symbol(symbols.load_module, "SymLoadModule") &&
        load_view_worker_symbol(symbols.set_options, "SymSetOptions") &&
        load_view_worker_symbol(symbols.get_options, "SymGetOptions") &&
        load_view_worker_symbol(symbols.initialize, "SymInitialize") &&
        load_view_worker_symbol(symbols.function_table, "SymFunctionTableAccess") &&
        load_view_worker_symbol(symbols.module_info, "SymGetModuleInfo") &&
        load_view_worker_symbol(symbols.undecorate_symbol, "SymUnDName") &&
        load_view_worker_symbol(symbols.undecorate_name, "UnDecorateSymbolName") &&
        load_view_worker_symbol(symbols.symbol_from_address, "SymGetSymFromAddr");
}

bool view_worker_symbols_ready_006573e0() {
    if (view_worker_symbols_cached_00f9cf2c == 0)
        view_worker_symbols_available_00f9cf2d = load_view_worker_symbols_00657400();
    return view_worker_symbols_available_00f9cf2d != 0;
}

DWORD CALLBACK view_worker_module_base_00657550(HANDLE process, DWORD address) {
    IMAGEHLP_MODULE module;
    NR_ASSERT_LAYOUT_32((sizeof(module) == 0x23c), "");
    module.SizeOfStruct = sizeof(module);
    if (view_worker_symbols.module_info(process, address, &module)) return module.BaseOfImage;

    MEMORY_BASIC_INFORMATION region;
    NR_ASSERT_LAYOUT_32((sizeof(region) == 0x1c), "");
    if (!VirtualQueryEx(process, reinterpret_cast<void*>(address), &region, sizeof(region))) return 0;
    char path[MAX_PATH]{};
    const auto base = reinterpret_cast<DWORD>(region.AllocationBase);
    const auto found = GetModuleFileNameA(static_cast<HMODULE>(region.AllocationBase), path, sizeof(path));
    if (!view_worker_symbols.load_module(process, nullptr, found ? path : nullptr, nullptr, base, 0))
        GetLastError();
    return base;
}

struct ViewWorkerSymbolText {
    DWORD address;
    DWORD displacement;
    char module[0x1000];
    char symbol[0x1000];
};

void describe_view_worker_address_00657610(HANDLE process, DWORD address, ViewWorkerSymbolText& text) {
    crt_fill_006d5d40(&text, 0, sizeof(text));
    IMAGEHLP_MODULE module;
    module.SizeOfStruct = sizeof(module);
    if (view_worker_symbols.module_info(process, address, &module)) {
        const char* basename = find_last_character_006c5b20(module.ImageName, '\\');
        lstrcpynA(text.module, basename ? basename + 1 : module.ImageName, sizeof(text.module));
        lstrcatA(text.module, "! ");
    } else {
        lstrcpyA(text.module, "<no module>");
    }

    struct {
        IMAGEHLP_SYMBOL record;
        char name_tail[0x1000];
    } buffer;
    NR_ASSERT_LAYOUT_32((sizeof(IMAGEHLP_SYMBOL) == 0x18 && offsetof(IMAGEHLP_SYMBOL, Name) == 0x14), "");
    char undecorated[0x1000];
    char displaced[0x1000];
    const char* name;
    buffer.record.SizeOfStruct = sizeof(buffer.record);
    buffer.record.Address = address;
    buffer.record.MaxNameLength = 0xfff;
    if (view_worker_symbols.symbol_from_address(process, address, &text.displacement, &buffer.record)) {
        name = reinterpret_cast<const char*>(&buffer) + offsetof(IMAGEHLP_SYMBOL, Name);
        if (view_worker_symbols.undecorate_name(name, undecorated, sizeof(undecorated), 0x82) ||
            view_worker_symbols.undecorate_symbol(&buffer.record, undecorated, sizeof(undecorated)))
            name = undecorated;
        if (text.displacement != 0) {
            wsprintfA(displaced, "%s + %d bytes", name, text.displacement);
            name = displaced;
        }
    } else {
        name = "<no symbol>";
    }
    lstrcpynA(text.symbol, name, sizeof(text.symbol));
}

// Main 006C74C4: preserve the recovered CRT's stream locks and format parser.
void __cdecl print_view_worker_report_006c74c4(CrtStream* stream, const char* format, ...) {
    crt_lock_stream_006c7c8c(stream);
    const auto temporary = crt_begin_temporary_buffer_006d2bcf(stream);
    va_list arguments;
    va_start(arguments, format);
    crt_format_stream_006cc5c4(stream, format, arguments);
    va_end(arguments);
    crt_end_temporary_buffer_006d2c5c(temporary, stream);
    crt_unlock_stream_006c7cde(stream);
}

void write_view_worker_stack_00656fe0(EXCEPTION_POINTERS* exception) {
    const auto configuration = reinterpret_cast<ViewAddress>(menus::diagnostic_configuration_00656fa0());
    if (view_field(configuration, 8) == 0) return;
    const auto* const path = reinterpret_cast<const char*>(view_field(configuration, 4));
    auto* const report = crt_open_stream_006c8b4d(path ? path : "", "a+");
    if (report == nullptr) return;
    ViewCleanup close_report{[report] { crt_close_stream_006c8c99(report); }};
    const auto time = static_cast<std::int32_t>(network::worker_clock_006c5825(nullptr));
    const auto calendar = reinterpret_cast<ViewWord>(menus::lap_class_crt_localtime_wrapper_006c56c5(&time));
    char line[1000];
    menus::lap_crt_strftime_006c9d14(reinterpret_cast<ViewWord>(line), sizeof(line),
        reinterpret_cast<ViewWord>("\n\n*** Begin WONDebug StackTrace %c ***\n"), calendar);
    print_view_worker_report_006c74c4(report, line);

    const bool symbols_ready = view_worker_symbols_ready_006573e0();
    DWORD* addresses = nullptr;
    ViewCleanup free_addresses{[&addresses] { menus::delete_no_track_object_00401cf0(addresses); }};
    free_addresses.armed = symbols_ready;
    if (!symbols_ready) {
        print_view_worker_report_006c74c4(report, "Unable to load DbgHelp.dll functions.\n");
    } else {
        const auto process = GetCurrentProcess();
        unsigned count = 0;
        if (view_worker_symbols.initialize(process, nullptr, FALSE)) {
            view_worker_symbols.set_options(view_worker_symbols.get_options() & ~SYMOPT_UNDNAME);
            const auto thread = GetCurrentThread();
            CONTEXT current;
            CONTEXT* context;
            if (exception != nullptr) {
                context = exception->ContextRecord;
            } else {
                current.ContextFlags = CONTEXT_FULL;
                if (!GetThreadContext(thread, &current)) return;
                context = &current;
            }
            STACKFRAME frame{};
            frame.AddrPC.Offset = context->Eip;
            frame.AddrFrame.Offset = context->Ebp;
            frame.AddrStack.Offset = context->Esp;
            frame.AddrPC.Mode = frame.AddrFrame.Mode = frame.AddrStack.Mode = AddrModeFlat;
            unsigned capacity = 0;
            // The stock in-process walk passes the process pseudo-handle twice.
            while (view_worker_symbols.walk(IMAGE_FILE_MACHINE_I386, process, process, &frame, context,
                nullptr, view_worker_symbols.function_table, view_worker_module_base_00657550, nullptr)) {
                if (count == capacity) {
                    capacity = capacity != 0 ? capacity * 2 : 1;
                    auto* const next = static_cast<DWORD*>(menus::allocate_no_track_object_00401d10(
                        capacity * sizeof(DWORD)));
                    if (next != nullptr && count != 0)
                        crt_move_006c5390(next, addresses, count * sizeof(DWORD));
                    menus::delete_no_track_object_00401cf0(addresses);
                    addresses = next;
                }
                addresses[count++] = frame.AddrPC.Offset;
                if (count == 0x400) break;
            }
        } else {
            wsprintfA(line, "AfxDumpStack Error: IMAGEHLP.DLL wasn't found. GetLastError() returned 0x%8.8X\n",
                GetLastError());
            print_view_worker_report_006c74c4(report, line);
        }
        for (unsigned i = 0; i != count; ++i) {
            wsprintfA(line, "%8.8X: ", addresses[i]);
            print_view_worker_report_006c74c4(report, line);
            ViewWorkerSymbolText text;
            describe_view_worker_address_00657610(process, addresses[i], text);
            print_view_worker_report_006c74c4(report, text.module);
            print_view_worker_report_006c74c4(report, text.symbol);
            print_view_worker_report_006c74c4(report, "\n");
        }
    }
    menus::lap_crt_strftime_006c9d14(reinterpret_cast<ViewWord>(line), sizeof(line),
        reinterpret_cast<ViewWord>("*** End WONDebug StackTrace %c ***\n"), calendar);
    print_view_worker_report_006c74c4(report, line);
}
#else
void write_view_worker_stack_00656fe0(EXCEPTION_POINTERS*) {}
#endif

int __cdecl filter_view_worker_fault_00656fd0(EXCEPTION_POINTERS* exception) {
    write_view_worker_stack_00656fe0(exception);
    return EXCEPTION_CONTINUE_SEARCH;
}

template<class Function>
Function view_worker_slot(ViewAddress self, ViewWord offset) {
    return reinterpret_cast<Function>(view_field(view_field(self), offset));
}

DWORD WINAPI view_worker_entry_006591f0(void* receiver) {
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    view_field(self, 0x18) = GetCurrentThreadId();
    view_worker_slot<void (__thiscall*)(void*)>(self, 0x10)(receiver);
    view_field<std::uint8_t>(self, 5) = 0;
    if (view_field<std::uint8_t>(self, 6) != 0)
        view_worker_slot<void* (__thiscall*)(void*, ViewWord)>(self, 0x14)(receiver, 1);
    return 0;
}

// Main's _beginthreadex variant uses the game's CRT TLS/hooks and leaves
// the handle owned by the caller. 006C737B closes its handle on thread exit.
DWORD WINAPI view_worker_crt_entry_006ca949(void* argument) {
    auto* const data = static_cast<CrtThreadData*>(argument);
    if (!TlsSetValue(crt_tls_index_0075d74c, data)) crt_message_exit_006c6708(16);
    data->thread_id = GetCurrentThreadId();
    if (crt_thread_begin_hook_0075cb9c != nullptr) crt_thread_begin_hook_0075cb9c();

    const auto callback = reinterpret_cast<LPTHREAD_START_ROUTINE>(nr::platform::ptr_to_u32(data->callback));
    const auto result = callback(data->callback_argument);
    if (crt_thread_end_hook_0075cba0 != nullptr) crt_thread_end_hook_0075cba0();
    auto* const thread_data = get_thread_data_006cfaf9();
    if (thread_data == nullptr) crt_message_exit_006c6708(16);
    free_thread_data_006cfb60(thread_data);
    ExitThread(result);
    return 0;
}

HANDLE __cdecl begin_view_worker_thread_006ca8de(LPSECURITY_ATTRIBUTES security, DWORD stack_size,
    LPTHREAD_START_ROUTINE callback, void* receiver, DWORD flags, DWORD* id) {
    auto* const data = static_cast<CrtThreadData*>(crt_callocate_006d2a92(1, sizeof(CrtThreadData)));
    DWORD error = 0;
    if (data != nullptr) {
        initialize_thread_data_006cfae6(data);
        data->handle = INVALID_HANDLE_VALUE;
        data->callback = reinterpret_cast<ThreadCallback>(nr::platform::ptr_to_u32(callback));
        data->callback_argument = receiver;
        const auto handle = CreateThread(security, stack_size, view_worker_crt_entry_006ca949, data, flags, id);
        if (handle != nullptr) return handle;
        error = GetLastError();
    }
    crt_free_006c6751(data);
    if (error != 0) map_thread_error_006d0513(error);
    return nullptr;
}

ViewWord __fastcall start_view_worker_00659280(void* receiver, void*) {
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    const DWORD flags = view_field(self, 0x10) == 2 ? 0 : CREATE_SUSPENDED;
    DWORD id;
    const auto thread = begin_view_worker_thread_006ca8de(nullptr, 0, view_worker_entry_006591f0,
        receiver, flags, &id);
    view_field(self, 0x14) = nr::platform::ptr_to_u32(thread);
    if (flags == 0) return nr::platform::ptr_to_u32(thread);
    view_worker_slot<BOOL (__thiscall*)(void*)>(self, 0x0c)(receiver);
    return ResumeThread(reinterpret_cast<HANDLE>(view_field(self, 0x14)));
}

DWORD __fastcall join_view_worker_006592d0(void* receiver, void*) {
    return static_cast<menus::WorkerHandleView*>(receiver)->join_006592d0();
}

std::uint8_t __fastcall is_view_worker_current_thread_006592e0(void* receiver, void*) {
    const auto id = GetCurrentThreadId();
    return id == view_field(reinterpret_cast<ViewAddress>(receiver), 0x18);
}

BOOL __fastcall configure_view_worker_00659300(void* receiver, void*) {
    const auto self = reinterpret_cast<ViewAddress>(receiver);
    const auto setting = view_field(self, 0x10);
    constexpr int priorities[]{THREAD_PRIORITY_HIGHEST, THREAD_PRIORITY_ABOVE_NORMAL,
        THREAD_PRIORITY_NORMAL, THREAD_PRIORITY_BELOW_NORMAL, THREAD_PRIORITY_LOWEST};
    const int priority = setting < sizeof(priorities) / sizeof(priorities[0]) ? priorities[setting] : 0;
    return SetThreadPriority(reinterpret_cast<HANDLE>(view_field(self, 0x14)), priority);
}

__declspec(noinline) void* __fastcall delete_view_timer_worker_base_0063d280(
    void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    destroy_view_timer_worker_base_00656260(reinterpret_cast<ViewAddress>(receiver));
    if ((*reinterpret_cast<volatile std::uint8_t*>(homes + 1) & 1u) != 0)
        menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

void __fastcall clear_view_worker_running_00656200(void* receiver, void*) {
    view_field<std::uint8_t>(reinterpret_cast<ViewAddress>(receiver), 5) = 0;
}

// These base virtuals are bare RET, XOR AL,AL; RET, and bare RET in Main.
void __fastcall wait_view_worker_base_00656210(void*, void*) {}
std::uint8_t __fastcall on_view_worker_base_thread_00656220(void*, void*) { return 0; }
void __fastcall configure_view_worker_base_00656230(void*, void*) {}

__declspec(noinline) void* __fastcall delete_view_worker_base_00656240(
    void* receiver, void*, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    destroy_view_timer_worker_base_00656260(reinterpret_cast<ViewAddress>(receiver));
    if ((*reinterpret_cast<volatile std::uint8_t*>(homes + 1) & 1u) != 0)
        menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

BOOL __fastcall signal_view_worker_stop_006562d0(void* receiver, void*) {
    return static_cast<menus::EventHandleView*>(receiver)->signal_stop_006562d0();
}
}

void* const game_view_client_stream_table_006fc980[1]{
    reinterpret_cast<void*>(delete_game_view_client_stream_00645230),
};

void* const game_view_client_transport_table_006fcda0[4]{
    reinterpret_cast<void*>(delete_game_view_client_transport_0067c310),
    reinterpret_cast<void*>(notify_view_client_transport_0064c1c0),
    reinterpret_cast<void*>(cancel_game_view_client_transport_0064d6f0),
    reinterpret_cast<void*>(accept_view_client_transport_0067c300),
};

void* const game_view_worker_event_table_006fcb24[1]{
    reinterpret_cast<void*>(delete_game_view_worker_event_0064c9d0),
};

void* const game_view_worker_base_table_006fcb9c[7]{
    reinterpret_cast<void*>(clear_view_worker_running_00656200),
    reinterpret_cast<void*>(wait_view_worker_base_00656210),
    reinterpret_cast<void*>(on_view_worker_base_thread_00656220),
    reinterpret_cast<void*>(configure_view_worker_base_00656230),
    reinterpret_cast<void*>(menus::pure_call_006c4ac0),
    reinterpret_cast<void*>(delete_view_worker_base_00656240),
    reinterpret_cast<void*>(signal_view_worker_stop_006562d0),
};

void* const game_view_timer_worker_base_table_006fc89c[7]{
    reinterpret_cast<void*>(start_view_worker_00659280),
    reinterpret_cast<void*>(join_view_worker_006592d0),
    reinterpret_cast<void*>(is_view_worker_current_thread_006592e0),
    reinterpret_cast<void*>(configure_view_worker_00659300),
    reinterpret_cast<void*>(menus::pure_call_006c4ac0),
    reinterpret_cast<void*>(delete_view_timer_worker_base_0063d280),
    reinterpret_cast<void*>(signal_view_worker_stop_006562d0),
};

void* const game_view_timer_worker_table_006fcb38[7]{
    reinterpret_cast<void*>(start_view_worker_00659280),
    reinterpret_cast<void*>(join_view_worker_006592d0),
    reinterpret_cast<void*>(is_view_worker_current_thread_006592e0),
    reinterpret_cast<void*>(configure_view_worker_00659300),
    reinterpret_cast<void*>(run_game_view_timer_worker_0064dde0),
    reinterpret_cast<void*>(delete_game_view_timer_0064d820),
    reinterpret_cast<void*>(signal_view_worker_stop_006562d0),
};

// Main 006C86EC: CRT __RTDynamicCast.
extern "C" void* __cdecl __RTDynamicCast(void*, long, void*, void*, int);
void* __cdecl game_view_dynamic_cast_006c86ec(
    void* inptr, int vfdelta, const void* src_type, const void* target_type,
    int is_reference) {
    return __RTDynamicCast(inptr, vfdelta, const_cast<void*>(src_type),
                           const_cast<void*>(target_type), is_reference);
}

// Main 00636CE0..00636D54, 117 bytes: invokes optional close callback, locks
// connection, calls virtual close (slot 2), and closes the underlying socket.
void __fastcall close_game_view_connection_00636ce0(void* object, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(object);
    if (auto* callback = view_field<void(__cdecl*)(void*)>(self, 0x6c))
        callback(object);
    ViewLockScope lock(self + 8u);
    invoke_view_method(self, 8u);
    close_game_view_socket_00636c20(object, nullptr);
}

// Main 0064C4C0..0064C568, 169 bytes: transitions a socket operation to pending
// completion (100000) if not already completed, then completes the timer.
void __fastcall finish_game_view_socket_operation_0064c4c0(
    void* object, void*, std::uint32_t status) {
    const auto self = reinterpret_cast<std::uintptr_t>(object);
    if (view_field(self, 0x34) != 100000u) {
        ViewLockScope lock(self + 8u);
        if (view_field<std::uint8_t>(self, 0x38) != 0)
            return;
        view_field(self, 0x34) = 100000u;
        view_field<std::uint8_t>(self, 0x39) = 0;
        lock.release();
    }
    complete_game_view_timer_0064c420(object, nullptr, status);
}

// Main 00624780..006248D9, 346 bytes: initializes game server view state,
// releases any pending model, parses the configured remote endpoint, and
// enables server discovery messages.
void __cdecl begin_game_server_view_00624780() {
    extern std::uint8_t main_zero_state_00761000[];
    auto* const endpoint_text =
        reinterpret_cast<const char*>(main_zero_state_00761000 + (0x00f9cdce - 0x00761000));
    initialize_task_signal_005f8f30(startup_log_signal_007566fc);
    const auto now = static_cast<ViewWord>(network::interrupt_count_005f7cd0());
    view_field(reinterpret_cast<std::uintptr_t>(game_view_discovery_deadline_00f99a70)) = now;
    *server_discovery_initial_00f9cd8d = 0;
    *game_view_connection_pending_00f9cd8f = 0;

    if (auto* pending = *reinterpret_cast<std::uint8_t* volatile*>(game_view_pending_model_00f78a59)) {
        if (InterlockedDecrement(reinterpret_cast<volatile LONG*>(pending + 4)) <= 0) {
            auto* const vtable = *reinterpret_cast<void** const*>(pending);
            using DeletingDtor = void(__thiscall*)(void*, std::uint32_t);
            reinterpret_cast<DeletingDtor>(vtable[0])(pending, 1);
        }
        *reinterpret_cast<void* volatile*>(game_view_pending_model_00f78a59) = nullptr;
    }

    struct LocalString {
        std::uint8_t allocator;
        std::uint8_t pad[3];
        char* data;
        std::uint32_t length;
        std::uint32_t capacity;
    } endpoint{};
    std::uint32_t len = 0;
    while (endpoint_text[len] != '\0')
        ++len;
    if ((reserve_native_string_00630f30(&endpoint, nullptr, len, 1) & 0xffu) != 0) {
        __movsb(reinterpret_cast<unsigned char*>(endpoint.data),
                reinterpret_cast<const unsigned char*>(endpoint_text),
                len);
        endpoint.length = len;
        endpoint.data[len] = '\0';
    }
    parse_game_view_endpoint_00638d80(game_view_remote_address_00f78970, nullptr, &endpoint);
    if (endpoint.data != nullptr) {
        auto* const header = reinterpret_cast<std::uint8_t*>(endpoint.data - 1);
        if (*header != 0)
            --(*header);
        else
            menus::delete_no_track_object_00401cf0(header);
    }

    __stosd(reinterpret_cast<unsigned long*>(game_view_pending_scratch_00f78998), 0, 0x30);
    *game_view_pending_active_00f78a58 = 0;
    *reinterpret_cast<volatile std::uint16_t*>(game_view_remote_port_00f78a5d) =
        *reinterpret_cast<const volatile std::uint16_t*>(game_view_default_port_00756698);
    *reinterpret_cast<volatile std::uint32_t*>(game_view_deadline_00f99a7c) = 0x7fffffffu;
    *reinterpret_cast<volatile std::uint32_t*>(
        reinterpret_cast<std::uintptr_t>(&game_view_interrupt_007566f4) + 4u) =
        static_cast<ViewWord>(network::interrupt_count_005f7cd0());
    *server_messages_enabled_00f9cd85 = 1;
}

// Main 0062D280: no-op async operation cleanup slot.
static void __fastcall game_view_async_noop_0062d280(void*, void*) {}

// Main 006371E0: virtual dispatch to slot 4 (+0x10).
static void __fastcall game_view_socket_op_dispatch_006371e0(void* object, void*) {
    invoke_view_method(reinterpret_cast<std::uintptr_t>(object), 0x10u);
}

// Main 0063A7C0: closes the socket connection at +0x54 and returns 0.
static std::uint32_t __fastcall game_view_close_op_execute_0063a7c0(void* object, void*) {
    auto* const conn = view_field<void*>(reinterpret_cast<std::uintptr_t>(object), 0x54);
    close_game_view_connection_00636ce0(conn, nullptr);
    return 0;
}

// Main 006371F0: default socket operation predicate returning 0.
static std::uint32_t __fastcall game_view_socket_op_zero_006371f0(void*, void*) {
    return 0;
}

// Main 006FC5FC: 2-slot vtable for game view completion callbacks.
void* const game_view_completion_table_006fc5fc[2]{
    reinterpret_cast<void*>(delete_game_view_callback_0062e010),
    reinterpret_cast<void*>(invoke_game_view_callback_0062dde0),
};

// Main 006FCB0C: 3-slot vtable for base async operations.
void* const game_view_async_operation_table_006fcb0c[3]{
    reinterpret_cast<void*>(delete_game_view_async_operation_0064c1d0),
    reinterpret_cast<void*>(notify_view_client_transport_0064c1c0),
    reinterpret_cast<void*>(game_view_async_noop_0062d280),
};

// Main 006FC7A4: 6-slot vtable for socket close operations.
void* const game_view_close_operation_table_006fc7a4[6]{
    reinterpret_cast<void*>(delete_game_view_close_operation_0063a7d0),
    reinterpret_cast<void*>(run_game_view_socket_operation_0063d1e0),
    reinterpret_cast<void*>(cleanup_game_view_socket_operation_0063d230),
    reinterpret_cast<void*>(game_view_socket_op_dispatch_006371e0),
    reinterpret_cast<void*>(game_view_close_op_execute_0063a7c0),
    reinterpret_cast<void*>(game_view_socket_op_zero_006371f0),
};

// Main 00637250: releases socket connection at +0x54 then destroys async base.
static void __fastcall destroy_game_view_socket_op_base_00637250(void* object, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(object);
    if (auto* conn = view_field<std::uint8_t*>(self, 0x54)) {
        if (InterlockedDecrement(reinterpret_cast<volatile LONG*>(conn + 4)) <= 0) {
            auto* const vtable = *reinterpret_cast<void** const*>(conn);
            using DeletingDtor = void(__thiscall*)(void*, std::uint32_t);
            reinterpret_cast<DeletingDtor>(vtable[0])(conn, 1);
        }
    }
    destroy_game_view_async_operation_0064c1f0(object, nullptr);
}

// Main 00637200: scalar deleting destructor for base socket operation.
static void* __fastcall delete_game_view_socket_op_base_00637200(
    void* object, void*, std::uint32_t flags) {
    destroy_game_view_socket_op_base_00637250(object, nullptr);
    if ((flags & 1u) != 0)
        menus::delete_no_track_object_00401cf0(object);
    return object;
}

// Main 006FC6B0: 6-slot vtable for base socket operations.
static void* const game_view_socket_op_base_table_006fc6b0[6]{
    reinterpret_cast<void*>(delete_game_view_socket_op_base_00637200),
    reinterpret_cast<void*>(run_game_view_socket_operation_0063d1e0),
    reinterpret_cast<void*>(cleanup_game_view_socket_operation_0063d230),
    reinterpret_cast<void*>(game_view_socket_op_dispatch_006371e0),
    reinterpret_cast<void*>(menus::pure_call_006c4ac0),
    reinterpret_cast<void*>(game_view_socket_op_zero_006371f0),
};

// Main 00637150..006371DE, 143 bytes: constructs base socket operation with
// ref-counted connection pointer at +0x54 and 3 completion slots at +0x48/+0x58.
void* __fastcall construct_game_view_socket_operation_00637150(
    void* object, void*, void* connection) {
    extern std::uint8_t main_zero_state_00761000[];
    const auto self = reinterpret_cast<std::uintptr_t>(object);
    construct_view_client_async_base_0064c170(object);
    view_field<std::uint8_t>(self, 0x44) = 0;
    if (connection != nullptr) {
        InterlockedIncrement(
            reinterpret_cast<volatile LONG*>(static_cast<std::uint8_t*>(connection) + 4));
    }
    view_field<void*>(self, 0x54) = connection;
    view_field(self, 0) = nr::platform::ptr_to_u32(game_view_socket_op_base_table_006fc6b0);
    view_field<std::uint8_t>(self, 0x3a) =
        main_zero_state_00761000[0x00f9cdf0 - 0x00761000];
    for (std::uint32_t i = 0; i < 3; ++i) {
        view_field<std::uint8_t>(self, 0x58 + i) = 0;
        view_field(self, 0x48 + i * 4u) = 0xffffffffu;
    }
    return object;
}

namespace {
struct GameViewRbNode {
    GameViewRbNode* left;
    GameViewRbNode* parent;
    GameViewRbNode* right;
};

struct GameViewRbTree {
    std::uint32_t allocator_or_pad;
    GameViewRbNode* head;
    GameViewRbNode* nil;
    std::uint32_t pad;
    std::uint32_t size;
};

GameViewRbNode* rb_next_node(GameViewRbNode* node, GameViewRbNode* nil) {
    if (node->right != nil) {
        node = node->right;
        while (node->left != nil)
            node = node->left;
        return node;
    }
    GameViewRbNode* parent = node->parent;
    while (node == parent->right) {
        node = parent;
        parent = parent->parent;
    }
    if (node->right != parent)
        node = parent;
    return node;
}

template <class DestroyPayload>
void rb_erase_subtree(GameViewRbNode* node, GameViewRbNode* nil,
                      DestroyPayload&& destroy_payload) {
    while (node != nil) {
        rb_erase_subtree(node->right, nil, destroy_payload);
        GameViewRbNode* const left = node->left;
        destroy_payload(reinterpret_cast<std::uint8_t*>(node) + 0x0c);
        menus::delete_no_track_object_00401cf0(node);
        node = left;
    }
}

template <class DestroyPayload>
void* erase_game_view_rb_range(void* tree_raw, void* out_raw,
                               std::uint32_t first_word,
                               std::uint32_t last_word,
                               DestroyPayload&& destroy_payload) {
    auto* const tree = static_cast<GameViewRbTree*>(tree_raw);
    auto* const head = tree->head;
    auto* const nil = tree->nil;
    auto* first = reinterpret_cast<GameViewRbNode*>(first_word);
    auto* const last = reinterpret_cast<GameViewRbNode*>(last_word);

    if (tree->size != 0 && first == head->left && last == head) {
        rb_erase_subtree(head->parent, nil, destroy_payload);
        tree->size = 0;
        head->parent = nil;
        head->left = head;
        head->right = head;
        *static_cast<GameViewRbNode**>(out_raw) = head->left;
        return out_raw;
    }

    while (first != last) {
        GameViewRbNode* const next = rb_next_node(first, nil);
        // Unlink and destroy single node from RB-tree.
        GameViewRbNode* target = first;
        GameViewRbNode* fix = nullptr;
        if (target->left == nil) {
            fix = target->right;
        } else if (target->right == nil) {
            fix = target->left;
        } else {
            target = next;
            fix = target->right;
        }
        if (target == first) {
            if (fix != nil)
                fix->parent = first->parent;
            if (head->parent == first)
                head->parent = fix;
            else if (first->parent->left == first)
                first->parent->left = fix;
            else
                first->parent->right = fix;
            if (head->left == first)
                head->left = (fix == nil) ? first->parent : fix;
            if (head->right == first)
                head->right = (fix == nil) ? first->parent : fix;
        } else {
            first->left->parent = target;
            target->left = first->left;
            if (target != first->right) {
                if (fix != nil)
                    fix->parent = target->parent;
                target->parent->left = fix;
                target->right = first->right;
                first->right->parent = target;
            }
            if (head->parent == first)
                head->parent = target;
            else if (first->parent->left == first)
                first->parent->left = target;
            else
                first->parent->right = target;
            target->parent = first->parent;
        }
        destroy_payload(reinterpret_cast<std::uint8_t*>(first) + 0x0c);
        menus::delete_no_track_object_00401cf0(first);
        if (tree->size > 0)
            --tree->size;
        first = next;
    }
    *static_cast<GameViewRbNode**>(out_raw) = first;
    return out_raw;
}
} // namespace

// Main 0062F940: erases cache RB-tree range releasing ref-counted value at +0x04.
void* __fastcall erase_game_view_cache_range_0062f940(
    void* tree, void*, void* out, std::uint32_t first, std::uint32_t last) {
    return erase_game_view_rb_range(tree, out, first, last, [](std::uint8_t* payload) {
        if (auto* p = *reinterpret_cast<std::uint8_t**>(payload + 4)) {
            if (InterlockedDecrement(reinterpret_cast<volatile LONG*>(p + 4)) <= 0) {
                auto* const vtable = *reinterpret_cast<void** const*>(p);
                using DeletingDtor = void(__thiscall*)(void*, std::uint32_t);
                reinterpret_cast<DeletingDtor>(vtable[0])(p, 1);
            }
        }
    });
}

// Main 00630270: erases POD cache RB-tree range.
void* __fastcall erase_game_view_cache_range_00630270(
    void* tree, void*, void* out, std::uint32_t first, std::uint32_t last) {
    return erase_game_view_rb_range(tree, out, first, last, [](std::uint8_t*) {});
}

// Main 00630660: erases POD cache RB-tree range.
void* __fastcall erase_game_view_cache_range_00630660(
    void* tree, void*, void* out, std::uint32_t first, std::uint32_t last) {
    return erase_game_view_rb_range(tree, out, first, last, [](std::uint8_t*) {});
}

// Main 00630A70: erases string-keyed cache RB-tree range.
void* __fastcall erase_game_view_cache_range_00630a70(
    void* tree, void*, void* out, std::uint32_t first, std::uint32_t last) {
    return erase_game_view_rb_range(tree, out, first, last, [](std::uint8_t* payload) {
        network::lower_protocol_0062e820(payload, nullptr, 1);
    });
}

extern std::uint8_t main_zero_state_00761000[];

namespace {
std::uint8_t* view_bss_base() {
    return main_zero_state_00761000;
}

template <class T = std::uint32_t>
volatile T& view_bss(std::uint32_t va) {
    return *reinterpret_cast<volatile T*>(view_bss_base() + (va - 0x00761000u));
}

void* view_bss_ptr(std::uint32_t va) {
    return view_bss_base() + (va - 0x00761000u);
}

void view_ref_release(std::uintptr_t obj) {
    if (obj != 0) {
        if (InterlockedDecrement(reinterpret_cast<volatile LONG*>(obj + 4u)) <= 0) {
            const auto vtable = view_field(obj);
            const auto dtor = view_field(vtable);
            reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(dtor)(
                reinterpret_cast<void*>(obj), 1u);
        }
    }
}

void view_ref_assign(std::uintptr_t slot_addr, std::uintptr_t incoming) {
    const auto previous = view_field(slot_addr);
    if (previous != incoming) {
        if (previous != 0) view_ref_release(previous);
        if (incoming != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(incoming + 4u));
        view_field(slot_addr) = static_cast<ViewWord>(incoming);
    }
}

void view_free_cow_string(std::uintptr_t str_addr) {
    const auto data = view_field(str_addr, 4u);
    if (data != 0) {
        auto* const ref = reinterpret_cast<volatile std::uint8_t*>(data - 1u);
        if (*ref == 0) {
            menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(data - 1u));
        } else {
            *ref = static_cast<std::uint8_t>(*ref - 1u);
        }
    }
    view_field(str_addr, 4u) = 0;
    view_field(str_addr, 8u) = 0;
    view_field(str_addr, 0xcu) = 0;
}

void view_free_cow_wstring(std::uintptr_t wstr_addr) {
    const auto data = view_field(wstr_addr, 4u);
    if (data != 0) {
        auto* const ref = reinterpret_cast<volatile std::uint8_t*>(data - 1u);
        if (*ref == 0) {
            menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(data - 2u));
        } else {
            *ref = static_cast<std::uint8_t>(*ref - 1u);
        }
    }
    view_field(wstr_addr, 4u) = 0;
    view_field(wstr_addr, 8u) = 0;
    view_field(wstr_addr, 0xcu) = 0;
}

// Main 0063B1C0 / 00640E20: destructor for OpCompletionWithParam (vtable 006FC78C).
void* __fastcall delete_game_view_param_completion_00640e20(
    void* receiver, void*, std::uint32_t flags) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_ref_release(view_field(self, 0xcu));
    view_field(self) = nr::platform::ptr_to_u32(network::protocol_stream_view_006fc674);
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

// Main 00640A40: invokes param completion callback(op, param) with owned references.
void __fastcall invoke_game_view_param_completion_00640a40(
    void* receiver, void*, void* op) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto param = view_field(self, 0xcu);
    if (param != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(param + 4u));
    const auto op_addr = reinterpret_cast<std::uintptr_t>(op);
    if (op_addr != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(op_addr + 4u));
    const auto fn = view_field(self, 8u);
    reinterpret_cast<void(__cdecl*)(void*, void*)>(fn)(op, reinterpret_cast<void*>(param));
    view_ref_release(op_addr);
}

static void* const game_view_param_completion_table_006fc78c[2]{
    reinterpret_cast<void*>(delete_game_view_param_completion_00640e20),
    reinterpret_cast<void*>(invoke_game_view_param_completion_00640a40),
};

std::uintptr_t allocate_game_view_param_completion(void* fn, std::uintptr_t param) {
    const auto item = reinterpret_cast<std::uintptr_t>(
        menus::allocate_no_track_object_00401d10(0x10));
    if (item == 0) return 0;
    view_field(item, 4u) = 0;
    view_field(item, 8u) = nr::platform::ptr_to_u32(fn);
    if (param != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(param + 4u));
    view_field(item, 0xcu) = static_cast<ViewWord>(param);
    view_field(item) = nr::platform::ptr_to_u32(game_view_param_completion_table_006fc78c);
    return item;
}

// Main 00641040: unlinks and destroys a socket queue list node.
void erase_game_view_socket_queue_node_00641040(std::uintptr_t list_addr, std::uintptr_t node) {
    const auto next = view_field(node);
    const auto prev = view_field(node, 4u);
    view_field(prev) = next;
    view_field(next, 4u) = prev;
    view_ref_release(view_field(node, 8u));
    menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(node));
    view_field(list_addr, 8u) = view_field(list_addr, 8u) - 1u;
}

// Main 00651670: reads 1/2/4 byte length prefix from protocol buffer reader.
std::int32_t read_game_view_protocol_length_00651670(void* reader, std::uint8_t width) {
    if (width == 1) return static_cast<std::int8_t>(network::read_protocol_byte_00651630(reader, nullptr));
    if (width == 2) return static_cast<std::int16_t>(network::read_protocol_word_00651640(reader, nullptr));
    if (width == 4) return static_cast<std::int32_t>(network::read_protocol_dword_00651650(reader, nullptr));
    return 0;
}

// Main 006516B0 / 006517D0: reads a length-prefixed ASCII string from protocol buffer reader.
void read_game_view_protocol_string_006517d0(void* reader, void* out_str, std::uint8_t width) {
    const auto length = static_cast<std::uint32_t>(read_game_view_protocol_length_00651670(reader, width));
    const auto str = reinterpret_cast<std::uintptr_t>(out_str);
    const auto old_len = view_field(str, 8u);
    if (old_len != 0) {
        const auto buf = view_field(str, 4u);
        if (buf != 0 && view_field<std::uint8_t>(buf - 1u) != 0) {
            reserve_native_string_00630f30(out_str, nullptr, old_len, 0);
        }
        const auto cur_buf = view_field(str, 4u);
        if (cur_buf != 0) view_field<std::uint8_t>(cur_buf - 1u) = 0;
        if (reserve_native_string_00630f30(out_str, nullptr, 0, 0) != 0) {
            const auto b = view_field(str, 4u);
            view_field(str, 8u) = 0;
            view_field<std::uint8_t>(b) = 0;
        }
    }
    const void* const raw = network::take_protocol_bytes_006514f0(reader, nullptr, length);
    if (length == 0) return;
    if (length > 0xfffffffdu) throw_native_string_length_006d9d10();
    const auto cur_buf = view_field(str, 4u);
    if ((cur_buf != 0 && view_field<std::uint8_t>(cur_buf - 1u) != 0) ||
        view_field(str, 0xcu) < length) {
        grow_native_string_006335d0(out_str, nullptr, length);
    }
    const auto dst = view_field(str, 4u);
    crt_move_006c5390(reinterpret_cast<void*>(dst), raw, length);
    view_field(str, 8u) = length;
    view_field<std::uint8_t>(dst + length) = 0;
}

// Main 006A0370: generates a random Blowfish key of length key_len (5..56) and initializes Blowfish.
std::uint8_t create_game_view_blowfish_key_006a0370(void* blowfish, std::int32_t key_len) {
    if (key_len < 5 || key_len > 56) return 0;
    std::uint8_t key_bytes[56]{};
    LARGE_INTEGER qpc{};
    QueryPerformanceCounter(&qpc);
    std::uint64_t state = static_cast<std::uint64_t>(qpc.QuadPart) ^
        (static_cast<std::uint64_t>(GetTickCount()) << 32) ^
        (static_cast<std::uint64_t>(GetCurrentProcessId()) << 16) ^
        static_cast<std::uint64_t>(GetCurrentThreadId());
    if (state == 0) state = 0x9e3779b97f4a7c15ull;
    for (std::int32_t i = 0; i < key_len; ++i) {
        state ^= state >> 12;
        state ^= state << 25;
        state ^= state >> 27;
        key_bytes[i] = static_cast<std::uint8_t>((state * 0x2545f4914f6cdd1dull) >> 56);
    }
    return static_cast<std::uint8_t>(network::lower_protocol_0069ee00(
        blowfish, nullptr, nr::platform::ptr_to_u32(key_bytes), static_cast<ViewWord>(key_len)));
}

// Main 0066A140: encrypts session key challenge response and writes output ByteBuffer.
std::uint32_t build_game_view_worker_challenge_0066a140(void* receiver, void* output_slot) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_field(self, 0x217cu) = 2;
    std::uint8_t outer_buf[0x1c]{};
    std::uint8_t inner_buf[0x1c]{};
    network::lower_protocol_00658c10(outer_buf, nullptr, view_field<std::uint8_t>(self, 0x2170u), 1);
    network::lower_protocol_00658e80(outer_buf, nullptr, 0xcbu);
    network::lower_protocol_00658e80(outer_buf, nullptr, 0x34u);
    network::lower_protocol_00658c10(inner_buf, nullptr, 0, 1);
    const auto peer_len = view_field(self, 0x211cu);
    network::lower_protocol_00658e70(inner_buf, nullptr, peer_len);
    const auto peer_ptr = view_field(self, 0x2118u);
    network::lower_protocol_00658db0(inner_buf, nullptr,
        peer_ptr != 0 ? peer_ptr : nr::platform::ptr_to_u32(network::worker_protocol_view_006fc618),
        peer_len);
    const auto secret_ptr = view_field(self, 0x1064u);
    const auto secret_len = view_field(self, 0x1068u);
    network::lower_protocol_00658db0(inner_buf, nullptr,
        secret_ptr != 0 ? secret_ptr : nr::platform::ptr_to_u32(network::worker_protocol_view_006fc618),
        secret_len);

    const auto inner_data = view_field(reinterpret_cast<std::uintptr_t>(inner_buf), 0x10u);
    const auto inner_size = view_field(reinterpret_cast<std::uintptr_t>(inner_buf), 0x0cu);
    const auto peer_cert = view_field(self, 0x2174u);
    ViewWord encrypted_buf = 0;
    network::lower_protocol_006a0bf0(reinterpret_cast<void*>(peer_cert + 0x20u), nullptr,
        nr::platform::ptr_to_u32(&encrypted_buf), inner_data, inner_size);
    if (encrypted_buf == 0) {
        network::lower_protocol_00658c60(inner_buf, nullptr);
        network::lower_protocol_00658c60(outer_buf, nullptr);
        return 0x186bfu;
    }
    const auto enc_len = view_field(encrypted_buf, 0x0cu);
    const auto enc_data = view_field(encrypted_buf, 0x08u);
    network::lower_protocol_00658e70(outer_buf, nullptr, static_cast<std::uint16_t>(enc_len));
    network::lower_protocol_00658db0(outer_buf, nullptr, enc_data, enc_len);
    ViewWord final_buf = 0;
    network::lower_protocol_00659070(outer_buf, nullptr, nr::platform::ptr_to_u32(&final_buf), 1);
    view_ref_assign(reinterpret_cast<std::uintptr_t>(output_slot), final_buf);
    view_ref_release(final_buf);
    view_ref_release(encrypted_buf);
    network::lower_protocol_00658c60(inner_buf, nullptr);
    network::lower_protocol_00658c60(outer_buf, nullptr);
    return 0;
}

// Main 006393E0: sets big-endian port in IPAddr+0x16.
void set_game_view_address_port_006393e0(void* addr, std::uint16_t port) {
    view_field<std::uint16_t>(reinterpret_cast<std::uintptr_t>(addr), 0x16u) = htons(port);
}

// Main 005C8530: parses an IPv4 (or IPX) endpoint string into address struct.
std::int32_t parse_game_view_endpoint_text_005c8530(void* dest, const char* text) {
    auto* const raw = static_cast<std::uint8_t*>(dest);
    if (network::parse_ipv4_005c8050(
            reinterpret_cast<std::uint32_t*>(raw + 4), text,
            reinterpret_cast<std::uint16_t*>(raw + 0x0e)) != 0) {
        *reinterpret_cast<std::uint32_t*>(raw) = 0;
        return 1;
    }
    return 0;
}

// Main 00624F10: pairwise skill-point delta table (006FC568 win, 006FC584 loss).
std::int32_t game_view_rating_pair_delta_00624f10(
    std::uint8_t beat_opponent, std::int32_t self_rating, std::int32_t other_rating) {
    static constexpr std::int32_t kWinDelta[7] = {0, 1, 2, 3, 4, 5, 5};
    static constexpr std::int32_t kLossDelta[7] = {-5, -5, -4, -3, -2, -1, 0};
    std::int32_t diff = other_rating - self_rating;
    if (diff > 3) diff = 3;
    else if (diff < -3) diff = -3;
    const std::int32_t index = diff + 3;
    return beat_opponent != 0 ? kWinDelta[index] : kLossDelta[index];
}

// Main 00624F50: incident penalty (-3 * incidents).
std::int32_t game_view_incident_penalty_00624f50(std::int32_t, std::int32_t incidents) {
    return -3 * incidents;
}

// Main 00624F60: promotion (+1) / demotion (-1) check against thresholds 006FC5A0 / 006FC5CC.
static constexpr std::int32_t kRatingPromoteThreshold_006fc5a0[11] = {
    6, 6, 6, 15, 15, 24, 24, 33, 33, 45, 45
};
static constexpr std::int32_t kRatingDemoteThreshold_006fc5cc[11] = {
    -45, -45, -45, -33, -33, -24, -24, -15, -15, -6, -6
};

std::int32_t game_view_rating_step_00624f60(std::int32_t rating, std::int32_t avg_points) {
    if (rating < 0 || rating > 10) return 0;
    if (avg_points <= kRatingDemoteThreshold_006fc5cc[rating] && rating > 0) return -1;
    if (avg_points >= kRatingPromoteThreshold_006fc5a0[rating] && rating < 10) return 1;
    return 0;
}
} // namespace

// Main 0063ACC0, 389 bytes: arms the persistent socket receive operation.
void __fastcall start_game_view_socket_receive_0063acc0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    ViewLockScope lock(self + 8u);
    const auto recv_op = view_field(self, 0x84u);
    if (recv_op == 0 || view_field(recv_op, 0x34u) == 100000u) return;
    const auto completion = allocate_game_view_param_completion(
        reinterpret_cast<void*>(&game_view_socket_operation_complete_0063a890), self);
    view_ref_assign(recv_op + 0x20u, completion);
    view_ref_assign(recv_op + 0x54u, self);
    reinterpret_cast<GameViewClient*>(recv_op)->timeout_0064c8a0(0xffffffffu);
}

// Main 0063B2B0, 405 bytes: pops and starts the next queued socket operation.
void __fastcall start_game_view_socket_queue_0063b2b0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    ViewLockScope lock(self + 8u);
    if (view_field(self, 0x88u) != 0) return;
    if (view_field(self, 0x98u) == 0) return;
    const auto head = view_field(self, 0x94u);
    const auto first = view_field(head);
    const auto op = view_field(first, 8u);
    replace_game_view_socket_operation_reference_00640fe0(
        reinterpret_cast<void*>(self + 0x88u), nullptr, reinterpret_cast<void*>(op));
    erase_game_view_socket_queue_node_00641040(self + 0x90u, first);
    const auto active = view_field(self, 0x88u);
    replace_game_view_completion_reference_0062e2a0(
        reinterpret_cast<void*>(self + 0x78u), nullptr,
        reinterpret_cast<void*>(view_field(active, 0x20u)));
    const auto completion = allocate_game_view_param_completion(
        reinterpret_cast<void*>(&game_view_socket_operation_complete_0063a890), self);
    replace_game_view_completion_reference_0062e2a0(
        reinterpret_cast<void*>(active + 0x20u), nullptr,
        reinterpret_cast<void*>(completion));
    view_ref_assign(active + 0x54u, self);
    const auto duration = view_field(active, 0x2cu);
    reinterpret_cast<GameViewClient*>(active)->timeout_0064c8a0(duration);
}

// Main 00669DE0, 854 bytes: consumes peer auth payload, verifies peer cert, builds challenge.
std::uint32_t __fastcall consume_game_view_worker_payload_00669de0(
    void* receiver, void*, void* reader, void* output) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto enc_len = network::read_protocol_word_00651640(reader, nullptr) & 0xffffu;
    const void* const enc_bytes = network::take_protocol_bytes_006514f0(reader, nullptr, enc_len);
    const auto context = view_field(self);
    ViewWord decrypted = 0;
    network::lower_protocol_006a1040(reinterpret_cast<void*>(context + 0x18u), nullptr,
        nr::platform::ptr_to_u32(&decrypted), nr::platform::ptr_to_u32(enc_bytes), enc_len);
    if (decrypted == 0) return 0x186bau;
    const auto dec_data = view_field(decrypted, 8u);
    const auto dec_size = view_field(decrypted, 0x0cu);
    const std::uint16_t key_len = static_cast<std::uint16_t>(
        static_cast<std::int8_t>(view_field<std::uint8_t>(dec_data)) |
        (static_cast<std::uint32_t>(view_field<std::uint8_t>(dec_data, 1u)) << 8));
    if (dec_size < 2u || static_cast<std::uint32_t>(key_len) > dec_size - 2u) {
        view_ref_release(decrypted);
        return 0x186bbu;
    }
    create_game_view_blowfish_key_006a0370(
        reinterpret_cast<void*>(self + 8u), view_field<std::uint8_t>(self, 0x2172u));
    const auto set_ok = static_cast<std::uint8_t>(network::lower_protocol_0069ee00(
        reinterpret_cast<void*>(self + 0x10bcu), nullptr,
        static_cast<ViewWord>(dec_data + 2u), key_len));
    if (set_ok == 0) {
        view_ref_release(decrypted);
        return 0x186bcu;
    }
    const auto cert_len = network::read_protocol_word_00651640(reader, nullptr) & 0xffffu;
    const auto use_extended = view_field<std::uint8_t>(self, 0x2173u);
    std::uintptr_t cert = 0;
    if (use_extended != 0) {
        cert = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x228));
        if (cert != 0) {
            const void* const cert_bytes = network::take_protocol_bytes_006514f0(reader, nullptr, cert_len);
            network::lower_protocol_006652b0(reinterpret_cast<void*>(cert), nullptr,
                nr::platform::ptr_to_u32(cert_bytes), cert_len);
            network::lower_protocol_0062e820(reinterpret_cast<void*>(cert + 0x1c8u), nullptr, 0);
            std::uint8_t scratch[8]{};
            network::lower_protocol_0066f490(reinterpret_cast<void*>(cert + 0x1d8u), nullptr,
                nr::platform::ptr_to_u32(&scratch[0]), nr::platform::ptr_to_u32(&scratch[1]));
            network::lower_protocol_0066f500(reinterpret_cast<void*>(cert + 0x1ecu), nullptr,
                nr::platform::ptr_to_u32(&scratch[2]), nr::platform::ptr_to_u32(&scratch[3]));
            network::lower_protocol_0066f630(reinterpret_cast<void*>(cert + 0x200u), nullptr,
                nr::platform::ptr_to_u32(&scratch[4]), nr::platform::ptr_to_u32(&scratch[5]));
            network::lower_protocol_0066f6a0(reinterpret_cast<void*>(cert + 0x214u), nullptr,
                nr::platform::ptr_to_u32(&scratch[6]), nr::platform::ptr_to_u32(&scratch[7]));
            view_field(cert) = nr::platform::ptr_to_u32(network::worker_protocol_view_006fcc4c);
            network::lower_protocol_0065f320(reinterpret_cast<void*>(cert), nullptr);
        }
    } else {
        cert = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x1d0));
        if (cert != 0) {
            const void* const cert_bytes = network::take_protocol_bytes_006514f0(reader, nullptr, cert_len);
            network::lower_protocol_006652b0(reinterpret_cast<void*>(cert), nullptr,
                nr::platform::ptr_to_u32(cert_bytes), cert_len);
            view_field(cert, 0x1c8u) = 0;
            view_field<std::uint16_t>(cert, 0x1ccu) = 0;
            view_field(cert) = nr::platform::ptr_to_u32(network::worker_protocol_view_006fcc3c);
            network::lower_protocol_0065f320(reinterpret_cast<void*>(cert), nullptr);
        }
    }
    network::lower_protocol_006724d0(reinterpret_cast<void*>(self + 0x2174u), nullptr,
        static_cast<ViewWord>(cert));
    const auto stored_cert = view_field(self, 0x2174u);
    if (view_field<std::uint8_t>(stored_cert, 0x18u) == 0) {
        view_ref_release(decrypted);
        return 0x186bdu;
    }
    if (static_cast<std::uint8_t>(network::lower_protocol_006657d0(
            reinterpret_cast<void*>(view_field(self)), nullptr, stored_cert)) == 0) {
        view_ref_release(decrypted);
        return 0x186beu;
    }
    const auto result = build_game_view_worker_challenge_0066a140(receiver, output);
    view_ref_release(decrypted);
    return result;
}

// Main 0066A360, 632 bytes: consumes peer auth response and creates PeerAuthSession.
std::uint32_t __fastcall consume_game_view_worker_response_0066a360(
    void* receiver, void*, void* reader) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto status = static_cast<std::int16_t>(network::read_protocol_word_00651640(reader, nullptr));
    const auto count_or_len = network::read_protocol_word_00651640(reader, nullptr) & 0xffffu;
    if (status < 0) {
        for (std::uint32_t i = 0; i < count_or_len; ++i) {
            std::uint8_t err_str[0x10]{};
            reset_native_string_0062e250(err_str, nullptr, 0);
            read_game_view_protocol_string_006517d0(reader, err_str, 2);
            reset_native_string_0062e250(err_str, nullptr, 1);
        }
        return static_cast<std::uint32_t>(static_cast<std::int32_t>(status));
    }
    const auto context = view_field(self);
    const void* const enc_bytes = network::take_protocol_bytes_006514f0(reader, nullptr, count_or_len);
    ViewWord decrypted = 0;
    network::lower_protocol_006a1040(reinterpret_cast<void*>(context + 0x18u), nullptr,
        nr::platform::ptr_to_u32(&decrypted), nr::platform::ptr_to_u32(enc_bytes), count_or_len);
    if (decrypted == 0) return 0x186c0u;
    const auto dec_size = view_field(decrypted, 0x0cu);
    if (dec_size < 2u) {
        view_ref_release(decrypted);
        return 0x186c1u;
    }
    const auto dec_data = view_field(decrypted, 8u);
    const std::uint16_t secret_len = static_cast<std::uint16_t>(
        static_cast<std::int8_t>(view_field<std::uint8_t>(dec_data)) |
        (static_cast<std::uint32_t>(view_field<std::uint8_t>(dec_data, 1u)) << 8));
    if (static_cast<std::uint32_t>(secret_len) > dec_size - 2u ||
        static_cast<std::uint32_t>(secret_len) != view_field(self, 0x1068u)) {
        view_ref_release(decrypted);
        return 0x186c2u;
    }
    const auto expected_ptr = view_field(self, 0x1064u);
    const auto* const expected = reinterpret_cast<const std::uint8_t*>(
        expected_ptr != 0 ? expected_ptr : nr::platform::ptr_to_u32(network::worker_protocol_view_006fc618));
    const auto* const actual = reinterpret_cast<const std::uint8_t*>(dec_data + 2u);
    for (std::uint32_t i = 0; i < secret_len; ++i) {
        if (expected[i] != actual[i]) {
            view_ref_release(decrypted);
            return 0x186c2u;
        }
    }
    std::uint32_t session_id = 0;
    if (view_field(self, 4u) == 1u) {
        session_id = network::read_protocol_word_00651640(reader, nullptr);
    }
    if (view_field(self, 4u) != 3u) {
        const auto session = reinterpret_cast<std::uintptr_t>(
            menus::allocate_no_track_object_00401d10(0x10cc));
        if (session != 0) {
            const auto key_src = view_field<std::uint8_t>(self, 0x2171u) != 0
                ? (self + 8u) : (self + 0x10bcu);
            network::ProtocolNativePacket10b4 key_copy{};
            network::lower_protocol_0066a5e0(&key_copy, nullptr, static_cast<ViewWord>(key_src));
            network::lower_protocol_00665cb0(reinterpret_cast<void*>(session), nullptr,
                view_field(self, 4u), session_id, key_copy,
                view_field<std::uint8_t>(self, 0x2170u));
        }
        view_ref_assign(self + 0x2178u, session);
    }
    view_ref_release(decrypted);
    return 0;
}

// Main 00623CE0, 596 bytes: completion callback for AddEntityOp probe discovery.
void __cdecl game_view_discovery_complete_00623ce0(void* operation) {
    const auto op = reinterpret_cast<std::uintptr_t>(operation);
    const auto gate_addr = reinterpret_cast<std::uintptr_t>(game_view_gate_00f99a74);
    const auto deadline_addr = reinterpret_cast<std::uintptr_t>(game_view_discovery_deadline_00f99a70);
    if (view_field(gate_addr) == 0) {
        view_field(deadline_addr) = static_cast<ViewWord>(network::interrupt_count_005f7cd0());
        if (op != 0) reinterpret_cast<GameViewChannel*>(op)->release_0062bf50();
        return;
    }
    if (view_field(op, 0x34u) != 0) {
        const auto rate = network::task_rate_005f7c50();
        const auto now = network::interrupt_count_005f7cd0();
        view_field(deadline_addr) = static_cast<ViewWord>(now + rate * 10);
    } else if (view_bss<std::uint8_t>(0x00f9cd53) == 0) {
        std::uint8_t addr_buf[0x28]{};
        construct_game_view_address_00638770(addr_buf, nullptr);
        const auto cur_gate = view_field(gate_addr);
        const auto entity_buf = view_field(cur_gate, 0x138u);
        const auto raw_addr = entity_buf != 0 ? view_field(entity_buf, 8u) : 0u;
        set_game_view_address_00638ea0(addr_buf, nullptr, reinterpret_cast<const void*>(raw_addr));
        const auto local_port = game_view_address_port_006396a0(view_bss_ptr(0x00f78544), nullptr);
        set_game_view_address_port_006393e0(addr_buf, local_port);
        if (equal_game_view_address_00639790(addr_buf, nullptr, view_bss_ptr(0x00f7856c)) == 0) {
            report_game_view_status_0061ce00(0x18, nullptr);
            view_bss<std::uint8_t>(0x00f7856c) = addr_buf[0];
            assign_native_substring_0062e040(view_bss_ptr(0x00f78570), nullptr, addr_buf + 4, 0, 0xffffffffu);
            view_bss<std::uint32_t>(0x00f78580) = *reinterpret_cast<std::uint32_t*>(addr_buf + 0x14);
            view_bss<std::uint32_t>(0x00f78584) = *reinterpret_cast<std::uint32_t*>(addr_buf + 0x18);
            view_bss<std::uint32_t>(0x00f78588) = *reinterpret_cast<std::uint32_t*>(addr_buf + 0x1c);
            view_bss<std::uint32_t>(0x00f7858c) = *reinterpret_cast<std::uint32_t*>(addr_buf + 0x20);
            view_bss<std::uint8_t>(0x00f78590) = addr_buf[0x24];
            std::uint8_t formatted[0x10]{};
            format_game_view_address_00639570(addr_buf, nullptr, formatted, 1);
            const auto fmt_ptr = view_field(reinterpret_cast<std::uintptr_t>(formatted), 4u);
            const char* const text = fmt_ptr != 0
                ? reinterpret_cast<const char*>(fmt_ptr)
                : reinterpret_cast<const char*>(protocol_native_view_006fc5f8);
            parse_game_view_endpoint_text_005c8530(view_bss_ptr(0x00f78a68), text);
            view_free_cow_string(reinterpret_cast<std::uintptr_t>(formatted));
        } else {
            report_game_view_status_0061ce00(0x19, nullptr);
        }
        view_field(deadline_addr) = static_cast<ViewWord>(network::interrupt_count_005f7cd0());
        view_bss<std::uint8_t>(0x00f9cd53) = 1;
        view_free_cow_string(reinterpret_cast<std::uintptr_t>(addr_buf + 4));
    }
    const auto old_gate = view_field(gate_addr);
    if (old_gate != 0) {
        view_ref_release(old_gate);
        view_field(gate_addr) = 0;
    }
    view_ref_release(op);
}

// Main 006249E0, 1324 bytes: computes updated online skill ratings and messages from race results.
void __cdecl build_game_view_results_006249e0(void* history_results, const void* race_packet) {
    const auto* const packet = static_cast<const std::uint8_t*>(race_packet);
    auto* const histories = static_cast<std::uint8_t*>(history_results);
    const std::int32_t track_type = *reinterpret_cast<const std::int32_t*>(packet + 0x0c);
    const std::int32_t driver_count = *reinterpret_cast<const std::int32_t*>(packet + 0x10);
    auto* const log_table = static_cast<char*>(view_bss_ptr(0x00f99a80));
    std::memset(log_table, 0, 0xc00u * 4u);

    std::int16_t race_points[64]{};
    const auto verbose = *static_cast<volatile std::uint8_t*>(game_view_verbose_00f9cd50);
    for (std::int32_t i = 0; i < driver_count; ++i) {
        const auto self_rating = static_cast<std::int8_t>(histories[i * 0x64 + track_type + 0x18]);
        char* const log_line = log_table + i * 0xc0;
        if (verbose != 0) {
            char tmp[64]{};
            format_006c4f81(tmp, "...[%2d:R%d", i, static_cast<std::int32_t>(self_rating));
            std::strcat(log_line, tmp);
        }
        std::uint8_t beat_flag = 0;
        std::int16_t pts = 0;
        for (std::int32_t j = 0; j < driver_count; ++j) {
            if (i == j) {
                beat_flag = 1;
            } else {
                const auto other_rating = static_cast<std::int8_t>(histories[j * 0x64 + track_type + 0x18]);
                pts = static_cast<std::int16_t>(pts +
                    game_view_rating_pair_delta_00624f10(beat_flag, self_rating, other_rating));
            }
        }
        const std::int32_t incidents = *reinterpret_cast<const std::int32_t*>(packet + 0x1c + i * 0x0d);
        pts = static_cast<std::int16_t>(pts + game_view_incident_penalty_00624f50(self_rating, incidents));
        race_points[i] = pts;
        if (verbose != 0) {
            char tmp[64]{};
            format_006c4f81(tmp, ",P%d[", static_cast<std::int32_t>(pts));
            std::strcat(log_line, tmp);
        }
    }

    const std::int32_t race_laps = *reinterpret_cast<const std::int32_t*>(packet + 8);
    auto* const summary_base = static_cast<std::uint8_t*>(view_bss_ptr(0x00f96ead));
    for (std::int32_t i = 0; i < driver_count; ++i) {
        auto* const hist_entry = histories + i * 0x64;
        auto* const rating_slot = reinterpret_cast<std::int8_t*>(hist_entry + track_type + 0x18);
        auto* const pts_history = reinterpret_cast<std::int16_t*>(hist_entry + track_type * 18 + 0x1c);
        char* const log_line = log_table + i * 0xc0;
        std::int32_t min1 = 10000;
        std::int32_t min2 = 10000;
        std::int32_t sum = 0;
        for (std::int32_t k = 0; k < 9; ++k) {
            const std::int32_t v = pts_history[k];
            if (verbose != 0) {
                char tmp[32]{};
                format_006c4f81(tmp, "%d,", v);
                std::strcat(log_line, tmp);
            }
            if (v < min1) { min2 = min1; min1 = v; }
            else if (v < min2) { min2 = v; }
            sum += v;
        }
        const std::int32_t cur_pts = race_points[i];
        if (cur_pts < min1) { min2 = min1; min1 = cur_pts; }
        else if (cur_pts < min2) { min2 = cur_pts; }
        sum = sum + cur_pts - min1 - min2;
        const std::int32_t avg = sum / 8;
        const std::int32_t old_rating = *rating_slot;
        std::int32_t new_rating = old_rating + game_view_rating_step_00624f60(old_rating, avg);
        if (new_rating < 0) new_rating = 0;
        else if (new_rating > 10) new_rating = 10;
        if (verbose != 0) {
            char tmp[64]{};
            format_006c4f81(tmp, ")X(%d,%d)S(%d),A(%d)N(%d)", min1, min2, sum, avg, new_rating);
            std::strcat(log_line, tmp);
        }
        bool changed = false;
        std::int32_t reported_avg = avg;
        if (new_rating != old_rating) {
            *rating_slot = static_cast<std::int8_t>(new_rating);
            changed = true;
            std::memset(pts_history, 0, 18);
            reported_avg = 0;
        } else {
            std::memmove(pts_history, pts_history + 1, 16);
            pts_history[8] = static_cast<std::int16_t>(cur_pts);
        }
        const auto* const pkt_driver = packet + 0x1c + i * 0x0d;
        const std::int32_t driver_laps = *reinterpret_cast<const std::int32_t*>(pkt_driver - 4);
        const std::int32_t driver_incidents = *reinterpret_cast<const std::int32_t*>(pkt_driver);
        const std::uint8_t driver_finished = pkt_driver[4];
        *reinterpret_cast<std::int32_t*>(hist_entry + 0x04) += 1;
        *reinterpret_cast<std::int32_t*>(hist_entry + 0x08) += (driver_finished != 0 ? 1 : 0);
        *reinterpret_cast<std::int32_t*>(hist_entry + 0x0c) += race_laps;
        *reinterpret_cast<std::int32_t*>(hist_entry + 0x10) += driver_laps;
        *reinterpret_cast<std::int32_t*>(hist_entry + 0x14) += driver_incidents;
        if (verbose != 0) {
            menus::write_race_result_report_0061ce50(log_line);
        }
        auto* const out_rec = summary_base + i * 0xa4;
        *reinterpret_cast<std::uint32_t*>(out_rec) = *reinterpret_cast<const std::uint32_t*>(hist_entry);
        static const std::uint16_t kNewPrefix[] = {'N', 'e', 'w', ' ', 0};
        static const std::uint16_t kEmptyPrefix[] = {0};
        static const std::uint16_t kResultFmt[] = {
            'I','n','c','i','d','e','n','t','s','(','%','d',')',',',' ',
            'P','o','i','n','t','s','(','%','d',')',':',' ','%','s',
            'R','a','t','i','n','g','(','%','d',')',',',' ',
            'A','v','e','r','a','g','e','(','%','d',')','.',' ',
            'U','p','@','(','%','d',')',' ','D','o','w','n','@','(','%','d',')', 0
        };
        format_wide_006c5990(
            reinterpret_cast<std::uint16_t*>(out_rec + 4),
            kResultFmt,
            driver_incidents, cur_pts,
            changed ? kNewPrefix : kEmptyPrefix,
            static_cast<std::int32_t>(*rating_slot),
            reported_avg,
            kRatingPromoteThreshold_006fc5a0[new_rating],
            kRatingDemoteThreshold_006fc5cc[new_rating]);
    }
}

namespace {
// Main 00658F20: writes length-prefixed UTF-16LE string to WriteBuffer.
void write_game_view_wstring_00658f20(void* writer, const void* wstr_ptr, std::uint32_t len_width) {
    const auto ws = reinterpret_cast<std::uintptr_t>(wstr_ptr);
    const auto len = view_field(ws, 8u);
    network::write_protocol_stream_length_00658ea0(writer, nullptr, len, len_width);
    const auto data = view_field(ws, 4u);
    const auto src = data != 0 ? data : nr::platform::ptr_to_u32(game_view_empty_wide_text_006fc614);
    network::lower_protocol_00658db0(writer, nullptr, src, len * 2u);
}

// Main 00658F60: writes length-prefixed ByteBuffer to WriteBuffer.
void write_game_view_bytebuf_00658f60(void* writer, const void* buf_ptr, std::uint32_t len_width) {
    const auto buf = reinterpret_cast<std::uintptr_t>(buf_ptr);
    const auto len = buf != 0 ? view_field(buf, 0x0cu) : 0u;
    network::write_protocol_stream_length_00658ea0(writer, nullptr, len, len_width);
    if (buf != 0 && len != 0) {
        network::lower_protocol_00658db0(writer, nullptr, view_field(buf, 8u), len);
    }
}

// Main 006518D0: reads length-prefixed UTF-16LE string from ReadBuffer into COW wstring.
void read_game_view_protocol_wstring_006518d0(void* reader, void* out_wstr, std::uint8_t width) {
    const auto char_count = static_cast<std::uint32_t>(read_game_view_protocol_length_00651670(reader, width));
    const void* const raw = network::take_protocol_bytes_006514f0(reader, nullptr, char_count * 2u);
    reinterpret_cast<GameViewWideString*>(out_wstr)->assign_00631250(raw, char_count);
}

// Main 006518F0: reads length-prefixed ByteBuffer from ReadBuffer.
std::uintptr_t read_game_view_protocol_bytebuf_006518f0(void* reader, std::uint8_t width) {
    const auto len = static_cast<std::uint32_t>(read_game_view_protocol_length_00651670(reader, width));
    const void* const raw = network::take_protocol_bytes_006514f0(reader, nullptr, len);
    const auto obj = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x10));
    if (obj == 0) return 0;
    construct_game_view_binary_value_0064def0(reinterpret_cast<void*>(obj), nullptr, raw, len, 0);
    InterlockedIncrement(reinterpret_cast<volatile LONG*>(obj + 4u));
    return obj;
}

// Main 0067CD30: tracks consistent error code across server retries.
void server_request_set_error_0067cd30(std::uintptr_t self, std::uint32_t err) {
    const auto prev = view_field(self, 0xf4u);
    if (prev == 0x186a4u) {
        view_field<std::uint8_t>(self, 0xf0u) = 1;
    } else if (err != prev) {
        view_field<std::uint8_t>(self, 0xf0u) = 0;
    }
    view_field(self, 0xf4u) = err;
}

// Main 0067CD70: records invalid-reply error (0x186e0) and returns retry code (0x186da).
std::uint32_t server_request_bad_reply_0067cd70(std::uintptr_t self) {
    server_request_set_error_0067cd30(self, 0x186e0u);
    return 0x186dau;
}

// Main 0064C8D0: remaining milliseconds for a blocking AsyncOp.
std::uint32_t async_op_time_left_0064c8d0(std::uintptr_t self) {
    if (view_field(self, 0x30u) == 1u) return 0;
    const auto elapsed = GetTickCount() - view_field(self, 0x28u);
    const auto limit = view_field(self, 0x2cu);
    return elapsed >= limit ? 0u : (limit - elapsed);
}

// Main 0064C8B0: runs an AsyncOp synchronously with timeout, returning true on status==0.
std::uint8_t async_op_run_block_0064c8b0(std::uintptr_t self, std::uint32_t timeout) {
    return schedule_game_view_timer_0064c6d0(
        reinterpret_cast<void*>(self), nullptr, 2, timeout) == 0 ? 1u : 0u;
}

std::uint32_t server_request_timeout_0067c360(std::uintptr_t self, std::uint32_t field_off) {
    const auto configured = view_field(self, field_off);
    if (view_field(self, 0x30u) == 1u) return configured;
    const auto left = async_op_time_left_0064c8d0(self);
    return left < configured ? left : configured;
}

// Main 0064D600 / 0064D670: OpTrackerCompletion (vtable 006FCB2C).
void* __fastcall delete_op_tracker_completion_0064d670(void* receiver, void*, std::uint32_t flags) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_ref_release(view_field(self, 8u));
    view_field(self) = nr::platform::ptr_to_u32(network::protocol_stream_view_006fc674);
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

void __fastcall invoke_op_tracker_completion_0064d600(void* receiver, void*, void* op) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto owner = view_field(self, 8u);
    const auto tag = view_field(self, 0x0cu);
    if (owner != 0) {
        const auto vt = view_field(owner);
        const auto cb = view_field(vt, 0x0cu);
        reinterpret_cast<std::uint8_t(__thiscall*)(void*, void*, std::uint32_t)>(cb)(
            reinterpret_cast<void*>(owner), op, tag);
    }
    view_ref_release(reinterpret_cast<std::uintptr_t>(op));
}

static void* const op_tracker_completion_table_006fcb2c[2]{
    reinterpret_cast<void*>(delete_op_tracker_completion_0064d670),
    reinterpret_cast<void*>(invoke_op_tracker_completion_0064d600),
};

// Main 0064D560: attaches OpTrackerCompletion(owner, tag) to child_op.
void server_request_track_op_0064d560(std::uintptr_t owner, std::uintptr_t child_op, std::uint32_t tag) {
    const auto comp = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x10));
    if (comp != 0) {
        view_field(comp, 4u) = 0;
        if (owner != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(owner + 4u));
        view_field(comp, 8u) = static_cast<ViewWord>(owner);
        view_field(comp, 0x0cu) = tag;
        view_field(comp) = nr::platform::ptr_to_u32(op_tracker_completion_table_006fcb2c);
    }
    view_ref_assign(child_op + 0x20u, comp);
}

// Main 0063AE50: queues a SocketOp onto an AsyncSocket and starts the queue.
void async_socket_queue_op_0063ae50(std::uintptr_t sock, std::uintptr_t op, std::uint32_t timeout) {
    if (sock == 0 || op == 0) return;
    ViewLockScope lock(sock + 8u);
    if (view_field(op, 0x34u) != 100000u) {
        view_field(op, 0x2cu) = timeout;
    }
    const auto head = view_field(sock, 0x94u);
    const auto prev = view_field(head, 4u);
    const auto node = reinterpret_cast<std::uintptr_t>(
        allocate_game_view_queue_node_0065a290(reinterpret_cast<void*>(head), reinterpret_cast<void*>(prev)));
    view_field(head, 4u) = static_cast<ViewWord>(node);
    view_field(view_field(node, 4u)) = static_cast<ViewWord>(node);
    InterlockedIncrement(reinterpret_cast<volatile LONG*>(op + 4u));
    view_field(node, 8u) = static_cast<ViewWord>(op);
    view_field(sock, 0x98u) = view_field(sock, 0x98u) + 1u;
    start_game_view_socket_queue_0063b2b0(reinterpret_cast<void*>(sock), nullptr);
}

// Main 0067D0E0: tracks and queues a SocketOp on ServerRequestOp's socket.
void server_request_queue_socket_op_0067d0e0(std::uintptr_t self, std::uintptr_t op, std::uint32_t timeout) {
    server_request_track_op_0064d560(self, op, 1u);
    async_socket_queue_op_0063ae50(view_field(self, 0x88u), op, timeout);
}

// Main 006353C0 / 00639EA0 / 00636DE0: constructs AsyncSocket (0xA0 bytes).
void* __fastcall delete_async_socket_00636e70(void* receiver, void*, std::uint32_t flags) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    close_game_view_socket_00636c20(receiver, nullptr);
    DeleteCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(self + 8u));
    view_free_cow_string(self + 0x2cu);
    if (const auto head = view_field(self, 0x64u)) {
        menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(head));
        view_field(self, 0x64u) = 0;
    }
    if (const auto qhead = view_field(self, 0x94u)) {
        menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(qhead));
        view_field(self, 0x94u) = 0;
    }
    view_field(self) = nr::platform::ptr_to_u32(network::protocol_stream_view_006fc674);
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

void __fastcall async_socket_noop_0063b620(void*, void*) {}

void __fastcall async_socket_clear_queue_0063b630(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    ViewLockScope lock(self + 8u);
    const auto head = view_field(self, 0x94u);
    if (head != 0) {
        auto cur = view_field(head);
        while (cur != head) {
            const auto next = view_field(cur);
            erase_game_view_socket_queue_node_00641040(self + 0x90u, cur);
            cur = next;
        }
    }
    const auto active = view_field(self, 0x88u);
    if (active != 0) {
        cancel_game_view_timer_0064c3e0(reinterpret_cast<void*>(active), nullptr, 1);
        view_ref_release(active);
        view_field(self, 0x88u) = 0;
    }
    const auto recv_op = view_field(self, 0x84u);
    if (recv_op != 0) {
        cancel_game_view_timer_0064c3e0(reinterpret_cast<void*>(recv_op), nullptr, 1);
        view_ref_release(recv_op);
        view_field(self, 0x84u) = 0;
    }
}

void __fastcall async_socket_close_hook_00636e00(void* receiver, void*) {
    async_socket_clear_queue_0063b630(receiver, nullptr);
}

static void* const async_socket_table_006fc67c[5]{
    reinterpret_cast<void*>(delete_async_socket_00636e70),
    reinterpret_cast<void*>(async_socket_noop_0063b620),
    reinterpret_cast<void*>(async_socket_clear_queue_0063b630),
    reinterpret_cast<void*>(async_socket_noop_0063b620),
    reinterpret_cast<void*>(async_socket_close_hook_00636e00),
};

std::uintptr_t construct_async_socket_00636de0(void* mem, std::uint32_t sock_type) {
    const auto self = reinterpret_cast<std::uintptr_t>(mem);
    std::memset(mem, 0, 0xa0);
    InitializeCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(self + 8u));
    construct_game_view_address_00638770(reinterpret_cast<void*>(self + 0x28u), nullptr);
    const auto filter_head = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x0c));
    view_field(filter_head) = static_cast<ViewWord>(filter_head);
    view_field(filter_head, 4u) = static_cast<ViewWord>(filter_head);
    view_field(self, 0x64u) = static_cast<ViewWord>(filter_head);
    view_field(self, 0x20u) = 0xffffffffu;
    view_field<std::uint8_t>(self, 0x50u) = 4;
    view_field(self, 0x24u) = sock_type;
    view_field(self, 0x54u) = 0x186a4u;
    const auto qhead = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x0c));
    view_field(qhead) = static_cast<ViewWord>(qhead);
    view_field(qhead, 4u) = static_cast<ViewWord>(qhead);
    view_field(self, 0x94u) = static_cast<ViewWord>(qhead);
    view_field(self) = nr::platform::ptr_to_u32(async_socket_table_006fc67c);
    return self;
}

// Forward declarations for ServerRequestOp state machine.
std::uint8_t server_request_try_next_0067d380(std::uintptr_t self);
std::uint32_t server_request_send_next_0067d640(std::uintptr_t self);

// Main 0067CC80: finishes ServerRequestOp and releases/caches auth session.
void server_request_finish_0067cc80(std::uintptr_t self, std::uint32_t status) {
    complete_game_view_timer_0064c420(reinterpret_cast<void*>(self), nullptr, status);
    const auto session = view_field(self, 0xb4u);
    view_ref_assign(self + 0xb8u, session);
    if (session != 0) {
        view_ref_release(session);
        view_field(self, 0xb4u) = 0;
    }
}

// Main 0067D7F0: checks if server returned auth-expired (service=1, msg=15).
std::uint8_t server_request_check_auth_expired_0067d7f0(std::uintptr_t self) {
    if (view_field<std::uint8_t>(self, 0xbcu) == 0) return 0;
    const auto reply = view_field(self, 0x100u);
    if (reply == 0 || view_field(reply, 0x0cu) < 0x0au) return 0;
    std::uint8_t reader[0x10]{};
    network::construct_protocol_reader_006514b0(reader, nullptr,
        reinterpret_cast<const void*>(view_field(reply, 8u)), view_field(reply, 0x0cu));
    const auto service = network::read_protocol_dword_00651650(reader, nullptr);
    const auto msg_type = network::read_protocol_dword_00651650(reader, nullptr);
    if (service == 1u && msg_type == 0x0fu) {
        view_field<std::uint8_t>(self, 0xbdu) = 1;
        const auto cur = view_field(self, 0xb0u);
        view_field(self, 0xb0u) = view_field(cur, 4u);
        return 1;
    }
    return 0;
}

// Main 0067D380: advances to next server in ServerContext address list.
std::uint8_t server_request_try_next_0067d380(std::uintptr_t self) {
    if (view_field(self, 0x34u) != 100000u) return 0;
    cancel_view_transport_timers_0064d3f0(self + 0x44u);
    invoke_view_method(self, 0x18u);
    const auto old_sock = view_field(self, 0x88u);
    if (old_sock != 0) {
        close_game_view_connection_00636ce0(reinterpret_cast<void*>(old_sock), nullptr);
        view_ref_release(old_sock);
        view_field(self, 0x88u) = 0;
    }
    const auto addr_head = view_field(self, 0xa8u);
    const auto cursor = view_field(self, 0xb0u);
    if (cursor != view_field(addr_head) && view_field<std::uint8_t>(self, 0xbdu) == 0) {
        const auto ctx = view_field(self, 0xf8u);
        if (ctx != 0) {
            requeue_view_cached_address_0067bdc0(ctx, self + 0xc0u);
        }
    }
    if (cursor == addr_head) {
        const auto err = view_field<std::uint8_t>(self, 0xf0u) != 0
            ? view_field(self, 0xf4u) : 0x186d7u;
        complete_game_view_timer_0064c420(reinterpret_cast<void*>(self), nullptr, err);
        return 0;
    }
    void* const sock_mem = menus::allocate_no_track_object_00401d10(0xa0);
    const auto sock = sock_mem != nullptr ? construct_async_socket_00636de0(sock_mem, 0) : 0u;
    view_ref_assign(self + 0x88u, sock);
    if (sock != 0) view_field<std::uint8_t>(sock, 0x50u) = view_field<std::uint8_t>(self, 0x94u);

    const auto src_addr = cursor + 8u;
    view_field<std::uint8_t>(self, 0xc0u) = view_field<std::uint8_t>(src_addr);
    assign_native_substring_0062e040(reinterpret_cast<void*>(self + 0xc4u), nullptr,
        reinterpret_cast<const void*>(src_addr + 4u), 0, 0xffffffffu);
    std::memcpy(reinterpret_cast<void*>(self + 0xd4u),
        reinterpret_cast<const void*>(src_addr + 0x14u), 0x11u);
    view_field<std::uint8_t>(self, 0xbcu) = 0;
    view_field<std::uint8_t>(self, 0xbdu) = 0;
    view_field(self, 0xb0u) = view_field(cursor);
    if (view_field(self, 0xb4u) != 0) {
        view_ref_release(view_field(self, 0xb4u));
        view_field(self, 0xb4u) = 0;
    }
    if (view_field(self, 0x30u) == 1u) {
        server_request_send_next_0067d640(self);
    }
    return 1;
}

// Main 0067D640: invokes virtual GetNextRequest (+0x10) and queues send/recv ops.
std::uint32_t server_request_send_next_0067d640(std::uintptr_t self) {
    for (;;) {
        const auto vt = view_field(self);
        const auto get_next = view_field(vt, 0x10u);
        const auto rc = reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(get_next)(
            reinterpret_cast<void*>(self));
        if (rc != 0x186dbu && rc != 0x186dcu) return rc;
        if (rc == 0x186dcu) return 0x186dcu;
    }
}

// Main 0067D110: ServerRequestOp::CallbackHook (vtable slot 3).
std::uint8_t __fastcall server_request_callback_0067d110(
    void* receiver, void*, void* child_op, std::uint32_t tag) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto child = reinterpret_cast<std::uintptr_t>(child_op);
    if (view_field<std::uint8_t>(child, 0x39u) != 0) {
        cancel_game_view_timer_0064c3e0(receiver, nullptr, 1);
        return 1;
    }
    const auto status = view_field(child, 0x34u);
    if (status != 0) {
        if (tag == 2u && status == 0x186d6u) {
            view_field(self, 0xecu) = view_field(child, 0xccu);
            complete_game_view_timer_0064c420(receiver, nullptr, 0x186dfu);
            return 1;
        }
        server_request_set_error_0067cd30(self, status);
        server_request_try_next_0067d380(self);
        return 1;
    }
    if (tag == 2u) {
        view_ref_assign(self + 0xb4u, view_field(child, 0x224cu));
        server_request_send_next_0067d640(self);
        return 1;
    }
    if (tag == 1u) {
        const auto reply_buf = view_field(child, 0xb0u);
        view_ref_assign(self + 0x100u, reply_buf);
        if (server_request_check_auth_expired_0067d7f0(self) != 0) {
            server_request_try_next_0067d380(self);
            return 1;
        }
        const auto vt = view_field(self);
        const auto check_resp = view_field(vt, 0x14u);
        const auto rc = reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(check_resp)(receiver);
        if (rc == 0x186dau) {
            server_request_try_next_0067d380(self);
        } else if (rc == 0x186dbu) {
            server_request_send_next_0067d640(self);
        } else if (rc != 0x186dcu && rc != 0x186ddu) {
            server_request_finish_0067cc80(self, rc);
        }
        return 1;
    }
    return 0;
}

// Main 0067D980: ServerRequestOp::RunHook (vtable slot 1).
void __fastcall server_request_run_0067d980(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_field(self, 0xecu) = 0x186a4u;
    view_field(self, 0xf4u) = 0x186a4u;
    view_field<std::uint8_t>(self, 0xf0u) = 0;
    const auto prev_session = view_field(self, 0xb8u);
    if (prev_session != 0) {
        view_ref_release(prev_session);
        view_field(self, 0xb8u) = 0;
    }
    if (view_field(self, 0xacu) == 0) {
        complete_game_view_timer_0064c420(receiver, nullptr, 0x186d8u);
        return;
    }
    const auto addr_head = view_field(self, 0xa8u);
    view_field<std::uint8_t>(self, 0xbcu) = 0;
    view_field(self, 0xb0u) = view_field(addr_head);
    view_field<std::uint8_t>(self, 0xbdu) = 0;
    if (view_field(self, 0x90u) != 0 && view_field(self, 0x8cu) == 0) {
        complete_game_view_timer_0064c420(receiver, nullptr, 0x186d9u);
        return;
    }
    if (view_field(self, 0x30u) == 1u) {
        server_request_try_next_0067d380(self);
        return;
    }
    while (server_request_try_next_0067d380(self) != 0) {
        const auto rc = server_request_send_next_0067d640(self);
        if (rc != 0x186dau && rc != 0x186deu) {
            server_request_finish_0067cc80(self, rc);
            return;
        }
        if (async_op_time_left_0064c8d0(self) == 0) {
            complete_game_view_timer_0064c420(receiver, nullptr, 0x186a1u);
            return;
        }
    }
}

// Main 0062CA60 / 00643B00: AddEntityOp destructor.
void destroy_add_entity_op_00643b00(std::uintptr_t self) {
    const auto head = view_field(self, 0x144u);
    if (head != 0) {
        auto cur = view_field(head);
        while (cur != head) {
            const auto next = view_field(cur);
            destroy_game_view_key_value_0062c9c0(reinterpret_cast<void*>(cur + 8u), nullptr);
            menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(cur));
            cur = next;
        }
        menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(head));
        view_field(self, 0x144u) = 0;
        view_field(self, 0x148u) = 0;
    }
    view_ref_release(view_field(self, 0x138u));
    view_free_cow_wstring(self + 0x128u);
    view_free_cow_wstring(self + 0x118u);
    view_free_cow_wstring(self + 0x108u);
    destroy_game_view_client_base_0067c7f0(reinterpret_cast<void*>(self), nullptr);
}

void* __fastcall delete_add_entity_op_00643ae0(void* receiver, void*, std::uint32_t flags) {
    destroy_add_entity_op_00643b00(reinterpret_cast<std::uintptr_t>(receiver));
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

void* __fastcall delete_discovery_add_entity_op_0062ca40(void* receiver, void*, std::uint32_t flags) {
    destroy_add_entity_op_00643b00(reinterpret_cast<std::uintptr_t>(receiver));
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

// Main 00643E50: AddEntityOp::GetNextRequest (vtable slot 4).
std::uint32_t __fastcall add_entity_op_get_next_request_00643e50(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    std::uint8_t writer[0x1c]{};
    network::lower_protocol_00658c10(writer, nullptr, view_field<std::uint8_t>(self, 0x94u), 1);
    network::write_protocol_stream_byte_00658e40(writer, nullptr, 5);
    network::lower_protocol_00658e70(writer, nullptr, 2);
    const auto is_service = view_field<std::uint8_t>(self, 0x14cu) != 0 ? 1u : 0u;
    network::lower_protocol_00658e70(writer, nullptr, 0xd6u + is_service);
    network::write_protocol_stream_byte_00658e40(writer, nullptr, view_field<std::uint8_t>(self, 0x104u));
    write_game_view_wstring_00658f20(writer, reinterpret_cast<const void*>(self + 0x108u), 2);
    write_game_view_wstring_00658f20(writer, reinterpret_cast<const void*>(self + 0x118u), 2);
    if (is_service != 0) {
        write_game_view_bytebuf_00658f60(writer, reinterpret_cast<const void*>(view_field(self, 0x138u)), 1);
    }
    write_game_view_wstring_00658f20(writer, reinterpret_cast<const void*>(self + 0x128u), 2);
    network::lower_protocol_00658e80(writer, nullptr, view_field(self, 0x13cu));
    network::lower_protocol_00658e70(writer, nullptr, view_field(self, 0x148u));
    const auto head = view_field(self, 0x144u);
    if (head != 0) {
        for (auto cur = view_field(head); cur != head; cur = view_field(cur)) {
            network::lower_protocol_00658ee0(writer, nullptr, static_cast<ViewWord>(cur + 8u), 1);
            write_game_view_bytebuf_00658f60(writer,
                reinterpret_cast<const void*>(view_field(cur, 0x18u)), 2);
        }
    }
    network::lower_protocol_00658e70(writer, nullptr, 0);
    ViewWord out_buf = 0;
    network::lower_protocol_00659070(writer, nullptr, nr::platform::ptr_to_u32(&out_buf), 1);
    view_ref_assign(self + 0xfcu, out_buf);
    view_ref_release(out_buf);
    network::lower_protocol_00658c60(writer, nullptr);
    return 0x186dcu;
}

// Main 00644030: AddEntityOp::CheckResponse (vtable slot 5).
std::uint32_t __fastcall add_entity_op_check_response_00644030(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto reply = view_field(self, 0x100u);
    std::uint8_t reader[0x10]{};
    network::construct_protocol_reader_006514b0(reader, nullptr,
        reply != 0 ? reinterpret_cast<const void*>(view_field(reply, 8u)) : nullptr,
        reply != 0 ? view_field(reply, 0x0cu) : 0u);
    const auto hdr_type = static_cast<std::uint8_t>(network::read_protocol_byte_00651630(reader, nullptr));
    const auto svc = static_cast<std::uint16_t>(network::read_protocol_word_00651640(reader, nullptr));
    const auto msg = static_cast<std::uint16_t>(network::read_protocol_word_00651640(reader, nullptr));
    if (hdr_type != 5 || svc != 2 || msg != 1) return server_request_bad_reply_0067cd70(self);
    const auto status = static_cast<std::int16_t>(network::read_protocol_word_00651640(reader, nullptr));
    if (status >= 0 && view_field<std::uint8_t>(self, 0x14cu) != 0 &&
        (view_field<std::uint8_t>(self, 0x104u) & 0x10u) != 0) {
        const auto addr_len = network::read_protocol_byte_00651630(reader, nullptr) & 0xffu;
        const auto obj = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x10));
        if (obj != 0) {
            const void* const raw = network::take_protocol_bytes_006514f0(reader, nullptr, addr_len);
            construct_game_view_binary_value_0064def0(reinterpret_cast<void*>(obj), nullptr, raw, addr_len, 0);
        }
        view_ref_assign(self + 0x138u, obj);
    }
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(status));
}

// Main 0062CBF0 / 006496D0: RemoveEntityOp destructor.
void destroy_remove_entity_op_006496d0(std::uintptr_t self) {
    view_ref_release(view_field(self, 0x124u));
    view_free_cow_wstring(self + 0x114u);
    view_free_cow_wstring(self + 0x104u);
    destroy_game_view_client_base_0067c7f0(reinterpret_cast<void*>(self), nullptr);
}

void* __fastcall delete_remove_entity_op_006496b0(void* receiver, void*, std::uint32_t flags) {
    destroy_remove_entity_op_006496d0(reinterpret_cast<std::uintptr_t>(receiver));
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

void* __fastcall delete_initial_remove_entity_op_0062cbd0(void* receiver, void*, std::uint32_t flags) {
    destroy_remove_entity_op_006496d0(reinterpret_cast<std::uintptr_t>(receiver));
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

// Main 00649820: RemoveEntityOp::GetNextRequest (vtable slot 4).
std::uint32_t __fastcall remove_entity_op_get_next_request_00649820(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    std::uint8_t writer[0x1c]{};
    network::lower_protocol_00658c10(writer, nullptr, view_field<std::uint8_t>(self, 0x94u), 1);
    network::write_protocol_stream_byte_00658e40(writer, nullptr, 5);
    network::lower_protocol_00658e70(writer, nullptr, 2);
    const auto is_service = view_field<std::uint8_t>(self, 0x128u) != 0 ? 1u : 0u;
    network::lower_protocol_00658e70(writer, nullptr, 0xd0u + is_service);
    write_game_view_wstring_00658f20(writer, reinterpret_cast<const void*>(self + 0x104u), 2);
    if (is_service != 0) {
        write_game_view_wstring_00658f20(writer, reinterpret_cast<const void*>(self + 0x114u), 2);
        write_game_view_bytebuf_00658f60(writer,
            reinterpret_cast<const void*>(view_field(self, 0x124u)), 1);
    }
    ViewWord out_buf = 0;
    network::lower_protocol_00659070(writer, nullptr, nr::platform::ptr_to_u32(&out_buf), 1);
    view_ref_assign(self + 0xfcu, out_buf);
    view_ref_release(out_buf);
    network::lower_protocol_00658c60(writer, nullptr);
    return 0x186dcu;
}

// Main 00649970: RemoveEntityOp::CheckResponse (vtable slot 5).
std::uint32_t __fastcall remove_entity_op_check_response_00649970(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto reply = view_field(self, 0x100u);
    std::uint8_t reader[0x10]{};
    network::construct_protocol_reader_006514b0(reader, nullptr,
        reply != 0 ? reinterpret_cast<const void*>(view_field(reply, 8u)) : nullptr,
        reply != 0 ? view_field(reply, 0x0cu) : 0u);
    const auto hdr_type = static_cast<std::uint8_t>(network::read_protocol_byte_00651630(reader, nullptr));
    const auto svc = static_cast<std::uint16_t>(network::read_protocol_word_00651640(reader, nullptr));
    const auto msg = static_cast<std::uint16_t>(network::read_protocol_word_00651640(reader, nullptr));
    if (hdr_type != 5 || svc != 2 || msg != 1) return server_request_bad_reply_0067cd70(self);
    const auto status = static_cast<std::int16_t>(network::read_protocol_word_00651640(reader, nullptr));
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(status));
}

// Main 006441C0: constructs a WONAPI::DirEntity (0x7C bytes).
void* __fastcall delete_dir_entity_006442a0(void* receiver, void*, std::uint32_t flags) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    if (const auto acl_head = view_field(self, 0x74u)) {
        auto cur = view_field(acl_head);
        while (cur != acl_head) {
            const auto next = view_field(cur);
            menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(cur));
            cur = next;
        }
        menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(acl_head));
        view_field(self, 0x74u) = 0;
        view_field(self, 0x78u) = 0;
    }
    if (const auto data_head = view_field(self, 0x68u)) {
        auto cur = view_field(data_head);
        while (cur != data_head) {
            const auto next = view_field(cur);
            destroy_game_view_key_value_0062c9c0(reinterpret_cast<void*>(cur + 8u), nullptr);
            menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(cur));
            cur = next;
        }
        menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(data_head));
        view_field(self, 0x68u) = 0;
        view_field(self, 0x6cu) = 0;
    }
    view_ref_release(view_field(self, 0x60u));
    view_free_cow_wstring(self + 0x2cu);
    view_free_cow_wstring(self + 0x1cu);
    view_free_cow_wstring(self + 0x0cu);
    view_field(self) = nr::platform::ptr_to_u32(network::protocol_stream_view_006fc674);
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

static void* const dir_entity_table_006fc978[1]{
    reinterpret_cast<void*>(delete_dir_entity_006442a0),
};

std::uintptr_t construct_dir_entity_006441c0(void* mem) {
    const auto self = reinterpret_cast<std::uintptr_t>(mem);
    std::memset(mem, 0, 0x7c);
    const auto data_head = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x1c));
    view_field(data_head) = static_cast<ViewWord>(data_head);
    view_field(data_head, 4u) = static_cast<ViewWord>(data_head);
    view_field(self, 0x68u) = static_cast<ViewWord>(data_head);
    const auto acl_head = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x18));
    view_field(acl_head) = static_cast<ViewWord>(acl_head);
    view_field(acl_head, 4u) = static_cast<ViewWord>(acl_head);
    view_field(self, 0x74u) = static_cast<ViewWord>(acl_head);
    view_field(self) = nr::platform::ptr_to_u32(dir_entity_table_006fc978);
    return self;
}

// Main 00645730: DirEntityRequest::Pack into WriteBuffer.
void dir_entity_pack_00645730(std::uintptr_t req, void* writer, std::uint32_t mode) {
    auto flags = view_field(req, 8u);
    if ((flags & 2u) != 0 && (flags & 5u) != 0) flags |= 0x10u;
    network::lower_protocol_00658e80(writer, nullptr, flags);
    if (mode == 0) {
        network::lower_protocol_00658e70(writer, nullptr, 0);
    } else if (mode == 1) {
        network::write_protocol_stream_byte_00658e40(writer, nullptr, 0x44);
    }
    write_game_view_wstring_00658f20(writer, reinterpret_cast<const void*>(req + 0x0cu), 2);
    network::lower_protocol_00658e70(writer, nullptr, view_field<std::uint16_t>(req, 0x2cu));
    const auto set_head = view_field(req, 0x20u);
    if (set_head != 0) {
        auto* const head = reinterpret_cast<GameViewRbNode*>(set_head);
        auto* node = head->left;
        while (node != head) {
            network::lower_protocol_00658ee0(writer, nullptr,
                nr::platform::ptr_to_u32(node) + 0x0cu, 1);
            auto* next = node->right;
            if (*reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(next) + 0x1du) == 0) {
                node = next;
                while (*reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(node->left) + 0x1du) == 0) {
                    node = node->left;
                }
            } else {
                auto* parent = node->parent;
                while (node == parent->right) {
                    node = parent;
                    parent = parent->parent;
                }
                if (node->right != parent) node = parent;
            }
        }
    }
}

// Main 00644530: unpacks DirEntity list from directory reply buffer.
std::uint32_t dir_entity_unpack_00644530(
    const void* raw_data, std::uint32_t raw_len, void* out_list, std::uint8_t* out_seq) {
    std::uint8_t reader[0x10]{};
    network::construct_protocol_reader_006514b0(reader, nullptr, raw_data, raw_len);
    const auto hdr_type = static_cast<std::uint8_t>(network::read_protocol_byte_00651630(reader, nullptr));
    const auto svc = static_cast<std::uint16_t>(network::read_protocol_word_00651640(reader, nullptr));
    const auto msg = static_cast<std::uint16_t>(network::read_protocol_word_00651640(reader, nullptr));
    if (hdr_type != 5 || svc != 2 || msg != 3) return 0x186e0u;
    const auto status = static_cast<std::int16_t>(network::read_protocol_word_00651640(reader, nullptr));
    if (status < 0) return static_cast<std::uint32_t>(static_cast<std::int32_t>(status));
    const auto seq = static_cast<std::uint8_t>(network::read_protocol_byte_00651630(reader, nullptr));
    if (out_seq != nullptr) *out_seq = seq;
    const bool more_packets = (seq & 0x80u) == 0;
    const auto flags = network::read_protocol_dword_00651650(reader, nullptr);
    const bool default_dir = ((~flags) >> 1) & 1u;
    const bool default_svc = (flags & 5u) == 0;
    const auto count = network::read_protocol_word_00651640(reader, nullptr) & 0xffffu;
    const auto list_addr = reinterpret_cast<std::uintptr_t>(out_list);

    for (std::uint32_t i = 0; i < count; ++i) {
        void* const mem = menus::allocate_no_track_object_00401d10(0x7c);
        const auto ent = mem != nullptr ? construct_dir_entity_006441c0(mem) : 0u;
        if (ent == 0) continue;
        InterlockedIncrement(reinterpret_cast<volatile LONG*>(ent + 4u));
        if ((flags & 0x10u) != 0) {
            view_field<std::uint8_t>(ent, 8u) =
                static_cast<std::uint8_t>(network::read_protocol_byte_00651630(reader, nullptr));
        }
        const auto etype = view_field<std::uint8_t>(ent, 8u);
        const bool is_svc = (etype == 0x53u) || default_svc;
        const bool is_dir = (etype == 0x44u) || default_dir;
        if (is_svc) {
            if ((flags & 0x01000000u) != 0)
                read_game_view_protocol_wstring_006518d0(reader, reinterpret_cast<void*>(ent + 0x0cu), 2);
            if ((flags & 0x02000000u) != 0)
                read_game_view_protocol_wstring_006518d0(reader, reinterpret_cast<void*>(ent + 0x1cu), 2);
            if ((flags & 0x04000000u) != 0) {
                const auto bb = read_game_view_protocol_bytebuf_006518f0(reader, 1);
                view_ref_assign(ent + 0x60u, bb);
                view_ref_release(bb);
            }
        } else if (is_dir) {
            if ((flags & 0x00010000u) != 0)
                read_game_view_protocol_wstring_006518d0(reader, reinterpret_cast<void*>(ent + 0x0cu), 2);
            if ((flags & 0x00020000u) != 0)
                read_game_view_protocol_wstring_006518d0(reader, reinterpret_cast<void*>(ent + 0x1cu), 2);
            if ((flags & 0x00040000u) != 0)
                view_field<std::uint8_t>(ent, 0x5cu) =
                    network::read_protocol_byte_00651630(reader, nullptr) != 0 ? 1u : 0u;
        }
        if ((flags & 0x20u) != 0)
            read_game_view_protocol_wstring_006518d0(reader, reinterpret_cast<void*>(ent + 0x2cu), 2);
        if ((flags & 0x100u) != 0) view_field(ent, 0x3cu) = network::read_protocol_dword_00651650(reader, nullptr);
        if ((flags & 0x40u) != 0) view_field(ent, 0x44u) = network::read_protocol_dword_00651650(reader, nullptr);
        if ((flags & 0x80u) != 0) view_field(ent, 0x50u) = network::read_protocol_dword_00651650(reader, nullptr);
        if ((flags & 0x2000u) != 0) view_field(ent, 0x40u) = network::read_protocol_dword_00651650(reader, nullptr);
        if ((flags & 0x8000u) != 0) {
            view_field(ent, 0x48u) = network::read_protocol_dword_00651650(reader, nullptr);
            view_field(ent, 0x54u) = network::read_protocol_dword_00651650(reader, nullptr);
        }
        if ((flags & 0x4000u) != 0) {
            view_field(ent, 0x4cu) = network::read_protocol_dword_00651650(reader, nullptr);
            view_field(ent, 0x58u) = network::read_protocol_dword_00651650(reader, nullptr);
        }
        if ((flags & 0x800u) != 0) {
            const auto dobj_count = network::read_protocol_word_00651640(reader, nullptr) & 0xffffu;
            for (std::uint32_t d = 0; d < dobj_count; ++d) {
                std::uint8_t kv[0x14]{};
                reset_native_string_0062e250(kv, nullptr, 0);
                if ((flags & 0x200u) != 0) read_game_view_protocol_string_006517d0(reader, kv, 1);
                if ((flags & 0x400u) != 0) {
                    const auto bb = read_game_view_protocol_bytebuf_006518f0(reader, 2);
                    view_ref_assign(reinterpret_cast<std::uintptr_t>(kv + 0x10), bb);
                    view_ref_release(bb);
                }
                const auto dhead = view_field(ent, 0x68u);
                const auto dprev = view_field(dhead, 4u);
                const auto dnode = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x1c));
                view_field(dnode) = dhead;
                view_field(dnode, 4u) = dprev != 0 ? dprev : static_cast<ViewWord>(dnode);
                view_field(dhead, 4u) = static_cast<ViewWord>(dnode);
                view_field(view_field(dnode, 4u)) = static_cast<ViewWord>(dnode);
                copy_game_view_key_value_00634c90(reinterpret_cast<void*>(dnode + 8u), kv);
                view_field(ent, 0x6cu) = view_field(ent, 0x6cu) + 1u;
                destroy_game_view_key_value_0062c9c0(kv, nullptr);
            }
        }
        if ((flags & 0x1000u) != 0) {
            const auto acl_groups = network::read_protocol_word_00651640(reader, nullptr) & 0xffffu;
            for (std::uint32_t g = 0; g < acl_groups; ++g) {
                const auto perm = static_cast<std::uint8_t>(network::read_protocol_byte_00651630(reader, nullptr));
                const auto entries = network::read_protocol_word_00651640(reader, nullptr) & 0xffffu;
                for (std::uint32_t e = 0; e < entries; ++e) {
                    const auto a0 = network::read_protocol_dword_00651650(reader, nullptr);
                    const auto a1 = network::read_protocol_dword_00651650(reader, nullptr);
                    const auto a2 = static_cast<std::uint16_t>(network::read_protocol_word_00651640(reader, nullptr));
                    const auto ahead = view_field(ent, 0x74u);
                    const auto aprev = view_field(ahead, 4u);
                    const auto anode = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x18));
                    view_field(anode) = ahead;
                    view_field(anode, 4u) = aprev != 0 ? aprev : static_cast<ViewWord>(anode);
                    view_field(ahead, 4u) = static_cast<ViewWord>(anode);
                    view_field(view_field(anode, 4u)) = static_cast<ViewWord>(anode);
                    view_field<std::uint8_t>(anode, 8u) = perm;
                    view_field(anode, 0x0cu) = a0;
                    view_field(anode, 0x10u) = a1;
                    view_field<std::uint16_t>(anode, 0x14u) = a2;
                    view_field(ent, 0x78u) = view_field(ent, 0x78u) + 1u;
                }
            }
        }
        const auto lhead = view_field(list_addr, 4u);
        const auto lprev = view_field(lhead, 4u);
        const auto lnode = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x0c));
        view_field(lnode) = lhead;
        view_field(lnode, 4u) = lprev != 0 ? lprev : static_cast<ViewWord>(lnode);
        view_field(lhead, 4u) = static_cast<ViewWord>(lnode);
        view_field(view_field(lnode, 4u)) = static_cast<ViewWord>(lnode);
        InterlockedIncrement(reinterpret_cast<volatile LONG*>(ent + 4u));
        view_field(lnode, 8u) = static_cast<ViewWord>(ent);
        view_field(list_addr, 8u) = view_field(list_addr, 8u) + 1u;
        view_ref_release(ent);
    }
    return more_packets ? 0x186dcu : 0u;
}

// Main 006474E0: GetDirOp::GetNextRequest (vtable slot 4).
std::uint32_t __fastcall get_dir_op_get_next_request_006474e0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    std::uint8_t writer[0x1c]{};
    network::lower_protocol_00658c10(writer, nullptr, view_field<std::uint8_t>(self, 0x94u), 1);
    network::write_protocol_stream_byte_00658e40(writer, nullptr, 5);
    network::lower_protocol_00658e70(writer, nullptr, 2);
    network::lower_protocol_00658e70(writer, nullptr, 0x67);
    dir_entity_pack_00645730(view_field(self, 0x104u), writer, 0);
    ViewWord out_buf = 0;
    network::lower_protocol_00659070(writer, nullptr, nr::platform::ptr_to_u32(&out_buf), 1);
    view_ref_assign(self + 0xfcu, out_buf);
    view_ref_release(out_buf);
    network::lower_protocol_00658c60(writer, nullptr);
    return 0x186dcu;
}

// Main 006475F0: GetDirOp::CheckResponse (vtable slot 5).
std::uint32_t __fastcall get_dir_op_check_response_006475f0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto reply = view_field(self, 0x100u);
    const auto req = view_field(self, 0x104u);
    const auto rc = dir_entity_unpack_00644530(
        reply != 0 ? reinterpret_cast<const void*>(view_field(reply, 8u)) : nullptr,
        reply != 0 ? view_field(reply, 0x0cu) : 0u,
        reinterpret_cast<void*>(req + 0x30u), nullptr);
    view_field(req, 0x50u) = rc;
    if (rc == 0x186e0u) return server_request_bad_reply_0067cd70(self);
    return rc;
}

// Main 006474D0 / 006457F0: GetDirOp::Reset (vtable slot 6).
void __fastcall get_dir_op_reset_006474d0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto req = view_field(self, 0x104u);
    if (req == 0) return;
    const auto head = view_field(req, 0x34u);
    if (head != 0) {
        auto cur = view_field(head);
        while (cur != head) {
            const auto next = view_field(cur);
            view_ref_release(view_field(cur, 8u));
            menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(cur));
            cur = next;
        }
        view_field(head) = head;
        view_field(head, 4u) = head;
        view_field(req, 0x38u) = 0;
    }
}

// Main 0068F440 / 00698460: DBProxyOp destructor.
void* __fastcall delete_db_proxy_op_00698460(void* receiver, void*, std::uint32_t flags) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_free_cow_string(self + 0x130u);
    view_ref_release(view_field(self, 0x12cu));
    network::lower_protocol_00658c60(reinterpret_cast<void*>(self + 0x110u), nullptr);
    view_ref_release(view_field(self, 0x10cu));
    destroy_game_view_client_base_0067c7f0(receiver, nullptr);
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

// Main 006985C0: DBProxyOp::GetNextRequest.
std::uint32_t __fastcall db_proxy_op_get_next_request_006985c0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    std::uint8_t writer[0x1c]{};
    network::lower_protocol_00658c10(writer, nullptr, view_field<std::uint8_t>(self, 0x94u), 1);
    network::write_protocol_stream_byte_00658e40(writer, nullptr, 5);
    network::lower_protocol_00658e70(writer, nullptr, 0x0e);
    network::lower_protocol_00658e70(writer, nullptr, view_field<std::uint16_t>(self, 0x104u));
    network::lower_protocol_00658e70(writer, nullptr, view_field<std::uint16_t>(self, 0x108u));
    write_game_view_bytebuf_00658f60(writer, reinterpret_cast<const void*>(view_field(self, 0x10cu)), 0);
    ViewWord out_buf = 0;
    network::lower_protocol_00659070(writer, nullptr, nr::platform::ptr_to_u32(&out_buf), 1);
    view_ref_assign(self + 0xfcu, out_buf);
    view_ref_release(out_buf);
    network::lower_protocol_00658c60(writer, nullptr);
    return 0x186dcu;
}

// Main 006986F0: DBProxyOp::CheckResponse.
std::uint32_t __fastcall db_proxy_op_check_response_006986f0(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto reply = view_field(self, 0x100u);
    std::uint8_t reader[0x10]{};
    network::construct_protocol_reader_006514b0(reader, nullptr,
        reply != 0 ? reinterpret_cast<const void*>(view_field(reply, 8u)) : nullptr,
        reply != 0 ? view_field(reply, 0x0cu) : 0u);
    const auto hdr_type = static_cast<std::uint8_t>(network::read_protocol_byte_00651630(reader, nullptr));
    const auto svc = static_cast<std::uint16_t>(network::read_protocol_word_00651640(reader, nullptr));
    view_field<std::uint16_t>(self, 0x106u) = static_cast<std::uint16_t>(network::read_protocol_word_00651640(reader, nullptr));
    view_field<std::uint16_t>(self, 0x10au) = static_cast<std::uint16_t>(network::read_protocol_word_00651640(reader, nullptr));
    const auto status = static_cast<std::int16_t>(network::read_protocol_word_00651640(reader, nullptr));
    read_game_view_protocol_string_006517d0(reader, reinterpret_cast<void*>(self + 0x130u), 2);
    const auto seq = static_cast<std::int8_t>(network::read_protocol_byte_00651630(reader, nullptr));
    if (hdr_type != 5 || svc != 0x0e) return server_request_bad_reply_0067cd70(self);
    const auto pos = view_field(reinterpret_cast<std::uintptr_t>(reader), 0u);
    const auto end = view_field(reinterpret_cast<std::uintptr_t>(reader), 8u);
    if (static_cast<std::int32_t>(pos) < static_cast<std::int32_t>(end)) {
        const auto base_ptr = view_field(reinterpret_cast<std::uintptr_t>(reader), 4u);
        network::lower_protocol_00658db0(reinterpret_cast<void*>(self + 0x110u), nullptr,
            base_ptr + pos, end - pos);
    }
    if (seq < 0) {
        ViewWord out_buf = 0;
        network::lower_protocol_00659070(reinterpret_cast<void*>(self + 0x110u), nullptr,
            nr::platform::ptr_to_u32(&out_buf), 1);
        view_ref_assign(self + 0x12cu, out_buf);
        view_ref_release(out_buf);
        return static_cast<std::uint32_t>(static_cast<std::int32_t>(status));
    }
    return 0x186dcu;
}

void __fastcall db_proxy_op_reset_006988b0(void*, void*) {}

static void* const db_proxy_op_table_006fcf84[7]{
    reinterpret_cast<void*>(delete_db_proxy_op_00698460),
    reinterpret_cast<void*>(server_request_run_0067d980),
    reinterpret_cast<void*>(finish_game_view_client_0067daa0),
    reinterpret_cast<void*>(server_request_callback_0067d110),
    reinterpret_cast<void*>(db_proxy_op_get_next_request_006985c0),
    reinterpret_cast<void*>(db_proxy_op_check_response_006986f0),
    reinterpret_cast<void*>(db_proxy_op_reset_006988b0),
};

// Main 00698320: constructs WONAPI::DBProxyOp (0x140 bytes).
std::uintptr_t construct_db_proxy_op_00698320(void* mem, void* context) {
    const auto self = reinterpret_cast<std::uintptr_t>(mem);
    construct_game_view_client_base_0067c650(mem, nullptr, context);
    view_field<std::uint16_t>(self, 0x104u) = 0;
    view_field<std::uint16_t>(self, 0x106u) = 0;
    view_field<std::uint16_t>(self, 0x108u) = 0;
    view_field<std::uint16_t>(self, 0x10au) = 0;
    view_field(self, 0x10cu) = 0;
    network::lower_protocol_00658c10(reinterpret_cast<void*>(self + 0x110u), nullptr, 0, 1);
    view_field(self, 0x12cu) = 0;
    view_field(self, 0x130u) = 0;
    view_field(self, 0x134u) = 0;
    view_field(self, 0x138u) = 0;
    view_field(self, 0x13cu) = 0;
    view_field(self) = nr::platform::ptr_to_u32(db_proxy_op_table_006fcf84);
    return self;
}

// Main 00625230: completion callback for request_game_view_histories_00624fa0.
void __cdecl game_view_histories_complete_00625230(void* operation) {
    const auto op = reinterpret_cast<std::uintptr_t>(operation);
    const auto gate_addr = reinterpret_cast<std::uintptr_t>(game_view_gate_00f997ad);
    const auto status = view_field(op, 0x34u);
    if (status == 0 && view_field(gate_addr) != 0) {
        const auto cur_op = view_field(gate_addr);
        const auto reply = view_field(cur_op, 0x12cu);
        if (reply != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(reply + 4u));
        std::uint8_t reader[0x10]{};
        network::construct_protocol_reader_006514b0(reader, nullptr,
            reply != 0 ? reinterpret_cast<const void*>(view_field(reply, 8u)) : nullptr,
            reply != 0 ? view_field(reply, 0x0cu) : 0u);
        view_ref_release(reply);
        const auto has_hist = network::read_protocol_byte_00651630(reader, nullptr);
        if (has_hist != 0) {
            const auto count = static_cast<std::int8_t>(network::read_protocol_byte_00651630(reader, nullptr));
            const auto base_idx = static_cast<std::int32_t>(view_bss<std::uint32_t>(0x00f95248));
            for (std::int32_t i = 0; i < count; ++i) {
                const auto idx = base_idx + i;
                auto* const dst = game_view_history_results_00f955a8 + idx * 0x64;
                *reinterpret_cast<std::uint32_t*>(dst) = view_bss<std::uint32_t>(0x00f95268 + idx * 0x0d);
                *reinterpret_cast<std::uint32_t*>(dst + 0x04) = network::read_protocol_dword_00651650(reader, nullptr);
                *reinterpret_cast<std::uint32_t*>(dst + 0x08) = network::read_protocol_dword_00651650(reader, nullptr);
                *reinterpret_cast<std::uint32_t*>(dst + 0x0c) = network::read_protocol_dword_00651650(reader, nullptr);
                *reinterpret_cast<std::uint32_t*>(dst + 0x10) = network::read_protocol_dword_00651650(reader, nullptr);
                *reinterpret_cast<std::uint32_t*>(dst + 0x14) = network::read_protocol_dword_00651650(reader, nullptr);
                for (std::int32_t t = 0; t < 4; ++t) {
                    dst[0x18 + t] = static_cast<std::uint8_t>(network::read_protocol_byte_00651630(reader, nullptr));
                }
                for (std::int32_t t = 0; t < 4; ++t) {
                    for (std::int32_t k = 0; k < 9; ++k) {
                        *reinterpret_cast<std::uint16_t*>(dst + 0x1c + (t * 9 + k) * 2) =
                            static_cast<std::uint16_t>(network::read_protocol_word_00651640(reader, nullptr));
                    }
                }
            }
            view_bss<std::uint32_t>(0x00f95248) = static_cast<std::uint32_t>(base_idx + count);
        } else {
            view_bss<std::uint32_t>(0x00f95248) = 0;
            view_bss<std::uint32_t>(0x00f95240) = view_bss<std::uint32_t>(0x00f95240) + 1u;
            menus::write_race_result_report_0061ce50("...ReadBufferException getting skill histories.");
        }
    } else {
        view_bss<std::uint32_t>(0x00f95248) = 0;
        view_bss<std::uint32_t>(0x00f95240) = view_bss<std::uint32_t>(0x00f95240) + 1u;
        const auto err_str = reinterpret_cast<const char*>(network::lower_protocol_00696800(status));
        char msg[128]{};
        format_006c4f81(msg, "...(%.50s) - get skill info", err_str);
        menus::write_race_result_report_0061ce50(msg);
    }
    const auto state = view_bss<std::uint32_t>(0x00f95238);
    if (view_bss<std::uint32_t>(0x00f95248) == 0) {
        if (state != 7u) {
            view_bss<std::uint32_t>(0x00f95238) = 2u;
            const auto rate = network::task_rate_005f7c50();
            const auto now = network::interrupt_count_005f7cd0();
            view_bss<std::uint32_t>(0x00f95244) = static_cast<std::uint32_t>(now + rate * 10);
            report_game_view_status_0061ce00(0x22, nullptr);
        }
    } else if (state != 7u) {
        view_bss<std::uint32_t>(0x00f95238) = 1u;
    }
    if (const auto old_gate = view_field(gate_addr)) {
        view_ref_release(old_gate);
        view_field(gate_addr) = 0;
    }
    view_ref_release(op);
}

// Main 00625580: completion callback for request_game_view_summaries_00625710.
void __cdecl game_view_summaries_complete_00625580(void* operation) {
    const auto op = reinterpret_cast<std::uintptr_t>(operation);
    const auto gate_addr = reinterpret_cast<std::uintptr_t>(game_view_gate_00f997ad);
    const auto status = view_field(op, 0x34u);
    if (status == 0 && view_field(gate_addr) != 0) {
        const auto batch = view_bss<std::uint32_t>(0x00f95250);
        const auto done = view_bss<std::uint32_t>(0x00f9524c) + batch;
        view_bss<std::uint32_t>(0x00f9524c) = done;
        if (view_bss<std::uint32_t>(0x00f95238) != 7u) {
            view_bss<std::uint32_t>(0x00f95238) = 4u;
            if (*static_cast<volatile std::uint8_t*>(game_view_verbose_00f9cd50) != 0) {
                char msg[128]{};
                format_006c4f81(msg, "...Succeeded putting records [%d..%d]",
                    static_cast<std::int32_t>(done - batch), static_cast<std::int32_t>(done - 1u));
                menus::write_race_result_report_0061ce50(msg);
            }
        }
    } else {
        view_bss<std::uint32_t>(0x00f95240) = view_bss<std::uint32_t>(0x00f95240) + 1u;
        if (view_bss<std::uint32_t>(0x00f95238) != 7u) {
            view_bss<std::uint32_t>(0x00f95238) = 5u;
            const auto rate = network::task_rate_005f7c50();
            const auto now = network::interrupt_count_005f7cd0();
            view_bss<std::uint32_t>(0x00f95244) = static_cast<std::uint32_t>(now + rate * 10);
        }
        const auto err_str = reinterpret_cast<const char*>(network::lower_protocol_00696800(status));
        char msg[128]{};
        format_006c4f81(msg, "...wonPutSkillInfoDone failed - %.50s", err_str);
        menus::write_race_result_report_0061ce50(msg);
        if (const auto cur_gate = view_field(gate_addr)) {
            const auto detail = view_field(cur_gate, 0x134u);
            menus::write_race_result_report_0061ce50(detail != 0
                ? reinterpret_cast<const char*>(detail)
                : reinterpret_cast<const char*>(protocol_native_view_006fc5f8));
        }
    }
    if (const auto old_gate = view_field(gate_addr)) {
        view_ref_release(old_gate);
        view_field(gate_addr) = 0;
    }
    view_ref_release(op);
}

struct InitGameViewVtables {
    InitGameViewVtables() {
        auto copy_slots = [](std::uint8_t* dst, std::uint32_t const (&src)[7]) {
            std::memcpy(dst, src, sizeof(src));
        };
        std::uint32_t const discovery_slots[7]{
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(delete_discovery_add_entity_op_0062ca40)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(server_request_run_0067d980)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(finish_game_view_client_0067daa0)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(server_request_callback_0067d110)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(add_entity_op_get_next_request_00643e50)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(add_entity_op_check_response_00644030)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(game_view_client_default_cleanup_0062c9b0)),
        };
        std::uint32_t const initial_slots[7]{
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(delete_initial_remove_entity_op_0062cbd0)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(server_request_run_0067d980)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(finish_game_view_client_0067daa0)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(server_request_callback_0067d110)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(remove_entity_op_get_next_request_00649820)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(remove_entity_op_check_response_00649970)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(game_view_client_default_cleanup_0062c9b0)),
        };
        std::uint32_t const discovery_base_slots[7]{
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(delete_add_entity_op_00643ae0)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(server_request_run_0067d980)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(finish_game_view_client_0067daa0)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(server_request_callback_0067d110)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(add_entity_op_get_next_request_00643e50)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(add_entity_op_check_response_00644030)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(game_view_client_default_cleanup_0062c9b0)),
        };
        std::uint32_t const client_slots[7]{
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(delete_game_view_client_006473b0)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(server_request_run_0067d980)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(finish_game_view_client_0067daa0)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(server_request_callback_0067d110)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(get_dir_op_get_next_request_006474e0)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(get_dir_op_check_response_006475f0)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(get_dir_op_reset_006474d0)),
        };
        std::uint32_t const initial_base_slots[7]{
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(delete_remove_entity_op_006496b0)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(server_request_run_0067d980)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(finish_game_view_client_0067daa0)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(server_request_callback_0067d110)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(remove_entity_op_get_next_request_00649820)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(remove_entity_op_check_response_00649970)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(game_view_client_default_cleanup_0062c9b0)),
        };
        std::uint32_t const client_base_slots[7]{
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(delete_game_view_client_base_0067c720)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(server_request_run_0067d980)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(finish_game_view_client_0067daa0)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(server_request_callback_0067d110)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(game_view_client_default_handshake_0067c700)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(game_view_client_default_reply_0067c710)),
            nr::platform::ptr_to_u32(reinterpret_cast<const void*>(game_view_client_default_cleanup_0062c9b0)),
        };
        copy_slots(game_view_discovery_table_006fc61c, discovery_slots);
        copy_slots(game_view_initial_table_006fc638, initial_slots);
        copy_slots(game_view_discovery_base_table_006fc958, discovery_base_slots);
        copy_slots(game_view_client_table_006fca08, client_slots);
        copy_slots(game_view_initial_base_table_006fcaa8, initial_base_slots);
        copy_slots(game_view_client_base_table_006fcdb4, client_base_slots);
    }
};
static InitGameViewVtables g_init_game_view_vtables;
} // namespace

// Main 006FC61C, 006FC638, 006FC958, 006FCA08, 006FCAA8, 006FCDB4: 7-slot WONAPI op vtables.
alignas(4) std::uint8_t game_view_discovery_table_006fc61c[28]{};
alignas(4) std::uint8_t game_view_initial_table_006fc638[28]{};
alignas(4) std::uint8_t game_view_discovery_base_table_006fc958[28]{};
alignas(4) std::uint8_t game_view_client_table_006fca08[28]{};
alignas(4) std::uint8_t game_view_initial_base_table_006fcaa8[28]{};
alignas(4) std::uint8_t game_view_client_base_table_006fcdb4[28]{};

// Main 00624FA0, 647 bytes: requests driver skill histories batch via DBProxyOp.
void __cdecl request_game_view_histories_00624fa0() {
    std::uint8_t writer[0x1c]{};
    network::lower_protocol_00658c10(writer, nullptr, 0, 1);
    network::write_protocol_stream_byte_00658e40(writer, nullptr, 1);
    const auto total = static_cast<std::int32_t>(view_bss<std::uint32_t>(0x00f95264));
    const auto done = static_cast<std::int32_t>(view_bss<std::uint32_t>(0x00f95248));
    std::int32_t batch = total - done;
    if (batch > 0x13) batch = 0x13;
    network::write_protocol_stream_byte_00658e40(writer, nullptr, static_cast<std::uint32_t>(batch));
    for (std::int32_t i = 0; i < batch; ++i) {
        const auto driver_id = view_bss<std::uint32_t>(0x00f95268 + (done + i) * 0x0d);
        network::lower_protocol_00658e80(writer, nullptr, driver_id);
    }
    void* const mem = menus::allocate_no_track_object_00401d10(0x140);
    const auto op = mem != nullptr
        ? construct_db_proxy_op_00698320(mem, reinterpret_cast<void*>(view_bss<std::uint32_t>(0x00f9521c)))
        : 0u;
    const auto gate_addr = reinterpret_cast<std::uintptr_t>(game_view_gate_00f997ad);
    view_ref_assign(gate_addr, op);
    if (op != 0) {
        const auto active = view_field(gate_addr);
        view_bss<std::uint32_t>(0x00f95250) = static_cast<std::uint32_t>(batch);
        view_field(active, 0x90u) = 1;
        view_ref_assign(active + 0x8cu,
            view_field(reinterpret_cast<std::uintptr_t>(network::worker_record_view_00f95228)));
        view_field<std::uint16_t>(active, 0x104u) = 0x3edu;
        view_field<std::uint16_t>(active, 0x108u) = 1u;
        ViewWord req_buf = 0;
        network::lower_protocol_00659070(writer, nullptr, nr::platform::ptr_to_u32(&req_buf), 1);
        view_ref_assign(active + 0x10cu, req_buf);
        view_ref_release(req_buf);
        const auto cb = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x0c));
        if (cb != 0) {
            view_field(cb, 4u) = 0;
            view_field(cb, 8u) = nr::platform::ptr_to_u32(&game_view_histories_complete_00625230);
            view_field(cb) = nr::platform::ptr_to_u32(game_view_completion_table_006fc5fc);
        }
        view_ref_assign(active + 0x20u, cb);
        reinterpret_cast<GameViewClient*>(active)->timeout_0064c8a0(0x7530u);
        view_bss<std::uint32_t>(0x00f95238) = 3u;
        if (*static_cast<volatile std::uint8_t*>(game_view_verbose_00f9cd50) != 0) {
            char msg[128]{};
            format_006c4f81(msg, "...Getting skill histories for drivers [%d..%d]",
                done, done + batch - 1);
            menus::write_race_result_report_0061ce50(msg);
        }
    } else {
        view_bss<std::uint32_t>(0x00f95240) = view_bss<std::uint32_t>(0x00f95240) + 1u;
        menus::write_race_result_report_0061ce50("...FAILED new DBProxyOp(...)");
    }
    network::lower_protocol_00658c60(writer, nullptr);
}

// Main 00625710, 1564 bytes: submits updated driver skill summaries batch via DBProxyOp.
void __cdecl request_game_view_summaries_00625710() {
    std::uint8_t writer[0x1c]{};
    network::lower_protocol_00658c10(writer, nullptr, 0, 1);
    const auto track_type = view_bss<std::uint32_t>(0x00f95260);
    network::write_protocol_stream_byte_00658e40(writer, nullptr, track_type);
    network::lower_protocol_00658e80(writer, nullptr, view_bss<std::uint32_t>(0x00f9525c));
    const auto total = static_cast<std::int32_t>(view_bss<std::uint32_t>(0x00f95264));
    const auto sent = static_cast<std::int32_t>(view_bss<std::uint32_t>(0x00f9524c));
    std::int32_t batch = total - sent;
    if (batch > 0x77) batch = 0x77;
    network::write_protocol_stream_byte_00658e40(writer, nullptr, static_cast<std::uint32_t>(batch));
    const auto verbose = *static_cast<volatile std::uint8_t*>(game_view_verbose_00f9cd50);
    for (std::int32_t i = 0; i < batch; ++i) {
        const auto idx = sent + i;
        const auto* const pkt_drv = static_cast<const std::uint8_t*>(view_bss_ptr(0x00f95268 + idx * 0x0d));
        const auto* const hist = game_view_history_results_00f955a8 + idx * 0x64;
        const auto driver_id = *reinterpret_cast<const std::uint32_t*>(pkt_drv);
        const auto finished = pkt_drv[0x0c] != 0 ? 1u : 0u;
        const auto laps = *reinterpret_cast<const std::uint32_t*>(pkt_drv + 4);
        const auto incidents = *reinterpret_cast<const std::uint32_t*>(pkt_drv + 8);
        const auto rating = hist[track_type + 0x18];
        auto last_pts = *reinterpret_cast<const std::int16_t*>(hist + track_type * 18 + 0x2c);
        if (last_pts == 0x7fff) {
            last_pts = 0x7ffe;
        } else if (last_pts == 0) {
            bool all_zero = true;
            for (std::int32_t k = 0; k < 9; ++k) {
                if (*reinterpret_cast<const std::int16_t*>(hist + track_type * 18 + 0x1c + k * 2) != 0) {
                    all_zero = false;
                    break;
                }
            }
            if (all_zero) last_pts = 0x7fff;
        }
        network::lower_protocol_00658e80(writer, nullptr, driver_id);
        network::write_protocol_stream_byte_00658e40(writer, nullptr, finished);
        network::lower_protocol_00658e80(writer, nullptr, laps);
        network::lower_protocol_00658e80(writer, nullptr, incidents);
        network::write_protocol_stream_byte_00658e40(writer, nullptr, rating);
        network::lower_protocol_00658e70(writer, nullptr, static_cast<std::uint16_t>(last_pts));
        if (verbose != 0) {
            char msg[128]{};
            format_006c4f81(msg, "...record:[%2d]F(%d),LC(%d),NI(%d),R(%d),SP(%d)",
                idx, static_cast<std::int32_t>(finished), static_cast<std::int32_t>(laps),
                static_cast<std::int32_t>(incidents), static_cast<std::int32_t>(static_cast<std::int8_t>(rating)),
                static_cast<std::int32_t>(last_pts));
            menus::write_race_result_report_0061ce50(msg);
        }
    }
    void* const mem = menus::allocate_no_track_object_00401d10(0x140);
    const auto op = mem != nullptr
        ? construct_db_proxy_op_00698320(mem, reinterpret_cast<void*>(view_bss<std::uint32_t>(0x00f9521c)))
        : 0u;
    const auto gate_addr = reinterpret_cast<std::uintptr_t>(game_view_gate_00f997ad);
    view_ref_assign(gate_addr, op);
    if (op == 0) {
        menus::write_race_result_report_0061ce50("...Could not new ContextCallOp() to put new records");
        network::lower_protocol_00658c60(writer, nullptr);
        return;
    }
    const auto active = view_field(gate_addr);
    view_field(active, 0x90u) = 1;
    view_bss<std::uint32_t>(0x00f95250) = static_cast<std::uint32_t>(batch);
    view_ref_assign(active + 0x8cu,
        view_field(reinterpret_cast<std::uintptr_t>(network::worker_record_view_00f95228)));
    view_field<std::uint16_t>(active, 0x104u) = 0x3edu;
    view_field<std::uint16_t>(active, 0x108u) = 3u;
    ViewWord req_buf = 0;
    network::lower_protocol_00659070(writer, nullptr, nr::platform::ptr_to_u32(&req_buf), 1);
    view_ref_assign(active + 0x10cu, req_buf);
    view_ref_release(req_buf);
    const auto cb = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x0c));
    if (cb != 0) {
        view_field(cb, 4u) = 0;
        view_field(cb, 8u) = nr::platform::ptr_to_u32(&game_view_summaries_complete_00625580);
        view_field(cb) = nr::platform::ptr_to_u32(game_view_completion_table_006fc5fc);
    }
    view_ref_assign(active + 0x20u, cb);
    reinterpret_cast<GameViewClient*>(active)->timeout_0064c8a0(0x7530u);
    view_bss<std::uint32_t>(0x00f95238) = 6u;
    if (verbose != 0) {
        char msg[128]{};
        format_006c4f81(msg, "...Putting skill records [%d..%d]", sent, sent + batch - 1);
        menus::write_race_result_report_0061ce50(msg);
    }
    network::lower_protocol_00658c60(writer, nullptr);
}

namespace {
// RB-tree lookup by uint16_t key at node+0x0c (payload ptr at node+0x10).
GameViewRbNode* rb_find_u16(void* tree_raw, std::uint16_t key) {
    auto* const tree = static_cast<GameViewRbTree*>(tree_raw);
    if (tree->head == nullptr || tree->nil == nullptr) return tree->head;
    auto* cur = tree->head->parent;
    auto* best = tree->head;
    while (cur != tree->nil) {
        const auto cur_key = *reinterpret_cast<const std::uint16_t*>(
            reinterpret_cast<const std::uint8_t*>(cur) + 0x0cu);
        if (cur_key < key) {
            cur = cur->right;
        } else {
            best = cur;
            cur = cur->left;
        }
    }
    if (best != tree->head) {
        const auto best_key = *reinterpret_cast<const std::uint16_t*>(
            reinterpret_cast<const std::uint8_t*>(best) + 0x0cu);
        if (best_key == key) return best;
    }
    return tree->head;
}

// RB-tree insert/update for uint16_t key at node+0x0c, ref-counted ptr at node+0x10.
GameViewRbNode* rb_find_or_insert_u16(void* tree_raw, std::uint16_t key) {
    auto* const tree = static_cast<GameViewRbTree*>(tree_raw);
    auto* const existing = rb_find_u16(tree_raw, key);
    if (existing != tree->head) return existing;
    auto* const head = tree->head;
    auto* const nil = tree->nil;
    auto* parent = head;
    auto* cur = head->parent;
    bool go_left = true;
    while (cur != nil) {
        parent = cur;
        const auto cur_key = *reinterpret_cast<const std::uint16_t*>(
            reinterpret_cast<const std::uint8_t*>(cur) + 0x0cu);
        if (key < cur_key) {
            go_left = true;
            cur = cur->left;
        } else {
            go_left = false;
            cur = cur->right;
        }
    }
    auto* const node = static_cast<GameViewRbNode*>(menus::allocate_no_track_object_00401d10(0x18));
    std::memset(node, 0, 0x18);
    node->left = nil;
    node->right = nil;
    node->parent = parent;
    *reinterpret_cast<std::uint16_t*>(reinterpret_cast<std::uint8_t*>(node) + 0x0cu) = key;
    if (parent == head) {
        head->parent = node;
        head->left = node;
        head->right = node;
    } else if (go_left) {
        parent->left = node;
        if (parent == head->left) head->left = node;
    } else {
        parent->right = node;
        if (parent == head->right) head->right = node;
    }
    ++tree->size;
    return node;
}

// Main 006267A0: closes stale routing connection if timeout has elapsed.
void close_stale_routing_connection_006267a0(std::uintptr_t conn) {
    if (conn == 0) return;
    bool timed_out = false;
    if (*static_cast<volatile std::uint8_t*>(server_messages_enabled_00f9cd85) != 0) {
        const auto now = network::interrupt_count_005f7cd0();
        const auto rate = network::task_rate_005f7c50();
        if (now - static_cast<std::int32_t>(game_view_interrupt_007566f4) > rate * 10) {
            timed_out = true;
        }
    }
    if (timed_out) {
        reinterpret_cast<GameViewModelService*>(conn)->stop_00636d60();
    }
}

// Main 006276E0: formats mute/ban duration into (number_buf, unit_buf).
void format_game_view_duration_006276e0(std::int32_t seconds, char* num_buf, char* unit_buf) {
    if (seconds == 0) {
        num_buf[0] = '\0';
        std::strcpy(unit_buf, "forever");
        return;
    }
    if (seconds < 60) {
        format_006c4f81(num_buf, " %d", seconds);
        format_006c4f81(unit_buf, "%s%s", " second", seconds > 1 ? "s" : "");
        return;
    }
    std::int32_t minutes = seconds / 60;
    if (minutes < 60) {
        format_006c4f81(num_buf, " %d", minutes);
        format_006c4f81(unit_buf, "%s%s", " minute", minutes > 1 ? "s" : "");
        return;
    }
    std::int32_t hours = minutes / 60;
    if (hours < 24) {
        format_006c4f81(num_buf, " %d", hours);
        format_006c4f81(unit_buf, "%s%s", " hour", hours > 1 ? "s" : "");
        return;
    }
    std::int32_t days = hours / 24;
    if (days < 7) {
        format_006c4f81(num_buf, " %d", days);
        format_006c4f81(unit_buf, "%s%s", " day", days > 1 ? "s" : "");
        return;
    }
    std::int32_t weeks = days / 7;
    format_006c4f81(num_buf, " %d", weeks);
    format_006c4f81(unit_buf, "%s%s", " week", weeks > 1 ? "s" : "");
}

// Main 00627360 (key 6): GroupFlagsChanged routing callback.
void __cdecl pending_cb_group_flags_00627360(void* op_raw) {
    const auto op = reinterpret_cast<std::uintptr_t>(op_raw);
    if (op != 0 && view_field(op, 0x34u) == 0) {
        const auto cur_conn = view_field(reinterpret_cast<std::uintptr_t>(game_view_connection_00f999b3));
        if (cur_conn != 0 && view_field(op, 0x64u) == cur_conn) {
            const auto id = view_field<std::uint16_t>(op, 0x68u);
            auto* const node = rb_find_u16(game_view_cache_first_00f999b7, id);
            auto* const tree = reinterpret_cast<GameViewRbTree*>(game_view_cache_first_00f999b7);
            if (node != tree->head) {
                const auto entry = view_field(reinterpret_cast<std::uintptr_t>(node), 0x10u);
                if (entry != 0) {
                    auto flags = view_field(entry, 0x1eu);
                    if ((view_field<std::uint8_t>(op, 0x6cu) & 1u) != 0) flags |= 1u;
                    else flags &= ~1u;
                    view_field(entry, 0x1eu) = flags;
                    view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) =
                        view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) + 1u;
                }
            }
        } else {
            close_stale_routing_connection_006267a0(view_field(op, 0x64u));
        }
    }
    view_ref_release(op);
}

// Main 00627460 (key 7): ClientJoinedGroup routing callback.
void __cdecl pending_cb_client_joined_group_00627460(void* op_raw) {
    const auto op = reinterpret_cast<std::uintptr_t>(op_raw);
    if (op != 0 && view_field(op, 0x34u) == 0) {
        const auto cur_conn = view_field(reinterpret_cast<std::uintptr_t>(game_view_connection_00f999b3));
        const auto group_id = view_field<std::uint16_t>(reinterpret_cast<std::uintptr_t>(game_view_value_00f9997a));
        if (cur_conn != 0 && view_field(op, 0x64u) == cur_conn &&
            view_field<std::uint16_t>(op, 0x68u) == group_id) {
            const auto client_id = view_field<std::uint16_t>(op, 0x6au);
            auto* const node = rb_find_or_insert_u16(game_view_cache_fifth_00f99a07, client_id);
            const auto slot = reinterpret_cast<std::uintptr_t>(node) + 0x10u;
            if (const auto old = view_field(slot)) {
                view_ref_release(old);
                view_field(slot) = 0;
            }
            view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) =
                view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) + 1u;
        } else {
            close_stale_routing_connection_006267a0(view_field(op, 0x64u));
        }
    }
    view_ref_release(op);
}

// Main 00626F80 (key 8): ClientJoinedServer routing callback.
void* __fastcall delete_client_record_00626f60(void* receiver, void*, std::uint32_t flags) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_free_cow_wstring(self + 8u);
    view_field(self) = nr::platform::ptr_to_u32(network::protocol_stream_view_006fc674);
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

static void* const client_record_table_006fc654[1]{
    reinterpret_cast<void*>(delete_client_record_00626f60),
};

void __cdecl pending_cb_client_joined_server_00626f80(void* op_raw) {
    const auto op = reinterpret_cast<std::uintptr_t>(op_raw);
    if (op != 0 && view_field(op, 0x34u) == 0) {
        const auto cur_conn = view_field(reinterpret_cast<std::uintptr_t>(game_view_connection_00f999b3));
        if (cur_conn != 0 && view_field(op, 0x64u) == cur_conn) {
            const auto info = view_field(op, 0x68u);
            const auto id = info != 0 ? view_field<std::uint16_t>(info, 0x18u) : 0u;
            auto* const tree = reinterpret_cast<GameViewRbTree*>(game_view_cache_first_00f999b7);
            if (rb_find_u16(tree, id) == tree->head) {
                const auto rec = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x22));
                if (rec != 0) {
                    std::memset(reinterpret_cast<void*>(rec), 0, 0x22);
                    view_field(rec) = nr::platform::ptr_to_u32(client_record_table_006fc654);
                    if (info != 0) {
                        reinterpret_cast<GameViewWideString*>(rec + 8u)->substring_0062e600(
                            reinterpret_cast<const void*>(info + 8u), 0, 0xffffffffu);
                        view_field<std::uint16_t>(rec, 0x18u) = view_field<std::uint16_t>(info, 0x18u);
                        view_field(rec, 0x1eu) = view_field(info, 0x1cu);
                    }
                    auto* const node = rb_find_or_insert_u16(tree, id);
                    view_ref_assign(reinterpret_cast<std::uintptr_t>(node) + 0x10u, rec);
                    view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) =
                        view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) + 1u;
                }
            }
        } else {
            close_stale_routing_connection_006267a0(view_field(op, 0x64u));
        }
    }
    view_ref_release(op);
}

// Main 00627D10 (key 9): ClientLeftGroup routing callback.
void __cdecl pending_cb_client_left_group_00627d10(void* op_raw) {
    const auto op = reinterpret_cast<std::uintptr_t>(op_raw);
    if (op != 0 && view_field(op, 0x34u) == 0) {
        const auto cur_conn = view_field(reinterpret_cast<std::uintptr_t>(game_view_connection_00f999b3));
        const auto group_id = view_field<std::uint16_t>(reinterpret_cast<std::uintptr_t>(game_view_value_00f9997a));
        if (cur_conn != 0 && view_field(op, 0x64u) == cur_conn &&
            view_field<std::uint16_t>(op, 0x68u) == group_id) {
            const auto client_id = view_field<std::uint16_t>(op, 0x6au);
            auto* const tree = reinterpret_cast<GameViewRbTree*>(game_view_cache_fifth_00f99a07);
            auto* const node = rb_find_u16(tree, client_id);
            if (node != tree->head) {
                void* out_it = nullptr;
                auto* const next = rb_next_node(node, tree->nil);
                erase_game_view_cache_range_0062f940(tree, nullptr, &out_it,
                    nr::platform::ptr_to_u32(node), nr::platform::ptr_to_u32(next));
                view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) =
                    view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) + 1u;
            }
        }
    }
    view_ref_release(op);
}

// Main 00627220 (key 10): ClientLeftServer routing callback.
void __cdecl pending_cb_client_left_server_00627220(void* op_raw) {
    const auto op = reinterpret_cast<std::uintptr_t>(op_raw);
    if (op != 0 && view_field(op, 0x34u) == 0) {
        const auto cur_conn = view_field(reinterpret_cast<std::uintptr_t>(game_view_connection_00f999b3));
        if (cur_conn != 0 && view_field(op, 0x64u) == cur_conn) {
            const auto client_id = view_field<std::uint16_t>(op, 0x68u);
            auto* const t1 = reinterpret_cast<GameViewRbTree*>(game_view_cache_first_00f999b7);
            auto* const n1 = rb_find_u16(t1, client_id);
            if (n1 != t1->head) {
                void* out_it = nullptr;
                erase_game_view_cache_range_0062f940(t1, nullptr, &out_it,
                    nr::platform::ptr_to_u32(n1),
                    nr::platform::ptr_to_u32(rb_next_node(n1, t1->nil)));
                view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) =
                    view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) + 1u;
            }
            auto* const t2 = reinterpret_cast<GameViewRbTree*>(game_view_cache_second_00f999cb);
            auto* const n2 = rb_find_u16(t2, client_id);
            if (n2 != t2->head) {
                void* out_it = nullptr;
                erase_game_view_cache_range_00630270(t2, nullptr, &out_it,
                    nr::platform::ptr_to_u32(n2),
                    nr::platform::ptr_to_u32(rb_next_node(n2, t2->nil)));
            }
        } else {
            close_stale_routing_connection_006267a0(view_field(op, 0x64u));
        }
    }
    view_ref_release(op);
}

// Main 00627990 (key 13): DataObjectModified routing callback (updates client rating).
void __cdecl pending_cb_data_object_00627990(void* op_raw) {
    const auto op = reinterpret_cast<std::uintptr_t>(op_raw);
    if (op != 0 && view_field(op, 0x34u) == 0 &&
        view_field(reinterpret_cast<std::uintptr_t>(game_view_connection_00f999b3)) != 0) {
        const auto key_ptr = view_bss<std::uint32_t>(0x00f7851c);
        const auto key_len = view_bss<std::uint32_t>(0x00f78520);
        const char* const key_str = key_ptr != 0
            ? reinterpret_cast<const char*>(key_ptr)
            : reinterpret_cast<const char*>(protocol_native_view_006fc5f8);
        if (compare_game_view_character_span_00635290(
                reinterpret_cast<const void*>(op + 0x6cu), nullptr, 0,
                view_field(op, 0x74u), key_str, key_len) == 0) {
            const auto client_id = view_field<std::uint16_t>(op, 0x68u);
            const auto data_buf = view_field(op, 0x7cu);
            if (data_buf != 0 && view_field(data_buf, 0x0cu) >= 4u) {
                const auto val = *reinterpret_cast<const std::uint32_t*>(view_field(data_buf, 8u));
                auto* const t1 = reinterpret_cast<GameViewRbTree*>(game_view_cache_first_00f999b7);
                auto* const node = rb_find_u16(t1, client_id);
                if (node != t1->head) {
                    const auto entry = view_field(reinterpret_cast<std::uintptr_t>(node), 0x10u);
                    if (entry != 0) {
                        view_field(entry, 0x1au) = val;
                        view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) =
                            view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) + 1u;
                    }
                }
            }
        }
    }
    view_ref_release(op);
}

// Main 00626A20 (key 20): GroupCreated routing callback.
void __cdecl pending_cb_group_created_00626a20(void* op_raw) {
    const auto op = reinterpret_cast<std::uintptr_t>(op_raw);
    if (op != 0 && view_field(op, 0x34u) == 0) {
        const auto cur_conn = view_field(reinterpret_cast<std::uintptr_t>(game_view_connection_00f999b3));
        if (cur_conn == 0 || view_field(op, 0x64u) != cur_conn) {
            close_stale_routing_connection_006267a0(view_field(op, 0x64u));
        } else {
            view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) =
                view_field(reinterpret_cast<std::uintptr_t>(game_view_cache_epoch_00f99a23)) + 1u;
        }
    }
    view_ref_release(op);
}

// Main 00626CA0 (key 22): no-op routing callback releasing its op.
void __cdecl pending_cb_noop_00626ca0(void* op_raw) {
    view_ref_release(reinterpret_cast<std::uintptr_t>(op_raw));
}

// Main 00626CD0 (key 39): PeerChat routing callback.
void __cdecl pending_cb_peer_chat_00626cd0(void* op_raw) {
    const auto op = reinterpret_cast<std::uintptr_t>(op_raw);
    if (op != 0 && view_field(op, 0x34u) == 0) {
        const auto display_cb = view_field(reinterpret_cast<std::uintptr_t>(game_view_cleanup_00f9cdb4));
        if (display_cb != 0) {
            const auto sender_id = view_field<std::uint16_t>(op, 0x68u);
            const auto cur_conn = view_field(reinterpret_cast<std::uintptr_t>(game_view_connection_00f999b3));
            std::uint8_t formatted[0x10]{};
            network::lower_protocol_0062e820(formatted, nullptr, 0);
            bool found_sender = false;
            if (cur_conn != 0 && view_field(op, 0x64u) == cur_conn) {
                auto* const t1 = reinterpret_cast<GameViewRbTree*>(game_view_cache_first_00f999b7);
                auto* const node = rb_find_u16(t1, sender_id);
                if (node != t1->head) {
                    const auto entry = view_field(reinterpret_cast<std::uintptr_t>(node), 0x10u);
                    if (entry != 0) {
                        std::uint8_t sep[0x10]{};
                        network::lower_protocol_0062e820(sep, nullptr, 0);
                        static const std::uint16_t kColonSpace[] = {':', ' ', 0};
                        reinterpret_cast<GameViewWideString*>(sep)->assign_00631250(kColonSpace, 2);
                        std::uint8_t prefix[0x10]{};
                        concatenate_game_view_strings_00634a20(prefix,
                            reinterpret_cast<const void*>(entry + 8u), sep);
                        concatenate_game_view_strings_00634a20(formatted, prefix,
                            reinterpret_cast<const void*>(op + 0x6cu));
                        view_free_cow_wstring(reinterpret_cast<std::uintptr_t>(prefix));
                        view_free_cow_wstring(reinterpret_cast<std::uintptr_t>(sep));
                        found_sender = true;
                    }
                }
            }
            if (!found_sender) {
                static const std::uint16_t kUnknownPrefix[] = {'?', ':', ' ', 0};
                std::uint8_t tmp[0x10]{};
                concatenate_game_view_prefix_00634b40(tmp, kUnknownPrefix,
                    reinterpret_cast<const void*>(op + 0x6cu));
                reinterpret_cast<GameViewWideString*>(formatted)->substring_0062e600(tmp, 0, 0xffffffffu);
                view_free_cow_wstring(reinterpret_cast<std::uintptr_t>(tmp));
            }
            const auto text_ptr = view_field(reinterpret_cast<std::uintptr_t>(formatted), 4u);
            const auto is_whisper = (view_field<std::uint8_t>(op, 0x6au) >> 2) & 1u;
            reinterpret_cast<void(__cdecl*)(const void*, std::uint32_t, std::uint32_t)>(display_cb)(
                text_ptr != 0 ? reinterpret_cast<const void*>(text_ptr) : game_view_empty_wide_text_006fc614,
                is_whisper, 0);
            view_free_cow_wstring(reinterpret_cast<std::uintptr_t>(formatted));
        }
    }
    view_ref_release(op);
}

// Main 006275D0 (key 58) & 00627890 (key 59): ClientMuted / ClientBanned callbacks.
void handle_game_view_moderation_cb(void* op_raw, std::int32_t msg_id, bool check_flag) {
    const auto op = reinterpret_cast<std::uintptr_t>(op_raw);
    if (op != 0 && view_field(op, 0x34u) == 0 &&
        (!check_flag || view_field<std::uint8_t>(op, 0x6au) != 0)) {
        const auto display_cb = view_field(reinterpret_cast<std::uintptr_t>(game_view_cleanup_00f9cdb4));
        if (display_cb != 0) {
            char num_buf[32]{};
            char unit_buf[32]{};
            format_game_view_duration_006276e0(
                static_cast<std::int32_t>(view_field(op, 0x6cu)), num_buf, unit_buf);
            char base_msg[256]{};
            network::format_network_message_00619640(base_msg, 256, server_error_code_0061cdf0(msg_id), nullptr);
            std::uint16_t wide_msg[256]{};
            static const std::uint16_t kModFmt[] = {'%', 'S', '%', 'S', '%', 'S', '.', 0};
            format_wide_006c5990(wide_msg, kModFmt, base_msg, num_buf, unit_buf);
            auto fn = reinterpret_cast<void(__cdecl*)(const void*, std::uint32_t, std::uint32_t)>(display_cb);
            fn(wide_msg, 0, 1);
            const auto comment = view_field(op, 0x74u);
            if (comment != 0 && *reinterpret_cast<const std::uint16_t*>(comment) != 0) {
                fn(reinterpret_cast<const void*>(comment), 0, 1);
            }
        }
    }
    view_ref_release(op);
}

void __cdecl pending_cb_muted_006275d0(void* op_raw) {
    handle_game_view_moderation_cb(op_raw, 0x42, true);
}

void __cdecl pending_cb_banned_00627890(void* op_raw) {
    handle_game_view_moderation_cb(op_raw, 0x43, false);
}

// Main 0067A790: PeerAuthOp completion thunk calling vtable[5] on RoutingConnection.
void __cdecl pending_client_auth_complete_0067a790(void* op_raw, void* conn_raw) {
    const auto op = reinterpret_cast<std::uintptr_t>(op_raw);
    const auto conn = reinterpret_cast<std::uintptr_t>(conn_raw);
    if (conn != 0) {
        const auto vt = view_field(conn);
        const auto fn = view_field(vt, 0x14u);
        reinterpret_cast<void(__thiscall*)(void*, void*)>(fn)(conn_raw, op_raw);
    }
    view_ref_release(op);
    view_ref_release(conn);
}

// Main 0066AB40 / 006FCCC4: constructs PeerAuthOp (0x2254 bytes).
void* __fastcall delete_peer_auth_op_0066acb0(void* receiver, void*, std::uint32_t flags) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_ref_release(view_field(self, 0x224cu));
    view_ref_release(view_field(self, 0x2248u));
    view_free_cow_string(self + 0xa8u);
    view_ref_release(view_field(self, 0x8cu));
    view_ref_release(view_field(self, 0x88u));
    destroy_game_view_async_operation_0064c1f0(receiver, nullptr);
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

void __fastcall peer_auth_op_run_0066b750(void* receiver, void*) {
    complete_game_view_timer_0064c420(receiver, nullptr, 0x186a4u);
}

void __fastcall peer_auth_op_cleanup_0066be50(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    cancel_view_transport_timers_0064d3f0(self + 0x44u);
}

std::uint8_t __fastcall peer_auth_op_callback_0066aff0(void*, void*, void*, std::uint32_t) {
    return 1;
}

static void* const peer_auth_op_table_006fccc4[4]{
    reinterpret_cast<void*>(delete_peer_auth_op_0066acb0),
    reinterpret_cast<void*>(peer_auth_op_run_0066b750),
    reinterpret_cast<void*>(peer_auth_op_cleanup_0066be50),
    reinterpret_cast<void*>(peer_auth_op_callback_0066aff0),
};

std::uintptr_t construct_peer_auth_op_0066ab40(
    void* mem, const void* addr, void* auth_ctx, std::uint32_t auth_type,
    void* socket_ptr, std::uint8_t use_session) {
    const auto self = reinterpret_cast<std::uintptr_t>(mem);
    std::memset(mem, 0, 0x2254);
    construct_view_client_transport_0067c230(mem);
    const auto src = reinterpret_cast<std::uintptr_t>(addr);
    view_field<std::uint8_t>(self, 0xa4u) = view_field<std::uint8_t>(src);
    reset_native_string_0062e250(reinterpret_cast<void*>(self + 0xa8u), nullptr, 0);
    assign_native_substring_0062e040(reinterpret_cast<void*>(self + 0xa8u), nullptr,
        reinterpret_cast<const void*>(src + 4u), 0, 0xffffffffu);
    std::memcpy(reinterpret_cast<void*>(self + 0xb8u),
        reinterpret_cast<const void*>(src + 0x14u), 0x11u);
    view_field(self, 0xd0u) = 0;
    view_field(self) = nr::platform::ptr_to_u32(peer_auth_op_table_006fccc4);
    view_ref_assign(self + 0x8cu, reinterpret_cast<std::uintptr_t>(auth_ctx));
    view_field(self, 0x90u) = auth_type;
    view_ref_assign(self + 0x88u, reinterpret_cast<std::uintptr_t>(socket_ptr));
    view_field<std::uint8_t>(self, 0x2247u) = use_session;
    return self;
}

// Main 006FE0B8: RoutingConnection vtable.
void* __fastcall delete_routing_connection_006a5330(void* receiver, void*, std::uint32_t flags) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_ref_release(view_field(self, 0x1bcu));
    for (std::uint32_t i = 0; i < 0x3du; ++i) {
        view_ref_release(view_field(self, 0xc8u + i * 4u));
        view_field(self, 0xc8u + i * 4u) = 0;
    }
    if (const auto head = view_field(self, 0xbcu)) {
        menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(head));
        view_field(self, 0xbcu) = 0;
        view_field(self, 0xc0u) = 0;
    }
    view_ref_release(view_field(self, 0xb0u));
    view_ref_release(view_field(self, 0xacu));
    view_ref_release(view_field(self, 0xa8u));
    view_ref_release(view_field(self, 0xa0u));
    delete_async_socket_00636e70(receiver, nullptr, 0);
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

void __fastcall routing_connection_auth_hook_0067a810(void* receiver, void*, void* op_raw) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto cb = view_field(self, 0xacu);
    if (cb != 0) {
        const auto vt = view_field(cb);
        const auto fn = view_field(vt, 4u);
        if (op_raw != nullptr) InterlockedIncrement(reinterpret_cast<volatile LONG*>(
            reinterpret_cast<std::uintptr_t>(op_raw) + 4u));
        reinterpret_cast<void(__thiscall*)(void*, void*)>(fn)(reinterpret_cast<void*>(cb), op_raw);
    }
}

void __fastcall routing_connection_noop_006a5320(void*, void*) {}

static void* const routing_connection_table_006fe0b8[12]{
    reinterpret_cast<void*>(delete_routing_connection_006a5330),
    reinterpret_cast<void*>(async_socket_noop_0063b620),
    reinterpret_cast<void*>(async_socket_clear_queue_0063b630),
    reinterpret_cast<void*>(async_socket_noop_0063b620),
    reinterpret_cast<void*>(async_socket_close_hook_00636e00),
    reinterpret_cast<void*>(routing_connection_auth_hook_0067a810),
    reinterpret_cast<void*>(routing_connection_noop_006a5320),
    reinterpret_cast<void*>(routing_connection_noop_006a5320),
    reinterpret_cast<void*>(routing_connection_noop_006a5320),
    reinterpret_cast<void*>(routing_connection_noop_006a5320),
    reinterpret_cast<void*>(routing_connection_noop_006a5320),
    reinterpret_cast<void*>(routing_connection_noop_006a5320),
};

// Main 006288B0: completion callback for RoutingRegisterClientOp.
void __cdecl game_view_register_complete_006288b0(void* op_raw) {
    const auto op = reinterpret_cast<std::uintptr_t>(op_raw);
    const auto model_addr = reinterpret_cast<std::uintptr_t>(game_view_pending_model_00f78a59);
    const auto status = view_field(op, 0x34u);
    if (view_field(model_addr) == 0 || status != 0) {
        const auto err_str = reinterpret_cast<const char*>(network::lower_protocol_00696800(status));
        char msg[128]{};
        format_006c4f81(msg, "<%.50s>", err_str);
        report_game_view_status_0061ce00(0x1b, msg);
        const auto conn = view_field(model_addr);
        if (conn != 0) {
            reinterpret_cast<GameViewModelService*>(conn)->stop_00636d60();
            const auto cur = view_field(model_addr);
            if (cur != 0) {
                view_ref_release(cur);
                view_field(model_addr) = 0;
            }
        }
        const auto rate = network::task_rate_005f7c50();
        const auto now = network::interrupt_count_005f7cd0();
        view_field(reinterpret_cast<std::uintptr_t>(game_view_reset_deadline_00f78a5f)) =
            static_cast<ViewWord>(now + rate * 60);
    }
    view_ref_release(op);
}

// Main 006B7360 / 006B74A0 / 006FE7D8: RoutingRegisterClientOp (0xB8 bytes).
void* __fastcall delete_routing_register_op_006b7360(void* receiver, void*, std::uint32_t flags) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    view_free_cow_wstring(self + 0x78u);
    view_free_cow_wstring(self + 0x68u);
    view_ref_release(view_field(self, 0x64u));
    network::lower_protocol_00658c60(reinterpret_cast<void*>(self + 0x44u), nullptr);
    destroy_game_view_async_operation_0064c1f0(receiver, nullptr);
    if ((flags & 1u) != 0) menus::delete_no_track_object_00401cf0(receiver);
    return receiver;
}

void __fastcall routing_register_op_run_006b69f0(void* receiver, void*) {
    complete_game_view_timer_0064c420(receiver, nullptr, 0);
}

void __fastcall routing_register_op_noop_0062d280(void*, void*) {}

static void* const routing_register_op_table_006fe7d8[6]{
    reinterpret_cast<void*>(delete_routing_register_op_006b7360),
    reinterpret_cast<void*>(routing_register_op_run_006b69f0),
    reinterpret_cast<void*>(routing_register_op_noop_0062d280),
    reinterpret_cast<void*>(routing_register_op_noop_0062d280),
    reinterpret_cast<void*>(routing_register_op_noop_0062d280),
    reinterpret_cast<void*>(routing_register_op_noop_0062d280),
};

// Main 006A7C80: allocates and runs RoutingRegisterClientOp on a RoutingConnection.
void routing_register_client_006a7c80(
    std::uintptr_t conn, const void* name_wstr, const void* pass_wstr,
    std::uint32_t host_id, std::uint32_t setup_flags, std::uint32_t client_flags,
    std::uint32_t reg_flags, void* completion) {
    void* const mem = menus::allocate_no_track_object_00401d10(0xb8);
    if (mem == nullptr) return;
    const auto op = reinterpret_cast<std::uintptr_t>(mem);
    std::memset(mem, 0, 0xb8);
    construct_view_client_async_base_0064c170(mem);
    network::lower_protocol_00658c10(reinterpret_cast<void*>(op + 0x44u), nullptr,
        conn != 0 ? view_field<std::uint8_t>(conn, 0x50u) : 2u, 1);
    view_ref_assign(op + 0x64u, conn);
    reinterpret_cast<GameViewWideString*>(op + 0x68u)->substring_0062e600(name_wstr, 0, 0xffffffffu);
    reinterpret_cast<GameViewWideString*>(op + 0x78u)->substring_0062e600(pass_wstr, 0, 0xffffffffu);
    view_field(op, 0x88u) = host_id;
    view_field(op, 0x8cu) = setup_flags;
    view_field(op, 0x90u) = client_flags;
    view_field(op, 0x94u) = reg_flags;
    view_field(op) = nr::platform::ptr_to_u32(routing_register_op_table_006fe7d8);
    InterlockedIncrement(reinterpret_cast<volatile LONG*>(op + 4u));
    view_ref_assign(op + 0x20u, reinterpret_cast<std::uintptr_t>(completion));
    reinterpret_cast<GameViewClient*>(op)->timeout_0064c8a0(0xffffffffu);
    view_ref_release(op);
}

// Main 00629A80: clears game_view_model_bank_00f9cd9c and releases game_view_gate_00f997b4.
void clear_game_view_refresh_state_00629a80() {
    const auto bank_addr = reinterpret_cast<std::uintptr_t>(game_view_model_bank_00f9cd9c);
    const auto count_addr = reinterpret_cast<std::uintptr_t>(game_view_model_count_00f9cd98);
    const auto cap_addr = reinterpret_cast<std::uintptr_t>(game_view_model_capacity_00f9cda0);
    const auto gate_addr = reinterpret_cast<std::uintptr_t>(game_view_gate_00f997b4);
    const auto bank = view_field(bank_addr);
    view_field(count_addr) = 0;
    if (bank != 0) {
        const auto count = view_field(bank - 4u);
        destroy_game_view_array_006c8126(reinterpret_cast<void*>(bank), 0xf8u, count,
            reinterpret_cast<void*>(&destroy_game_view_record_0062d1f0));
        menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(bank - 4u));
    }
    view_field(bank_addr) = 0;
    if (const auto gate = view_field(gate_addr)) {
        view_ref_release(gate);
        view_field(gate_addr) = 0;
    }
    view_field(cap_addr) = 0;
}

struct InitGameViewPendingCallbacks {
    InitGameViewPendingCallbacks() {
        struct Pair { std::uint32_t key; std::uint32_t fn; };
        static_assert(sizeof(Pair) == 8u, "RoutingConnection callback table entry must be 8 bytes");
        const Pair pairs[11] = {
            {6u,  nr::platform::ptr_to_u32(reinterpret_cast<const void*>(&pending_cb_group_flags_00627360))},
            {7u,  nr::platform::ptr_to_u32(reinterpret_cast<const void*>(&pending_cb_client_joined_group_00627460))},
            {8u,  nr::platform::ptr_to_u32(reinterpret_cast<const void*>(&pending_cb_client_joined_server_00626f80))},
            {9u,  nr::platform::ptr_to_u32(reinterpret_cast<const void*>(&pending_cb_client_left_group_00627d10))},
            {10u, nr::platform::ptr_to_u32(reinterpret_cast<const void*>(&pending_cb_client_left_server_00627220))},
            {13u, nr::platform::ptr_to_u32(reinterpret_cast<const void*>(&pending_cb_data_object_00627990))},
            {20u, nr::platform::ptr_to_u32(reinterpret_cast<const void*>(&pending_cb_group_created_00626a20))},
            {22u, nr::platform::ptr_to_u32(reinterpret_cast<const void*>(&pending_cb_noop_00626ca0))},
            {39u, nr::platform::ptr_to_u32(reinterpret_cast<const void*>(&pending_cb_peer_chat_00626cd0))},
            {58u, nr::platform::ptr_to_u32(reinterpret_cast<const void*>(&pending_cb_muted_006275d0))},
            {59u, nr::platform::ptr_to_u32(reinterpret_cast<const void*>(&pending_cb_banned_00627890))},
        };
        std::memcpy(game_view_pending_callbacks_00756700, pairs, sizeof(pairs));
    }
};
static InitGameViewPendingCallbacks g_init_game_view_pending_callbacks;
} // namespace

// Main 00756700: 11-entry (event_id, callback) table (0x58 bytes) for RoutingConnection.
alignas(4) std::uint8_t game_view_pending_callbacks_00756700[0x58]{};

// Main 006A4F10, 161 bytes: constructs WONAPI::RoutingConnection (0x1C0 bytes).
void* __fastcall construct_game_view_pending_client_006a4f10(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    construct_async_socket_00636de0(receiver, 0);
    view_field(self, 0xa0u) = 0;
    view_field(self, 0xa4u) = 0;
    view_field(self, 0xa8u) = 0;
    view_field(self, 0xacu) = 0;
    view_field(self, 0xb0u) = 0;
    view_field(self, 0xb4u) = 0x12cu;
    const auto head = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x0c));
    view_field(head) = static_cast<ViewWord>(head);
    view_field(head, 4u) = static_cast<ViewWord>(head);
    view_field(self, 0xbcu) = static_cast<ViewWord>(head);
    view_field(self, 0xc0u) = 0;
    for (std::uint32_t i = 0; i < 0x3du; ++i) {
        view_field(self, 0xc8u + i * 4u) = 0;
    }
    view_field(self, 0x1bcu) = 0;
    view_field(self) = nr::platform::ptr_to_u32(routing_connection_table_006fe0b8);
    view_field<std::uint8_t>(self, 0x50u) = 2;
    view_field<std::uint8_t>(self, 0xc4u) = 1;
    return receiver;
}

// Main 0067ADD0, 425 bytes: closes existing connection and starts PeerAuthOp connect.
std::uint32_t __fastcall connect_game_view_pending_client_0067add0(
    void* receiver, void*, const void* address, std::uint32_t timeout) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    ViewLockScope lock(self + 8u);
    close_game_view_connection_00636ce0(receiver, nullptr);
    void* const mem = menus::allocate_no_track_object_00401d10(0x2254);
    const auto auth_op = mem != nullptr
        ? construct_peer_auth_op_0066ab40(
            mem, address,
            reinterpret_cast<void*>(view_field(self, 0xa0u)),
            view_field(self, 0xa4u), receiver, 1)
        : 0u;
    view_ref_assign(self + 0xa8u, auth_op);
    const auto comp = allocate_game_view_param_completion(
        reinterpret_cast<void*>(&pending_client_auth_complete_0067a790), self);
    const auto active = view_field(self, 0xa8u);
    if (active != 0) {
        view_ref_assign(active + 0x20u, comp);
        reinterpret_cast<GameViewClient*>(active)->timeout_0064c8a0(timeout);
    }
    return view_field(self, 0xa8u);
}

// Main 00628FA0, 583 bytes: completion callback for pending RoutingConnection connect/reset.
void __cdecl game_view_reset_complete_00628fa0(void* op_raw) {
    const auto op = reinterpret_cast<std::uintptr_t>(op_raw);
    reset_game_server_view_00629f90();
    const auto status = view_field(op, 0x34u);
    const auto model_addr = reinterpret_cast<std::uintptr_t>(game_view_pending_model_00f78a59);
    const auto conn = view_field(model_addr);
    if (status == 0 && conn != 0 && view_field(op, 0x88u) == conn) {
        const auto cb = reinterpret_cast<std::uintptr_t>(menus::allocate_no_track_object_00401d10(0x0c));
        if (cb != 0) {
            view_field(cb, 4u) = 0;
            view_field(cb, 8u) = nr::platform::ptr_to_u32(&game_view_register_complete_006288b0);
            view_field(cb) = nr::platform::ptr_to_u32(game_view_completion_table_006fc5fc);
        }
        std::uint8_t pass_wstr[0x10]{};
        network::lower_protocol_0062e820(pass_wstr, nullptr, 0);
        const auto* const pass_src = static_cast<const std::uint16_t*>(view_bss_ptr(0x00f9cde0));
        reinterpret_cast<GameViewWideString*>(pass_wstr)->assign_00631250(
            pass_src, menus::lap_crt_wide_length_006c5c1a(nr::platform::ptr_to_u32(pass_src)));

        std::uint8_t fallback_name[0x10]{};
        const void* name_ptr = nullptr;
        bool used_fallback = false;
        const auto auth_ctx = view_field(reinterpret_cast<std::uintptr_t>(network::worker_record_view_00f95228));
        if (auth_ctx != 0) {
            name_ptr = reinterpret_cast<const void*>(auth_ctx + 0x60u);
        } else {
            network::lower_protocol_0062e820(fallback_name, nullptr, 0);
            const auto* const name_src = static_cast<const std::uint16_t*>(view_bss_ptr(0x00f9cde2));
            reinterpret_cast<GameViewWideString*>(fallback_name)->assign_00631250(
                name_src, menus::lap_crt_wide_length_006c5c1a(nr::platform::ptr_to_u32(name_src)));
            name_ptr = fallback_name;
            used_fallback = true;
        }
        routing_register_client_006a7c80(conn, name_ptr, pass_wstr, 0, 0, 5, 0, reinterpret_cast<void*>(cb));
        if (used_fallback) network::lower_protocol_0062e820(fallback_name, nullptr, 1);
        network::lower_protocol_0062e820(pass_wstr, nullptr, 1);
        view_ref_release(op);
        return;
    }
    const auto err_str = reinterpret_cast<const char*>(network::lower_protocol_00696800(status));
    char msg[128]{};
    format_006c4f81(msg, "<%.50s>", err_str);
    report_game_view_status_0061ce00(0x1b, msg);
    if (conn != 0) {
        reinterpret_cast<GameViewModelService*>(conn)->stop_00636d60();
        if (const auto cur = view_field(model_addr)) {
            view_ref_release(cur);
            view_field(model_addr) = 0;
        }
    }
    const auto rate = network::task_rate_005f7c50();
    const auto now = network::interrupt_count_005f7cd0();
    view_field(reinterpret_cast<std::uintptr_t>(game_view_reset_deadline_00f78a5f)) =
        static_cast<ViewWord>(now + rate * 60);
    view_ref_release(op);
}

// Main 00629280, 1512 bytes: completion callback for GetDirOp server list refresh.
void __cdecl game_view_refresh_complete_00629280(void* op_raw) {
    const auto op = reinterpret_cast<std::uintptr_t>(op_raw);
    const auto gate_addr = reinterpret_cast<std::uintptr_t>(game_view_gate_00f997b4);
    const auto gate = view_field(gate_addr);
    const auto status = view_field(op, 0x34u);
    if (gate == 0 || view_bss<std::uint32_t>(0x00f9cd74) != 2u) {
        clear_game_view_refresh_state_00629a80();
    } else if (status == 0) {
        const auto req = view_field(gate, 0x104u);
        const auto list_head = req != 0 ? view_field(req, 0x34u) : 0u;
        const auto count = req != 0 ? view_field(req, 0x38u) : 0u;
        if (list_head != 0 && count != 0) {
            void* const raw_alloc = menus::allocate_no_track_object_00401d10(count * 0xf8u + 4u);
            if (raw_alloc != nullptr) {
                *static_cast<std::uint32_t*>(raw_alloc) = count;
                auto* const records = static_cast<std::uint8_t*>(raw_alloc) + 4;
                std::memset(records, 0, count * 0xf8u);
                for (std::uint32_t i = 0; i < count; ++i) {
                    construct_game_view_address_00638770(records + i * 0xf8u + 0xc4u, nullptr);
                }
                view_field(reinterpret_cast<std::uintptr_t>(game_view_model_bank_00f9cd9c)) =
                    nr::platform::ptr_to_u32(records);
                view_field(reinterpret_cast<std::uintptr_t>(game_view_model_count_00f9cd98)) = count;
                std::uint32_t idx = 0;
                for (auto node = view_field(list_head); node != list_head && idx < count;
                     node = view_field(node), ++idx) {
                    const auto ent = view_field(node, 8u);
                    if (ent == 0) continue;
                    auto* const rec = records + idx * 0xf8u;
                    std::uint8_t peer_addr[0x28]{};
                    game_view_peer_address_00644430(reinterpret_cast<void*>(ent), nullptr, peer_addr);
                    rec[0xc4] = peer_addr[0];
                    assign_native_substring_0062e040(rec + 0xc8, nullptr, peer_addr + 4, 0, 0xffffffffu);
                    std::memcpy(rec + 0xd8, peer_addr + 0x14, 0x11u);
                    view_free_cow_string(reinterpret_cast<std::uintptr_t>(peer_addr + 4));
                }
                view_bss<std::uint32_t>(0x00f9cda8) = idx;
                view_bss<std::uint32_t>(0x00f9cdac) = 0;
                view_bss<std::uint32_t>(0x00f9cdb0) = 0;
                view_field(reinterpret_cast<std::uintptr_t>(game_view_model_capacity_00f9cda0)) = 1;
                view_ref_release(gate);
                view_field(gate_addr) = 0;
                view_ref_release(op);
                return;
            }
        }
    }
    if (const auto old_gate = view_field(gate_addr)) {
        view_ref_release(old_gate);
        view_field(gate_addr) = 0;
    }
    const auto rate = network::task_rate_005f7c50();
    const auto now = network::interrupt_count_005f7cd0();
    view_bss<std::uint32_t>(0x00f9522c) = static_cast<std::uint32_t>(now + rate * 10);
    view_ref_release(op);
}

#pragma runtime_checks("", restore)
}
