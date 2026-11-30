#include "layout_editor_internal.h"

#include "application_profile.h"
#include "layout_bitmap_observer.h"
#include "layout_button_shared.h"
#include "layout_control_state.h"
#include "layout_controls.h"
#include "layout_multiline_events.h"
#include "layout_multiline_interaction.h"
#include "layout_radio_group.h"
#include "layout_slider.h"
#include "view_manager_pump.h"
#include "view_tables.h"
#include "window_dialog_commands.h"
#include "../core/car_resources.h"
#include "../core/crt_locale.h"
#include "../core/profile_series.h"
#include "../graphics/main_bitmap.h"

namespace nr2003::menus {
extern void* const layout_editor_control_table_006fa7e8[39];

// This is the selector-26 literal, not the observer's separate 0075667C copy.
#pragma section(".data$layout_editor_path", read, write)
__declspec(allocate(".data$layout_editor_path")) alignas(4) const char layout_editor_directory_0075664c[] = "LAYOUT";

// Main [006189A0, 00618B96). The file and child reuse one local output word.
// The color parser's two arguments stay pending across the child allocation.
__declspec(naked) void* __fastcall initialize_layout_control_006189a0(void*, void*, LayoutCursor*) {
    __asm {
        sub esp, 14h
        push ebx
        mov ebx, [esp + 1Ch]
        push ebp
        push esi
        push edi
        push ebx
        mov esi, ecx
        call initialize_multiline_base_cursor_005fdbb0

        lea edi, [esi + 1DBh]
        mov ebp, 4
        push 10h
        push edi
        mov dword ptr [esi + 1CFh], 0
        mov [esi + 1D3h], ebp
        mov [esi + 1D7h], ebp
        call mem_allocate_005cfce4
        add esp, 8
        test eax, eax
        jne second_vector
        mov [edi], eax
    second_vector:
        lea edi, [esi + 1EBh]
        push 10h
        push edi
        mov dword ptr [esi + 1DFh], 0
        mov [esi + 1E3h], ebp
        mov [esi + 1E7h], ebp
        call mem_allocate_005cfce4
        add esp, 8
        test eax, eax
        jne capture_record
        mov [edi], eax
    capture_record:
        mov edi, [ebx + 4]
        lea ebp, [esi + 1B6h]
        mov byte ptr [esi + 1EFh], 0
        mov dword ptr [esi], offset layout_editor_control_table_006fa7e8
        mov eax, [edi + 104h]
        mov edx, [edi + 10Ch]
        mov ecx, [edi + 108h]
        mov [esp + 14h], eax
        add edx, eax
        mov eax, [edi + 110h]
        add eax, ecx
        lea ebx, [edi + 32Fh]
        mov [esp + 20h], eax
        mov dword ptr [ebp], 0
        mov al, [ebx]
        mov [esp + 18h], ecx
        test al, al
        mov [esp + 1Ch], edx
        je allocate_text
        call core::file_home_directory_005cfd1a
        push eax
        call core::file_change_directory_005cfd14
        add esp, 4
        test eax, eax
        je allocate_text
        push offset layout_editor_directory_0075664c
        call core::file_change_directory_005cfd14
        add esp, 4
        test eax, eax
        je allocate_text
        lea ecx, [esp + 28h]
        push ebx
        push ecx
        call core::file_open_read_005cfd0e
        add esp, 8
        cmp eax, 1
        jne allocate_text
        mov edx, [esp + 28h]
        push edx
        push ebp
        call load_bitmap_observer_surface_0061aa60
        mov eax, [esp + 30h]
        push eax
        call core::file_close_005cfd08
        add esp, 0Ch
    allocate_text:
        lea eax, [edi + 1EDh]
        lea ecx, [esp + 10h]
        push eax
        push ecx
        call parse_layout_color_005fa970
        lea edx, [esp + 30h]
        push 8Dh
        push edx
        call mem_allocate_005cfce4
        add esp, 10h
        test eax, eax
        je no_text
        mov ebx, [esp + 28h]
        test ebx, ebx
        je no_text
        mov eax, [ebp]
        lea edx, [esp + 10h]
        push eax
        push ecx
        mov ecx, esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax, [edi + 431h]
        mov ecx, [edi + 43Dh]
        push eax
        mov eax, [edi + 435h]
        lea edx, [edi + 305h]
        push ecx
        push edx
        lea ecx, [esp + 28h]
        push eax
        push ecx
        mov ecx, ebx
        call initialize_layout_editor_text_00617900
        jmp store_child
    no_text:
        xor eax, eax
    store_child:
        test eax, eax
        mov [esi + 1B2h], eax
        mov [esi + 12h], eax
        je return_control
        lea edx, [edi + 1EDh]
        lea ecx, [edi + 1CCh]
        mov [esi + 1BEh], edx
        lea edx, [edi + 20Eh]
        mov [esi + 1C2h], edx
        lea edx, [edi + 22Fh]
        mov [esi + 1C6h], edx
        mov edx, [eax]
        mov [esi + 1BAh], ecx
        mov [eax + 5Ch], ecx
        mov ecx, eax
        call dword ptr [edx + 8]
        mov eax, [edi + 441h]
        mov dword ptr [esi + 1CBh], 9
        test eax, eax
        sete al
        mov [esi + 1CAh], al
        mov byte ptr [esi + 1EFh], 1
    return_control:
        mov eax, esi
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 14h
        ret 4
    }
}

// Main [00618BA0, 00618C2A). Do not clear either collection's stride.
__declspec(naked) void __fastcall dispose_layout_editor_control_00618ba0(void*, void*) {
    __asm {
        push ebx
        push esi
        mov esi, ecx
        xor ebx, ebx
        mov al, [esi + 1EFh]
        mov dword ptr [esi], offset layout_editor_control_table_006fa7e8
        cmp al, bl
        je release_second_vector
        mov ecx, [esi + 12h]
        cmp ecx, ebx
        je release_bitmap
        mov eax, [ecx]
        push 1
        call dword ptr [eax + 4]
    release_bitmap:
        mov eax, [esi + 1B6h]
        cmp eax, ebx
        je release_second_vector
        push eax
        call release_profile_bitmap_0061aa50
        add esp, 4
    release_second_vector:
        mov eax, [esi + 1EBh]
        cmp eax, ebx
        je release_first_vector
        push eax
        call mem_free_005cfccc
        add esp, 4
        mov [esi + 1EBh], ebx
        mov [esi + 1DFh], ebx
        mov [esi + 1E3h], ebx
    release_first_vector:
        mov eax, [esi + 1DBh]
        cmp eax, ebx
        je dispose_base
        push eax
        call mem_free_005cfccc
        add esp, 4
        mov [esi + 1DBh], ebx
        mov [esi + 1CFh], ebx
        mov [esi + 1D3h], ebx
    dispose_base:
        mov ecx, esi
        pop esi
        pop ebx
        jmp dispose_multiline_base_005fdbe0
    }
}

// Main [006195B0, 006195D2): sample the public flag after teardown.
__declspec(naked) void* __fastcall destroy_layout_editor_control_006195b0(void*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_layout_editor_control_00618ba0
        test byte ptr [esp + 8], 1
        je return_self
        test esi, esi
        je return_self
        push esi
        call mem_free_005cfccc
        add esp, 4
    return_self:
        mov eax, esi
        pop esi
        ret 4
    }
}

void __fastcall set_layout_editor_top_line_006188f0(void*, void*, std::int32_t);
std::int32_t __fastcall layout_editor_top_line_006188d0(void*, void*);

__declspec(naked) std::uint32_t __fastcall bind_layout_editor_view_00618c30(void*, void*, std::uint32_t) {
    __asm {
        mov eax, [esp + 4]
        push esi
        push eax
        mov esi, ecx
        call bind_layout_event_view_00609d10
        mov ecx, esi
        call register_layout_allocation_00609e60
        pop esi
        ret 4
    }
}

__declspec(naked) std::uint32_t __fastcall acquire_layout_editor_focus_00618ff0(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        call acquire_layout_focus_00609cb0
        mov al, [esi + 1CAh]
        test al, al
        je show_caret
        mov ecx, [esi + 1B2h]
        mov eax, [esi + 1C2h]
        mov edx, [ecx]
        mov [ecx + 5Ch], eax
        call dword ptr [edx + 8]
    show_caret:
        mov ecx, [esi + 1B2h]
        mov eax, [ecx]
        mov byte ptr [ecx + 4Fh], 1
        call dword ptr [eax + 8]
        push ecx
        mov ecx, [esi + 0Ah]
        mov eax, esp
        push 0AAA5000h
        mov edx, [ecx]
        push esi
        mov dword ptr [esi + 1CBh], 9
        mov dword ptr [eax], 0
        call dword ptr [edx + 40h]
        pop esi
        ret
    }
}

__declspec(naked) std::uint32_t __fastcall release_layout_editor_focus_00619050(void*, void*, void*) {
    __asm {
        mov eax, [esp + 4]
        push esi
        push eax
        mov esi, ecx
        call release_layout_focus_00609ce0
        mov al, [esi + 1CAh]
        test al, al
        je hide_caret
        mov ecx, [esi + 1B2h]
        mov edx, [esi + 1BAh]
        mov eax, [ecx]
        mov [ecx + 5Ch], edx
        call dword ptr [eax + 8]
    hide_caret:
        mov ecx, [esi + 1B2h]
        mov edx, [ecx]
        mov byte ptr [ecx + 4Fh], 0
        call dword ptr [edx + 8]
        push ecx
        mov ecx, [esi + 0Ah]
        mov eax, esp
        push 0AAA5001h
        push esi
        mov dword ptr [eax], 0
        mov eax, [ecx]
        call dword ptr [eax + 40h]
        pop esi
        ret 4
    }
}

__declspec(naked) void __fastcall set_layout_editor_control_top_line_006190e0(void*, void*, std::int32_t) {
    __asm {
        mov ecx, [ecx + 1B2h]
        jmp set_layout_editor_top_line_006188f0
    }
}

__declspec(naked) void __fastcall move_layout_editor_control_top_line_006190f0(void*, void*, std::int32_t) {
    __asm {
        mov ecx, [ecx + 1B2h]
        jmp move_layout_editor_top_line_00618910
    }
}

// Both return forms are distinct: 619100 preserves EAX, 619150 clears AL only.
__declspec(naked) void __fastcall ignore_layout_editor_range_00619100(void*, void*, std::uint32_t, std::uint32_t) {
    __asm { ret 8 }
}

__declspec(naked) std::int32_t __fastcall layout_editor_control_top_line_00619110(void*, void*) {
    __asm {
        mov ecx, [ecx + 1B2h]
        jmp layout_editor_top_line_006188d0
    }
}

__declspec(naked) std::uint32_t* __fastcall layout_editor_control_range_00619120(void*, void*, std::uint32_t*) {
    __asm {
        mov ecx, [ecx + 1B2h]
        mov eax, [ecx + 70h]
        mov edx, [ecx + 74h]
        sub eax, edx
        xor ecx, ecx
        test eax, eax
        setle cl
        dec ecx
        xor edx, edx
        and ecx, eax
        mov eax, [esp + 4]
        mov [eax], edx
        mov [eax + 4], ecx
        ret 4
    }
}

__declspec(naked) std::uint8_t __fastcall layout_editor_compare_false_00619150(void*, void*, const void*) {
    __asm {
        xor al, al
        ret 4
    }
}

__declspec(naked) void __fastcall enable_layout_editor_editing_00619590(void*, void*) {
    __asm {
        mov byte ptr [ecx + 1CAh], 1
        ret
    }
}
__declspec(naked) void __fastcall disable_layout_editor_editing_006195a0(void*, void*) {
    __asm {
        mov byte ptr [ecx + 1CAh], 0
        ret
    }
}

__declspec(naked) void __fastcall notify_layout_editor_range_and_top_line_00619160(void*, void*) {
    __asm {
        sub esp, 8
        push esi
        mov esi, ecx
        mov eax, [esi + 0Ah]
        test eax, eax
        je return_to_caller
        mov eax, [esi]
        lea ecx, [esp + 4]
        push ecx
        mov ecx, esi
        call dword ptr [eax + 84h]
        mov edx, [eax + 4]
        mov eax, [eax]
        push edx
        push eax
        mov ecx, esi
        call notify_multiline_range_005fdc20
        mov edx, [esi]
        mov ecx, esi
        call dword ptr [edx + 80h]
        push eax
        mov ecx, esi
        call notify_multiline_selection_005fdc00
    return_to_caller:
        pop esi
        add esp, 8
        ret
    }
}

__declspec(naked) std::int32_t __fastcall layout_editor_top_line_006188d0(void*, void*) {
    __asm {
        mov edx, [ecx + 60h]
        mov ecx, [ecx + 68h]
        xor eax, eax
        cmp edx, ecx
        je return_line
    next_line:
        mov edx, [edx + 0Ch]
        inc eax
        cmp edx, ecx
        jne next_line
    return_line:
        ret
    }
}

__declspec(naked) void __fastcall set_layout_editor_top_line_006188f0(void*, void*, std::int32_t) {
    __asm {
        push esi
        mov esi, ecx
        call layout_editor_top_line_006188d0
        mov ecx, [esp + 8]
        sub ecx, eax
        push ecx
        mov ecx, esi
        call move_layout_editor_top_line_00618910
        pop esi
        ret 4
    }
}

// Main 00618C50..00618FEA, selector-26 event virtual at +08.
namespace {
using pump_detail::field;
using pump_detail::invoke;
constexpr std::uint32_t handled = 0xF00D;
constexpr std::uint32_t pass_through = 0xF00E;

void notify_edit(void* control) {
    invoke(control, 0x98);
    auto* owner = field<void*>(control, 0x0A);
    auto* table = field<const volatile std::uintptr_t*>(owner, 0);
    // ECX=owner, [ESP+4]=control, [ESP+8]=0AAA5002h, [ESP+0Ch]=zero word.
    // Native PUSH ECX reserves the last word, then MOV [saved ESP],0 replaces it.
    // No pointer to that word is passed; the callee consumes all three stack words.
    using Notify = void (__thiscall*)(void*, void*, std::uint32_t, std::uint32_t);
    reinterpret_cast<Notify>(table[0x40 / 4])(owner, control, 0x0AAA5002u, 0);
}

void invoke_actions(void* control, std::size_t count_offset, std::size_t list_offset) {
    const auto count = field<std::int32_t>(control, count_offset);
    if (count <= 0) return;
    auto current = reinterpret_cast<std::uintptr_t>(field<void*>(control, list_offset));
    const auto end = current + 4u * static_cast<std::uint32_t>(count);
    while (current != end) {
        invoke(*reinterpret_cast<void* volatile*>(current), 4);
        current += 4;
    }
}

bool printable_byte(std::uint8_t byte) {
    return core::multibyte_width_0075d45c > 1
        ? core::classify_character_006cbb7b(byte, 0x157) != 0
        : (core::ctype_table_0075d250[byte] & 0x157) != 0;
}
}

std::uint32_t __fastcall dispatch_layout_editor_event_00618c50(void* control, void*, void* packet) {
    switch (field<std::uint32_t>(packet, 0)) {
    case 0x0B0E: {
        if (field<std::uint8_t>(control, 9) == 0) return handled;
        const auto ticks = field<std::uint32_t>(control, 0x1CB) - 1;
        field<std::uint32_t>(control, 0x1CB) = ticks;
        if (ticks != 0) return handled;
        auto* text = field<void*>(control, 0x1B2);
        field<std::uint8_t>(text, 0x4F) = field<std::uint8_t>(text, 0x4F) == 0;
        invoke(text, 8);
        field<std::uint32_t>(control, 0x1CB) = 9;
        return pass_through;
    }
    case 0x0B0C: {
        if (field<std::uint8_t>(control, 9) == 0 || !(field<std::uint8_t>(packet, 0x10) & 2)) return handled;
        const auto y = field<std::int32_t>(packet, 8);
        const auto x = field<std::int32_t>(packet, 4);
        auto* text = field<void*>(control, 0x1B2);
        place_layout_editor_caret_00617fb0(text, nullptr, x, y);
        field<std::uint8_t>(text, 0x4F) = 1;
        invoke(text, 8);
        field<std::uint32_t>(control, 0x1CB) = 9;
        return handled;
    }
    case 0x0B0B:
        break;
    default:
        return handled;
    }

    if (field<std::uint8_t>(control, 9) == 0) return pass_through;
    auto* text = field<void*>(control, 0x1B2);
    field<std::uint8_t>(text, 0x4F) = 1;
    invoke(text, 8);
    const auto key = field<std::int32_t>(packet, 4);
    field<std::uint32_t>(control, 0x1CB) = 9;
    switch (key) {
    case 0x2100: layout_editor_caret_page_up_00617d10(text, nullptr); break;
    case 0x2200: layout_editor_caret_page_down_00617dc0(text, nullptr); break;
    case 0x2300: layout_editor_caret_line_end_00617c00(text, nullptr); break;
    case 0x2400: layout_editor_caret_line_start_00617bc0(text, nullptr); break;
    case 0x2500: layout_editor_caret_left_00617b10(text, nullptr); break;
    case 0x2600: layout_editor_caret_up_00617c50(text, nullptr); break;
    case 0x2700: layout_editor_caret_right_00617b60(text, nullptr); break;
    case 0x2800: layout_editor_caret_down_00617cb0(text, nullptr); break;
    case 9:
        invoke_actions(control, 0x1CF, 0x1DB);
        return handled;
    case 0xBF00:
        invoke_actions(control, 0x1DF, 0x1EB);
        return handled;
    case 8:
    case 0x2E00:
        if (field<std::uint8_t>(control, 0x1CA) == 0) return pass_through;
        if (delete_layout_editor_byte_00618080(text, nullptr, key == 0x2E00)) notify_edit(control);
        return handled;
    default: {
        if (field<std::uint8_t>(control, 0x1CA) == 0) return pass_through;
        const auto byte = field<std::uint8_t>(packet, 4);
        if (!printable_byte(byte) && key != '\n' && key != '\r') return pass_through;
        // CR first attempts LF. Only a failed LF attempt falls through to CR.
        if ((key == '\r' && insert_layout_editor_byte_00618030(text, nullptr, '\n')) ||
            insert_layout_editor_byte_00618030(text, nullptr, byte)) notify_edit(control);
        return handled;
    }
    }
    invoke(control, 0x98); // Direction keys notify even if the caret did not move.
    return handled;
}

void* const layout_editor_control_table_006fa7e8[39] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_layout_editor_control_006195b0),
    reinterpret_cast<void*>(dispatch_layout_editor_event_00618c50),
    reinterpret_cast<void*>(enter_layout_group_005fd960),
    reinterpret_cast<void*>(leave_layout_group_005fd970),
    reinterpret_cast<void*>(acquire_layout_editor_focus_00618ff0),
    reinterpret_cast<void*>(release_layout_editor_focus_00619050),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_layout_editor_view_00618c30),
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
    reinterpret_cast<void*>(set_layout_editor_control_top_line_006190e0),
    reinterpret_cast<void*>(move_layout_editor_control_top_line_006190f0),
    reinterpret_cast<void*>(ignore_layout_editor_range_00619100),
    reinterpret_cast<void*>(layout_editor_control_top_line_00619110),
    reinterpret_cast<void*>(layout_editor_control_range_00619120),
    reinterpret_cast<void*>(fix_multiline_selection_005fdaf0),
    reinterpret_cast<void*>(layout_editor_compare_false_00619150),
    reinterpret_cast<void*>(enable_layout_editor_editing_00619590),
    reinterpret_cast<void*>(disable_layout_editor_editing_006195a0),
    reinterpret_cast<void*>(notify_layout_editor_range_and_top_line_00619160),
};
static_assert(sizeof(layout_editor_control_table_006fa7e8) == 0x9C);
}
