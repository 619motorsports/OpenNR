#include "profile_layout.h"

namespace nr2003::menus {
using pump_detail::field;

// Actual constructor boundaries. Their bodies and storage remain unresolved here.
void* __fastcall initialize_layout_control_0060b460(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_0060bb60(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_0060bfd0(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_0060c6e0(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_00613bb0(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_00613e10(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_00613f50(void*, void*, LayoutCursor*, std::uint32_t);
void* __fastcall initialize_layout_control_006143c0(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_005fe3f0(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_005fed90(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_005ff710(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_00606d40(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_00605dc0(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_0061b270(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_0060a520(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_006086e0(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_0061aca0(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_0060a480(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_00601bf0(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_006189a0(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_00600170(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void* __fastcall initialize_layout_control_005fcac0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void* __cdecl parse_layout_color_005fa970(void*, const char*);
void* __fastcall initialize_layout_rectangle_00486b00(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall translate_layout_text_005f9730(void*, void*, std::uint32_t, std::uint16_t*, std::uint32_t);
void __fastcall set_layout_text_005fcf60(void*, void*, const std::uint16_t*);

// NR2003.exe 0060D680..0060DC79. The native selector has 27 entries, including five failure cases.
__declspec(noinline) std::uint8_t __cdecl create_layout_resource_0060d680(LayoutCursor* cursor) {
    struct Capture { LayoutCursor* cursor; void* record; void* allocation; void* result; }; volatile Capture saved;
    std::uint16_t text[4096];
    std::uint32_t rectangle[4];
    saved.cursor = cursor;
    if (!saved.cursor) return 0;
    saved.record = field<void*>(saved.cursor, 4);
    if (!saved.record) return 0;
    void* allocation;
    saved.result = nullptr;
    switch (field<std::uint32_t>(saved.record, 0x100)) {
    case 0:
        if (mem_allocate_005cfce4(&allocation, 0x206) && allocation) saved.result = initialize_layout_control_0060b460(allocation, nullptr, saved.cursor);
        break;
    case 1:
        if (mem_allocate_005cfce4(&allocation, 0x1FE) && allocation) saved.result = initialize_layout_control_0060bb60(allocation, nullptr, saved.cursor);
        break;
    case 2:
        if (mem_allocate_005cfce4(&allocation, 0x212) && allocation) saved.result = initialize_layout_control_0060bfd0(allocation, nullptr, saved.cursor);
        break;
    case 3:
        if (mem_allocate_005cfce4(&allocation, 0x212) && allocation) saved.result = initialize_layout_control_0060c6e0(allocation, nullptr, saved.cursor);
        break;
    case 4:
        if (!mem_allocate_005cfce4(&allocation, 0x2B1) || !allocation) break;
        saved.allocation = allocation;
        // Each color parser writes a pending by-value argument before the next callback.
        __asm {
            mov edi, saved.record
            mov esi, saved.allocation
            mov ecx, dword ptr [edi+32Bh]
            mov edx, dword ptr [edi+114h]
            push ecx
            push edx
            push ecx
            lea eax, [edi+22Fh]
            mov ecx, esp
            push eax
            push ecx
            call parse_layout_color_005fa970
            add esp, 4
            lea edx, [edi+20Eh]
            mov eax, esp
            push edx
            push eax
            call parse_layout_color_005fa970
            add esp, 4
            lea ecx, [edi+1EDh]
            mov edx, esp
            push ecx
            push edx
            call parse_layout_color_005fa970
            add esp, 4
            lea eax, [edi+1CCh]
            mov ecx, esp
            push eax
            push ecx
            call parse_layout_color_005fa970
            mov eax, dword ptr [edi+431h]
            mov ecx, dword ptr [edi+10Ch]
            add esp, 8
            lea edx, [edi+305h]
            push edx
            mov edx, dword ptr [edi+43Dh]
            push eax
            mov eax, dword ptr [edi+439h]
            push ecx
            mov ecx, dword ptr [edi+435h]
            push edx
            mov edx, dword ptr [edi+108h]
            push eax
            mov eax, dword ptr [edi+104h]
            push ecx
            push edx
            push eax
            push edi
            mov ecx, esi
            call initialize_layout_control_00600170
            mov saved.result, eax
        }
        break;
    case 5:
        if (mem_allocate_005cfce4(&allocation, 0x1B2) && allocation) saved.result = initialize_layout_control_00613bb0(allocation, nullptr, saved.cursor);
        break;
    case 6:
        if (mem_allocate_005cfce4(&allocation, 0x1AD) && allocation) saved.result = initialize_layout_control_00613e10(allocation, nullptr, saved.cursor);
        break;
    case 8:
        if (!mem_allocate_005cfce4(&allocation, 0x1B6) || !allocation) break;
        saved.allocation = allocation;
        __asm {
            mov edi, saved.record
            mov ebx, saved.allocation
            mov eax, dword ptr [edi+108h]
            mov edx, dword ptr [edi+110h]
            mov ecx, dword ptr [edi+104h]
            add edx, eax
            push edx
            mov edx, dword ptr [edi+10Ch]
            add edx, ecx
            push edx
            push eax
            push ecx
            lea ecx, rectangle
            call initialize_layout_rectangle_00486b00
            mov ecx, dword ptr [edi+439h]
            mov edx, dword ptr [edi+431h]
            mov esi, eax
            mov eax, dword ptr [edi+114h]
            push eax
            push ecx
            push edx
            push ecx
            lea eax, [edi+1CCh]
            mov ecx, esp
            push eax
            push ecx
            call parse_layout_color_005fa970
            add esp, 8
            mov ecx, dword ptr [esi]
            lea edx, [edi+305h]
            push edx
            mov edx, dword ptr [esi+4]
            sub esp, 10h
            mov eax, esp
            push edi
            mov dword ptr [eax], ecx
            mov ecx, dword ptr [esi+8]
            mov dword ptr [eax+4], edx
            mov edx, dword ptr [esi+0Ch]
            mov dword ptr [eax+8], ecx
            mov ecx, ebx
            mov dword ptr [eax+0Ch], edx
            call initialize_layout_control_005fcac0
            mov saved.result, eax
        }
        if (saved.result) {
            auto identifier = field<std::uint32_t>(saved.record, 0x327);
            if (identifier) {
                translate_layout_text_005f9730(layout_text_catalog_00f72794, nullptr, identifier, text, 0xFFF);
                set_layout_text_005fcf60(saved.result, nullptr, text);
            }
        }
        break;
    case 9:
        if (mem_allocate_005cfce4(&allocation, 0x1B9) && allocation) saved.result = initialize_layout_control_00613f50(allocation, nullptr, saved.cursor, 1);
        break;
    case 11:
        if (mem_allocate_005cfce4(&allocation, 0x1AD) && allocation) saved.result = initialize_layout_control_006143c0(allocation, nullptr, saved.cursor);
        break;
    case 12:
        if (mem_allocate_005cfce4(&allocation, 0x1D4) && allocation) saved.result = initialize_layout_control_005fe3f0(allocation, nullptr, saved.cursor);
        break;
    case 13:
        if (mem_allocate_005cfce4(&allocation, 0x1DF) && allocation) saved.result = initialize_layout_control_005fed90(allocation, nullptr, saved.cursor);
        break;
    case 14:
        if (mem_allocate_005cfce4(&allocation, 0x9C9) && allocation) saved.result = initialize_layout_control_005ff710(allocation, nullptr, saved.cursor);
        break;
    case 15:
        if (mem_allocate_005cfce4(&allocation, 0x9D0) && allocation) saved.result = initialize_layout_control_00606d40(allocation, nullptr, saved.cursor);
        break;
    case 16:
        if (mem_allocate_005cfce4(&allocation, 0x1FC) && allocation) saved.result = initialize_layout_control_00605dc0(allocation, nullptr, saved.cursor);
        break;
    case 17:
        if (mem_allocate_005cfce4(&allocation, 0x9C2) && allocation) saved.result = initialize_layout_control_0061b270(allocation, nullptr, saved.cursor);
        break;
    case 18:
        if (mem_allocate_005cfce4(&allocation, 0x9B9) && allocation) saved.result = initialize_layout_control_0060a520(allocation, nullptr, saved.cursor);
        break;
    case 19:
        if (mem_allocate_005cfce4(&allocation, 0x1EB) && allocation) saved.result = initialize_layout_control_006086e0(allocation, nullptr, saved.cursor);
        break;
    case 21:
        if (mem_allocate_005cfce4(&allocation, 0x1CB) && allocation) saved.result = initialize_layout_control_0061aca0(allocation, nullptr, saved.cursor);
        break;
    case 22:
        if (mem_allocate_005cfce4(&allocation, 0x9B5) && allocation) saved.result = initialize_layout_control_0060a480(allocation, nullptr, saved.cursor);
        break;
    case 23:
        if (mem_allocate_005cfce4(&allocation, 0x2B5) && allocation) saved.result = initialize_layout_control_00601bf0(allocation, nullptr, saved.cursor);
        break;
    case 25:
        if (mem_allocate_005cfce4(&allocation, 0x1B9) && allocation) saved.result = initialize_layout_control_00613f50(allocation, nullptr, saved.cursor, 0);
        break;
    case 26:
        if (mem_allocate_005cfce4(&allocation, 0x1F0) && allocation) saved.result = initialize_layout_control_006189a0(allocation, nullptr, saved.cursor);
        break;
    default:
        break;
    }
    if (saved.result) field<void*>(saved.record, 0x46D) = saved.result;
    return saved.result != nullptr;
}
}
