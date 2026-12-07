#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "lap_time_class.h"
#include <cstring>

namespace nr2003::menus {

namespace {

using CopyRowsFn = void(__thiscall*)(void*, void*, std::uint32_t);
using CachedBestIntervalFn = double(__thiscall*)(void*, std::uint32_t, std::int32_t*);
using LapCountFn = std::int32_t(__thiscall*)(void*, std::int32_t);
using VCallVoidFn = std::uint32_t(__thiscall*)(void*);
using VCallU32Fn = std::uint32_t(__thiscall*)(void*, std::uint32_t);
using VCall2U32Fn = std::uint32_t(__thiscall*)(void*, std::uint32_t, std::uint32_t);

template <typename T>
inline T& field_at(void* base, std::uintptr_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + offset);
}

inline const std::uintptr_t* vtable_of(void* obj) {
    return *reinterpret_cast<const std::uintptr_t* const*>(obj);
}

#pragma pack(push, 4)
struct SnapshotRow {
    std::uint32_t lap_index;
    double lap_time;
};
struct LapSnapshot {
    std::int32_t count;
    double best_time;
    SnapshotRow rows[512];
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(SnapshotRow) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(LapSnapshot) == 0x180C), "");

constexpr double kInvalidLapSentinel = -1.0;

inline bool is_invalid_bits(const double& value) {
    std::uint32_t words[2];
    std::memcpy(words, &value, sizeof(words));
    return words[0] == 0u && words[1] == 0xBFF00000u;
}

inline double make_sentinel_max() {
    const std::uint32_t words[2] = { 0xD1EB851Fu, 0x41106249u };
    double value = 0.0;
    std::memcpy(&value, words, sizeof(value));
    return value;
}

} // namespace

// Main 0048C910, 57 bytes.
std::uint32_t __fastcall lap_class_copy_recorded_grid_and_request_refresh_0048c910(
    void* receiver, void*, std::uint32_t source_grid) {
    auto* dest_grid = static_cast<std::uint8_t*>(receiver) + 0x1022;
    reinterpret_cast<CopyRowsFn>(&lap_class_provider_00543470)(
        dest_grid, reinterpret_cast<void*>(source_grid), 0u);
    field_at<std::uint8_t>(receiver, 0x2076) = 1u;
    const std::uint32_t visible = reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x20 / 4])(receiver);
    if (static_cast<std::uint8_t>(visible) != 0) {
        const auto sort_mode = static_cast<std::uint32_t>(lap_class_data_008c5f30[0]);
        return reinterpret_cast<VCallU32Fn>(vtable_of(receiver)[0x30 / 4])(receiver, sort_mode);
    }
    return visible;
}

// Main 0048C950, 575 bytes.
std::uint32_t __fastcall lap_class_build512_row_snapshot_and_optional_minimum_order_0048c950(
    void* receiver, void*, std::uint32_t snapshot_addr, std::uint32_t sort_by_time) {
    lap_class_data_008c5f30[0] = static_cast<std::uint8_t>(sort_by_time);
    auto* snapshot = reinterpret_cast<LapSnapshot*>(snapshot_addr);
    for (int i = 0; i < 512; ++i) {
        snapshot->rows[i].lap_index = 512u;
        std::memset(&snapshot->rows[i].lap_time, 0, sizeof(double));
    }
    if (field_at<std::uint8_t>(receiver, 0x2076) == 0) {
        return 0;
    }

    void* grid = static_cast<std::uint8_t*>(receiver) + 0x1022;
    std::int32_t best_lap_out = 0;
    const double best_time = reinterpret_cast<CachedBestIntervalFn>(&lap_class_provider_005443f0)(
        grid, 0u, &best_lap_out);
    const std::int32_t lap_count = reinterpret_cast<LapCountFn>(&lap_class_provider_005443c0)(grid, 0);

    auto* lap_times = reinterpret_cast<double*>(static_cast<std::uint8_t*>(receiver) + 0x21);
    for (int i = 0; i < 512; ++i) {
        lap_times[i] = kInvalidLapSentinel;
    }
    for (std::int32_t i = 0; i < lap_count; ++i) {
        const double dt = lap_class_unsigned28_bit_timestamp_difference_and_extended_x87_in_00543a40(
            grid, nullptr, 0u, static_cast<std::uint32_t>(i + 1));
        if (dt != lap_times[i]) {
            lap_times[i] = dt;
        }
    }

    if (lap_class_data_008c5f30[0] != 0) {
        double work[512];
        const double max_sentinel = make_sentinel_max();
        for (int i = 0; i < 512; ++i) {
            if (is_invalid_bits(lap_times[i]) && i < lap_count) {
                work[i] = max_sentinel;
            } else {
                work[i] = lap_times[i];
            }
        }

        const double ceiling = *reinterpret_cast<const double*>(lap_class_data_006f0ee0);
        const double invalid_ref = *reinterpret_cast<const double*>(lap_class_data_006ea4b8);
        for (std::int32_t out_idx = 0; out_idx < lap_count; ++out_idx) {
            double best = ceiling;
            std::uint32_t best_index = 512u;
            for (std::uint32_t i = 0; i < 512u; ++i) {
                if (is_invalid_bits(work[i])) continue;
                if (work[i] <= ceiling && !(best < work[i])) {
                    best = work[i];
                    best_index = i;
                }
            }
            if (best != invalid_ref && best <= ceiling) {
                snapshot->rows[out_idx].lap_time = best;
                snapshot->rows[out_idx].lap_index = best_index;
                work[best_index] = kInvalidLapSentinel;
            } else {
                snapshot->rows[out_idx].lap_time = kInvalidLapSentinel;
            }
        }
    } else {
        for (std::int32_t i = 0; i < lap_count; ++i) {
            snapshot->rows[i].lap_index = static_cast<std::uint32_t>(i);
            snapshot->rows[i].lap_time = lap_times[i];
        }
    }

    snapshot->count = lap_count;
    snapshot->best_time = best_time;
    for (std::int32_t i = lap_count; i < 512; ++i) {
        snapshot->rows[i].lap_time = kInvalidLapSentinel;
        snapshot->rows[i].lap_index = 512u;
    }
    return 0;
}

// Main 0048CD40, 55 bytes.
std::uint32_t __fastcall lap_class_build_then_update_through_current_virtual_table_0048cd40(
    void* receiver, void*, std::uint32_t sort_by_time) {
    LapSnapshot snapshot;
    reinterpret_cast<VCall2U32Fn>(vtable_of(receiver)[0x28 / 4])(
        receiver, nr::platform::ptr_to_u32(&snapshot), sort_by_time);
    return reinterpret_cast<VCallU32Fn>(vtable_of(receiver)[0x2C / 4])(
        receiver, nr::platform::ptr_to_u32(&snapshot));
}

// Main 0048C350, 183 bytes.
std::uint32_t __fastcall lap_class_aggregate_initialize_five_children_0048c350(
    void* receiver, void*, std::uint32_t arg) {
    static constexpr std::uintptr_t kChildOffsets[5] = {
        0x39, 0x20D1, 0x4169, 0x6201, 0x8299
    };
    std::uint32_t all_ok = 1;
    for (int i = 0; i < 5; ++i) {
        void* child = static_cast<std::uint8_t*>(receiver) + kChildOffsets[i];
        if (reinterpret_cast<VCallU32Fn>(vtable_of(child)[0])(child, arg) != 0) {
            reinterpret_cast<VCallVoidFn>(vtable_of(child)[0x10 / 4])(child);
        } else {
            all_ok = 0;
        }
    }
    return all_ok;
}

// Main 0048C410, 84 bytes.
std::uint32_t __fastcall lap_class_aggregate_reset_then_detach_five_children_0048c410(
    void* receiver, void*) {
    while (static_cast<std::uint8_t>(
        reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x08 / 4])(receiver)) != 0) {
    }
    static constexpr std::uintptr_t kChildOffsets[5] = {
        0x39, 0x20D1, 0x4169, 0x6201, 0x8299
    };
    std::uint32_t last_result = 0;
    for (int i = 0; i < 5; ++i) {
        void* child = static_cast<std::uint8_t*>(receiver) + kChildOffsets[i];
        last_result = reinterpret_cast<VCallVoidFn>(vtable_of(child)[0x04 / 4])(child);
    }
    return last_result;
}

// Main 0048C470, 190 bytes.
std::uint32_t __fastcall lap_class_bind_aggregate_children_by_session_type_0048c470(
    void* receiver, void*, std::uint32_t schedule_addr) {
    auto* base = static_cast<std::uint8_t*>(receiver);
    auto* schedule = reinterpret_cast<const std::uint8_t*>(schedule_addr);
    field_at<std::int32_t>(receiver, 0xA351) = -1;
    field_at<std::int32_t>(receiver, 0xA355) = -1;
    field_at<std::uint32_t>(receiver, 0xA359) = 0;

    const std::int32_t session_count = *reinterpret_cast<const std::int32_t*>(schedule + 0x67);
    auto* child_slots = reinterpret_cast<void**>(base + 0xA331);
    std::int32_t practice_count = 0;
    std::int32_t qual_count = 0;
    std::int32_t race_count = 0;

    for (std::int32_t i = 0; i < 8; ++i) {
        const std::int32_t session_type = (i < session_count)
            ? static_cast<std::int32_t>(*reinterpret_cast<const std::int16_t*>(schedule + 0x6B + i * 8))
            : 0;
        void* bound = nullptr;
        switch (session_type) {
            case 2:
                ++practice_count;
                if (practice_count == 1) bound = base + 0x39;
                break;
            case 4:
                ++practice_count;
                if (practice_count == 1) bound = base + 0x20D1;
                else if (practice_count == 2) bound = base + 0x4169;
                break;
            case 5:
            case 6:
                ++qual_count;
                if (qual_count == 1) bound = base + 0x6201;
                break;
            case 7:
                ++race_count;
                if (race_count == 1) bound = base + 0x8299;
                break;
            default:
                break;
        }
        child_slots[i] = bound;
    }
    return 0;
}

// Main 0048C550, 13 bytes.
std::uint32_t __fastcall lap_class_publish_pending_session_index_0048c550(
    void* receiver, void*, std::uint32_t session_index) {
    field_at<std::uint32_t>(receiver, 0xA351) = session_index;
    return session_index;
}

// Main 0048C560, 204 bytes.
std::uint32_t __fastcall lap_class_switch_active_session_and_show_current_child_0048c560(
    void* receiver, void*, std::uint32_t session_index, std::uint32_t session_cookie) {
    const auto target = static_cast<std::int32_t>(session_index);
    auto& current = field_at<std::int32_t>(receiver, 0xA355);
    auto& pending = field_at<std::int32_t>(receiver, 0xA351);
    auto& cookie = field_at<std::uint32_t>(receiver, 0xA359);
    auto* child_slots = reinterpret_cast<void**>(static_cast<std::uint8_t*>(receiver) + 0xA331);

    if (target > current) {
        for (std::int32_t i = current + 1; i <= target; ++i) {
            if (child_slots[i] != nullptr) {
                reinterpret_cast<VCallU32Fn>(vtable_of(receiver)[0x04 / 4])(
                    receiver, nr::platform::ptr_to_u32(child_slots[i]));
            }
        }
        current = target;
        cookie = session_cookie;
        if (pending < 0) {
            pending = target;
        }
        return 0;
    }

    if (target < pending || (target == pending && session_cookie != cookie)) {
        std::int32_t cursor = pending;
        while (cursor >= target) {
            const std::uint32_t removed = reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x08 / 4])(receiver);
            if (static_cast<std::uint8_t>(removed) == 0) break;
            --cursor;
        }
        pending = target;
        current = target;
        cookie = session_cookie;
        if (child_slots[target] != nullptr) {
            reinterpret_cast<VCallU32Fn>(vtable_of(receiver)[0x04 / 4])(
                receiver, nr::platform::ptr_to_u32(child_slots[target]));
        }
        return reinterpret_cast<VCallU32Fn>(vtable_of(receiver)[0x3C / 4])(
            receiver, static_cast<std::uint32_t>(pending));
    }
    return 0;
}

// Main 0048C630, 19 bytes.
std::uint32_t __fastcall lap_class_unpack_switch_event_0048c630(
    void* receiver, void*, std::uint32_t event_addr) {
    const auto* event = reinterpret_cast<const std::uint32_t*>(event_addr);
    return lap_class_switch_active_session_and_show_current_child_0048c560(
        receiver, nullptr, event[0], event[1]);
}

// Main 0048C650, 76 bytes.
std::uint32_t __fastcall lap_class_select_session_and_deliver_recorded_grid_update_0048c650(
    void* receiver, void*, std::uint32_t grid_addr, std::uint32_t session_index, std::uint32_t session_cookie) {
    const auto idx = static_cast<std::int32_t>(session_index);
    if (idx < 0 || idx >= 8) return 0;

    const auto current = field_at<std::int32_t>(receiver, 0xA355);
    const auto cookie = field_at<std::uint32_t>(receiver, 0xA359);
    if (idx > current || (idx == current && session_cookie != cookie)) {
        lap_class_switch_active_session_and_show_current_child_0048c560(
            receiver, nullptr, session_index, session_cookie);
    }

    auto* child_slots = reinterpret_cast<void**>(static_cast<std::uint8_t*>(receiver) + 0xA331);
    if (void* child = child_slots[idx]) {
        return reinterpret_cast<VCallU32Fn>(vtable_of(child)[0x24 / 4])(child, grid_addr);
    }
    return 0;
}

// Main 0048C6A0, 44 bytes.
std::uint32_t __fastcall lap_class_deliver_sort_mode_refresh_to_matching_child_0048c6a0(
    void* receiver, void*, std::uint32_t sort_mode) {
    const auto idx = field_at<std::int32_t>(receiver, 0xA351);
    if (idx < 0 || idx >= 8) return 0;
    auto* child_slots = reinterpret_cast<void**>(static_cast<std::uint8_t*>(receiver) + 0xA331);
    if (void* child = child_slots[idx]) {
        return reinterpret_cast<VCallU32Fn>(vtable_of(child)[0x30 / 4])(child, sort_mode);
    }
    return 0;
}

// Main 0048C6D0, 46 bytes.
std::uint32_t __fastcall lap_class_publish_current_session_metadata_0048c6d0(
    void* receiver, void*, std::uint32_t metadata_addr, std::uint32_t session_index, std::uint32_t) {
    auto* child_slots = reinterpret_cast<void**>(static_cast<std::uint8_t*>(receiver) + 0xA331);
    if (void* child = child_slots[session_index]) {
        auto* dest = static_cast<std::uint8_t*>(child) + 0x2077;
        field_at<std::uint8_t>(child, 0x2097) = 1u;
        std::memcpy(dest, reinterpret_cast<const void*>(metadata_addr), 32u);
    }
    return 0;
}

} // namespace nr2003::menus
