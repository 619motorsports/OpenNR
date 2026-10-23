#include "game_server_track_dependencies.h"
#include <intrin.h>

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

namespace nr2003::core {
// Main 0054B610, 35 bytes. Only the low input byte selects bit 28.
void __thiscall TrackStepDamage::set_flag_0054b610(std::uint32_t input) {
    auto& flags = server_packet_field<std::uint32_t>(reinterpret_cast<std::uint8_t*>(this), 0xC);
    const auto old = flags;
    flags = (old & ~0x10000000u) | ((input & 0xFFu) != 0 ? 0x10000000u : 0u);
}

// Main 00549BE0, 28 bytes. Native negative cursors are not rejected.
void __cdecl queue_controller_damage_00549be0(std::uint32_t model) {
    auto& cursor = *reinterpret_cast<volatile std::uint32_t*>(server_damage_event_cursor_00bf39ec);
    const auto index = cursor;
    if (static_cast<std::int32_t>(index) < 4) {
        const auto address = reinterpret_cast<std::uintptr_t>(controller_damage_models_00bef710) + index * 4u;
        *reinterpret_cast<volatile std::uint32_t*>(address) = model;
        cursor = index + 1u;
    }
}

// Main 0040C090, 140 bytes. Keep fresh bucket reads around each atomic operation.
std::uint32_t* __fastcall allocate_background_double_cell_0040c090(network::ProtectedPool* input) {
    auto* pool = static_cast<volatile network::ProtectedPool*>(input);
    std::uint32_t index = 0;
    std::uint32_t offset = 0;
    if (pool->bucket_count <= 0) return nullptr;
    for (;;) {
        auto* lock = reinterpret_cast<volatile LONG*>(reinterpret_cast<std::uintptr_t>(pool->buckets) + offset);
        if (_InterlockedIncrement(lock) == 0) {
            auto* base = reinterpret_cast<std::uint8_t*>(pool->buckets);
            if (server_packet_field<std::uint32_t*>(base, offset + 8) != nullptr) {
                base = reinterpret_cast<std::uint8_t*>(pool->buckets);
                auto* bucket = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(base) + index * 12u);
                auto* result = server_packet_field<std::uint32_t*>(bucket, 8);
                auto* head = server_packet_field<std::uint32_t*>(bucket, 8);
                const auto next = server_packet_field<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(head), 0);
                server_packet_field<std::uint32_t*>(bucket, 8) = next;
                const auto count = server_packet_field<std::uint32_t>(bucket, 4);
                server_packet_field<std::uint32_t>(bucket, 4) = count - 1u;
                _InterlockedDecrement(reinterpret_cast<volatile LONG*>(bucket));
                return result;
            }
        }
        auto* base = pool->buckets;
        _InterlockedDecrement(reinterpret_cast<volatile LONG*>(reinterpret_cast<std::uintptr_t>(base) + offset));
        const auto count = pool->bucket_count;
        ++index;
        offset += 12u;
        if (static_cast<std::int32_t>(index) >= count) return nullptr;
    }
}
}
