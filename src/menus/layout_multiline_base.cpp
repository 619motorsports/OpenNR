#include "layout_multiline.h"
#include "layout_button_shared.h"
#include "layout_control_state.h"
#include "layout_radio_group.h"
#include "layout_slider.h"
#include "resource_objects.h"
#include "view_tables.h"
#include "window_dialog_commands.h"
#include "../core/task_thread.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00609AF0..00609BCF.
__declspec(noinline) void* __fastcall initialize_layout_values_00609af0(void* control, void*, const char*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    struct Capture { void* control; const char* name; std::uint32_t kind, flags, x, y, message; }; volatile Capture saved;
    saved.control = control;
    field<std::uint32_t>(saved.control, 0x1A1) = 0;
    field<std::uint32_t>(saved.control, 0x1A5) = 0;
    field<std::uint8_t>(saved.control, 0x8F) = 1;
    field<std::uint8_t>(saved.control, 0x90) = 1;
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.name, eax
    }
    field<void* const*>(saved.control, 0) = layout_control_table_006f9a30;
    field<void*>(saved.control, 0x12) = nullptr;
    field<void*>(saved.control, 0xE) = nullptr;
    field<void*>(saved.control, 0xA) = nullptr;
    field<std::uint8_t>(saved.control, 8) = 0;
    field<std::uint8_t>(saved.control, 9) = 0;
    field<void*>(saved.control, 4) = nullptr;
    core::copy_n_006c4b00(static_cast<char*>(saved.control) + 0x91, saved.name, 0xFF);
    __asm {
        mov eax, dword ptr [ebp+10h]
        mov saved.flags, eax
        mov edx, dword ptr [ebp+0Ch]
        mov saved.kind, edx
        mov ecx, dword ptr [ebp+1Ch]
        mov saved.message, ecx
    }
    field<std::uint32_t>(saved.control, 0x195) = saved.flags;
    __asm {
        mov eax, dword ptr [ebp+18h]
        mov saved.y, eax
    }
    field<std::uint32_t>(saved.control, 0x191) = saved.kind;
    __asm {
        mov edx, dword ptr [ebp+14h]
        mov saved.x, edx
    }
    field<std::uint32_t>(saved.control, 0x1A5) = saved.y;
    field<std::uint32_t>(saved.control, 0x7F) = 0xBF800000;
    field<std::uint32_t>(saved.control, 0x83) = 0xBF800000;
    field<std::uint32_t>(saved.control, 0x87) = 0xBF800000;
    field<std::uint32_t>(saved.control, 0x8B) = 0xBF800000;
    field<std::uint32_t>(saved.control, 0x199) = 0;
    field<std::uint32_t>(saved.control, 0x19D) = saved.message;
    field<std::uint32_t>(saved.control, 0x1A1) = saved.x;
    field<std::uint32_t>(saved.control, 0x1A9) = 0;
    field<std::uint32_t>(saved.control, 0x17) = 0;
    field<std::uint32_t>(saved.control, 0x1B) = 0;
    field<std::uint32_t>(saved.control, 0x1F) = 0;
    field<std::uint32_t>(saved.control, 0x23) = 0;
    field<std::uint32_t>(saved.control, 0x27) = 0;
    field<std::uint32_t>(saved.control, 0x2B) = 0;
    field<std::uint32_t>(saved.control, 0x2F) = 0;
    field<std::uint32_t>(saved.control, 0x33) = 0;
    field<std::uint32_t>(saved.control, 0x37) = 0;
    field<std::uint32_t>(saved.control, 0x43) = 0;
    field<std::uint32_t>(saved.control, 0x47) = 0;
    field<std::uint32_t>(saved.control, 0x4B) = 0;
    field<std::uint32_t>(saved.control, 0x4F) = 0;
    field<std::uint32_t>(saved.control, 0x53) = 0;
    field<std::uint32_t>(saved.control, 0x57) = 0;
    field<std::uint32_t>(saved.control, 0x5B) = 0;
    return saved.control;
}

// NR2003.exe 005FDB60..005FDBA8.
__declspec(noinline) void* __fastcall initialize_multiline_base_005fdb60(void* control, void*, const char* name, std::uint32_t kind, std::uint32_t flags, std::uint32_t x, std::uint32_t y, std::uint32_t message) {
    struct Capture { void* control; }; volatile Capture saved;
    saved.control = control;
    initialize_layout_values_00609af0(saved.control, nullptr, name, kind, flags, x, y, message);
    field<std::uint8_t>(saved.control, 0x8F) = 1;
    field<std::uint8_t>(saved.control, 0x1AD) = 0;
    field<void*>(saved.control, 0x1AE) = nullptr;
    field<void* const*>(saved.control, 0) = layout_multiline_base_table_006f9010;
    return saved.control;
}

// NR2003.exe 00609E80..00609E86.
__declspec(noinline) std::uint32_t __fastcall layout_control_kind_00609e80(void* control, void*) {
    return field<std::uint32_t>(control, 0x191);
}

// NR2003.exe 005FF900..005FF922 (end exclusive).
__declspec(naked) void* __fastcall destroy_multiline_base_005ff900(void*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_multiline_base_005fdbe0
        test byte ptr [esp + 08h], 01h
        je loc_005ff91c
        test esi, esi
        je loc_005ff91c
        push esi
        call mem_free_005cfccc
        add esp, 04h
    loc_005ff91c:
        mov eax, esi
        pop esi
        ret 04h
    }
}

void* const layout_multiline_base_table_006f9010[36] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_multiline_base_005ff900),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(enter_layout_group_005fd960),
    reinterpret_cast<void*>(leave_layout_group_005fd970),
    reinterpret_cast<void*>(acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(release_layout_focus_00609ce0),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_layout_event_view_00609d10),
    reinterpret_cast<void*>(apply_control_child_configuration_00609d40),
    reinterpret_cast<void*>(forward_multiline_selection_005fdac0),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(read_multiline_selection_005fdad0),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(enable_multiline_control_005fd9e0),
    reinterpret_cast<void*>(disable_multiline_control_005fd9f0),
    reinterpret_cast<void*>(clear_layout_control_state_00609e20),
    reinterpret_cast<void*>(set_layout_control_state_00609e40),
    reinterpret_cast<void*>(multiline_state_005fda00),
    reinterpret_cast<void*>(layout_control_focus_byte_005fda10),
    reinterpret_cast<void*>(multiline_has_focus_children_005fda20),
    reinterpret_cast<void*>(multiline_focus_event_005fda30),
    reinterpret_cast<void*>(layout_control_rectangle_00609eb0),
    reinterpret_cast<void*>(layout_child_bounds_00609f30),
    reinterpret_cast<void*>(offset_multiline_control_005fda40),
    reinterpret_cast<void*>(invalidate_layout_child_00609e70),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(fix_multiline_selection_005fdaf0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
};
}

#pragma runtime_checks("", off)
#pragma optimize("gsy", on)
namespace nr2003::menus {
// NR2003.exe 00609EA0..00609EA6.
std::uint32_t __fastcall layout_control_identifier_00609ea0(void* child, void*) {
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(child) + 0x199);
}

// NR2003.exe 00609E70..00609E77.
void __fastcall invalidate_layout_child_00609e70(void* control, void* incoming_edx) {
    void* const receiver = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(control) + 0x12);
    auto* const table = *static_cast<const std::uintptr_t* volatile*>(receiver);
    using Invalidate = void (__fastcall*)(void*, void*);
    return reinterpret_cast<Invalidate>(table[0x08 / 4])(receiver, incoming_edx);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
