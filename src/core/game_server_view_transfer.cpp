#include "../platform/ptr32.h"
#if defined(NR2003_GAME_VIEW_NATIVE_CLOSE)
#if defined(_WIN32) && (!defined(__clang__))
#error Native free thiscall providers require the Clang producer.
#endif
#include "game_server_view_transfer.h"
#include "game_server_view_selection.h"
#include "menus/audio_backend_two.h"
#include "menus/audio_object_allocate.h"
#include <intrin.h>
#include <windows.h>
#include <type_traits>
#undef InterlockedIncrement
extern "C" __declspec(dllimport) LONG __stdcall InterlockedIncrement(volatile LONG*);
#pragma intrinsic(_AddressOfReturnAddress)

namespace nr2003::core {
static_assert(std::is_same<decltype(&set_game_view_send_completion_0063a200),
    void (__thiscall*)(void*, void*)>::value, "The actual send-completion entry must be thiscall.");
static_assert(std::is_same<decltype(&clear_game_view_socket_queue_0063b630),
    void (__thiscall*)(void*)>::value, "The actual queue-close entry must be thiscall.");
static_assert(std::is_same<decltype(&release_game_view_queue_node_reference_00637030),
    void (__thiscall*)(void*)>::value, "The actual reference-slot entry must be thiscall.");

namespace {
using ViewWord = std::uint32_t;
template<class T = ViewWord>
volatile T& view_field(std::uintptr_t address, ViewWord offset = 0) {
    return *reinterpret_cast<volatile T*>(address + offset);
}
struct ViewLockScope {
    volatile ViewWord section;
    volatile ViewWord depth;
    explicit ViewLockScope(std::uintptr_t address) : section(static_cast<ViewWord>(address)) {
        EnterCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(address));
        depth = 1;
    }
    ~ViewLockScope() noexcept(false) { release_game_view_lock_006357a0(this, nullptr); }
};
}

// Main00637030,35 bytes. Capture the queue node's referenced operation before release.
void __thiscall release_game_view_queue_node_reference_00637030(void* receiver) {
    const auto object = view_field(reinterpret_cast<std::uintptr_t>(receiver));
    if (object != 0) reinterpret_cast<GameViewChannel*>(object)->release_0062bf50();
}

// Main0063A200,163 bytes. Read the current argument home after acquiring the lock.
__declspec(noinline) void __thiscall set_game_view_send_completion_0063a200(
    void* receiver, void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    ViewLockScope lock(self + 8u);
    const auto previous = view_field(self, 0x7c);
    const auto incoming = homes[1];
    if (previous != incoming) {
        if (previous != 0) reinterpret_cast<GameViewChannel*>(previous)->release_0062bf50();
        if (incoming != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(incoming + 4u));
        view_field(self, 0x7c) = incoming;
    }
}

// Main0063B630,283 bytes. Cancellation and reference callbacks can replace each live slot.
void __thiscall clear_game_view_socket_queue_0063b630(void* receiver) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    auto operation = view_field(self, 0x84);
    view_field<std::uint8_t>(self, 0x9c) = 0;
    if (operation != 0) {
        const auto completion = view_field(self, 0x7c);
        replace_game_view_completion_reference_0062e2a0(
            reinterpret_cast<void*>(operation + 0x20u), nullptr, reinterpret_cast<void*>(completion));
        const auto current = view_field(self, 0x84);
        cancel_game_view_timer_0064c3e0(reinterpret_cast<void*>(current), nullptr, 1);
        replace_game_view_socket_operation_reference_00640fe0(
            reinterpret_cast<void*>(self + 0x84u), nullptr, nullptr);
    }
    operation = view_field(self, 0x88);
    if (operation != 0) {
        const auto completion = view_field(self, 0x78);
        replace_game_view_completion_reference_0062e2a0(
            reinterpret_cast<void*>(operation + 0x20u), nullptr, reinterpret_cast<void*>(completion));
        const auto current = view_field(self, 0x88);
        cancel_game_view_timer_0064c3e0(reinterpret_cast<void*>(current), nullptr, 1);
        replace_game_view_socket_operation_reference_00640fe0(
            reinterpret_cast<void*>(self + 0x88u), nullptr, nullptr);
        const auto retained = view_field(self, 0x78);
        if (retained != 0) {
            reinterpret_cast<GameViewChannel*>(retained)->release_0062bf50();
            view_field(self, 0x78) = 0;
        }
    }
    auto sentinel = view_field(self, 0x94);
    auto node = view_field(sentinel);
    while (node != sentinel) {
        const auto queued = view_field(node, 8);
        cancel_game_view_timer_0064c3e0(reinterpret_cast<void*>(queued), nullptr, 1);
        node = view_field(node);
        sentinel = view_field(self, 0x94);
    }
    auto pending = view_field(self, 0x8c);
    if (pending != 0) {
        cancel_game_view_timer_0064c3e0(reinterpret_cast<void*>(pending), nullptr, 1);
        pending = view_field(self, 0x8c);
        if (pending != 0) {
            reinterpret_cast<GameViewChannel*>(pending)->release_0062bf50();
            view_field(self, 0x8c) = 0;
        }
    }
    const auto clear_sentinel = view_field(self, 0x94);
    node = view_field(clear_sentinel);
    while (node != clear_sentinel) {
        const auto captured = node;
        node = view_field(captured);
        const auto previous = view_field(captured, 4);
        const auto next = view_field(captured);
        view_field(previous) = next;
        const auto current_next = view_field(captured);
        const auto current_previous = view_field(captured, 4);
        view_field(current_next, 4) = current_previous;
        release_game_view_queue_node_reference_00637030(reinterpret_cast<void*>(captured + 8u));
        menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(captured));
        const auto count = view_field(self, 0x98);
        view_field(self, 0x98) = count - 1u;
    }
}


// Keep both allocations and each live field load; native code has no local rollback.
void* __thiscall construct_game_view_tree_nodes_006baf40(void* receiver) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto nil = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(0x18));
    view_field(nil, 4) = 0;
    view_field<std::uint8_t>(nil, 0x14) = 1;
    view_field<std::uint8_t>(nil, 0x15) = 0;
    view_field(self, 8) = nil;
    view_field<std::uint8_t>(nil, 0x15) = 1;
    const auto left_nil = view_field(self, 8);
    view_field(left_nil) = 0;
    const auto right_nil = view_field(self, 8);
    view_field(right_nil, 8) = 0;
    const auto parent_nil = view_field(self, 8);
    const auto allocation = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(0x18));
    view_field(allocation, 4) = parent_nil;
    view_field<std::uint8_t>(allocation, 0x14) = 0;
    view_field<std::uint8_t>(allocation, 0x15) = 0;
    view_field(self, 4) = allocation;
    view_field(allocation) = allocation;
    const auto head = view_field(self, 4);
    view_field(head, 8) = head;
    view_field(self, 0x10) = 0;
    return reinterpret_cast<void*>(head);
}
static_assert(std::is_same<decltype(&construct_game_view_tree_nodes_006baf40),
    void* (__thiscall*)(void*)>::value, "The actual tree-node entry must be thiscall.");

// Main006B27B0,68 bytes. The native byte home is read after EnterCriticalSection.
void __thiscall set_game_view_route_mode_006b27b0(void* receiver, std::uint32_t) {
    auto* const home = reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    auto* const section = reinterpret_cast<LPCRITICAL_SECTION>(self + 8u);
    EnterCriticalSection(section);
    const auto flag = *home;
    view_field(self, 0x21c) = flag != 0 ? 2u : 3u;
    LeaveCriticalSection(section);
}

// Main006B2800,48 bytes. No native local unwind registration protects this store.
void __thiscall set_game_view_route_option_006b2800(void* receiver, std::uint32_t) {
    auto* const home = reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    auto* const section = reinterpret_cast<LPCRITICAL_SECTION>(self + 8u);
    EnterCriticalSection(section);
    const auto flag = *home;
    view_field<std::uint8_t>(self, 0x220) = flag;
    LeaveCriticalSection(section);
}
static_assert(std::is_same<decltype(&set_game_view_route_mode_006b27b0),
    void (__thiscall*)(void*, std::uint32_t)>::value, "The actual mode entry has one native word home.");
static_assert(std::is_same<decltype(&set_game_view_route_option_006b2800),
    void (__thiscall*)(void*, std::uint32_t)>::value, "The actual option entry has one native word home.");

}
#else
#include "game_server_view_transfer.h"
#include <intrin.h>
#include "game_server_view_queries.h"
#include "game_startup_text.h"
#include "network/worker_reference_lifetime.h"
#include "network/worker_packet_protocol_dependencies.h"
#include "network/socket_startup.h"
#include "menus/audio_object_allocate.h"
#include "menus/lap_time_class_crt.h"
#include "game_server_discovery_storage.h"
#include "network/worker_channel_status.h"
#include "network/session_activation.h"
#include "network/worker_backend_frames.h"
#include "menus/audio_backend_two.h"
#include <windows.h>
#undef InterlockedIncrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);

#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

#pragma intrinsic(_AddressOfReturnAddress)

namespace nr2003::core {
namespace {
std::uintptr_t record_address(std::uint32_t index) {
    return reinterpret_cast<std::uintptr_t>(game_server_view_records_00f78b84)
        + index * 796u - 0x10cu;
}
template<class T> T volatile& field(std::uintptr_t record, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(record + offset);
}
void forward_copy(std::uintptr_t output, std::uintptr_t input, std::uint32_t bytes) {
    auto words = bytes >> 2;
    while (words-- != 0) {
        *reinterpret_cast<volatile std::uint32_t*>(output) =
            *reinterpret_cast<volatile const std::uint32_t*>(input);
        output += 4;
        input += 4;
    }
    auto tail = bytes & 3u;
    while (tail-- != 0) {
        *reinterpret_cast<volatile std::uint8_t*>(output) =
            *reinterpret_cast<volatile const std::uint8_t*>(input);
        ++output;
        ++input;
    }
}
}

// Main 00625E40, 74 bytes. Native callers consume AL.
bool __cdecl server_view_transfer_pending_00625e40(std::int32_t index) {
    const auto record = record_address(static_cast<std::uint32_t>(index));
    const auto queued = field<std::int32_t>(record, 0x108);
    const auto acknowledged = field<std::int32_t>(record, 0x10c);
    if (queued > acknowledged) return true;
    const auto descriptor = field<std::uintptr_t>(record, 0);
    const auto busy = field<std::uint32_t>(descriptor, 0x2180);
    if (busy != 0) return true;
    return field<std::int32_t>(record, 0x218) > 0;
}

// Main 00625E90, 108 bytes. Read the original homes after the active-view query.
std::uint8_t __cdecl queue_server_view_request_00625e90(std::int32_t, std::int32_t, const void*) {
    auto* homes = reinterpret_cast<volatile std::uintptr_t*>(_AddressOfReturnAddress()) + 1;
    if (!game_server_view_active_0061f420()) return 0;
    const auto bytes = static_cast<std::uint32_t>(homes[1]);
    if (static_cast<std::int32_t>(bytes) <= 0 || bytes > 256u) return 0;
    const auto record = record_address(static_cast<std::uint32_t>(homes[0]));
    const auto source = homes[2];
    forward_copy(record + 8u, source, bytes);
    const auto next = *reinterpret_cast<volatile std::uint32_t*>(game_server_view_sequence_00f99a6c) + 1u;
    field<std::uint32_t>(record, 4) = bytes;
    field<std::uint32_t>(record, 0x108) = next;
    *reinterpret_cast<volatile std::uint32_t*>(game_server_view_sequence_00f99a6c) = next;
    return 1;
}

// Main 00625F30, 63 bytes. The original copy has no size check.
void __cdecl copy_server_view_received_00625f30(std::int32_t index, std::uint32_t bytes, const void* input) {
    const auto record = record_address(static_cast<std::uint32_t>(index));
    forward_copy(record + 0x114u, reinterpret_cast<std::uintptr_t>(input), bytes);
    field<std::uint32_t>(record, 0x110) = bytes;
}

// Main 00625F70, 118 bytes. Each output can change a later public argument.
std::uint8_t __cdecl read_server_view_transfer_00625f70(void**, std::int32_t*, std::uint8_t*, std::int32_t) {
    auto* homes = reinterpret_cast<volatile std::uintptr_t*>(_AddressOfReturnAddress()) + 1;
    const auto record = record_address(static_cast<std::uint32_t>(homes[3]));
    if (field<std::uint32_t>(record, 0x108) != 0) return 0;
    const auto ready = field<std::uint32_t>(record, 0x214);
    if (ready == 0) return 0;
    auto* data = reinterpret_cast<volatile std::uintptr_t*>(homes[0]);
    const bool error = ready == 2;
    *data = record + 0x21cu;
    auto* count = reinterpret_cast<volatile std::int32_t*>(homes[1]);
    const auto bytes = field<std::int32_t>(record, 0x218);
    *count = bytes;
    auto* failure = reinterpret_cast<volatile std::uint8_t*>(homes[2]);
    *failure = static_cast<std::uint8_t>(error);
    if (error || bytes == 0) {
        field<std::uint32_t>(record, 0x214) = 0;
        const auto descriptor = field<std::uintptr_t>(record, 0);
        field<std::uint32_t>(descriptor, 0x2180) = 0;
    }
    return 1;
}

// Main 00625FF0, 56 bytes. Capture the descriptor before both record stores.
bool __cdecl finish_server_view_transfer_00625ff0(std::int32_t index) {
    const auto record = record_address(static_cast<std::uint32_t>(index));
    const auto descriptor = field<std::uintptr_t>(record, 0);
    field<std::uint32_t>(record, 0x214) = 0;
    field<std::uint32_t>(record, 0x218) = 0;
    return field<std::uint32_t>(descriptor, 0x2180) == 0;
}

#pragma runtime_checks("", off)
#pragma optimize("gt", on)
namespace {
using ViewWord = std::uint32_t;
using ViewDecrement = LONG (WINAPI*)(volatile LONG*);
using ViewDelete = void (__thiscall*)(void*, ViewWord);

void release_view_reference(ViewWord object, ViewDecrement decrement) {
    if (object != 0 && decrement(reinterpret_cast<volatile LONG*>(object + 4u)) <= 0) {
        const auto table = field<ViewWord>(object, 0);
        const auto destroy = field<ViewWord>(table, 0);
        reinterpret_cast<ViewDelete>(destroy)(reinterpret_cast<void*>(object), 1);
    }
}

void release_view_slot(std::uintptr_t slot, ViewDecrement decrement) {
    const auto object = field<ViewWord>(slot, 0);
    if (object != 0) {
        release_view_reference(object, decrement);
        field<ViewWord>(slot, 0) = 0;
    }
}
}

// Main 0061CFC0..0061D03A, 123 bytes. Only the low release byte is consumed by 00625E20.
void __cdecl flush_game_server_view_0061cfc0() {
    void* volatile message;
    volatile std::int32_t index;
    volatile std::uint8_t ready;
    if (acquire_server_discovery_00625dc0(
            const_cast<void**>(&message), const_cast<std::int32_t*>(&index),
            const_cast<std::uint8_t*>(&ready)) != 0) {
        std::uint32_t accepted = 0;
        if ((ready != 0 || game_view_discovery_ready_00623670() != 0) &&
            game_view_discovery_blocked_00623660() == 0) {
            const auto captured_index = index;
            auto* const captured_message = message;
            if (submit_game_view_discovery_006236c0(captured_message, captured_index) != 0)
                accepted = 1;
        }
        release_server_discovery_00625e20(accepted);
    }
    if (game_view_reset_pending_00624280() != 0) start_game_view_reset_006242b0();
    network::process_worker_channels_00626030();
}

// Main 00629F90..0062A063, 212 bytes. Reload the bank and count after each record.
void __cdecl reset_game_server_view_00629f90() {
    auto bank = field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_model_bank_00f9cd9c), 0);
    if (bank == 0) {
        field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_model_capacity_00f9cda0), 0) = 0;
        return;
    }
    ViewWord index = 0;
    ViewWord offset = 0;
    if (field<std::int32_t>(reinterpret_cast<std::uintptr_t>(game_view_model_count_00f9cd98), 0) > 0) {
        do {
            const auto record = bank + offset;
            const auto allocation = field<ViewWord>(record, 0xf4);
            menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(allocation));
            const auto service = field<ViewWord>(record, 0xec);
            if (service != 0) {
                reinterpret_cast<GameViewModelService*>(service)->stop_00636d60();
                const auto released = field<ViewWord>(record, 0xec);
                if (released != 0) {
                    release_view_reference(released, InterlockedDecrement);
                    field<ViewWord>(record, 0xec) = 0;
                }
            }
            const auto count = field<std::int32_t>(
                reinterpret_cast<std::uintptr_t>(game_view_model_count_00f9cd98), 0);
            ++index;
            offset += 0xf8u;
            bank = field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_model_bank_00f9cd9c), 0);
            if (static_cast<std::int32_t>(index) >= count) break;
        } while (true);
    }
    if (bank != 0) {
        const auto cookie = bank - 4u;
        const auto count = field<ViewWord>(cookie, 0);
        destroy_game_view_array_006c8126(reinterpret_cast<void*>(bank), 0xf8, count,
            reinterpret_cast<void*>(&destroy_game_view_record_0062d1f0));
        menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(cookie));
    }
    const auto revision = field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_model_revision_00f9cd90), 0);
    field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_model_bank_00f9cd9c), 0) = 0;
    field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_model_count_00f9cd98), 0) = 0;
    field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_model_capacity_00f9cda0), 0) = 0;
    field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_model_revision_00f9cd90), 0) = revision + 1u;
}

// Main 00620B20..00620BE5, 198 bytes. Capture the decrement import before the first callback.
void __cdecl finish_game_server_view_00620b20() {
    const auto manager_slot = reinterpret_cast<std::uintptr_t>(network::worker_record_view_00f95228);
    const auto manager = field<ViewWord>(manager_slot, 0);
    ViewDecrement const volatile decrement = InterlockedDecrement;
    if (manager != 0) {
        reinterpret_cast<GameViewWorkerManager*>(manager)->stop_00661cd0();
        release_view_slot(manager_slot, decrement);
    }
    release_view_slot(reinterpret_cast<std::uintptr_t>(game_view_secondary_service_00f95230), decrement);
    release_view_slot(reinterpret_cast<std::uintptr_t>(game_view_primary_service_00f95218), decrement);
    const auto final_service = field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_gate_00f78514), 0);
    field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_cleanup_00f9cdb4), 0) = 0;
    if (final_service != 0) {
        release_view_reference(final_service, decrement);
        field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_gate_00f78514), 0) = 0;
    }
    *static_cast<volatile ViewWord*>(&game_view_mode_00f9cd74) = 0;
    reset_game_view_state_00629b10();
}

// Main 0065EBC0..0065EC3A, 123 bytes. Callback writes can change both public argument homes.
__declspec(noinline) void __thiscall GameServerViewReceiver::advance_0065ebc0(ViewWord, ViewWord) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress()) + 1;
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    const auto initial_tick = GetTickCount();
    ViewWord elapsed = 0;
    do {
        auto remaining = homes[0] - elapsed;
        auto* const queue = reinterpret_cast<GameViewQueue*>(self + 4u);
        if (field<std::uint8_t>(self, 0xa1) != 0) {
            const auto option = homes[1];
            queue->process_0064cd10(remaining, option);
        } else {
            auto* const timer = reinterpret_cast<GameViewTimer*>(self + 0x3cu);
            const auto limit = timer->remaining_0064dd90();
            if (limit < remaining) remaining = limit;
            const auto receiver = field<ViewWord>(self, 0x9c);
            const auto table = field<ViewWord>(receiver, 0);
            const auto target = field<ViewWord>(table, 0x24);
            reinterpret_cast<void (__thiscall*)(void*, ViewWord)>(target)(
                reinterpret_cast<void*>(receiver), remaining);
            timer->advance_0064dc20();
            const auto option = homes[1];
            queue->process_0064cd10(0, option);
        }
        elapsed = GetTickCount() - initial_tick;
    } while (elapsed < homes[0]);
}

namespace {
struct ViewStringScope {
    alignas(4) std::uint8_t bytes[16];
    bool armed = false;
    ~ViewStringScope() noexcept(false) {
        if (armed) reinterpret_cast<GameViewWideString*>(bytes)->destroy_0062d780();
    }
    void release() {
        armed = false;
        network::lower_protocol_0062e820(bytes, nullptr, 1);
    }
};
struct ViewAllocationScope {
    void* value;
    bool armed = false;
    ~ViewAllocationScope() noexcept(false) {
        if (armed) menus::delete_no_track_object_00401cf0(value);
    }
};
struct ViewHeldReference {
    volatile ViewWord value;
    bool armed = false;
    ~ViewHeldReference() noexcept(false) {
        if (armed) release_view_reference(value, InterlockedDecrement);
    }
};
}

// Main 0062D780..0062D7BA, 59 bytes. Cleanup clears only the three string words.
void __thiscall GameViewWideString::destroy_0062d780() {
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    const auto text = field<ViewWord>(self, 4);
    if (text != 0) {
        const auto references = field<std::uint8_t>(text - 1u, 0);
        if (references == 0) menus::delete_no_track_object_00401cf0(reinterpret_cast<void*>(text - 2u));
        else field<std::uint8_t>(text - 1u, 0) = static_cast<std::uint8_t>(references - 1u);
    }
    field<ViewWord>(self, 4) = 0;
    field<ViewWord>(self, 8) = 0;
    field<ViewWord>(self, 0xc) = 0;
}

// Main 0062BF50..0062BF6E, 31 bytes. Even a null receiver reaches the decrement import.
void __thiscall GameViewChannel::release_0062bf50() {
    const auto object = nr::platform::ptr_to_u32(this);
    const auto remaining = InterlockedDecrement(reinterpret_cast<volatile LONG*>(object + 4u));
    if (remaining <= 0 && object != 0) {
        const auto table = field<ViewWord>(object, 0);
        const auto destroy = field<ViewWord>(table, 0);
        reinterpret_cast<ViewDelete>(destroy)(reinterpret_cast<void*>(object), 1);
    }
}

// Main 0062EE90..0062EEA5, 22 bytes. Capture both pointers before the first store, then read the tag.
__declspec(noinline) void __thiscall GameViewIterator::copy_0062ee90(const void*, const void*) {
    auto* const homes = reinterpret_cast<volatile ViewWord*>(_AddressOfReturnAddress()) + 1;
    const auto source = homes[0];
    const auto node = field<ViewWord>(source, 0);
    const auto tag_source = homes[1];
    field<ViewWord>(reinterpret_cast<std::uintptr_t>(this), 0) = node;
    field<std::uint8_t>(reinterpret_cast<std::uintptr_t>(this), 4) = field<std::uint8_t>(tag_source, 0);
}

// Main 0061D560..0061D81B, 700 bytes. The allocation and three strings have separate unwind lifetimes.
void __cdecl transition_game_server_view_0061d560() {
    if (game_view_initial_connection_00623f40() != 0) start_game_view_initial_connection_00623f60();
    if (game_view_connection_pending_00624580() != 0) stop_game_view_pending_connection_00624590();
    if (*static_cast<const volatile std::uint8_t*>(&game_view_pending_00f9cd7d) == 0 &&
        *static_cast<const volatile std::uint8_t*>(server_messages_enabled_00f9cd85) == 0) {
        const auto tick = network::interrupt_count_005f7cd0();
        if (static_cast<std::int32_t>(*static_cast<const volatile ViewWord*>(&game_view_deadline_00f99a7c)) < tick &&
            field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997c8), 0) == 0 &&
            game_server_view_mode_four_006209b0() == 0) {
            ViewAllocationScope allocation;
            allocation.value = menus::allocate_no_track_object_00401d10(0x108);
            allocation.armed = true;
            void* client = nullptr;
            if (allocation.value != nullptr) {
                const auto context = field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_context_00f9caf4), 0);
                client = static_cast<GameViewClient*>(allocation.value)->construct_00647350(
                    reinterpret_cast<void*>(context));
            }
            allocation.armed = false;
            reinterpret_cast<GameViewClientSlot*>(game_view_gate_00f997c8)->replace_0062f230(client);
            if (client != nullptr) {
                ViewStringScope name, suffix, combined;
                // The reset provider initializes offsets 4, 8, and C. The allocator byte stays private.
                network::lower_protocol_0062e820(name.bytes, nullptr, 0);
                const auto name_length = menus::lap_crt_wide_length_006c5c1a(
                    nr::platform::ptr_to_u32(startup_log_wide_name_00f85188));
                reinterpret_cast<GameViewWideString*>(name.bytes)->assign_00631250(
                    startup_log_wide_name_00f85188, name_length);
                name.armed = true;
                network::lower_protocol_0062e820(suffix.bytes, nullptr, 0);
                const auto suffix_length = menus::lap_crt_wide_length_006c5c1a(
                    nr::platform::ptr_to_u32(game_view_suffix_00756808));
                reinterpret_cast<GameViewWideString*>(suffix.bytes)->assign_00631250(
                    game_view_suffix_00756808, suffix_length);
                suffix.armed = true;
                const auto joined = concatenate_game_view_strings_00634a20(combined.bytes, suffix.bytes, name.bytes);
                combined.armed = true;
                auto owner = field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997c8), 0);
                auto nested = field<ViewWord>(owner, 0x104);
                reinterpret_cast<GameViewWideString*>(nested + 0xcu)->substring_0062e600(joined, 0, 0xffffffffu);
                combined.release();
                suffix.release();
                name.release();

                owner = field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997c8), 0);
                nested = field<ViewWord>(owner, 0x104);
                field<ViewWord>(nested, 8) = 0x0600068a;
                auto* lookup = reinterpret_cast<GameViewLookup*>(nested + 0x1cu);
                lookup->find_0062eb70(name.bytes, game_view_first_key_00f78534);
                ViewWord node = field<ViewWord>(reinterpret_cast<std::uintptr_t>(name.bytes), 0);
                reinterpret_cast<GameViewIterator*>(suffix.bytes)->copy_0062ee90(&node, name.bytes + 4);
                owner = field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997c8), 0);
                nested = field<ViewWord>(owner, 0x104);
                lookup = reinterpret_cast<GameViewLookup*>(nested + 0x1cu);
                lookup->find_0062eb70(name.bytes, game_view_second_key_00f78158);
                node = field<ViewWord>(reinterpret_cast<std::uintptr_t>(name.bytes), 0);
                reinterpret_cast<GameViewIterator*>(suffix.bytes)->copy_0062ee90(&node, name.bytes + 4);
                owner = field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997c8), 0);
                nested = field<ViewWord>(owner, 0x104);
                alignas(4) std::uint8_t last_result[8];
                reinterpret_cast<GameViewLookup*>(nested + 0x1cu)->find_0062eb70(
                    last_result, game_view_third_key_00f99a5c);
                const auto callback = nr::platform::ptr_to_u32(menus::allocate_no_track_object_00401d10(12));
                if (callback != 0) {
                    field<ViewWord>(callback, 4) = 0;
                    field<ViewWord>(callback, 8) = nr::platform::ptr_to_u32(&game_view_transition_complete_0061d040);
                    field<ViewWord>(callback, 0) = nr::platform::ptr_to_u32(game_view_completion_table_006fc5fc);
                }
                owner = field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997c8), 0);
                const auto old = field<ViewWord>(owner, 0x20);
                const auto slot = owner + 0x20u;
                if (old != callback) {
                    release_view_reference(old, InterlockedDecrement);
                    if (callback != 0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(callback + 4u));
                    field<ViewWord>(slot, 0) = callback;
                }
                owner = field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_gate_00f997c8), 0);
                reinterpret_cast<GameViewClient*>(owner)->timeout_0064c8a0(120000);
            }
        }
    }
    process_game_view_discovery_00625b00();
}

// Main 00626390..006265E3, 596 bytes. Both response routes keep their actual cleanup stages.
void __cdecl begin_pending_game_server_view_00626390() {
    auto* const pending = reinterpret_cast<volatile ViewWord*>(game_view_pending_sequence_00f7816c);
    auto* const send_size = reinterpret_cast<volatile ViewWord*>(game_view_send_size_00f78174);
    bool reset = *static_cast<const volatile ViewWord*>(&network::client_pending_revision_00f78170) != 0;
    for (;;) {
        if (reset) {
            const auto worker = field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_worker_00f78168), 0);
            reinterpret_cast<GameViewWorker*>(worker)->reset_00669dd0();
            const auto before = *pending;
            const auto revision = *static_cast<const volatile ViewWord*>(&network::client_pending_revision_00f78170);
            field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_response_state_00f78278), 0) = 0;
            field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_response_size_00f7827c), 0) = 0;
            *send_size = 0;
            if (static_cast<std::int32_t>(before) < static_cast<std::int32_t>(revision)) *pending = 0;
            *static_cast<volatile ViewWord*>(&network::client_pending_revision_00f78170) = 0;
        }
        if (*pending == 0) break;
        ViewHeldReference acquired, response;
        const auto manager = field<ViewWord>(reinterpret_cast<std::uintptr_t>(network::worker_record_view_00f95228), 0);
        const auto output = reinterpret_cast<network::WorkerChannelManagerView*>(manager)
            ->acquire_worker_channel_00664af0(const_cast<ViewWord*>(&acquired.value));
        const auto channel = field<ViewWord>(reinterpret_cast<std::uintptr_t>(output), 0);
        acquired.armed = true;
        const auto worker = field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_worker_00f78168), 0);
        reinterpret_cast<GameViewWorker*>(worker)->receive_0066a860(
            const_cast<ViewWord*>(&response.value), reinterpret_cast<void*>(channel), 2, 0);
        response.armed = true;
        acquired.armed = false;
        const auto acquired_channel = acquired.value;
        if (acquired_channel != 0) reinterpret_cast<GameViewChannel*>(acquired_channel)->release_0062bf50();
        const auto packet = response.value;
        bool valid = false;
        if (packet != 0 && field<ViewWord>(packet, 8) != 0) {
            const auto bytes = field<ViewWord>(packet, 0xc);
            valid = bytes != 0 && bytes <= 256;
        }
        if (valid) {
            const auto bytes = field<ViewWord>(packet, 0xc);
            const auto input = field<ViewWord>(packet, 8);
            forward_copy(reinterpret_cast<std::uintptr_t>(game_view_response_buffer_00f78280), input, bytes);
            field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_response_size_00f7827c), 0) = bytes;
            *send_size = 0;
            field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_response_state_00f78278), 0) = 1;
            release_view_reference(packet, InterlockedDecrement);
            *pending = 0;
            response.armed = false;
            break;
        }
        *pending = 0;
        response.armed = false;
        release_view_reference(packet, InterlockedDecrement);
        reset = true;
    }
    const auto requested = static_cast<std::int32_t>(*send_size);
    if (requested <= 0) return;
    ViewHeldReference response;
    response.value = 0;
    response.armed = true;
    const auto worker = field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_worker_00f78168), 0);
    const auto status = reinterpret_cast<GameViewWorker*>(worker)->send_0066aa00(
        game_view_send_buffer_00f78178, static_cast<ViewWord>(requested), const_cast<ViewWord*>(&response.value));
    const auto packet = response.value;
    bool valid = status == 0;
    if (valid && packet != 0) {
        const auto bytes = field<ViewWord>(packet, 0xc);
        valid = bytes <= 256;
        if (valid) {
            field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_response_size_00f7827c), 0) = bytes;
            if (static_cast<std::int32_t>(bytes) > 0) {
                const auto input = field<ViewWord>(packet, 8);
                forward_copy(reinterpret_cast<std::uintptr_t>(game_view_response_buffer_00f78280), input, bytes);
            }
        }
    } else if (valid) {
        field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_response_size_00f7827c), 0) = 0;
    }
    field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_response_state_00f78278), 0) = valid ? 1 : 2;
    if (!valid) field<ViewWord>(reinterpret_cast<std::uintptr_t>(game_view_response_size_00f7827c), 0) = 0;
    *send_size = 0;
    if (packet != 0) {
        release_view_reference(packet, InterlockedDecrement);
        response.value = 0;
    }
    const auto final_packet = response.value;
    response.armed = false;
    release_view_reference(final_packet, InterlockedDecrement);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
#endif
