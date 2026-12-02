#include "layout_controls.h"
#include "audio_root.h"
#include "../core/task_thread.h"
#include <cstring>

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

const char layout_sound_directory_00756498[] = "sound";
const char layout_second_sound_directory_007564a0[] = "sound";

// NR2003.exe 00609880..00609AE6.
void* __fastcall initialize_layout_base_00609880(void* control, void*, LayoutCursor* cursor) {
    auto* record = field<void*>(cursor, 4);
    field<std::uint32_t>(control, 0x1A1) = 0;
    field<std::uint32_t>(control, 0x1A5) = 0;
    field<void* const*>(control, 0) = layout_control_table_006f9a30;
    field<void*>(control, 0x12) = nullptr;
    field<void*>(control, 0xE) = record;
    field<void*>(record, 0x46D) = control;
    field<void*>(control, 0xA) = nullptr;
    field<std::uint8_t>(control, 0x8F) = 1;
    field<std::uint8_t>(control, 8) = 0;
    field<std::uint8_t>(control, 9) = 0;
    field<std::uint8_t>(control, 0x90) = 1;
    field<void*>(control, 4) = nullptr;
    core::copy_n_006c4b00(static_cast<char*>(control) + 0x91, static_cast<const char*>(record), 0xFF);
    record = field<void*>(control, 0xE);
    field<void*>(control, 0x1A9) = nullptr;
    field<void*>(control, 0x17) = nullptr;
    auto flags = field<std::uint32_t>(record, 0x114);
    auto kind = field<std::uint32_t>(record, 0x100);
    auto identifier = field<std::uint32_t>(record, 0x459);
    field<std::uint32_t>(control, 0x195) = flags;
    auto x = field<std::uint32_t>(record, 0x104);
    field<std::uint32_t>(control, 0x191) = kind;
    auto message = field<std::uint32_t>(record, 0x32B);
    field<std::uint32_t>(control, 0x1A1) = x;
    field<std::uint32_t>(control, 0x199) = identifier;
    auto y = field<std::uint32_t>(record, 0x108);
    const auto* sound = static_cast<const char*>(record) + 0x182;
    field<std::uint32_t>(control, 0x19D) = message;
    field<std::uint32_t>(control, 0x1A5) = y;
    field<void*>(control, 0x1F) = nullptr;

    float percent_scale = 0.0f;
    std::memcpy(&percent_scale, &audio_percent_scale_006ea4a4, sizeof(percent_scale));

    if (sound && *sound) {
        auto* resource = resource_manager_00611db0()->load_00612160(layout_sound_directory_00756498, sound);
        field<void*>(control, 0x17) = resource;
        if (resource && invoke<std::uint8_t>(resource, 0)) {
            field<float>(control, 0x1B) = static_cast<float>(field<std::int32_t>(record, 0x1A3)) * percent_scale;
        } else {
            field<void*>(control, 0x17) = nullptr;
            field<std::uint32_t>(control, 0x1B) = 0;
        }
    } else {
        field<void*>(control, 0x17) = nullptr;
        field<std::uint32_t>(control, 0x1B) = 0;
    }

    sound = static_cast<const char*>(record) + 0x1A7;
    if (sound && *sound) {
        auto* resource = resource_manager_00611db0()->load_00612160(layout_second_sound_directory_007564a0, sound);
        field<void*>(control, 0x1F) = resource;
        if (resource && invoke<std::uint8_t>(resource, 0)) {
            field<float>(control, 0x23) = static_cast<float>(field<std::int32_t>(record, 0x1C8)) * percent_scale;
        } else {
            field<void*>(control, 0x1F) = nullptr;
            field<std::uint32_t>(control, 0x23) = 0;
        }
    } else {
        field<void*>(control, 0x1F) = nullptr;
        field<std::uint32_t>(control, 0x23) = 0;
    }

    auto value = field<std::uint32_t>(record, 0x120);
    auto count = field<std::int32_t>(record, 0x11C);
    auto mode = field<std::int32_t>(record, 0x118);
    field<std::uint32_t>(control, 0x2F) = value;
    value = field<std::uint32_t>(record, 0x124);
    field<std::uint32_t>(control, 0x33) = value;
    value = field<std::uint32_t>(record, 0x128);
    field<std::int32_t>(control, 0x27) = mode;
    field<std::int32_t>(control, 0x2B) = count;
    field<std::uint32_t>(control, 0x37) = value;
    if (count > 0 && mode == 0) {
        field<std::uint32_t>(record, 0x118) = 1;
        field<std::uint32_t>(control, 0x27) = 1;
    } else if (count < 1 && mode != 0 && mode != 3) {
        field<std::uint32_t>(record, 0x118) = 0;
        field<std::uint32_t>(control, 0x27) = 0;
    }
    field<std::uint32_t>(control, 0x3B) = field<std::uint32_t>(record, 0x12C);
    field<std::uint32_t>(control, 0x3F) = field<std::uint32_t>(record, 0x130);
    field<std::uint32_t>(control, 0x43) = field<std::uint32_t>(record, 0x134);
    field<std::uint32_t>(control, 0x47) = field<std::uint32_t>(record, 0x138);
    field<std::uint32_t>(control, 0x4B) = field<std::uint32_t>(record, 0x13C);
    field<std::uint32_t>(control, 0x4F) = field<std::uint32_t>(record, 0x140);
    field<std::uint32_t>(control, 0x53) = field<std::uint32_t>(record, 0x144);
    field<std::uint32_t>(control, 0x57) = field<std::uint32_t>(record, 0x148);
    field<std::uint32_t>(control, 0x5B) = field<std::uint32_t>(record, 0x14C);
    field<std::uint32_t>(control, 0x5F) = field<std::uint32_t>(record, 0x150);
    field<std::uint32_t>(control, 0x63) = field<std::uint32_t>(record, 0x154);
    field<std::uint32_t>(control, 0x67) = field<std::uint32_t>(record, 0x158);
    field<std::uint32_t>(control, 0x6B) = field<std::uint32_t>(record, 0x15C);
    field<std::uint32_t>(control, 0x6F) = field<std::uint32_t>(record, 0x160);
    field<std::uint32_t>(control, 0x73) = field<std::uint32_t>(record, 0x164);
    field<std::uint32_t>(control, 0x77) = field<std::uint32_t>(record, 0x168);
    field<std::uint32_t>(control, 0x7B) = field<std::uint32_t>(record, 0x16C);
    field<std::uint32_t>(control, 0x7F) = field<std::uint32_t>(record, 0x170);
    field<std::uint32_t>(control, 0x83) = field<std::uint32_t>(record, 0x174);
    field<std::uint32_t>(control, 0x87) = field<std::uint32_t>(record, 0x178);
    field<std::uint32_t>(control, 0x8B) = field<std::uint32_t>(record, 0x17C);
    return control;
}

// NR2003.exe 0061ABF0..0061AC16.
void* __fastcall initialize_layout_button_base_0061abf0(void* control, void*, LayoutCursor* cursor) {
    initialize_layout_base_00609880(control, nullptr, cursor);
    field<void* const*>(control, 0) = layout_button_base_table_006f94f8;
    field<std::uint8_t>(control, 0x8F) = 1;
    field<std::uint8_t>(control, 0x1AD) = 0;
    return control;
}

// NR2003.exe 0060AC10..0060AC9E.
void* __fastcall initialize_layout_button_list_0060ac10(void* control, void*, LayoutCursor* cursor) {
    initialize_layout_button_base_0061abf0(control, nullptr, cursor);
    field<std::uint32_t>(control, 0x1BA) = 0;
    field<std::uint32_t>(control, 0x1CA) = 0;
    field<std::uint32_t>(control, 0x1CE) = 4;
    field<std::uint32_t>(control, 0x1D2) = 4;
    auto** output = reinterpret_cast<void**>(static_cast<std::uint8_t*>(control) + 0x1D6);
    if (!mem_allocate_005cfce4(output, 16)) field<void*>(control, 0x1D6) = nullptr;
    auto* record = field<void*>(cursor, 4);
    field<void* const*>(control, 0) = layout_button_list_table_006f9cf8;
    field<std::uint32_t>(control, 0x1C6) = 0;
    field<std::uint32_t>(control, 0x1B6) = field<std::uint32_t>(record, 0x43D);
    field<std::uint32_t>(control, 0x1B2) = 1;
    field<std::uint32_t>(control, 0x1AE) = 1;
    field<std::uint32_t>(control, 0x1C2) = field<std::uint32_t>(record, 0x441);
    return control;
}
}
