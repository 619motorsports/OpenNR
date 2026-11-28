#include "layout_controls.h"
#include "audio_root.h"
#include "../core/task_thread.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

const char layout_sound_directory_00756498[] = "sound";
const char layout_second_sound_directory_007564a0[] = "sound";

// NR2003.exe 00609880..00609AE6.
__declspec(noinline) void* __fastcall initialize_layout_base_00609880(void* control, void*, LayoutCursor* cursor) {
    struct Capture { void* control; void* record; void* resource; const char* sound; }; volatile Capture saved;
    saved.control = control;
    auto* record = field<void*>(cursor, 4);
    field<std::uint32_t>(saved.control, 0x1A1) = 0;
    field<std::uint32_t>(saved.control, 0x1A5) = 0;
    field<void* const*>(saved.control, 0) = layout_control_table_006f9a30;
    field<void*>(saved.control, 0x12) = nullptr;
    field<void*>(saved.control, 0xE) = record;
    field<void*>(record, 0x46D) = saved.control;
    field<void*>(saved.control, 0xA) = nullptr;
    field<std::uint8_t>(saved.control, 0x8F) = 1;
    field<std::uint8_t>(saved.control, 8) = 0;
    field<std::uint8_t>(saved.control, 9) = 0;
    field<std::uint8_t>(saved.control, 0x90) = 1;
    field<void*>(saved.control, 4) = nullptr;
    core::copy_n_006c4b00(static_cast<char*>(saved.control) + 0x91, static_cast<const char*>(record), 0xFF);
    saved.record = field<void*>(saved.control, 0xE);
    field<void*>(saved.control, 0x1A9) = nullptr;
    field<void*>(saved.control, 0x17) = nullptr;
    auto flags = field<std::uint32_t>(saved.record, 0x114);
    auto kind = field<std::uint32_t>(saved.record, 0x100);
    auto identifier = field<std::uint32_t>(saved.record, 0x459);
    field<std::uint32_t>(saved.control, 0x195) = flags;
    auto x = field<std::uint32_t>(saved.record, 0x104);
    field<std::uint32_t>(saved.control, 0x191) = kind;
    auto message = field<std::uint32_t>(saved.record, 0x32B);
    field<std::uint32_t>(saved.control, 0x1A1) = x;
    field<std::uint32_t>(saved.control, 0x199) = identifier;
    auto y = field<std::uint32_t>(saved.record, 0x108);
    saved.sound = reinterpret_cast<const char*>(reinterpret_cast<std::uint32_t>(saved.record) + 0x182u);
    field<std::uint32_t>(saved.control, 0x19D) = message;
    field<std::uint32_t>(saved.control, 0x1A5) = y;
    field<void*>(saved.control, 0x1F) = nullptr;
    saved.resource = nullptr;
    if (saved.sound && *reinterpret_cast<const volatile char*>(saved.sound)) {
        // Both native load arguments remain on the stack during the manager callback.
        __asm {
            mov eax, saved.sound
            push eax
            push offset layout_sound_directory_00756498
            call resource_manager_00611db0
            mov ecx, eax
            call ResourceManager::load_00612160
            mov saved.resource, eax
        }
        field<void*>(saved.control, 0x17) = saved.resource;
        if (saved.resource && invoke<std::uint8_t>(saved.resource, 0)) {
            __asm {
                mov eax, saved.record
                fild dword ptr [eax+1A3h]
                fmul dword ptr [audio_percent_scale_006ea4a4]
                mov eax, saved.control
                fstp dword ptr [eax+1Bh]
            }
        } else {
            field<void*>(saved.control, 0x17) = nullptr;
            field<std::uint32_t>(saved.control, 0x1B) = 0;
        }
    } else {
        field<void*>(saved.control, 0x17) = nullptr;
        field<std::uint32_t>(saved.control, 0x1B) = 0;
    }
    saved.sound = reinterpret_cast<const char*>(reinterpret_cast<std::uint32_t>(saved.record) + 0x1A7u);
    saved.resource = nullptr;
    if (saved.sound && *reinterpret_cast<const volatile char*>(saved.sound)) {
        __asm {
            mov eax, saved.sound
            push eax
            push offset layout_second_sound_directory_007564a0
            call resource_manager_00611db0
            mov ecx, eax
            call ResourceManager::load_00612160
            mov saved.resource, eax
        }
        field<void*>(saved.control, 0x1F) = saved.resource;
        if (saved.resource && invoke<std::uint8_t>(saved.resource, 0)) {
            __asm {
                mov eax, saved.record
                fild dword ptr [eax+1C8h]
                fmul dword ptr [audio_percent_scale_006ea4a4]
                mov eax, saved.control
                fstp dword ptr [eax+23h]
            }
        } else {
            field<void*>(saved.control, 0x1F) = nullptr;
            field<std::uint32_t>(saved.control, 0x23) = 0;
        }
    } else {
        field<void*>(saved.control, 0x1F) = nullptr;
        field<std::uint32_t>(saved.control, 0x23) = 0;
    }
    auto value = field<std::uint32_t>(saved.record, 0x120);
    auto count = field<std::int32_t>(saved.record, 0x11C);
    auto mode = field<std::int32_t>(saved.record, 0x118);
    field<std::uint32_t>(saved.control, 0x2F) = value;
    value = field<std::uint32_t>(saved.record, 0x124);
    field<std::uint32_t>(saved.control, 0x33) = value;
    value = field<std::uint32_t>(saved.record, 0x128);
    field<std::int32_t>(saved.control, 0x27) = mode;
    field<std::int32_t>(saved.control, 0x2B) = count;
    field<std::uint32_t>(saved.control, 0x37) = value;
    if (count > 0 && mode == 0) {
        field<std::uint32_t>(saved.record, 0x118) = 1;
        field<std::uint32_t>(saved.control, 0x27) = 1;
    } else if (count < 1 && mode != 0 && mode != 3) {
        field<std::uint32_t>(saved.record, 0x118) = 0;
        field<std::uint32_t>(saved.control, 0x27) = 0;
    }
    field<std::uint32_t>(saved.control, 0x3B) = field<std::uint32_t>(saved.record, 0x12C);
    field<std::uint32_t>(saved.control, 0x3F) = field<std::uint32_t>(saved.record, 0x130);
    field<std::uint32_t>(saved.control, 0x43) = field<std::uint32_t>(saved.record, 0x134);
    auto color = field<std::uint32_t>(saved.record, 0x138);
    value = field<std::uint32_t>(saved.record, 0x140);
    field<std::uint32_t>(saved.control, 0x4F) = value;
    auto next = field<std::uint32_t>(saved.record, 0x14C);
    field<std::uint32_t>(saved.control, 0x47) = color;
    value = field<std::uint32_t>(saved.record, 0x13C);
    color = field<std::uint32_t>(saved.record, 0x144);
    field<std::uint32_t>(saved.control, 0x4B) = value;
    value = field<std::uint32_t>(saved.record, 0x148);
    field<std::uint32_t>(saved.control, 0x53) = color;
    color = field<std::uint32_t>(saved.record, 0x150);
    field<std::uint32_t>(saved.control, 0x57) = value;
    value = field<std::uint32_t>(saved.record, 0x154);
    field<std::uint32_t>(saved.control, 0x5B) = next;
    next = field<std::uint32_t>(saved.record, 0x158);
    field<std::uint32_t>(saved.control, 0x5F) = color;
    color = field<std::uint32_t>(saved.record, 0x15C);
    field<std::uint32_t>(saved.control, 0x63) = value;
    value = field<std::uint32_t>(saved.record, 0x160);
    field<std::uint32_t>(saved.control, 0x67) = next;
    next = field<std::uint32_t>(saved.record, 0x164);
    field<std::uint32_t>(saved.control, 0x6B) = color;
    color = field<std::uint32_t>(saved.record, 0x168);
    field<std::uint32_t>(saved.control, 0x6F) = value;
    value = field<std::uint32_t>(saved.record, 0x16C);
    field<std::uint32_t>(saved.control, 0x73) = next;
    next = field<std::uint32_t>(saved.record, 0x170);
    field<std::uint32_t>(saved.control, 0x77) = color;
    color = field<std::uint32_t>(saved.record, 0x174);
    field<std::uint32_t>(saved.control, 0x7B) = value;
    value = field<std::uint32_t>(saved.record, 0x178);
    field<std::uint32_t>(saved.control, 0x7F) = next;
    next = field<std::uint32_t>(saved.record, 0x17C);
    field<std::uint32_t>(saved.control, 0x83) = color;
    field<std::uint32_t>(saved.control, 0x87) = value;
    field<std::uint32_t>(saved.control, 0x8B) = next;
    return saved.control;
}

// NR2003.exe 0061ABF0..0061AC16.
__declspec(noinline) void* __fastcall initialize_layout_button_base_0061abf0(void* control, void*, LayoutCursor* cursor) {
    struct Capture { void* control; LayoutCursor* cursor; }; volatile Capture saved;
    saved.control = control;
    saved.cursor = cursor;
    initialize_layout_base_00609880(saved.control, nullptr, saved.cursor);
    field<void* const*>(saved.control, 0) = layout_button_base_table_006f94f8;
    field<std::uint8_t>(saved.control, 0x8F) = 1;
    field<std::uint8_t>(saved.control, 0x1AD) = 0;
    return saved.control;
}

// NR2003.exe 0060AC10..0060AC9E.
__declspec(noinline) void* __fastcall initialize_layout_button_list_0060ac10(void* control, void*, LayoutCursor* cursor) {
    struct Capture { void* control; LayoutCursor* cursor; void* record; }; volatile Capture saved;
    saved.control = control;
    saved.cursor = cursor;
    initialize_layout_button_base_0061abf0(saved.control, nullptr, saved.cursor);
    field<std::uint32_t>(saved.control, 0x1BA) = 0;
    field<std::uint32_t>(saved.control, 0x1CA) = 0;
    field<std::uint32_t>(saved.control, 0x1CE) = 4;
    field<std::uint32_t>(saved.control, 0x1D2) = 4;
    auto** output = reinterpret_cast<void**>(static_cast<std::uint8_t*>(saved.control) + 0x1D6);
    if (!mem_allocate_005cfce4(output, 16)) field<void*>(saved.control, 0x1D6) = nullptr;
    saved.record = field<void*>(saved.cursor, 4);
    field<void* const*>(saved.control, 0) = layout_button_list_table_006f9cf8;
    field<std::uint32_t>(saved.control, 0x1C6) = 0;
    auto primary = field<std::uint32_t>(saved.record, 0x43D);
    auto secondary = field<std::uint32_t>(saved.record, 0x441);
    field<std::uint32_t>(saved.control, 0x1B6) = primary;
    field<std::uint32_t>(saved.control, 0x1B2) = 1;
    field<std::uint32_t>(saved.control, 0x1AE) = 1;
    field<std::uint32_t>(saved.control, 0x1C2) = secondary;
    return saved.control;
}
}
