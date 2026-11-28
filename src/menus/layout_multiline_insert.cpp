#include "layout_multiline.h"
#include "bff_metrics.h"
#include "../graphics/main_bitmap.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FD1F0..005FD212. Keep the pending by-value color packet.
__declspec(noinline) std::uint32_t __fastcall append_multiline_text_005fd1f0(void* sprite, void*, std::uint16_t*) {
    struct Capture { void* sprite; std::uint32_t result; }; volatile Capture saved;
    saved.sprite = sprite;
    __asm {
        mov esi, saved.sprite
        push dword ptr [esi+77h]
        push ecx
        lea edx, [esi+73h]
        mov ecx, esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax, dword ptr [ebp+8]
        push eax
        mov ecx, saved.sprite
        call insert_multiline_text_005fd220
        mov saved.result, eax
    }
    return saved.result;
}

// NR2003.exe 005FD220..005FD46B.
__declspec(noinline) std::uint32_t __fastcall insert_multiline_text_005fd220(void* sprite, void*, std::uint16_t*, std::uint32_t, std::uint32_t) {
    struct Capture {
        void* sprite; volatile std::uint32_t* incoming; BffResource* font;
        std::uint16_t* text; std::uint16_t* cut; void* text_out; void* text_buffer; void* node_out; void* node; void* grown;
        std::uint32_t result, delimiter, color, mode, count, capacity, new_capacity, index, cell, value, left, right, current, last;
        std::int32_t width; std::uint16_t next; std::uint8_t third; bool not_pinned, done;
    }; volatile Capture saved;
    std::uint16_t fallback[2];
    saved.sprite = sprite;
    saved.font = field<BffResource*>(saved.sprite, 0x6F);
    if (!saved.font) return 0;
    __asm {
        lea eax, [ebp+8]
        mov saved.incoming, eax
    }
    saved.text = reinterpret_cast<std::uint16_t*>(saved.incoming[0]);
    fallback[0] = 0x20;
    fallback[1] = 0;
    if (!saved.text) {
        __asm {
            mov esi, saved.incoming
            push dword ptr [esi+8]
            push ecx
            lea edx, [esi+4]
            mov ecx, esp
            push edx
            call BitmapColorView::copy_bitmap_color_00446e70
            lea eax, fallback
            push eax
            mov ecx, saved.sprite
            call insert_multiline_text_005fd220
            mov saved.result, eax
        }
        return saved.result;
    }
    saved.current = field<std::uint32_t>(saved.sprite, 0x57);
    saved.last = field<std::uint32_t>(saved.sprite, 0x63);
    saved.not_pinned = saved.last != saved.current;
    saved.done = false;
    if (!saved.not_pinned) field<std::uint32_t>(saved.sprite, 0x5F) = saved.current;
    for (;;) {
        saved.delimiter = 0x20;
        saved.cut = nullptr;
        saved.font = field<BffResource*>(saved.sprite, 0x6F);
        saved.width = text_width_005fa4d0(saved.font, nullptr, saved.text, 0, 0);
        saved.right = field<std::uint32_t>(saved.sprite, 0x10);
        saved.left = field<std::uint32_t>(saved.sprite, 8);
        if (saved.width > static_cast<std::int32_t>(saved.right - saved.left + 1u)) {
            saved.right = field<std::uint32_t>(saved.sprite, 0x10);
            saved.cut = split_multiline_text_005fcde0(saved.sprite, nullptr, saved.text,
                reinterpret_cast<std::uint16_t*>(const_cast<std::uint32_t*>(&saved.delimiter)),
                static_cast<std::int32_t>(saved.right - saved.left + 1u));
        } else saved.done = true;
        // The length argument stays pending through the allocator call.
        __asm {
            push saved.text
            call layout_text_length_005fa9d0
            lea ecx, [eax+eax+2]
            lea edx, saved.text_out
            push ecx
            push edx
            call mem_allocate_005cfce4
            add esp, 0Ch
            mov saved.result, eax
        }
        if (!saved.result || !saved.text_out) break;
        saved.text_buffer = saved.text_out;
        __asm {
            push saved.text
            push saved.text_buffer
            call copy_layout_text_005fa9f0
            lea eax, saved.node_out
            push 0Ch
            push eax
            call mem_allocate_005cfce4
            add esp, 10h
            mov saved.result, eax
        }
        if (!saved.result || !saved.node_out) {
            mem_free_005cfccc(saved.text_buffer);
            break;
        }
        saved.node = saved.node_out;
        __asm {
            mov edx, saved.incoming
            add edx, 4
            push edx
            lea ecx, saved.color
            call BitmapColorView::copy_bitmap_color_00446e70
        }
        field<void*>(saved.node, 0) = saved.text_buffer;
        field<std::uint8_t>(saved.node, 4) = reinterpret_cast<const volatile std::uint8_t*>(&saved.color)[0];
        field<std::uint8_t>(saved.node, 5) = reinterpret_cast<const volatile std::uint8_t*>(&saved.color)[1];
        saved.third = reinterpret_cast<const volatile std::uint8_t*>(&saved.color)[2];
        saved.mode = saved.incoming[2];
        saved.count = field<std::uint32_t>(saved.sprite, 0x47);
        field<std::uint8_t>(saved.node, 6) = saved.third;
        field<std::uint8_t>(saved.node, 7) = reinterpret_cast<const volatile std::uint8_t*>(&saved.color)[3];
        field<std::uint32_t>(saved.node, 8) = saved.mode;
        saved.capacity = field<std::uint32_t>(saved.sprite, 0x4B);
        saved.result = 1;
        if (static_cast<std::int32_t>(saved.count) >= static_cast<std::int32_t>(saved.capacity)) {
            saved.grown = nullptr;
            saved.new_capacity = field<std::uint32_t>(saved.sprite, 0x4F) + saved.capacity;
            saved.result = mem_allocate_005cfce4(const_cast<void**>(&saved.grown), saved.new_capacity * 4u);
            if (saved.result) {
                field<std::uint32_t>(saved.sprite, 0x4B) = saved.new_capacity;
                saved.index = 0;
                while (static_cast<std::int32_t>(saved.index) < static_cast<std::int32_t>(saved.count)) {
                    saved.cell = reinterpret_cast<std::uint32_t>(saved.grown) + saved.index * 4u;
                    if (saved.cell) {
                        saved.value = field<std::uint32_t>(saved.sprite, 0x53);
                        saved.value = *reinterpret_cast<volatile std::uint32_t*>(saved.value + saved.index * 4u);
                        *reinterpret_cast<volatile std::uint32_t*>(saved.cell) = saved.value;
                    }
                    saved.index += 1u;
                }
                saved.value = field<std::uint32_t>(saved.sprite, 0x53);
                if (saved.value) mem_free_005cfccc(reinterpret_cast<void*>(saved.value));
                field<void*>(saved.sprite, 0x53) = saved.grown;
            }
        }
        if (saved.result) {
            saved.cell = field<std::uint32_t>(saved.sprite, 0x53) + saved.count * 4u;
            if (saved.cell) *reinterpret_cast<void* volatile*>(saved.cell) = saved.node;
            field<std::uint32_t>(saved.sprite, 0x47) = saved.count + 1u;
        }
        // A failed growth still advances the native logical row counters.
        saved.current = field<std::uint32_t>(saved.sprite, 0x57);
        saved.last = field<std::uint32_t>(saved.sprite, 0x5B);
        saved.current += 1u;
        field<std::uint32_t>(saved.sprite, 0x57) = saved.current;
        if (saved.current == saved.last) {
            if (saved.not_pinned && field<std::uint32_t>(saved.sprite, 0x5F) == saved.last) {
                field<std::uint32_t>(saved.sprite, 0x5B) = saved.last + 1u;
                saved.value = field<std::uint32_t>(saved.sprite, 0x63);
                field<std::uint32_t>(saved.sprite, 0x63) = saved.value + 1u;
            } else field<std::uint32_t>(saved.sprite, 0x5B) = saved.last + 1u;
        }
        if (saved.cut) {
            saved.text = restore_multiline_break_005fce60(saved.sprite, nullptr, saved.cut, saved.delimiter);
            saved.next = *reinterpret_cast<const volatile std::uint16_t*>(saved.text);
            saved.incoming[0] = reinterpret_cast<std::uint32_t>(saved.text);
            if (!saved.next) saved.done = true;
        }
        saved.value = field<std::uint32_t>(saved.sprite, 0x67);
        field<std::uint32_t>(saved.sprite, 0x67) = saved.value + 1u;
        if (saved.done) break;
        saved.text = reinterpret_cast<std::uint16_t*>(saved.incoming[0]);
    }
    if (!saved.not_pinned) field<std::uint32_t>(saved.sprite, 0x63) = field<std::uint32_t>(saved.sprite, 0x57);
    return normalize_multiline_scroll_005fcca0(saved.sprite, nullptr);
}
}
