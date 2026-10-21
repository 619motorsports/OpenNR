#include "window_dialog_events.h"
#include "profile_workflow.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 00609E90..00609E96.
const char* __fastcall layout_resource_name_00609e90(void* resource, void*) {
    return static_cast<const char*>(resource) + 0x91;
}

// Main 00605940..0060598B retains the two captured ends and final fresh end.
void* __fastcall layout_row_text_00605940(void* rows, void*, std::int32_t index) {
    auto cursor = field<std::uintptr_t>(rows, 0x7B);
    const auto initial_end = cursor + field<std::uint32_t>(rows, 0x6F) * 4u;
    std::uint32_t position = 0;
    if (cursor != initial_end) {
        const auto end = cursor + field<std::uint32_t>(rows, 0x6F) * 4u;
        do {
            if (static_cast<std::int32_t>(position) >= index) break;
            cursor += 4;
            ++position;
        } while (cursor != end);
    }
    const auto count = field<std::uint32_t>(rows, 0x6F);
    const auto data = field<std::uintptr_t>(rows, 0x7B);
    if (cursor != data + count * 4u && position == static_cast<std::uint32_t>(index))
        return *reinterpret_cast<void* volatile*>(cursor);
    return nullptr;
}

// Main 00606800..0060680C.
void* __fastcall file_list_child_text_00606800(void* list, void*, std::int32_t index) {
    auto* owner = field<void*>(list, 0x1B7);
    return layout_row_text_00605940(field<void*>(owner, 0), nullptr, index);
}

// Main 00607030..0060703A.
void* __fastcall file_list_text_00607030(void* list, void*, std::int32_t index) {
    return file_list_child_text_00606800(field<void*>(list, 0x9C9), nullptr, index);
}

// Main 006030C0..006030FC captures the input table before the list getter.
void __fastcall copy_file_dialog_selection_006030c0(void* dialog, void*, std::int32_t index) {
    if (field<std::uint8_t>(dialog, 0x125) && !field<std::uint8_t>(dialog, 0x126)) return;
    const auto selected = static_cast<volatile std::int32_t&>(index);
    if (selected < 0) return;
    auto* input = field<void*>(dialog, 0x11C);
    auto* list = field<void*>(dialog, 0x110);
    auto* table = field<const volatile std::uintptr_t*>(input, 0);
    auto* text = file_list_text_00607030(list, nullptr, selected);
    reinterpret_cast<void(__thiscall*)(void*, void*)>(table[0x7C / 4])(input, text);
}

// Main 00603160..006031BA keeps the native unbounded copy and three-byte rewrite.
void __fastcall enable_file_dialog_action_00603160(void* dialog, void*, void* resource, std::uint32_t) {
    char name[256];
    const char* source = layout_resource_name_00609e90(resource, nullptr);
    volatile char* destination = name;
    char byte;
    do { byte = *source++; *destination++ = byte; } while (byte);
    auto* session = field<void*>(dialog, 4);
    static_cast<volatile char&>(name[0]) = 't';
    static_cast<volatile char&>(name[1]) = 'r';
    static_cast<volatile char&>(name[2]) = 'g';
    void* action;
    if (find_dialog_action_005fbec0(session, nullptr, &action, name))
        enable_dialog_action_0060b400(action, nullptr);
}

// Main 006031C0..0060321A.
void __fastcall disable_file_dialog_action_006031c0(void* dialog, void*, void* resource, std::uint32_t) {
    char name[256];
    const char* source = layout_resource_name_00609e90(resource, nullptr);
    volatile char* destination = name;
    char byte;
    do { byte = *source++; *destination++ = byte; } while (byte);
    auto* session = field<void*>(dialog, 4);
    static_cast<volatile char&>(name[0]) = 't';
    static_cast<volatile char&>(name[1]) = 'r';
    static_cast<volatile char&>(name[2]) = 'g';
    void* action;
    if (find_dialog_action_005fbec0(session, nullptr, &action, name))
        disable_dialog_action_0060b320(action, nullptr);
}
}
