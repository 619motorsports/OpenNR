#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "worker_channel_status.h"
#include "worker_backend_frames.h"
#include "worker_packet_protocol.h"
#include "worker_reference_lifetime.h"
#include "internet_client_fields.h"
#include <cstddef>
#include "core/game_server_view_queries.h"
#include "core/game_server.h"
#include <windows.h>
#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);
using namespace nr2003::core;
#pragma runtime_checks("", off)
namespace nr2003::network {
namespace {
using PumpWord = std::uint32_t;
using PumpDecrement = LONG (WINAPI*)(volatile LONG*);
using PumpDestroy = void (__thiscall*)(void*, PumpWord);

// Field offsets from the reset-sequence view at +0x10C in each record.
constexpr std::int32_t kRequestSequenceOffset = -0x004;
constexpr std::int32_t kConnectionOffset = -0x10C;
constexpr std::int32_t kReplyStatusOffset = 0x108;
constexpr std::int32_t kRequestLengthOffset = -0x108;
constexpr std::int32_t kReplyLengthOffset = 0x10C;
constexpr std::int32_t kReceivedLengthOffset = 0x004;
constexpr std::int32_t kRequestPayloadOffset = -0x104;
constexpr std::int32_t kReceivedPayloadOffset = 0x008;
constexpr std::int32_t kReplyPayloadOffset = 0x110;

__forceinline PumpWord pump_record_address(PumpWord offset, std::int32_t field_offset) {
    return nr::platform::ptr_to_u32(core::game_server_view_records_00f78b84)
        + static_cast<PumpWord>(field_offset) + offset;
}

__forceinline volatile PumpWord& pump_record_word(PumpWord offset, std::int32_t field_offset) {
    return *reinterpret_cast<volatile PumpWord*>(pump_record_address(offset, field_offset));
}

void release_pump_reference(PumpWord reference) {
    if (reference == 0) return;
    PumpDecrement const volatile decrement = InterlockedDecrement;
    if (decrement(reinterpret_cast<volatile LONG*>(reference + 4u)) <= 0) {
        const PumpWord table = client_field<PumpWord>(reinterpret_cast<void*>(reference), 0);
        const PumpWord method = client_field<PumpWord>(reinterpret_cast<void*>(table), 0);
        reinterpret_cast<PumpDestroy>(method)(reinterpret_cast<void*>(reference), 1u);
    }
}

struct PumpReference {
    volatile PumpWord* slot;
    bool armed;
    ~PumpReference() noexcept(false) {
        if (armed) release_pump_reference(*slot);
    }
};

void copy_pump_bytes(PumpWord destination, PumpWord source, PumpWord bytes) {
    for (PumpWord words = bytes >> 2; words != 0; --words) {
        const PumpWord value = client_field<PumpWord>(reinterpret_cast<void*>(source), 0);
        client_field<PumpWord>(reinterpret_cast<void*>(destination), 0) = value;
        source += 4u;
        destination += 4u;
    }
    for (PumpWord tail = bytes & 3u; tail != 0; --tail) {
        const auto value = client_field<std::uint8_t>(reinterpret_cast<void*>(source), 0);
        client_field<std::uint8_t>(reinterpret_cast<void*>(destination), 0) = value;
        ++source;
        ++destination;
    }
}
}

// Main 00626030..0062627E. Only the two output references have unwind cleanups.
__declspec(noinline) void __cdecl process_worker_channels_00626030() {
    struct Scratch { PumpWord reply, index, acquired; };
    NR_ASSERT_LAYOUT_32((sizeof(Scratch) == 12 && offsetof(Scratch, index) == 4 && offsetof(Scratch, acquired) == 8), "");
    volatile Scratch scratch;
    PumpWord index = 0;
    for (;;) {
        scratch.index = index;
        if (static_cast<std::int32_t>(index) >= 64) return;
        const PumpWord offset = index * 796u;
        bool reset = client_field<PumpWord>(core::game_server_view_records_00f78b84, offset) != 0;
        for (;;) {
            if (reset) {
                const PumpWord connection = pump_record_word(offset, kConnectionOffset);
                const PumpWord requested = pump_record_word(offset, kRequestSequenceOffset);
                const PumpWord previous = client_field<PumpWord>(core::game_server_view_records_00f78b84, offset);
                pump_record_word(offset, kReplyStatusOffset) = 0;
                client_field<PumpWord>(reinterpret_cast<void*>(connection), 0x2180) = 0;
                pump_record_word(offset, kRequestLengthOffset) = 0;
                pump_record_word(offset, kReplyLengthOffset) = 0;
                pump_record_word(offset, kReceivedLengthOffset) = 0;
                if (static_cast<std::int32_t>(requested) < static_cast<std::int32_t>(previous))
                    pump_record_word(offset, kRequestSequenceOffset) = 0;
                client_field<PumpWord>(core::game_server_view_records_00f78b84, offset) = 0;
            }
            if (pump_record_word(offset, kRequestSequenceOffset) == 0) break;
            if ((game_server_view_ready_0061d950() & 0xffu) == 0 ||
                !game_server_view_active_0061f420() ||
                (worker_channels_enabled_006234d0() & 0xffu) == 0) {
                pump_record_word(offset, kRequestSequenceOffset) = 0;
                reset = true;
                continue;
            }
            const PumpWord manager = client_field<PumpWord>(worker_record_view_00f95228, 0);
            pump_record_word(offset, kReplyStatusOffset) = 0;
            pump_record_word(offset, kReplyLengthOffset) = 0;
            void* const output = reinterpret_cast<WorkerChannelManagerView*>(manager)
                ->acquire_worker_channel_00664af0(const_cast<PumpWord*>(&scratch.acquired));
            const PumpWord acquired = client_field<PumpWord>(output, 0);
            const PumpWord connection = pump_record_word(offset, kConnectionOffset);
            {
                PumpReference held{&scratch.acquired, true};
                reinterpret_cast<WorkerConnectionView*>(connection)
                    ->replace_worker_connection_0066bed0(reinterpret_cast<void*>(acquired), 0);
                const PumpWord temporary = scratch.acquired;
                held.armed = false;
                release_pump_reference(temporary);
            }
            const PumpWord bytes = pump_record_word(offset, kRequestLengthOffset);
            copy_pump_bytes(pump_record_address(offset, kReceivedPayloadOffset),
                pump_record_address(offset, kRequestPayloadOffset), bytes);
            const PumpWord current_bytes = pump_record_word(offset, kRequestLengthOffset);
            index = scratch.index;
            pump_record_word(offset, kReceivedLengthOffset) = current_bytes;
            pump_record_word(offset, kRequestLengthOffset) = 0;
            pump_record_word(offset, kRequestSequenceOffset) = 0;
            break;
        }
        const PumpWord bytes = pump_record_word(offset, kReceivedLengthOffset);
        if (static_cast<std::int32_t>(bytes) > 0) {
            scratch.reply = 0;
            const PumpWord connection = pump_record_word(offset, kConnectionOffset);
            PumpReference reply{&scratch.reply, true};
            const PumpWord status = decode_worker_packet_0066c940(reinterpret_cast<void*>(connection), nullptr,
                pump_record_address(offset, kReceivedPayloadOffset), bytes,
                nr::platform::ptr_to_u32(const_cast<PumpWord*>(&scratch.reply)));
            const PumpWord reference = scratch.reply;
            PumpWord size = 0;
            bool accepted = status == 0;
            if (accepted && reference != 0) {
                size = client_field<PumpWord>(reinterpret_cast<void*>(reference), 12);
                accepted = size <= 256u;
            }
            if (!accepted) {
                pump_record_word(offset, kReplyStatusOffset) = 2;
                pump_record_word(offset, kReplyLengthOffset) = 0;
            } else {
                pump_record_word(offset, kReplyLengthOffset) = size;
                if (static_cast<std::int32_t>(size) > 0) {
                    const PumpWord source = reference != 0
                        ? client_field<PumpWord>(reinterpret_cast<void*>(reference), 8) : 0u;
                    copy_pump_bytes(pump_record_address(offset, kReplyPayloadOffset), source, size);
                    index = scratch.index;
                }
                pump_record_word(offset, kReplyStatusOffset) = 1;
            }
            pump_record_word(offset, kReceivedLengthOffset) = 0;
            if (reference != 0) {
                release_pump_reference(reference);
                scratch.reply = 0;
            }
            reply.armed = false;
        }
        ++index;
    }
}
}
#pragma runtime_checks("", restore)
