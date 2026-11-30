#include "layout_editor_internal.h"

#include "bff_metrics.h"
#include "layout_controls.h"
#include "resource_manager.h"
#include "view_manager_pump.h"
#include "view_object_initialize.h"
#include "view_tables.h"
#include "../core/crt_memory.h"
#include <cstddef>
#include <intrin.h>

namespace nr2003::menus {
extern void* const layout_editor_text_table_006fa780[26];
extern void* const layout_editor_buffer_table_006fa778[1];
void __fastcall ensure_layout_editor_caret_visible_00617f30(void*, void*);

namespace {
using I = std::int32_t;
using U = std::uint32_t;
using Byte = std::uint8_t;
using pump_detail::field;
using core::crt_move_006c5390;
using pump_detail::invoke;

// Signed comparisons and IDIV are native, but ADD/SUB first truncate to a DWORD.
I add(I a, I b) { return static_cast<I>(static_cast<U>(a) + static_cast<U>(b)); }
I sub(I a, I b) { return static_cast<I>(static_cast<U>(a) - static_cast<U>(b)); }

struct Line {
    I start, width;
    void* text;
    Line *next, *prev;
};
static_assert(sizeof(Line) == 0x14 && offsetof(Line, prev) == 0x10);

void* gap(void* text) { return field<void*>(text, 0x47); }
volatile I& cursor(void* buffer) { return field<I>(buffer, 0x08); }
volatile I& length(void* buffer) { return field<I>(buffer, 0x0C); }
volatile Byte& changed(void* buffer) { return field<Byte>(buffer, 0x10); }
volatile I& capacity(void* buffer) { return field<I>(buffer, 0x11); }
volatile I& min_capacity(void* buffer) { return field<I>(buffer, 0x15); }
volatile I& slack_threshold(void* buffer) { return field<I>(buffer, 0x19); }
volatile Byte& growable(void* buffer) { return field<Byte>(buffer, 0x1D); }
volatile I& gap_begin(void* buffer) { return field<I>(buffer, 0x1E); }
volatile I& gap_last(void* buffer) { return field<I>(buffer, 0x22); }
volatile I& gap_size(void* buffer) { return field<I>(buffer, 0x26); }
Byte* bytes(void* buffer) { return field<Byte*>(buffer, 4); }

Line* volatile& first_line(void* text) { return field<Line*>(text, 0x60); }
Line* volatile& caret_line(void* text) { return field<Line*>(text, 0x64); }
Line* volatile& top_line(void* text) { return field<Line*>(text, 0x68); }
Line* volatile& bottom_line(void* text) { return field<Line*>(text, 0x6C); }
volatile I& line_count(void* text) { return field<I>(text, 0x70); }
volatile I& visible_lines(void* text) { return field<I>(text, 0x74); }
volatile I& page_lines(void* text) { return field<I>(text, 0x78); }
I pitch(void* text) { return field<I>(text, 0x7C); }
I line_width(void* text) { return field<I>(text, 0x4B); }
BffResource* font(void* text) { return field<BffResource*>(text, 0x58); }

I cursor_index(void* buffer) {
    const auto index = cursor(buffer);
    return index > gap_begin(buffer) ? sub(index, gap_size(buffer)) : index;
}
Byte gap_byte(void* buffer, I index) {
    if (index >= gap_begin(buffer)) index = add(index, gap_size(buffer));
    const auto* data = bytes(buffer);
    return data && index < capacity(buffer) ? data[index] : 0;
}

void forward_copy(Byte* to, const Byte* from, U count) {
    if (count == 0) return;
    __movsd(reinterpret_cast<unsigned long*>(to), reinterpret_cast<const unsigned long*>(from), count >> 2);
    __movsb(to + (count & ~3u), from + (count & ~3u), count & 3u);
}

// 00617400: physical cursor becomes the first gap index; +22 is inclusive.
void reset_gap_edges(void* buffer) {
    const auto size = sub(capacity(buffer), length(buffer));
    const auto position = cursor(buffer);
    gap_begin(buffer) = position;
    gap_size(buffer) = size;
    gap_last(buffer) = sub(add(position, size), 1);
}

// Construction and disposal empty the buffer, so there is no suffix to move.
void reset_new_or_disposing_gap(void* buffer) {
    length(buffer) = 0;
    cursor(buffer) = 0;
    changed(buffer) = 0;
    reset_gap_edges(buffer);
}

// 00617420: shift a contiguous suffix into its new physical position.
void install_gap(void* buffer) {
    reset_gap_edges(buffer);
    if (gap_size(buffer) == 0) return;
    const auto position = cursor(buffer);
    const auto end = length(buffer);
    if (position >= end) return;
    auto* data = bytes(buffer);
    crt_move_006c5390(data + add(gap_last(buffer), 1), data + position, sub(end, position));
}

// 00617460: take the current physical cursor as the new gap's insertion point.
void move_gap_to_cursor(void* buffer) {
    if (gap_size(buffer) == 0) {
        reset_gap_edges(buffer);
        return;
    }
    const auto begin = gap_begin(buffer);
    if (begin == length(buffer)) {
        install_gap(buffer);
        return;
    }
    const auto position = cursor(buffer);
    if (position < begin) {
        const auto count = sub(begin, position);
        reset_gap_edges(buffer);
        auto* data = bytes(buffer);
        crt_move_006c5390(data + add(gap_last(buffer), 1), data + cursor(buffer), count);
        return;
    }
    auto* data = bytes(buffer);
    const auto after = add(gap_last(buffer), 1);
    const auto count = sub(position, after);
    crt_move_006c5390(data + begin, data + after, count);
    cursor(buffer) = add(begin, count);
    reset_gap_edges(buffer);
}

// Shared copy/free tail of stock 006172F0 (grow) and 00617380 (shrink).
bool resize_contiguous_buffer(void* buffer, I new_capacity) {
    void* allocation;
    if (!mem_allocate_005cfce4(&allocation, new_capacity) || !allocation) return false;
    auto* old = bytes(buffer);
    forward_copy(static_cast<Byte*>(allocation), old, length(buffer));
    capacity(buffer) = new_capacity;
    slack_threshold(buffer) = new_capacity >> 3;
    if (old) mem_free_005cfccc(old);
    field<Byte*>(buffer, 4) = static_cast<Byte*>(allocation);
    return true;
}

bool grow_buffer_006172f0(void* buffer, I requested) {
    if (growable(buffer) == 0) return false;
    if (requested == 0) {
        const auto old = capacity(buffer);
        requested = add(old, old);
        if (requested == 0 || requested == 0x7fffffff) return false;
    }
    return resize_contiguous_buffer(buffer, requested);
}

// 006176F0 rounds upward strictly, even when requested is a power of two.
I next_power_of_two(I requested) {
    U shifts = 1;
    while (requested != 1) {
        requested >>= 1;
        ++shifts;
    }
    return static_cast<I>(1u << (shifts & 31));
}

// Main 006176D0, on the native positive-size domain.
bool is_exact_power_of_two(std::int32_t candidate) {
    while (!(candidate & 1)) candidate >>= 1;
    return candidate == 1;
}
}

// Main 00617120. The selector call passes 0 for the final byte, but the
// native constructor's alternate growable branch is preserved here too.
void* __fastcall initialize_layout_editor_buffer_00617120(void* buffer, void*, std::uint32_t capacity, std::uint32_t growable) {
    using pump_detail::field;
    const auto flag = static_cast<std::uint8_t>(growable);
    field<std::uint8_t>(buffer, 0x1D) = flag;
    field<std::uint32_t>(buffer, 0x15) = capacity;
    field<void* const*>(buffer, 0) = layout_editor_buffer_table_006fa778;
    field<std::uint8_t>(buffer, 0x2A) = 0;
    if (flag && !is_exact_power_of_two(static_cast<std::int32_t>(capacity)))
        field<std::uint32_t>(buffer, 0x15) = next_power_of_two(static_cast<std::int32_t>(capacity));
    capacity = field<std::uint32_t>(buffer, 0x15);
    void* bytes;
    bytes = mem_allocate_005cfce4(&bytes, capacity) ? bytes : nullptr;
    field<void*>(buffer, 4) = bytes;
    if (bytes) {
        field<std::uint32_t>(buffer, 0x19) = field<std::uint8_t>(buffer, 0x1D)
            ? static_cast<std::int32_t>(capacity) >> 3 : 0;
        field<std::uint32_t>(buffer, 0x11) = capacity;
        reset_new_or_disposing_gap(buffer);
        field<std::uint8_t>(buffer, 0x2A) = 1;
    }
    return buffer;
}

void __fastcall dispose_layout_editor_buffer_006171b0(void* buffer, void*) {
    using pump_detail::field;
    auto active = field<std::uint8_t>(buffer, 0x2A);
    field<void* const*>(buffer, 0) = layout_editor_buffer_table_006fa778;
    if (active) {
        reset_new_or_disposing_gap(buffer);
        if (auto* bytes = field<void*>(buffer, 4)) mem_free_005cfccc(bytes);
        field<void*>(buffer, 4) = nullptr;
        field<std::uint32_t>(buffer, 0x11) = 0;
        field<std::uint8_t>(buffer, 0x2A) = 0;
    }
}

__declspec(naked) void* __fastcall destroy_layout_editor_buffer_00619530(void*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_layout_editor_buffer_006171b0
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

void* const layout_editor_buffer_table_006fa778[1] = {
    reinterpret_cast<void*>(destroy_layout_editor_buffer_00619530),
};
static_assert(sizeof(layout_editor_buffer_table_006fa778) == 4);

// Main [00617A60, 00617AB6). Only AL is the Boolean result.
__declspec(naked) std::uint8_t __fastcall initialize_layout_editor_line_head_00617a60(void*, void*) {
    __asm {
        push ecx
        push esi
        lea eax, [esp + 4]
        push 14h
        push eax
        mov esi, ecx
        call mem_allocate_005cfce4
        add esp, 8
        xor ecx, ecx
        test eax, eax
        je no_allocation
        mov eax, [esp + 4]
        cmp eax, ecx
        je no_allocation
        mov [eax], ecx
        mov [eax + 4], ecx
        mov [eax + 0Ch], ecx
        mov [eax + 10h], ecx
        jmp store_head
    no_allocation:
        xor eax, eax
    store_head:
        cmp eax, ecx
        mov [esi + 60h], eax
        je share_head
        mov edx, 1
        mov [eax + 8], esi
        mov [esi + 74h], edx
        mov [esi + 70h], edx
    share_head:
        cmp eax, ecx
        mov [esi + 6Ch], eax
        mov [esi + 68h], eax
        mov [esi + 64h], eax
        setne al
        pop esi
        pop ecx
        ret
    }
}

void __fastcall dispose_layout_editor_lines_00617ac0(void* text, void*) {
    using pump_detail::field;
    auto* line = field<void*>(text, 0x60);
    if (line) {
        do {
            auto* next = field<void*>(line, 0xC);
            mem_free_005cfccc(line);
            line = next;
        } while (line);
        field<void*>(text, 0x60) = nullptr;
    }
    line = field<void*>(text, 0x60);
    field<std::uint32_t>(text, 0x74) = 0;
    field<void*>(text, 0x6C) = line;
    field<void*>(text, 0x68) = line;
    field<void*>(text, 0x64) = line;
    field<std::uint32_t>(text, 0x70) = 0;
}

// Main [00617900, 00617A0C). Seven public words and RET 1Ch. Even when
// backing allocation or head initialization fails, returns the receiver.
__declspec(naked) void* __fastcall initialize_layout_editor_text_00617900(void*, void*, const std::uint32_t*, std::uint32_t, const char*, std::uint32_t, std::uint32_t, std::uint32_t, void*) {
    __asm {
        mov eax, [esp + 4]
        push ebx
        push ebp
        push esi
        mov edx, [eax + 0Ch]
        mov esi, ecx
        mov ecx, [eax + 4]
        push edi
        mov edi, [eax + 8]
        sub edx, ecx
        push 0
        push 0
        lea ebp, [edx + 1]
        mov edx, [eax]
        sub edi, edx
        push ebp
        lea eax, [edi + 1]
        push eax
        push ecx
        push edx
        mov ecx, esi
        call initialize_view_resource_base_00614fd0
        mov ecx, [esp + 1Ch]
        mov dword ptr [esi], offset layout_editor_text_table_006fa780
        push ecx
        call resource_manager_00611db0
        mov ecx, eax
        call load_layout_font_00612040
        mov ebx, [esp + 18h]
        mov [esi + 58h], eax
        test ebx, ebx
        jne allocate_buffer
        mov ebx, 400h
    allocate_buffer:
        lea edx, [esp + 14h]
        push 2Bh
        push edx
        call mem_allocate_005cfce4
        add esp, 8
        test eax, eax
        je no_buffer
        mov ecx, [esp + 14h]
        test ecx, ecx
        je no_buffer
        push 0
        push ebx
        call initialize_layout_editor_buffer_00617120
        jmp test_buffer
    no_buffer:
        xor eax, eax
    test_buffer:
        test eax, eax
        mov [esi + 47h], eax
        je drop_buffer
        mov cl, [eax + 2Ah]
        test cl, cl
        je drop_buffer
        mov ecx, esi
        call initialize_layout_editor_line_head_00617a60
        test al, al
        je drop_buffer
        mov eax, [esp + 2Ch]
        mov ecx, [esp + 28h]
        mov edx, [esp + 24h]
        mov [esi + 54h], eax
        mov [esi + 50h], ecx
        mov eax, [esi + 58h]
        mov ecx, [esp + 20h]
        mov [esi + 84h], edx
        mov edx, [eax + 10h]
        mov ebx, [eax + 0Ch]
        add edx, ebx
        mov [esi + 80h], ecx
        mov eax, ebp
        mov [esi + 4Bh], edi
        lea ecx, [edx + ecx + 1]
        mov byte ptr [esi + 8Ch], 1
        cdq
        idiv ecx
        mov [esi + 7Ch], ecx
        pop edi
        mov [esi + 78h], eax
        xor eax, eax
        mov [esi + 4Fh], al
        mov [esi + 88h], eax
        mov eax, esi
        pop esi
        pop ebp
        pop ebx
        ret 1Ch
    drop_buffer:
        mov ecx, [esi + 47h]
        test ecx, ecx
        je clear_buffer
        mov eax, [ecx]
        push 1
        call dword ptr [eax]
    clear_buffer:
        mov dword ptr [esi + 47h], 0
        mov eax, esi
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 1Ch
    }
}

__declspec(naked) void __fastcall dispose_layout_editor_text_00617a10(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        mov eax, [esi + 58h]
        mov dword ptr [esi], offset layout_editor_text_table_006fa780
        test eax, eax
        je test_ready
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
    test_ready:
        mov al, [esi + 8Ch]
        test al, al
        je dispose_base
        mov ecx, esi
        call dispose_layout_editor_lines_00617ac0
        mov ecx, [esi + 47h]
        test ecx, ecx
        je clear_ready
        mov eax, [ecx]
        push 1
        call dword ptr [eax]
    clear_ready:
        mov byte ptr [esi + 8Ch], 0
    dispose_base:
        mov ecx, esi
        pop esi
        jmp dispose_view_resource_base_00615080
    }
}

__declspec(naked) void* __fastcall destroy_layout_editor_text_00619560(void*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_layout_editor_text_00617a10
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

namespace {
bool insert_buffer_byte_006174e0(void* buffer, Byte byte) {
    if (length(buffer) == capacity(buffer)) {
        if (!grow_buffer_006172f0(buffer, 0)) return false;
        install_gap(buffer);
    }
    if (cursor(buffer) != gap_begin(buffer)) move_gap_to_cursor(buffer);
    const auto position = cursor(buffer);
    auto* data = bytes(buffer);
    changed(buffer) = 1;
    data[position] = byte;
    cursor(buffer) = add(position, 1);
    gap_begin(buffer) = add(gap_begin(buffer), 1);
    gap_size(buffer) = sub(gap_size(buffer), 1);
    length(buffer) = add(length(buffer), 1);
    return true;
}

bool delete_buffer_byte_00617560(void* buffer, U direction) {
    if (cursor(buffer) != gap_begin(buffer)) move_gap_to_cursor(buffer);
    if (direction == 0) {
        const auto position = cursor(buffer);
        if (position <= 0) return false;
        cursor(buffer) = sub(position, 1);
        gap_begin(buffer) = sub(gap_begin(buffer), 1);
    } else if (direction == 1) {
        if (cursor(buffer) >= length(buffer)) return false;
        gap_last(buffer) = add(gap_last(buffer), 1);
    } else {
        return false;
    }
    gap_size(buffer) = add(gap_size(buffer), 1);
    length(buffer) = sub(length(buffer), 1);
    changed(buffer) = 1;
    if (growable(buffer) && capacity(buffer) > min_capacity(buffer) &&
        add(slack_threshold(buffer), length(buffer)) < capacity(buffer) / 2) {
        const auto index = cursor_index(buffer);
        cursor(buffer) = capacity(buffer);
        move_gap_to_cursor(buffer);
        if (growable(buffer)) resize_contiguous_buffer(buffer, capacity(buffer) / 2);
        cursor(buffer) = index;
        install_gap(buffer);
    }
    return true;
}

// 00617610 preserves ECX at the native implementation. All translated callers
// retain the buffer pointer as a C++ local; both explicit words are callee-pop.
void move_cursor(void* buffer, U direction, I distance) {
    const auto old = cursor(buffer);
    if (direction == 1) {
        const auto begin = gap_begin(buffer);
        if (old <= begin && distance > sub(begin, old)) distance = add(distance, gap_size(buffer));
        auto position = add(old, distance);
        cursor(buffer) = position;
        if (position < old || position > capacity(buffer)) cursor(buffer) = position = capacity(buffer);
        if (position > begin) {
            const auto after = add(gap_last(buffer), 1);
            if (position <= after) cursor(buffer) = position == after ? begin : add(after, 1);
        }
    } else if (direction == 0) {
        const auto after = add(gap_last(buffer), 1);
        if (old > after && distance > sub(old, after)) distance = add(distance, gap_size(buffer));
        if (old <= distance) {
            cursor(buffer) = 0;
        } else {
            const auto position = sub(old, distance);
            cursor(buffer) = position;
            const auto begin = gap_begin(buffer);
            if (position > begin && position <= after) cursor(buffer) = begin;
        }
    }
}

Line* next_reflow_line_00618380(void* text, Line* line) {
    if (line->next) return line->next;
    // Stock reuses the non-null incoming line-pointer home for this allocation.
    void* allocation = line;
    if (!mem_allocate_005cfce4(&allocation, 0x14) || !allocation) return nullptr;
    const auto rows_fit = page_lines(text);
    auto* next = static_cast<Line*>(allocation);
    next->start = 0;
    next->width = 0;
    next->next = nullptr;
    next->prev = nullptr;
    line->next = next;
    next->prev = line;
    const auto lines = add(line_count(text), 1);
    next->text = text;
    line_count(text) = lines;
    if (lines <= rows_fit) {
        auto* head = first_line(text);
        bottom_line(text) = next;
        top_line(text) = head;
        visible_lines(text) = add(visible_lines(text), 1);
    }
    return next;
}

// 00618660 only recognizes these three byte breakpoints (not CRT isspace).
bool soft_break(Byte byte) { return byte == ' ' || byte == '\t' || byte == '-'; }

void reflow_layout_editor_lines_00618400(void* text, Line* line) {
    const auto caret = cursor_index(gap(text));
    const auto size = length(gap(text));
    I used = 0, break_width = 0, previous_break_width = 0;
    I breakpoint = -1, previous_break = -1;
    auto position = line->start;
    for (; position < size; position = add(position, 1)) {
        if (position == caret) caret_line(text) = line;
        auto* buffer = gap(text);
        const auto byte = gap_byte(buffer, position);
        if (soft_break(byte)) {
            previous_break = breakpoint;
            previous_break_width = break_width;
            breakpoint = position;
            break_width = used;
        }

        I next_start;
        if (byte == '\r' || byte == '\n') {
            line->width = used;
            const auto next = gap_byte(buffer, add(position, 1));
            if (byte == '\r' && next == '\n') position = add(position, 1);
            next_start = add(position, 1);
        } else {
            const auto width = add(used, byte_advance_005fa4c0(font(text), nullptr, static_cast<std::int8_t>(byte)));
            if (width <= line_width(text)) {
                used = width;
                continue;
            }
            if (position == breakpoint && previous_break == sub(breakpoint, 1)) {
                breakpoint = previous_break;
                break_width = previous_break_width;
            }
            line->width = breakpoint == -1 ? used : break_width;
            next_start = breakpoint == -1 ? position : add(breakpoint, 1);
        }
        line = next_reflow_line_00618380(text, line);
        if (!line) continue;
        if (line->start == next_start && next_start > caret) break;
        line->start = next_start;
        used = break_width = previous_break_width = 0;
        breakpoint = previous_break = -1;
        position = sub(next_start, 1);
    }
    if (position == size) {
        if (caret == size) caret_line(text) = line;
        auto* removed = line->next;
        line->width = used;
        if (removed) {
            auto* top = top_line(text);
            auto* bottom = bottom_line(text);
            line->next = nullptr;
            auto lines = line_count(text);
            I removed_index = 1;
            do {
                if (removed == top) top = line;
                if (removed == bottom) {
                    bottom = line;
                    const auto visible = visible_lines(text);
                    if (removed_index < visible) visible_lines(text) = sub(visible, removed_index);
                }
                auto* old = removed;
                removed = removed->next;
                mem_free_005cfccc(old);
                removed_index = add(removed_index, 1);
                lines = sub(lines, 1);
            } while (removed);
            top_line(text) = top;
            bottom_line(text) = bottom;
            line_count(text) = lines;
        }
    }
    ensure_layout_editor_caret_visible_00617f30(text, nullptr);
}

bool mutate_text(void* text, U arg, bool inserting) {
    auto* buffer = gap(text);
    if (!(inserting ? insert_buffer_byte_006174e0(buffer, static_cast<Byte>(arg)) :
                     delete_buffer_byte_00617560(buffer, arg))) return false;
    auto* current = caret_line(text);
    const I delta = inserting ? 1 : -1;
    for (auto* later = current->next; later; later = later->next) later->start = add(later->start, delta);
    reflow_layout_editor_lines_00618400(text, current->prev ? current->prev : current);
    invoke(text, 8);
    return true;
}
}

bool __fastcall insert_layout_editor_byte_00618030(void* text, void*, std::uint32_t data) {
    return mutate_text(text, data, true);
}
bool __fastcall delete_layout_editor_byte_00618080(void* text, void*, std::uint32_t direction) {
    return mutate_text(text, direction, false);
}

namespace {
I alignment_offset(const Line* line) {
    const auto mode = field<I>(line->text, 0x84);
    if (mode != 1 && mode != 2) return 0;
    const auto free_width = sub(line_width(line->text), line->width);
    return mode == 1 ? free_width : free_width / 2;
}

// 00617710 and 006177F0 use independent 1024-byte stack arrays. The
// initializing bytes 00F72938/39 are unreferenced elsewhere, loader-zero
// bytes, overwritten by the first read or the terminating NUL. BFF width
// only sees the explicitly terminated prefix, not the zeroed array tail.
I cursor_x_00617710(const Line* line, I index) {
    auto* text = line->text;
    auto* font_resource = font(text);
    auto* buffer = gap(text);
    char prefix[1024];
    std::size_t count = 0;
    for (auto i = line->start; i < index && count < 1023; i = add(i, 1))
        prefix[count++] = static_cast<char>(gap_byte(buffer, i));
    prefix[count] = '\0';
    const auto width = byte_text_width_005fa7b0(font_resource, nullptr, prefix, 0, 0);
    return add(width, alignment_offset(line));
}

I cursor_at_x_006177f0(const Line* line, I x) {
    auto target = sub(x, alignment_offset(line));
    if (target < 0) target = 0;
    auto position = line->start;
    auto* buffer = gap(line->text);
    auto* font_resource = font(line->text);
    const auto end = line->next ? sub(line->next->start, 1) : length(buffer);
    I width = 0, previous_distance = target;
    std::size_t count = 0;
    char prefix[1024];
    while (position < end && width < target) {
        if (count < 1023) {
            prefix[count++] = static_cast<char>(gap_byte(buffer, position));
            position = add(position, 1);
        }
        previous_distance = sub(target, width);
        prefix[count] = '\0';
        width = byte_text_width_005fa7b0(font_resource, nullptr, prefix, 0, 0);
    }
    return position != end && sub(width, target) > previous_distance ? sub(position, 1) : position;
}

I caret_region_00617ef0(void* text) {
    auto* buffer = gap(text);
    const auto caret = cursor_index(buffer);
    const auto first = top_line(text)->start;
    auto* after = bottom_line(text)->next;
    const auto end = after ? after->start : length(buffer);
    if (caret < first) return 1;
    return caret >= end ? 2 : 0;
}

bool document_start_00617e60(void* text) {
    auto* buffer = gap(text);
    const auto caret = cursor_index(buffer);
    if (caret == 0) return false;
    caret_line(text) = first_line(text);
    move_cursor(buffer, 0, caret);
    ensure_layout_editor_caret_visible_00617f30(text, nullptr);
    invoke(text, 8);
    return true;
}

bool document_end_00617ea0(void* text) {
    auto* buffer = gap(text);
    const auto caret = cursor_index(buffer);
    const auto end = length(buffer);
    if (caret == end) return false;
    auto* last = caret_line(text);
    if (last->next) {
        do { last = last->next; } while (last->next);
        caret_line(text) = last;
    }
    move_cursor(buffer, 1, sub(end, caret));
    invoke(text, 8); // No ensure-visible call on this stock branch.
    return true;
}
}

void __fastcall ensure_layout_editor_caret_visible_00617f30(void* text, void*) {
    const auto region = caret_region_00617ef0(text);
    if (region == 2) {
        while (bottom_line(text)->next && caret_region_00617ef0(text) != 0) {
            auto* bottom = bottom_line(text);
            auto* top = top_line(text);
            top_line(text) = top->next;
            bottom_line(text) = bottom->next;
        }
    } else if (region == 1) {
        while (top_line(text)->prev && caret_region_00617ef0(text) != 0) {
            auto* top = top_line(text);
            const auto visible = visible_lines(text);
            top_line(text) = top->prev;
            if (visible >= page_lines(text)) bottom_line(text) = bottom_line(text)->prev;
            else visible_lines(text) = add(visible, 1);
        }
    }
}

bool __fastcall layout_editor_caret_left_00617b10(void* text, void*) {
    auto* buffer = gap(text);
    if (cursor_index(buffer) == 0) return false;
    move_cursor(buffer, 0, 1);
    auto* current = caret_line(text);
    if (cursor_index(buffer) < current->start) {
        caret_line(text) = current->prev;
        ensure_layout_editor_caret_visible_00617f30(text, nullptr);
    }
    invoke(text, 8);
    return true;
}

bool __fastcall layout_editor_caret_right_00617b60(void* text, void*) {
    auto* buffer = gap(text);
    if (cursor_index(buffer) >= length(buffer)) return false;
    move_cursor(buffer, 1, 1);
    const auto caret = cursor_index(buffer);
    auto* next = caret_line(text)->next;
    if (next && caret >= next->start) {
        caret_line(text) = next;
        ensure_layout_editor_caret_visible_00617f30(text, nullptr);
    }
    invoke(text, 8);
    return true;
}

bool __fastcall layout_editor_caret_line_start_00617bc0(void* text, void*) {
    auto* buffer = gap(text);
    const auto caret = cursor_index(buffer);
    const auto start = caret_line(text)->start;
    if (caret <= start) return false;
    move_cursor(buffer, 0, sub(caret, start));
    invoke(text, 8);
    return true;
}

bool __fastcall layout_editor_caret_line_end_00617c00(void* text, void*) {
    auto* buffer = gap(text);
    const auto caret = cursor_index(buffer);
    auto* next = caret_line(text)->next;
    const auto end = next ? sub(next->start, 1) : length(buffer);
    if (caret >= end) return false;
    move_cursor(buffer, 1, sub(end, caret));
    invoke(text, 8);
    return true;
}

namespace {
bool move_caret_row(void* text, bool down) {
    auto* current = caret_line(text);
    if (!(down ? current->next : current->prev)) return false;
    auto* buffer = gap(text);
    const auto caret = cursor_index(buffer);
    const auto x = cursor_x_00617710(current, caret);
    current = caret_line(text);
    current = down ? current->next : current->prev;
    caret_line(text) = current;
    const auto target = cursor_at_x_006177f0(current, x);
    move_cursor(buffer, down, down ? sub(target, caret) : sub(caret, target));
    ensure_layout_editor_caret_visible_00617f30(text, nullptr);
    invoke(text, 8);
    return true;
}
}
bool __fastcall layout_editor_caret_up_00617c50(void* text, void*) { return move_caret_row(text, false); }
bool __fastcall layout_editor_caret_down_00617cb0(void* text, void*) { return move_caret_row(text, true); }

bool __fastcall layout_editor_caret_page_up_00617d10(void* text, void*) {
    if (!top_line(text)->prev) return document_start_00617e60(text);
    auto* buffer = gap(text);
    const auto caret = cursor_index(buffer);
    const auto x = cursor_x_00617710(caret_line(text), caret);
    const auto page = page_lines(text);
    for (I i = 0; i < sub(page, 1); ++i) {
        auto* prev = top_line(text)->prev;
        if (!prev) break;
        top_line(text) = prev;
        const auto visible = visible_lines(text);
        if (visible >= page) bottom_line(text) = bottom_line(text)->prev;
        else visible_lines(text) = add(visible, 1);
        caret_line(text) = caret_line(text)->prev;
    }
    move_cursor(buffer, 0, sub(caret, cursor_at_x_006177f0(caret_line(text), x)));
    invoke(text, 8);
    return true;
}

bool __fastcall layout_editor_caret_page_down_00617dc0(void* text, void*) {
    auto* buffer = gap(text);
    const auto caret = cursor_index(buffer);
    const auto x = cursor_x_00617710(caret_line(text), caret);
    if (!bottom_line(text)->next) return document_end_00617ea0(text);
    const auto rows = sub(page_lines(text), 1);
    for (I i = 0; i < rows; ++i) {
        auto* next = bottom_line(text)->next;
        if (!next) break;
        bottom_line(text) = next;
        top_line(text) = top_line(text)->next;
        caret_line(text) = caret_line(text)->next;
    }
    move_cursor(buffer, 1, sub(cursor_at_x_006177f0(caret_line(text), x), caret));
    invoke(text, 8);
    return true;
}

void __fastcall place_layout_editor_caret_00617fb0(void* text, void*, std::int32_t x, std::int32_t y) {
    const auto local_x = sub(x, field<I>(text, 8));
    auto row = sub(y, field<I>(text, 0xC)) / pitch(text);
    auto* line = top_line(text);
    // Signed negative rows also keep walking until the next pointer is null.
    while (row != 0) {
        auto* next = line->next;
        row = sub(row, 1);
        if (!next) break;
        line = next;
    }
    caret_line(text) = line;
    const auto target = cursor_at_x_006177f0(line, local_x);
    auto* buffer = gap(text);
    const auto caret = cursor_index(buffer);
    if (target > caret) move_cursor(buffer, 1, sub(target, caret));
    else if (target < caret) move_cursor(buffer, 0, sub(caret, target));
    invoke(text, 8);
}

void __fastcall scroll_layout_editor_up_006186d0(void* text, void*, std::int32_t rows) {
    if (!top_line(text)->prev) return;
    auto* buffer = gap(text);
    const auto caret = cursor_index(buffer);
    const auto x = cursor_x_00617710(caret_line(text), caret);
    bool moved_caret = false;
    for (I i = 0; i < rows; ++i) {
        auto* prev = top_line(text)->prev;
        if (!prev) break;
        const auto page = page_lines(text);
        top_line(text) = prev;
        const auto visible = visible_lines(text);
        if (visible >= page) {
            auto* bottom = bottom_line(text);
            if (caret_line(text) == bottom) {
                caret_line(text) = bottom->prev;
                moved_caret = true;
            }
            bottom_line(text) = bottom->prev;
        } else {
            visible_lines(text) = add(visible, 1);
        }
    }
    if (moved_caret) move_cursor(buffer, 0, sub(caret, cursor_at_x_006177f0(caret_line(text), x)));
    invoke(text, 8);
}

void __fastcall scroll_layout_editor_down_00618780(void* text, void*, std::int32_t rows) {
    if (!bottom_line(text)->next) return;
    const auto caret = cursor_index(gap(text));
    const auto x = cursor_x_00617710(caret_line(text), caret);
    bool moved_caret = false;
    for (I i = 0; i < rows; ++i) {
        auto* next = bottom_line(text)->next;
        if (!next) break;
        auto* top = top_line(text);
        if (caret_line(text) == top) {
            caret_line(text) = top->next;
            moved_caret = true;
        }
        top_line(text) = top->next;
        bottom_line(text) = next;
    }
    if (moved_caret) {
        const auto target = cursor_at_x_006177f0(caret_line(text), x);
        move_cursor(gap(text), 1, sub(target, caret));
    }
    invoke(text, 8);
}

// Stock 00618910 rewrites the original stack home then tail-dispatches.
// Keep the ABI shape for existing 006190F0 and 006188F0 bridges.
__declspec(naked) void __fastcall move_layout_editor_top_line_00618910(void*, void*, std::int32_t) {
    __asm {
        mov eax, [esp + 4]
        test eax, eax
        jle backward
        mov [esp + 4], eax
        jmp scroll_layout_editor_down_00618780
    backward:
        neg eax
        mov [esp + 4], eax
        jmp scroll_layout_editor_up_006186d0
    }
}

void* const layout_editor_text_table_006fa780[26] = {
    reinterpret_cast<void*>(view_resource_ready_005fc800),
    reinterpret_cast<void*>(destroy_layout_editor_text_00619560),
    reinterpret_cast<void*>(invalidate_view_resource_006150b0),
    reinterpret_cast<void*>(set_view_resource_order_006151b0),
    reinterpret_cast<void*>(view_resource_order_005fc7d0),
    reinterpret_cast<void*>(hide_view_resource_006151e0),
    reinterpret_cast<void*>(show_view_resource_00615200),
    reinterpret_cast<void*>(move_view_resource_006150d0),
    reinterpret_cast<void*>(view_resource_notify_005fc7e0),
    reinterpret_cast<void*>(resize_view_resource_00615140),
    reinterpret_cast<void*>(view_resource_live_005fc7f0),
    reinterpret_cast<void*>(view_resource_entry_11_005fc820),
    reinterpret_cast<void*>(view_resource_entry_12_005fc810),
    reinterpret_cast<void*>(view_resource_entry_13_005fc830),
    reinterpret_cast<void*>(view_resource_entry_14_005fc850),
    reinterpret_cast<void*>(view_resource_entry_15_005fc840),
    reinterpret_cast<void*>(view_resource_entry_16_005fc860),
    reinterpret_cast<void*>(view_resource_entry_17_005fc870),
    reinterpret_cast<void*>(view_resource_entry_18_005fc880),
    reinterpret_cast<void*>(view_resource_entry_19_005fc890),
    reinterpret_cast<void*>(view_resource_entry_20_005fc8a0),
    reinterpret_cast<void*>(draw_layout_editor_text_006180d0),
    reinterpret_cast<void*>(view_resource_contains_005fc8b0),
    reinterpret_cast<void*>(attach_view_resource_registry_00615220),
    reinterpret_cast<void*>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void*>(view_resource_entry_25_005fc900),
};
static_assert(sizeof(layout_editor_text_table_006fa780) == 0x68);
}
