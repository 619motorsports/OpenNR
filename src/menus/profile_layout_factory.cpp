#include "../platform/ptr32.h"
#include "layout_multiline.h"

namespace nr2003::menus {
using pump_detail::field;

// Actual constructor boundaries. Their bodies and storage remain unresolved here.
void* __fastcall initialize_layout_control_0060bb60(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_0060bfd0(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_control_0060c6e0(void*, void*, LayoutCursor*);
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
    case 4: {
        if (!mem_allocate_005cfce4(&allocation, 0x2B1) || !allocation) break;
        auto* rec = static_cast<std::uint8_t*>(saved.record);
        std::uint32_t c3 = 0, c2 = 0, c1 = 0, c0 = 0;
        parse_layout_color_005fa970(&c3, reinterpret_cast<const char*>(rec + 0x22Fu));
        parse_layout_color_005fa970(&c2, reinterpret_cast<const char*>(rec + 0x20Eu));
        parse_layout_color_005fa970(&c1, reinterpret_cast<const char*>(rec + 0x1EDu));
        parse_layout_color_005fa970(&c0, reinterpret_cast<const char*>(rec + 0x1CCu));
        saved.result = initialize_layout_control_00600170(
            allocation, nullptr,
            nr::platform::ptr_to_u32(rec),
            field<std::uint32_t>(rec, 0x104),
            field<std::uint32_t>(rec, 0x108),
            field<std::uint32_t>(rec, 0x435),
            field<std::uint32_t>(rec, 0x439),
            field<std::uint32_t>(rec, 0x43D),
            field<std::uint32_t>(rec, 0x10C),
            field<std::uint32_t>(rec, 0x431),
            nr::platform::ptr_to_u32(rec + 0x305u),
            c0, c1, c2, c3,
            field<std::uint32_t>(rec, 0x114),
            field<std::uint32_t>(rec, 0x32B));
        break;
    }
    case 5:
        if (mem_allocate_005cfce4(&allocation, 0x1B2) && allocation) saved.result = initialize_layout_control_00613bb0(allocation, nullptr, saved.cursor);
        break;
    case 6:
        if (mem_allocate_005cfce4(&allocation, 0x1AD) && allocation) saved.result = initialize_layout_control_00613e10(allocation, nullptr, saved.cursor);
        break;
    case 8: {
        if (!mem_allocate_005cfce4(&allocation, 0x1B6) || !allocation) break;
        auto* rec = static_cast<std::uint8_t*>(saved.record);
        const auto left = field<std::uint32_t>(rec, 0x104);
        const auto top = field<std::uint32_t>(rec, 0x108);
        const auto right = left + field<std::uint32_t>(rec, 0x10C);
        const auto bottom = top + field<std::uint32_t>(rec, 0x110);
        auto* rect = reinterpret_cast<LayoutRectangleView*>(rectangle)
            ->initialize_layout_rectangle_00486b00(left, top, right, bottom);
        std::uint32_t color = 0;
        parse_layout_color_005fa970(&color, reinterpret_cast<const char*>(rec + 0x1CCu));
        auto* rect_words = reinterpret_cast<const std::uint32_t*>(rect);
        saved.result = initialize_layout_control_005fcac0(
            allocation, nullptr,
            nr::platform::ptr_to_u32(rec),
            rect_words[0], rect_words[1], rect_words[2], rect_words[3],
            nr::platform::ptr_to_u32(rec + 0x305u),
            color,
            field<std::uint32_t>(rec, 0x431),
            field<std::uint32_t>(rec, 0x439),
            field<std::uint32_t>(rec, 0x114));
        if (saved.result) {
            auto identifier = field<std::uint32_t>(saved.record, 0x327);
            if (identifier) {
                translate_layout_text_005f9730(layout_text_catalog_00f72794, nullptr, identifier, text, 0xFFF);
                set_layout_text_005fcf60(saved.result, nullptr, text);
            }
        }
        break;
    }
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
