#include <cstdint>

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];

std::int32_t __cdecl controller_event_space_00501800();
void __cdecl wrap_controller_events_00501830();
bool __cdecl advance_controller_playback_00502f90(std::int32_t);
std::int32_t __cdecl task_get_rate_005f7760();
std::uint32_t __cdecl next_controller_record_005019b0(std::uint32_t);

namespace {
inline volatile std::uint32_t& state_u32(std::uintptr_t offset) {
    return *reinterpret_cast<volatile std::uint32_t*>(server_zero_state_00760000 + offset);
}
inline volatile std::int32_t& state_i32(std::uintptr_t offset) {
    return *reinterpret_cast<volatile std::int32_t*>(server_zero_state_00760000 + offset);
}
inline volatile std::uint8_t& state_u8(std::uintptr_t offset) {
    return *reinterpret_cast<volatile std::uint8_t*>(server_zero_state_00760000 + offset);
}
inline std::uintptr_t state_addr(std::uintptr_t offset) {
    return reinterpret_cast<std::uintptr_t>(server_zero_state_00760000 + offset);
}
inline volatile std::uint32_t& mem_u32(std::uintptr_t address) {
    return *reinterpret_cast<volatile std::uint32_t*>(address);
}
inline volatile std::uint16_t& mem_u16(std::uintptr_t address) {
    return *reinterpret_cast<volatile std::uint16_t*>(address);
}
inline volatile std::uint8_t& mem_u8(std::uintptr_t address) {
    return *reinterpret_cast<volatile std::uint8_t*>(address);
}

// Server zero-state offsets (base 00760000):
constexpr std::uintptr_t kEndAddress = 0x40fe28;        // 00B6FE28
constexpr std::uintptr_t kOldest = 0x40fe2c;            // 00B6FE2C
constexpr std::uintptr_t kPlaybackMode = 0x410634;      // 00B70634
constexpr std::uintptr_t kSavedHeader = 0x410638;       // 00B70638
constexpr std::uintptr_t kSavedCursor = 0x41063c;       // 00B7063C
constexpr std::uintptr_t kScratchBuffer = 0x410640;     // 00B70640
constexpr std::uintptr_t kScratchReady = 0x410e40;      // 00B70E40
constexpr std::uintptr_t kRecordCount = 0x42d5f6;       // 00B8D5F6
constexpr std::uintptr_t kStage = 0x42d5fa;             // 00B8D5FA
constexpr std::uintptr_t kHeader = 0x42d5fe;            // 00B8D5FE
constexpr std::uintptr_t kEventHeader = 0x42d602;       // 00B8D602
constexpr std::uintptr_t kCursor = 0x42d606;            // 00B8D606
constexpr std::uintptr_t kPlaybackActive = 0x42d60a;    // 00B8D60A
constexpr std::uintptr_t kPlaybackCursor = 0x42d60e;    // 00B8D60E
constexpr std::uintptr_t kPlaybackRemaining = 0x42d612; // 00B8D612
constexpr std::uintptr_t kCountdown = 0x42d616;         // 00B8D616
constexpr std::uintptr_t kMarkerSkipped = 0x42d624;     // 00B8D624
constexpr std::uintptr_t kMarkerCursor = 0x42d625;      // 00B8D625
constexpr std::uintptr_t kObserver = 0x42d98d;          // 00B8D98D
} // namespace

// Server 005051B0
bool __cdecl controller_event_playback_005051b0() {
    return state_u32(kPlaybackMode) == 2u;
}

// Server 005AD140
std::int32_t __cdecl controller_event_alignment_005ad140(std::uint32_t address) {
    const auto remainder = static_cast<std::int32_t>(address & 3u);
    return remainder <= 0 ? 0 : 4 - remainder;
}

// Server 00501690
void* __cdecl allocate_controller_event_00501690(std::int32_t size) {
    if (state_u32(kStage) == 0u || size <= 0) return nullptr;
    if (controller_event_space_00501800() < size) {
        if (controller_event_playback_005051b0()) return nullptr;
        wrap_controller_events_00501830();
    }
    const auto start = state_u32(kCursor);
    const auto end = start + (static_cast<std::uint32_t>(size) & 0xffffu);
    const auto stage = state_u32(kStage);
    if (stage == 3u) {
        mem_u16(state_u32(kEventHeader) + 2u) += static_cast<std::uint16_t>(size);
    }
    if (stage == 2u || stage == 3u) {
        mem_u16(state_u32(kHeader)) += static_cast<std::uint16_t>(size);
    }
    auto oldest = state_u32(kOldest);
    while (start <= oldest && oldest < end) {
        if (state_i32(kPlaybackActive) > 0 && state_u32(kPlaybackCursor) == oldest) {
            advance_controller_playback_00502f90(1);
            const auto rate = static_cast<std::uint32_t>(task_get_rate_005f7760());
            state_u32(kCountdown) = rate * 2u;
            oldest = state_u32(kOldest);
        }
        const auto marker = state_u32(kMarkerCursor);
        if (marker == oldest) {
            state_u8(kMarkerSkipped) = 1u;
            state_u32(kMarkerCursor) = next_controller_record_005019b0(marker);
            oldest = state_u32(kOldest);
        }
        const auto observer = state_u32(kObserver);
        if (observer != 0u && mem_u32(observer + 8u) == oldest) {
            auto* vtable = *reinterpret_cast<void** volatile*>(observer);
            const auto target = reinterpret_cast<void* volatile*>(vtable)[2];
            reinterpret_cast<void (__thiscall*)(void*)>(target)(reinterpret_cast<void*>(observer));
            oldest = state_u32(kOldest);
        }
        const auto next = next_controller_record_005019b0(oldest);
        const auto count = state_u32(kRecordCount);
        state_u32(kOldest) = next;
        const auto remaining = state_i32(kPlaybackRemaining);
        state_u32(kRecordCount) = count - 1u;
        if (remaining > 0) {
            state_i32(kPlaybackRemaining) = remaining - 1;
        }
        const auto current_observer = state_u32(kObserver);
        if (current_observer != 0u) {
            --mem_u32(current_observer + 0xcu);
        }
        mem_u16(state_u32(kOldest) + 2u) = 0u;
        oldest = state_u32(kOldest);
    }
    const auto previous_end = state_u32(kEndAddress);
    state_u32(kCursor) = end;
    if (end > previous_end && !controller_event_playback_005051b0()) {
        state_u32(kEndAddress) = state_u32(kCursor);
    }
    return reinterpret_cast<void*>(start);
}

// Server 00501380
void __cdecl begin_controller_event_00501380(std::uint16_t type) {
    if (state_u32(kStage) != 0u && !controller_event_playback_005051b0()) {
        auto* allocated = allocate_controller_event_00501690(4);
        state_u32(kEventHeader) = reinterpret_cast<std::uintptr_t>(allocated);
        if (allocated == nullptr) return;
        const auto current_type = *static_cast<volatile std::uint16_t*>(&type);
        mem_u16(reinterpret_cast<std::uintptr_t>(allocated)) = current_type;
        mem_u16(state_u32(kEventHeader) + 2u) = 4u;
        state_u32(kStage) = 3u;
        return;
    }
    if (!controller_event_playback_005051b0()) return;
    const auto saved_header = state_u32(kHeader);
    const auto saved_cursor = state_u32(kCursor);
    state_u32(kSavedHeader) = saved_header;
    state_u32(kSavedCursor) = saved_cursor;
    state_u8(kScratchReady) = 0u;
    const auto scratch = state_addr(kScratchBuffer);
    const auto padding = controller_event_alignment_005ad140(static_cast<std::uint32_t>(scratch));
    const auto playback = state_u32(kPlaybackCursor);
    const auto temporary = scratch + static_cast<std::uintptr_t>(padding);
    state_u32(kHeader) = static_cast<std::uint32_t>(temporary);
    const auto old_bits = mem_u16(temporary + 4u);
    const auto source_bits = mem_u16(playback + 4u);
    mem_u16(temporary + 4u) = static_cast<std::uint16_t>(old_bits ^ ((source_bits ^ old_bits) & 0x3ffu));
    mem_u16(state_u32(kHeader) + 6u) = 0xcu;
    mem_u8(state_u32(kHeader) + 5u) &= 3u;
    mem_u16(state_u32(kHeader)) = 8u;
    mem_u16(state_u32(kHeader) + 2u) = 0u;
    const auto cursor = state_u32(kHeader) + 8u;
    state_u32(kStage) = 2u;
    state_u32(kCursor) = cursor;
    auto* allocated = allocate_controller_event_00501690(4);
    state_u32(kEventHeader) = reinterpret_cast<std::uintptr_t>(allocated);
    if (allocated != nullptr) {
        const auto current_type = *static_cast<volatile std::uint16_t*>(&type);
        mem_u16(reinterpret_cast<std::uintptr_t>(allocated)) = current_type;
        mem_u16(state_u32(kEventHeader) + 2u) = 4u;
        state_u32(kStage) = 3u;
        return;
    }
    const auto previous_header = state_u32(kSavedHeader);
    const auto previous_cursor = state_u32(kSavedCursor);
    state_u32(kHeader) = previous_header;
    state_u32(kCursor) = previous_cursor;
    state_u32(kSavedHeader) = 0u;
    state_u32(kSavedCursor) = 0u;
    state_u32(kStage) = 0u;
}

// Server 00501530
void* __cdecl reserve_controller_event_00501530(std::int32_t size) {
    if (state_u32(kStage) == 0u) return nullptr;
    return allocate_controller_event_00501690(size);
}

// Server 00501550
__declspec(noinline) void __cdecl commit_controller_event_00501550() {
    if (state_u32(kStage) == 0u) return;
    const auto padding = controller_event_alignment_005ad140(state_u32(kCursor));
    state_u32(kStage) = 2u;
    if (padding > 0) {
        auto cursor = reinterpret_cast<std::uintptr_t>(allocate_controller_event_00501690(padding));
        if (cursor != 0u) {
            for (auto remaining = static_cast<std::uint32_t>(padding) >> 2; remaining != 0u;
                 --remaining, cursor += 4u) {
                mem_u32(cursor) = 0u;
            }
            for (auto remaining = static_cast<std::uint32_t>(padding) & 3u; remaining != 0u;
                 --remaining, ++cursor) {
                mem_u8(cursor) = 0u;
            }
        }
    }
    state_u32(kEventHeader) = 0u;
    if (!controller_event_playback_005051b0()) return;
    const auto saved_header = state_u32(kSavedHeader);
    const auto saved_cursor = state_u32(kSavedCursor);
    state_u8(kScratchReady) = 1u;
    state_u32(kHeader) = saved_header;
    state_u32(kCursor) = saved_cursor;
    state_u32(kSavedHeader) = 0u;
    state_u32(kSavedCursor) = 0u;
    state_u32(kStage) = 0u;
}

} // namespace nr2003::server
