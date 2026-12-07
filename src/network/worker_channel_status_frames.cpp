#include "../platform/ptr32.h"
#include "worker_channel_status.h"
#include "worker_backend_frames.h"
#include "worker_packet_protocol.h"
#include "worker_reference_lifetime.h"
#include "core/game_server_view_queries.h"
#include "core/game_server.h"
#include <windows.h>
#include <intrin.h>
#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);
using namespace nr2003::core;
#pragma runtime_checks("", off)
namespace nr2003::network {
namespace {
using ChannelWord = std::uint32_t;
using ChannelDecrement = LONG (WINAPI*)(volatile LONG*);
using ChannelDelete = void (__thiscall*)(void*, ChannelWord);

void release_channel(ChannelWord channel, ChannelDecrement decrement) {
    if (channel != 0 && decrement(reinterpret_cast<volatile LONG*>(channel + 4u)) <= 0) {
        const ChannelWord table = *reinterpret_cast<volatile ChannelWord*>(channel);
        const ChannelWord destroy = *reinterpret_cast<volatile ChannelWord*>(table);
        reinterpret_cast<ChannelDelete>(destroy)(reinterpret_cast<void*>(channel), 1u);
    }
}

struct HeldChannel {
    ChannelWord channel = 0;
    bool armed = true;
    ~HeldChannel() noexcept(false) {
        if (armed && channel != 0)
            release_channel(channel, InterlockedDecrement);
    }
};
}

// Main 006234D0, 27 bytes.
std::uint32_t __cdecl worker_channels_enabled_006234d0() {
    if ((game_server_view_active_0061f420() & 0xffu) == 0)
        return 0;
    return static_cast<std::int32_t>(worker_channel_remaining_006234f0()) > 0 ? 1u : 0u;
}

// Main 006234F0, 257 bytes; only the held reference has an armed unwind action.
std::uint32_t __cdecl worker_channel_remaining_006234f0() {
    HeldChannel held;
    const ChannelWord manager = *reinterpret_cast<volatile ChannelWord*>(worker_record_view_00f95228);
    ChannelDecrement const volatile decrement = InterlockedDecrement;
    ChannelWord result = 0;
    if (manager != 0) {
        volatile ChannelWord temporary;
        void* const output = reinterpret_cast<WorkerChannelManagerView*>(manager)
            ->acquire_worker_channel_00664af0(const_cast<ChannelWord*>(&temporary));
        const ChannelWord acquired = *reinterpret_cast<volatile ChannelWord*>(output);
        if (acquired != 0) {
            InterlockedIncrement(reinterpret_cast<volatile LONG*>(acquired + 4u));
            held.channel = acquired;
        }
        const ChannelWord temporary_channel = temporary;
        const bool has_held = held.channel != 0;
        release_channel(temporary_channel, decrement);
        if (has_held && (worker_channel_ready_00665820(
                reinterpret_cast<void*>(held.channel), nullptr) & 0xffu) != 0) {
            result = worker_channel_time_left_00665880(
                reinterpret_cast<void*>(held.channel), nullptr);
        }
    }
    held.armed = false;
    release_channel(held.channel, decrement);
    return result;
}
namespace {
using StatusWord = std::uint32_t;

std::uint8_t expired_at_home(StatusWord object, const volatile StatusWord* home) {
    if (*reinterpret_cast<const volatile std::uint8_t*>(object + 0x18u) == 0)
        return 1;
    const StatusWord clock = worker_clock_006c5825(nullptr);
    const StatusWord offset = *home;
    const StatusWord deadline = *reinterpret_cast<const volatile StatusWord*>(object + 0x14u);
    return static_cast<std::int32_t>(deadline) <= static_cast<std::int32_t>(clock + offset) ? 1 : 0;
}
}

// Main 00665820..00665848. All three gates run in native order.
__declspec(noinline) std::uint32_t __fastcall worker_channel_ready_00665820(void* object, void*) {
    const auto self = nr::platform::ptr_to_u32(object);
    const auto first = *reinterpret_cast<const volatile StatusWord*>(self + 0x10u);
    if (*reinterpret_cast<const volatile std::uint8_t*>(first + 0x18u) == 0)
        return 0;
    const auto second = *reinterpret_cast<const volatile StatusWord*>(self + 8u);
    if (*reinterpret_cast<const volatile std::uint8_t*>(second + 0x18u) == 0)
        return 0;
    return worker_channel_ready_byte_006a0690(reinterpret_cast<void*>(self + 0x18u),
        reinterpret_cast<void*>(second)) != 0 ? 1u : 0u;
}

// Main 00665880..006658B1. Capture the deadline before the clock call.
__declspec(noinline) std::uint32_t __fastcall worker_channel_time_left_00665880(
    void* object, void* secondary) {
    if (worker_channel_expired_relative_006657e0(object, secondary, 0) != 0)
        return 0;
    const auto self = nr::platform::ptr_to_u32(object);
    const auto source = *reinterpret_cast<const volatile StatusWord*>(self + 8u);
    const auto deadline = *reinterpret_cast<const volatile StatusWord*>(source + 0x14u);
    const auto clock = worker_clock_006c5825(nullptr);
    const auto offset = *reinterpret_cast<const volatile StatusWord*>(self + 0x1c0u);
    return deadline - offset - clock;
}

// Main 006657E0..006657F9. The tail shares the original published argument home.
__declspec(noinline) std::uint8_t __fastcall worker_channel_expired_relative_006657e0(
    void* object, void*, std::uint32_t) {
    auto* const home = static_cast<volatile StatusWord*>(_AddressOfReturnAddress()) + 1;
    const StatusWord delta = *home;
    const auto self = nr::platform::ptr_to_u32(object);
    const StatusWord source = *reinterpret_cast<const volatile StatusWord*>(self + 8u);
    const StatusWord offset = *reinterpret_cast<const volatile StatusWord*>(self + 0x1c0u);
    *home = offset + delta;
    return expired_at_home(source, home);
}

// Main 006A0690..006A0696. Only AL is the result.
__declspec(noinline) std::uint8_t __fastcall worker_channel_ready_byte_006a0690(void* object, void*) {
    const auto self = nr::platform::ptr_to_u32(object);
    return *reinterpret_cast<const volatile std::uint8_t*>(self + 0x1a0u);
}

// Main 0065F430..0065F45F. The offset home is read after the clock callback.
__declspec(noinline) std::uint8_t __fastcall lower_protocol_0065f430(void* object, void*, std::uint32_t) {
    const auto* const home = static_cast<const volatile StatusWord*>(_AddressOfReturnAddress()) + 1;
    return expired_at_home(nr::platform::ptr_to_u32(object), home);
}
}
#pragma runtime_checks("", restore)
