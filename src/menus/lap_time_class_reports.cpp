#include "../platform/msvc_alias.h"
#include "lap_time_class.h"
#include <cstring>

namespace nr2003::menus {

namespace {

using TranslateFn = std::uint32_t(__fastcall*)(void*, void*, std::uint32_t, std::uint16_t*, std::uint32_t);
using FormatFn = int(__cdecl*)(char*, const char*, ...);
using FormatWideFn = int(__cdecl*)(std::uint16_t*, const std::uint16_t*, ...);
using FormatLocalizedFn = std::uint32_t(__cdecl*)(void*, std::uint32_t, std::uint16_t*, std::uint32_t, ...);
using FormatSpeedFn = std::uint32_t(__cdecl*)(std::uint16_t*, std::int32_t, double, std::int32_t, std::int32_t, std::uint8_t);
using VCallU32Fn = std::uint32_t(__thiscall*)(void*, std::uint32_t);
using VCall2U32Fn = std::uint32_t(__thiscall*)(void*, std::uint32_t, std::uint32_t);

inline const std::uintptr_t* vtable_of(void* obj) {
    return *reinterpret_cast<const std::uintptr_t* const*>(obj);
}

#pragma pack(push, 4)
struct SnapshotRow {
    std::uint32_t lap_index;
    std::uint32_t time_lo;
    std::uint32_t time_hi;
};
struct LapSnapshot {
    std::int32_t count;
    std::uint32_t best_lo;
    std::uint32_t best_hi;
    SnapshotRow rows[512];
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(SnapshotRow) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(LapSnapshot) == 0x180C), "");

inline void split_double(double value, std::uint32_t& lo, std::uint32_t& hi) {
    std::uint32_t words[2];
    std::memcpy(words, &value, sizeof(words));
    lo = words[0];
    hi = words[1];
}

} // namespace

// Main 0048CEB0, 69 bytes.
std::uint32_t __fastcall lap_class_three_stage_formatted_report_export_0048ceb0(
    void* receiver, void*, std::uint32_t file_addr) {
    const auto heading_id = *reinterpret_cast<const std::uint32_t*>(static_cast<const std::uint8_t*>(receiver) + 8);
    if (lap_class_write_localized_report_heading_0048cf00(file_addr, heading_id) != 1u) {
        return 0;
    }
    if (lap_class_write_snapshot_table_0048d030(receiver, nullptr, file_addr) != 1u) {
        return 0;
    }
    return lap_class_write_flagged_session_description_0048d2a0(receiver, nullptr, file_addr) == 1u ? 1u : 0u;
}

// Main 0048CF00, 283 bytes.
std::uint32_t __stdcall lap_class_write_localized_report_heading_0048cf00(
    std::uint32_t file_addr, std::uint32_t heading_id) {
    std::uint16_t wide_buf[256]{};
    wide_buf[0] = *reinterpret_cast<const std::uint16_t*>(lap_class_data_008c5f38);
    char narrow_buf[80]{};
    narrow_buf[0] = static_cast<char>(lap_class_data_008c5f3a[0]);

    if (lap_class_write_html_heading_terminator_00413280(file_addr) == 0) {
        return 0;
    }

    std::uint32_t resource_id = 0;
    switch (heading_id) {
        case 0x49A6u: resource_id = 0x528Au; break;
        case 0x49A7u: resource_id = 0x528Cu; break;
        case 0x49A8u: resource_id = 0x528Bu; break;
        case 0x49A9u: resource_id = 0x528Du; break;
        case 0x49AAu: resource_id = 0x528Eu; break;
        default: break;
    }

    reinterpret_cast<TranslateFn>(&lap_class_provider_005f9730)(
        lap_class_data_00f72794, nullptr, resource_id, wide_buf, 0x100u);
    reinterpret_cast<FormatFn>(&lap_class_provider_006c4f81)(
        narrow_buf, reinterpret_cast<const char*>(lap_class_data_0073c12c), wide_buf);
    reinterpret_cast<FormatLocalizedFn>(&lap_class_provider_005f9900)(
        lap_class_data_00f72794, 0x526Fu, wide_buf, 0x100u, narrow_buf);

    if (lap_class_write_html_heading_00413130(
            file_addr, 0u, 3u, reinterpret_cast<std::uint32_t>(wide_buf), 0u) == 0) {
        return 0;
    }
    return lap_class_write_html_heading_terminator_00413280(file_addr) != 0 ? 1u : 0u;
}

// Main 0048D030, 184 bytes.
std::uint32_t __fastcall lap_class_write_snapshot_table_0048d030(
    void* receiver, void*, std::uint32_t file_addr) {
    if (lap_class_write_html_table_opener_004132d0(file_addr, 0u, 2u, 0u) == 0) {
        return 0;
    }
    if (lap_class_write_table_header_0048d0f0(file_addr) == 0) {
        return 0;
    }

    LapSnapshot snapshot;
    const auto sort_mode = static_cast<std::uint32_t>(lap_class_data_008c5f30[0]);
    reinterpret_cast<VCall2U32Fn>(vtable_of(receiver)[0x28 / 4])(
        receiver, reinterpret_cast<std::uint32_t>(&snapshot), sort_mode);

    for (std::int32_t i = 0; i < snapshot.count; ++i) {
        if (lap_class_write_one_snapshot_row_0048d1b0(
                file_addr, reinterpret_cast<std::uint32_t>(&snapshot.rows[i])) == 0) {
            return 0;
        }
    }

    if (lap_class_write_html_document_terminator_00413360(file_addr) == 0) return 0;
    if (lap_class_write_html_heading_terminator_00413280(file_addr) == 0) return 0;
    if (lap_class_write_html_heading_terminator_00413280(file_addr) == 0) return 0;
    return 1u;
}

// Main 0048D0F0, 178 bytes.
std::uint32_t __stdcall lap_class_write_table_header_0048d0f0(std::uint32_t file_addr) {
    if (lap_class_write_html_row_opener_00413500(file_addr, 0u) == 0) {
        return 0;
    }

    std::uint16_t wide_buf[256];
    auto translate = reinterpret_cast<TranslateFn>(&lap_class_provider_005f9730);
    translate(lap_class_data_00f72794, nullptr, 0x5295u, wide_buf, 0x100u);
    if (lap_class_write_html_cell_004136f0(
            file_addr, 0u, reinterpret_cast<std::uint32_t>(wide_buf), 0u) == 0) {
        return 0;
    }

    translate(lap_class_data_00f72794, nullptr, 0x5296u, wide_buf, 0x100u);
    if (lap_class_write_html_cell_004136f0(
            file_addr, 0u, reinterpret_cast<std::uint32_t>(wide_buf), 0u) == 0) {
        return 0;
    }

    return lap_class_write_html_row_terminator_00413550(file_addr) != 0 ? 1u : 0u;
}

// Main 0048D1B0, 225 bytes.
std::uint32_t __stdcall lap_class_write_one_snapshot_row_0048d1b0(
    std::uint32_t file_addr, std::uint32_t row_addr) {
    const auto* row = reinterpret_cast<const SnapshotRow*>(row_addr);
    if (row->lap_index >= 512u) {
        return 1u;
    }

    if (lap_class_write_html_row_opener_00413500(file_addr, 0u) == 0) {
        return 0;
    }

    std::uint16_t wide_buf[20];
    auto format_wide = reinterpret_cast<FormatWideFn>(&lap_class_provider_006c5990);
    format_wide(wide_buf, reinterpret_cast<const std::uint16_t*>(lap_class_data_0073c130), row->lap_index + 1u);
    if (lap_class_write_html_cell_004136f0(
            file_addr, 0u, reinterpret_cast<std::uint32_t>(wide_buf), 0u) == 0) {
        return 0;
    }

    const bool is_invalid = (row->time_lo == 0u && row->time_hi == 0xBFF00000u) ||
        (row->time_lo == 0xD1EB851Fu && row->time_hi == 0x41106249u);
    if (is_invalid) {
        format_wide(wide_buf, reinterpret_cast<const std::uint16_t*>(lap_class_data_0073c140));
    } else {
        format_wide(wide_buf, reinterpret_cast<const std::uint16_t*>(lap_class_data_0073c138),
            row->time_lo, row->time_hi);
    }

    if (lap_class_write_html_cell_004136f0(
            file_addr, 0u, reinterpret_cast<std::uint32_t>(wide_buf), 0u) == 0) {
        return 0;
    }
    return 1u;
}

// Main 0048D2A0, 554 bytes.
std::uint32_t __fastcall lap_class_write_flagged_session_description_0048d2a0(
    void* receiver, void*, std::uint32_t file_addr) {
    std::uint16_t wide_buf[256]{};
    wide_buf[0] = *reinterpret_cast<const std::uint16_t*>(lap_class_data_008c5f3c);
    char weather_buf[80]{};
    weather_buf[0] = static_cast<char>(lap_class_data_008c5f3e[0]);
    char temp_buf[80]{};
    temp_buf[0] = static_cast<char>(lap_class_data_008c5f3f[0]);
    char dir_buf[80]{};
    dir_buf[0] = static_cast<char>(lap_class_data_008c5f40[0]);
    char speed_buf[80]{};
    speed_buf[0] = static_cast<char>(lap_class_data_008c5f41[0]);

    const auto* base = static_cast<const std::uint8_t*>(receiver);
    if (base[0x2097] != 0) {
        const auto weather_code = *reinterpret_cast<const std::uint32_t*>(base + 0x2093);
        std::uint32_t weather_id = 0x4876u;
        if (weather_code == 2u) weather_id = 0x4877u;
        else if (weather_code == 3u) weather_id = 0x4879u;

        lap_class_byte_localized_formatter_005f99e0(
            reinterpret_cast<std::uint32_t>(lap_class_data_00f72794),
            weather_id, reinterpret_cast<std::uint32_t>(weather_buf), 0x50u);

        auto format = reinterpret_cast<FormatFn>(&lap_class_provider_006c4f81);
        std::uint32_t lo = 0, hi = 0;

        split_double(static_cast<double>(*reinterpret_cast<const float*>(base + 0x2077)), lo, hi);
        lap_class_localized_duration_unit_formatting_004354d0(
            reinterpret_cast<std::uint32_t>(wide_buf), 0x50u, lo, hi, 0u);
        format(temp_buf, reinterpret_cast<const char*>(lap_class_data_0073c148), wide_buf);

        split_double(static_cast<double>(*reinterpret_cast<const float*>(base + 0x207F)), lo, hi);
        lap_class_localized_normalized_compass_direction_004355b0(
            reinterpret_cast<std::uint32_t>(wide_buf), 0x50u, lo, hi, 0u);
        format(dir_buf, reinterpret_cast<const char*>(lap_class_data_0073c14c), wide_buf);

        reinterpret_cast<FormatSpeedFn>(&lap_class_provider_00435150)(
            wide_buf, 0x50, static_cast<double>(*reinterpret_cast<const float*>(base + 0x2083)), 0, 1, 0u);
        format(speed_buf, reinterpret_cast<const char*>(lap_class_data_0073c150), wide_buf);

        reinterpret_cast<FormatLocalizedFn>(&lap_class_provider_005f9900)(
            lap_class_data_00f72794, 0x5274u, wide_buf, 0x100u,
            weather_buf, temp_buf, dir_buf, speed_buf);

        if (lap_class_write_html_heading_00413130(
                file_addr, 0u, 3u, reinterpret_cast<std::uint32_t>(wide_buf), 0u) == 0) {
            return 0;
        }
    }

    return lap_class_write_html_heading_terminator_00413280(file_addr) != 0 ? 1u : 0u;
}

// Main 0048C700, 335 bytes.
std::uint32_t __fastcall lap_class_write_aggregate_report_and_dispatch_current_child_expor_0048c700(
    void* receiver, void*, std::uint32_t file_addr) {
    std::uint16_t wide_buf[256]{};
    wide_buf[0] = *reinterpret_cast<const std::uint16_t*>(lap_class_data_008c5f32);
    char narrow_buf[80]{};
    narrow_buf[0] = static_cast<char>(lap_class_data_008c5f34[0]);

    reinterpret_cast<TranslateFn>(&lap_class_provider_005f9730)(
        lap_class_data_00f72794, nullptr, 0x5294u, wide_buf, 0x100u);
    if (lap_class_write_html_heading_00413130(
            file_addr, 0u, 1u, reinterpret_cast<std::uint32_t>(wide_buf), 0u) == 0) {
        return 0;
    }

    auto localize = reinterpret_cast<FormatLocalizedFn>(&lap_class_provider_005f9900);
    localize(lap_class_data_00f72794, 0x526Du, wide_buf, 0x100u, lap_class_data_00bddd40);
    if (lap_class_write_html_heading_00413130(
            file_addr, 0u, 3u, reinterpret_cast<std::uint32_t>(wide_buf), 0u) == 0) {
        return 0;
    }

    const std::uint32_t now = worker_clock_006c5825(nullptr);
    lap_class_localized_report_date_formatter_00434ed0(
        reinterpret_cast<std::uint32_t>(wide_buf), 0x100u, now);
    reinterpret_cast<FormatFn>(&lap_class_provider_006c4f81)(
        narrow_buf, reinterpret_cast<const char*>(lap_class_data_0073c0d8), wide_buf);
    localize(lap_class_data_00f72794, 0x526Eu, wide_buf, 0x100u, narrow_buf);
    if (lap_class_write_html_heading_00413130(
            file_addr, 0u, 3u, reinterpret_cast<std::uint32_t>(wide_buf), 0u) == 0) {
        return 0;
    }

    return reinterpret_cast<VCallU32Fn>(vtable_of(receiver)[0x44 / 4])(receiver, file_addr) != 0 ? 1u : 0u;
}

} // namespace nr2003::menus
