// SierraUp WONAPI::TextArea, TextLine, TextSegment and TextSegmentPiece.
namespace {

struct TextAreaRow;
struct TextAreaSegment {
    NativeMethod const* table;
    LONG references;
    TextAreaRow* row; // Borrowed from the row deque.
    LONG begin, end, width, height, ascent, x, y;
    BYTE lineEnd;
};
struct TextAreaText {
    TextAreaSegment segment;
    Ref text;
    DWORD color;
    Ref font;
};
struct TextAreaPiece {
    TextAreaSegment segment;
    TextAreaSegment* whole; // Borrowed from the source list, not another owner.
    LONG first, last;
};
struct TextAreaSegmentNode {
    TextAreaSegmentNode *next, *previous;
    TextAreaSegment* segment;
};
struct TextAreaRow {
    NativeMethod const* table;
    LONG references;
    LONG x, y, width, height, ascent, descent;
    UpdaterList<TextAreaSegmentNode> segments;
};
struct TextAreaRows {
    BYTE allocator;
    TextAreaRow*** blocks;
    DWORD blockCount, first, count;
};
struct TextAreaSelectionColors { DWORD background, foreground, mode; };
using TextAreaIndex = ResourceIndexTree<Ref, DWORD>;
struct TextAreaStorage {
    alignas(4) std::byte scrollArea[0x11c];
    UpdaterList<TextAreaSegmentNode> sources;
    TextAreaRows rows;
    DWORD firstVisible;
    LONG maxCharacters, maxLines, lineCount;
    TextAreaSegment *hoverLink, *hitCache;
    Ref activeLink;
    BYTE selecting, anchorOnRight;
    LONG selectionStart, selectionEnd;
    TextAreaRow* searchRow;
    DWORD options;
    Ref font, linkFont;
    DWORD textColor, linkColor;
    TextAreaSelectionColors selection;
    LONG indent, alignment;
    TextAreaIndex index;
};
static_assert(sizeof(TextAreaSegment) == 0x2c && offsetof(TextAreaSegment, lineEnd) == 0x28 &&
              offsetof(TextAreaSegment, width) == 0x14 && offsetof(TextAreaSegment, x) == 0x20 &&
              sizeof(TextAreaText) == 0x38 && offsetof(TextAreaText, font) == 0x34 &&
              sizeof(TextAreaPiece) == 0x38 && offsetof(TextAreaPiece, whole) == 0x2c &&
              sizeof(TextAreaSegmentNode) == 0xc && sizeof(TextAreaRow) == 0x2c &&
              offsetof(TextAreaRow, y) == 0xc && offsetof(TextAreaRow, segments) == 0x20 &&
              sizeof(TextAreaRows) == 0x14 && sizeof(TextAreaIndex::Node) == 0x18 &&
              sizeof(TextAreaStorage) == 0x1a4 && offsetof(TextAreaStorage, sources) == 0x11c &&
              offsetof(TextAreaStorage, rows) == 0x128 && offsetof(TextAreaStorage, firstVisible) == 0x13c &&
              offsetof(TextAreaStorage, hoverLink) == 0x14c && offsetof(TextAreaStorage, activeLink) == 0x154 &&
              offsetof(TextAreaStorage, selectionStart) == 0x15c && offsetof(TextAreaStorage, searchRow) == 0x164 &&
              offsetof(TextAreaStorage, font) == 0x16c && offsetof(TextAreaStorage, selection) == 0x17c &&
              offsetof(TextAreaStorage, index) == 0x190);

extern NativeMethod const text_area_vtable_004a8bc8[48];
extern NativeMethod const text_area_row_vtable_004a8bc0[1];
extern NativeMethod const text_area_text_vtable_004a8b50[13];
extern NativeMethod const text_area_piece_vtable_004a8b88[13];

constexpr DWORD TextAreaWrap = 0x01;
constexpr DWORD TextAreaSelect = 0x02;
constexpr DWORD TextAreaFollowEnd = 0x04;
constexpr DWORD TextAreaPartialLastRow = 0x08;
constexpr DWORD TextAreaSnapRows = 0x10;
constexpr DWORD textAreaRowsPerBlock = 0x400;
using TextAreaMetric = LONG (__thiscall*)(Ref);
using TextAreaMeasure = LONG (__thiscall*)(Ref, const Ref*, WORD, WORD);
using TextAreaCharWidth = LONG (__thiscall*)(Ref, UINT);
using TextAreaSelectAt = void (__thiscall*)(Ref, LONG, LONG, BYTE);
using TextAreaLinkState = BYTE (__thiscall*)(TextAreaSegment*);
using TextAreaLinkText = const Ref* (__thiscall*)(TextAreaSegment*);
using TextAreaGetWhole = TextAreaSegment* (__thiscall*)(TextAreaSegment*);

TextAreaStorage& text_area_state(Ref view) { return field<TextAreaStorage, 0>(view); }
ScrollGeometry& text_area_geometry(Ref view) { return field<ScrollGeometry, 0xa8>(view); }

void notify_text_area_scroll(Ref view) { method<ScrollChange, 0xb0>(view)(view, 0); }
void invalidate_text_area(Ref view) { method<Method, 0x60>(view)(view); }

TextAreaRow*& text_area_row_slot(const TextAreaRows& rows, DWORD offset) {
    DWORD block = offset / textAreaRowsPerBlock;
    if (block >= rows.blockCount) block -= rows.blockCount;
    return rows.blocks[block][offset % textAreaRowsPerBlock];
}
TextAreaRow& text_area_row(const TextAreaRows& rows, DWORD index) {
    return *text_area_row_slot(rows, rows.first + index);
}

// 004176E0 / 00416D70: keep 1024 row owners per block. Map growth relocates
// block pointers only; the text lines and the segments' borrowed row pointers stay put.
void push_text_area_row(TextAreaRows& rows, TextAreaRow* row) {
    const DWORD end = rows.first + rows.count;
    if (end % textAreaRowsPerBlock == 0 &&
        (rows.count + textAreaRowsPerBlock) / textAreaRowsPerBlock >= rows.blockCount) {
        constexpr DWORD maxBlocks = 0xfffff;
        if (rows.blockCount == maxBlocks) throw std::length_error("deque<T> too long");
        const auto suggested = (std::max)(DWORD{8}, rows.blockCount / 2);
        const DWORD extra = suggested <= maxBlocks - rows.blockCount ? suggested : 1;
        const auto count = rows.blockCount + extra;
        auto** const blocks = static_cast<TextAreaRow***>(cpp_allocate_0048c65e(count * sizeof(*rows.blocks)));
        const auto firstBlock = rows.first / textAreaRowsPerBlock;
        const auto tail = rows.blockCount - firstBlock;
        const auto wrapped = (std::min)(firstBlock, extra);
        const auto head = firstBlock - wrapped;
        if (tail) std::memcpy(blocks + firstBlock, rows.blocks + firstBlock, tail * sizeof(*blocks));
        if (wrapped) std::memcpy(blocks + rows.blockCount, rows.blocks, wrapped * sizeof(*blocks));
        if (head) std::memcpy(blocks, rows.blocks + wrapped, head * sizeof(*blocks));
        if (wrapped) std::memset(blocks + head, 0, wrapped * sizeof(*blocks));
        if (extra != wrapped)
            std::memset(blocks + rows.blockCount + wrapped, 0, (extra - wrapped) * sizeof(*blocks));
        crt_free_0048f17d(rows.blocks);
        rows.blocks = blocks;
        rows.blockCount = count;
    }
    auto block = end / textAreaRowsPerBlock;
    if (block >= rows.blockCount) block -= rows.blockCount;
    if (!rows.blocks[block])
        rows.blocks[block] = static_cast<TextAreaRow**>(cpp_allocate_0048c65e(textAreaRowsPerBlock * sizeof(TextAreaRow*)));
    text_area_row_slot(rows, end) = retain(row);
    ++rows.count;
}

void pop_text_area_row(TextAreaRows& rows, bool front) {
    release(text_area_row_slot(rows, front ? rows.first : rows.first + rows.count - 1));
    if (!--rows.count) rows.first = 0;
    else if (front && ++rows.first == rows.blockCount * textAreaRowsPerBlock) rows.first = 0;
}

void clear_text_area_rows(TextAreaRows& rows) {
    while (rows.count) pop_text_area_row(rows, false);
    for (auto count = rows.blockCount; count; --count) crt_free_0048f17d(rows.blocks[count - 1]);
    crt_free_0048f17d(rows.blocks);
    rows.blocks = nullptr;
    rows.blockCount = 0;
}

void append_text_area_node(UpdaterList<TextAreaSegmentNode>& list, TextAreaSegment* segment) {
    auto* const head = list.head;
    auto* const previous = head->previous;
    auto* const node = ::new (cpp_allocate_0048c65e(sizeof(TextAreaSegmentNode))) TextAreaSegmentNode{
        head, previous, retain(segment)};
    previous->next = head->previous = node;
    ++list.count;
}

void clear_text_area_nodes(UpdaterList<TextAreaSegmentNode>& list) {
    clear_updater_list(list, [](TextAreaSegmentNode& node) { release(node.segment); });
}

// 004148A0 / 00414940: every line, including the search key, owns its list.
TextAreaRow* construct_text_area_row_004148a0(void* storage) {
    auto* const row = ::new (storage) TextAreaRow{};
    construct_updater_list(row->segments, 0);
    row->table = text_area_row_vtable_004a8bc0;
    return row;
}

TextAreaRow* __fastcall delete_text_area_row_00414920(TextAreaRow* row, void*, unsigned flags) {
    clear_text_area_nodes(row->segments);
    free_updater_list_head(row->segments);
    row->table = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(row);
    return row;
}

NativeMethod const text_area_row_vtable_004a8bc0[1]{reinterpret_cast<NativeMethod>(delete_text_area_row_00414920)};

TextAreaRow& add_text_area_row_00415690(Ref view, LONG height, LONG ascent) {
    auto& rows = text_area_state(view).rows;
    auto* const row = retain(allocate_view(sizeof(TextAreaRow), construct_text_area_row_004148a0));
    UpdaterCleanup owner{[&] { release(row); }};
    row->height = height;
    row->ascent = ascent;
    if (rows.count) {
        const auto& previous = text_area_row(rows, rows.count - 1);
        row->y = add_text_width(previous.y, previous.height);
    }
    push_text_area_row(rows, row);
    auto& geometry = text_area_geometry(view);
    geometry.contentHeight = add_text_width(geometry.contentHeight, height);
    return *row;
}

// 00415460 / 00415650: align mixed ascents on each row, then place the row.
void put_text_area_segment_00415460(Ref view, TextAreaSegment* segment) {
    auto& area = text_area_state(view);
    auto& row = text_area_row(area.rows, area.rows.count - 1);
    const auto previousAscent = row.ascent;
    row.ascent = (std::max)(row.ascent, segment->ascent);
    row.descent = (std::max)(row.descent, subtract_text_width(segment->height, segment->ascent));
    const auto height = (std::max)((std::max)(row.height, segment->height), add_text_width(row.ascent, row.descent));
    auto& geometry = text_area_geometry(view);
    const bool heightChanged = height != row.height;
    if (heightChanged) {
        geometry.contentHeight = add_text_width(geometry.contentHeight, subtract_text_width(height, row.height));
        row.height = height;
    }
    if (row.ascent != previousAscent || heightChanged) {
        for (auto* node = row.segments.head->next; node != row.segments.head; node = node->next)
            node->segment->y = subtract_text_width(row.ascent, node->segment->ascent);
    }
    segment->x = row.width;
    segment->y = subtract_text_width(row.ascent, segment->ascent);
    segment->row = &row;
    append_text_area_node(row.segments, segment);
    row.width = add_text_width(row.width, segment->width);
    const auto spare = subtract_text_width(geometry.viewWidth, row.width);
    row.x = (std::max)(0L, area.alignment == 1 ? spare / 2 : area.alignment == 2 ? spare : 0L);
}

TextAreaText& text_area_text(TextAreaSegment* segment) { return *reinterpret_cast<TextAreaText*>(segment); }
TextAreaPiece& text_area_piece(TextAreaSegment* segment) { return *reinterpret_cast<TextAreaPiece*>(segment); }

Ref make_text_area_slice(const WideText& source, WORD first, WORD count) {
    return allocate_text([&](void* storage) {
        auto& text = begin_wide_text(storage);
        reserve_new_wide_text(text, count);
        if (count) std::memcpy(text.units, source.units + first, count * sizeof(wchar_t));
        text.units[count] = 0;
        text.length = count;
        return reinterpret_cast<Ref>(&text);
    });
}

LONG measure_text_area_span(const TextAreaText& text, LONG first, LONG count) {
    return method<TextAreaMeasure, 0xc>(text.font)(text.font, &text.text,
                                                   static_cast<WORD>(first), static_cast<WORD>(count));
}

TextAreaSegment* construct_text_area_text_00414000(void* storage) {
    auto* const text = ::new (storage) TextAreaText{};
    text->text = retain(get_command_seed()); // 0041C6D0
    text->segment.table = text_area_text_vtable_004a8b50;
    return &text->segment;
}

TextAreaSegment* __fastcall delete_text_area_text_00414080(TextAreaSegment* segment, void*, unsigned flags) {
    auto& text = text_area_text(segment);
    UpdaterCleanup allocation{[&] {
        segment->table = ref_base_vtable_004a7548;
        if (flags & 1u) crt_free_0048f17d(segment);
    }};
    UpdaterCleanup payload{[&] { release(text.text); }};
    release(text.font);
    return segment;
}

TextAreaSegment* __fastcall delete_text_area_piece_00401f20(TextAreaSegment* piece, void*, unsigned flags) {
    piece->table = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(piece);
    return piece;
}

LONG __fastcall text_area_segment_length_00414070(TextAreaSegment* segment, void*) {
    return field<WORD, 0xc>(text_area_text(segment).text);
}
void __fastcall measure_text_area_segment_00414130(TextAreaSegment* segment, void*) {
    const auto& text = text_area_text(segment);
    segment->width = measure_text_area_span(text, 0, text_area_segment_length_00414070(segment, nullptr));
    segment->height = method<TextAreaMetric, 0x14>(text.font)(text.font);
    segment->ascent = method<TextAreaMetric, 0x18>(text.font)(text.font);
}

// 004147C0: a piece keeps no extra text or font ownership.
void add_text_area_piece_004147c0(Ref view, TextAreaSegment* segment, LONG first, LONG last, LONG width) {
    auto* const piece = ::new (cpp_allocate_0048c65e(sizeof(TextAreaPiece))) TextAreaPiece{};
    piece->segment.table = text_area_piece_vtable_004a8b88;
    piece->segment.width = width;
    piece->segment.height = segment->height;
    piece->segment.ascent = segment->ascent;
    piece->whole = segment;
    piece->first = first;
    piece->last = last;
    retain(&piece->segment);
    UpdaterCleanup owner{[&] { release(&piece->segment); }};
    put_text_area_segment_00415460(view, &piece->segment);
}

void __fastcall wrap_text_area_segment_00414370(TextAreaSegment* segment, void*, Ref view, TextAreaRow* row) {
    const auto& area = text_area_state(view);
    const auto& text = text_area_text(segment);
    const auto& units = *reinterpret_cast<const WideText*>(text.text);
    const auto charWidth = method<TextAreaCharWidth, 0x10>(text.font);
    const auto viewWidth = text_area_geometry(view).viewWidth;
    segment->row = nullptr;
    for (LONG first = 0; first < units.length;) {
        LONG lastSpace = first - 1;
        LONG width = row->width;
        LONG spaceWidth = width;
        LONG cursor = first;
        while (cursor < units.length) {
            const auto ch = units.units[cursor];
            width = add_text_width(width, charWidth(text.font, ch));
            if (ch == L' ') {
                lastSpace = cursor;
                spaceWidth = width;
            }
            if (viewWidth < width) break;
            ++cursor;
        }
        bool splitWord = false;
        if (lastSpace < first) {
            if (width < viewWidth) lastSpace = units.length;
            else if (!row->segments.count) {
                lastSpace = cursor == first ? cursor + 1 : cursor;
                spaceWidth = viewWidth;
                splitWord = true;
            } else {
                cursor = 0;
            }
        }
        if (lastSpace >= first) {
            if (lastSpace != first) {
                add_text_area_piece_004147c0(view, segment, first, lastSpace, spaceWidth);
                if (!segment->row) segment->row = row;
            }
            cursor = splitWord ? lastSpace : lastSpace + 1;
        }
        if (cursor >= units.length) break;
        row = &add_text_area_row_00415690(view, segment->height, segment->ascent);
        if (!area.alignment) row->width = area.indent;
        const auto remaining = measure_text_area_span(text, cursor, units.length - cursor);
        if (remaining <= subtract_text_width(viewWidth, row->width)) {
            add_text_area_piece_004147c0(view, segment, cursor, units.length, remaining);
            if (!segment->row) segment->row = row;
            break;
        }
        first = cursor;
    }
}

// 00414730 uses per-unit widths and rounds at half the last traversed glyph.
LONG text_area_character_at_00414730(TextAreaText& text, LONG x, LONG first, LONG last) {
    const auto& units = *reinterpret_cast<const WideText*>(text.text);
    const auto charWidth = method<TextAreaCharWidth, 0x10>(text.font);
    LONG width = 0, advance = 0;
    while (first < last && width < x) {
        advance = charWidth(text.font, units.units[first++]);
        width = add_text_width(width, advance);
    }
    if (x >= 0 && x < subtract_text_width(width, advance / 2)) --first;
    return add_text_width(text.segment.begin, first);
}

LONG __fastcall text_area_character_at_00414790(TextAreaSegment* segment, void*, LONG x) {
    return text_area_character_at_00414730(text_area_text(segment), subtract_text_width(x, segment->x),
                                           0, text_area_segment_length_00414070(segment, nullptr));
}
LONG __fastcall text_area_piece_character_at_00414880(TextAreaSegment* segment, void*, LONG x) {
    const auto& piece = text_area_piece(segment);
    return text_area_character_at_00414730(text_area_text(piece.whole), subtract_text_width(x, segment->x),
                                           piece.first, piece.last);
}

void paint_text_area_span_004145c0(const TextAreaText& text, ImageGraphics* graphics, Ref view,
                                    LONG first, LONG last, LONG x, LONG y, LONG rowHeight) {
    const auto& area = text_area_state(view);
    const LONG start = (std::max)(first, subtract_text_width(area.selectionStart, text.segment.begin));
    const LONG finish = (std::min)(last, subtract_text_width(area.selectionEnd, text.segment.begin));
    set_button_paint_color(graphics, text.color);
    if (graphics->font != text.font) {
        assign_reference(graphics->font, text.font);
        method<void (__thiscall*)(Ref, ImageDisplay*), 4>(text.font)(text.font, graphics->display);
    }
    const auto draw = [&](LONG offset, LONG count, LONG drawX) {
        using Draw = void (__thiscall*)(Ref, ImageDisplay*, const Ref*, WORD, WORD, LONG, LONG);
        method<Draw, 8>(text.font)(text.font, graphics->display, &text.text,
            static_cast<WORD>(offset), static_cast<WORD>(count), add_text_width(drawX, graphics->x),
            add_text_width(y, graphics->y));
    };
    if (start != first || finish != last) draw(first, last - first, x);
    if (finish <= start) return;
    const LONG selectedX = add_text_width(x, measure_text_area_span(text, first, start - first));
    const LONG selectedWidth = measure_text_area_span(text, start, finish - start);
    set_button_paint_color(graphics, area.selection.background);
    fill_scroll_rect(graphics, selectedX, 0, selectedWidth, rowHeight);
    const auto& colors = area.selection;
    set_button_paint_color(graphics, colors.mode == 0 ? text.color : colors.mode == 1 ? text.color ^ 0xffffffu :
                                      colors.mode == 2 ? colors.foreground : 0xffffffu);
    draw(start, finish - start, selectedX);
}

void __fastcall paint_text_area_segment_00414700(TextAreaSegment* segment, void*, ImageGraphics* graphics, Ref view) {
    paint_text_area_span_004145c0(text_area_text(segment), graphics, view, 0,
        text_area_segment_length_00414070(segment, nullptr), segment->x, segment->y, segment->row->height);
}
void __fastcall paint_text_area_piece_00414850(TextAreaSegment* segment, void*, ImageGraphics* graphics, Ref view) {
    const auto& piece = text_area_piece(segment);
    paint_text_area_span_004145c0(text_area_text(piece.whole), graphics, view, piece.first, piece.last,
                                   segment->x, segment->y, segment->row->height);
}

// 00414170 copies original segments, not display pieces or soft-wrap spaces.
void append_text_area_copy_units(Ref& output, const wchar_t* units, unsigned count) {
    detach_shared_text(output);
    auto& text = *reinterpret_cast<WideText*>(output);
    const auto oldLength = text.length;
    reserve_wide_text(text, oldLength + count);
    std::memcpy(text.units + oldLength, units, count * sizeof(wchar_t));
    text.length = static_cast<WORD>(oldLength + count);
    text.units[text.length] = 0;
}
void __fastcall copy_text_area_segment_00414170(TextAreaSegment* segment, void*, Ref view, Ref* output) {
    const auto& area = text_area_state(view);
    const auto first = (std::max)(segment->begin, area.selectionStart);
    const auto last = (std::min)(segment->end, area.selectionEnd);
    if (last <= first) return;
    const auto& units = *reinterpret_cast<const WideText*>(text_area_text(segment).text);
    append_text_area_copy_units(*output, units.units + first - segment->begin, last - first);
    if (segment->lineEnd && segment->end < area.selectionEnd)
        append_text_area_copy_units(*output, L"\r\n", 2);
}

// Native non-link slots (0043FFE0 / 00402370 / 00413E40 / 00413E50).
BYTE __fastcall text_area_not_a_link_0043ffe0(TextAreaSegment*, void*) { return 0; }
void __fastcall text_area_segment_noop_00402370(TextAreaSegment*, void*) {}
const Ref* __fastcall text_area_empty_link_text_00413e40(TextAreaSegment*, void*) {
    return &seed_reference_004c8968;
}
TextAreaSegment* __fastcall text_area_whole_00413e50(TextAreaSegment* segment, void*) { return segment; }
TextAreaSegment* __fastcall text_area_piece_whole_00414840(TextAreaSegment* segment, void*) {
    return text_area_piece(segment).whole;
}
LONG __fastcall text_area_unit_length_00413e00(TextAreaSegment*, void*) { return 1; }

// 00413E60 is the segment-base wrap fallback, inherited by a piece.
void __fastcall wrap_text_area_piece_00413e60(TextAreaSegment* segment, void*, Ref view, TextAreaRow* row) {
    if (row->segments.count) row = &add_text_area_row_00415690(view, 0, 0);
    row->width = text_area_state(view).indent;
    put_text_area_segment_00415460(view, segment);
}
// A piece's source-list copy slot is the base hard-break-only path (00413EA0).
void __fastcall copy_text_area_piece_00413ea0(TextAreaSegment* segment, void*, Ref view, Ref* output) {
    const auto& area = text_area_state(view);
    if (segment->lineEnd && area.selectionStart <= segment->begin && segment->end < area.selectionEnd)
        append_text_area_copy_units(*output, L"\r\n", 2);
}
BYTE __fastcall text_area_piece_is_link_00414800(TextAreaSegment* segment, void*) {
    auto* const whole = text_area_piece(segment).whole;
    return method<TextAreaLinkState, 0x20>(whole)(whole);
}
void __fastcall text_area_piece_press_00414810(TextAreaSegment* segment, void*) {
    auto* const whole = text_area_piece(segment).whole;
    method<void (__thiscall*)(TextAreaSegment*), 0x24>(whole)(whole);
}
BYTE __fastcall text_area_piece_release_00414820(TextAreaSegment* segment, void*) {
    auto* const whole = text_area_piece(segment).whole;
    return method<TextAreaLinkState, 0x28>(whole)(whole);
}
const Ref* __fastcall text_area_piece_link_text_00414830(TextAreaSegment* segment, void*) {
    auto* const whole = text_area_piece(segment).whole;
    return method<TextAreaLinkText, 0x2c>(whole)(whole);
}

NativeMethod const text_area_text_vtable_004a8b50[13]{
    reinterpret_cast<NativeMethod>(delete_text_area_text_00414080),
    reinterpret_cast<NativeMethod>(text_area_segment_length_00414070),
    reinterpret_cast<NativeMethod>(measure_text_area_segment_00414130),
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0), // 00401EE0: RET 4
    reinterpret_cast<NativeMethod>(copy_text_area_segment_00414170),
    reinterpret_cast<NativeMethod>(paint_text_area_segment_00414700),
    reinterpret_cast<NativeMethod>(text_area_character_at_00414790),
    reinterpret_cast<NativeMethod>(wrap_text_area_segment_00414370),
    reinterpret_cast<NativeMethod>(text_area_not_a_link_0043ffe0),
    reinterpret_cast<NativeMethod>(text_area_segment_noop_00402370),
    reinterpret_cast<NativeMethod>(text_area_not_a_link_0043ffe0),
    reinterpret_cast<NativeMethod>(text_area_empty_link_text_00413e40),
    reinterpret_cast<NativeMethod>(text_area_whole_00413e50),
};
NativeMethod const text_area_piece_vtable_004a8b88[13]{
    reinterpret_cast<NativeMethod>(delete_text_area_piece_00401f20),
    reinterpret_cast<NativeMethod>(text_area_unit_length_00413e00),
    reinterpret_cast<NativeMethod>(text_area_segment_noop_00402370),
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0),
    reinterpret_cast<NativeMethod>(copy_text_area_piece_00413ea0),
    reinterpret_cast<NativeMethod>(paint_text_area_piece_00414850),
    reinterpret_cast<NativeMethod>(text_area_piece_character_at_00414880),
    reinterpret_cast<NativeMethod>(wrap_text_area_piece_00413e60),
    reinterpret_cast<NativeMethod>(text_area_piece_is_link_00414800),
    reinterpret_cast<NativeMethod>(text_area_piece_press_00414810),
    reinterpret_cast<NativeMethod>(text_area_piece_release_00414820),
    reinterpret_cast<NativeMethod>(text_area_piece_link_text_00414830),
    reinterpret_cast<NativeMethod>(text_area_piece_whole_00414840),
};

// 004157B0: logical hard breaks get a fresh zero-height row. The next
// segment (including an empty text segment) supplies its actual height.
void place_text_area_source_004157b0(Ref view, TextAreaSegment* segment) {
    auto& area = text_area_state(view);
    auto& geometry = text_area_geometry(view);
    if (!area.rows.count) add_text_area_row_00415690(view, 0, 0);
    auto& row = text_area_row(area.rows, area.rows.count - 1);
    segment->row = &row;
    method<void (__thiscall*)(TextAreaSegment*, Ref), 0xc>(segment)(segment, view);
    if ((area.options & TextAreaWrap) && geometry.viewWidth < add_text_width(row.width, segment->width)) {
        using Wrap = void (__thiscall*)(TextAreaSegment*, Ref, TextAreaRow*);
        method<Wrap, 0x1c>(segment)(segment, view, &row);
    } else {
        put_text_area_segment_00415460(view, segment);
        if (!(area.options & TextAreaWrap))
            geometry.contentWidth = (std::max)(geometry.contentWidth, row.width);
    }
    if (segment->lineEnd) {
        ++area.lineCount;
        add_text_area_row_00415690(view, 0, 0);
    }
}

bool text_area_row_visible_00415f20(Ref view, const TextAreaRow& row) {
    const auto& geometry = text_area_geometry(view);
    const auto bottom = add_text_width(row.y, row.height);
    return bottom >= geometry.y &&
           ((text_area_state(view).options & TextAreaPartialLastRow) ? row.y : bottom) <=
               add_text_width(geometry.y, geometry.viewHeight);
}

bool text_area_follow_end_00415890(Ref view) {
    const auto& area = text_area_state(view);
    if (!(area.options & TextAreaFollowEnd) || !area.rows.count) return false;
    auto last = area.rows.count - 1;
    if (last && !text_area_row(area.rows, last).height) --last;
    return text_area_row_visible_00415f20(view, text_area_row(area.rows, last));
}

// 00416050 / 0041A3A0: lower_bound of the row top, then step back only
// when the exact top was not found. This matters at zero-height rows.
DWORD find_text_area_row_00416050(TextAreaStorage& area, LONG y) {
    area.searchRow->y = y;
    DWORD first = 0, count = area.rows.count;
    while (count) {
        const auto half = count / 2;
        const auto midpoint = first + half;
        if (text_area_row(area.rows, midpoint).y < y) {
            first = midpoint + 1;
            count -= half + 1;
        } else count = half;
    }
    if (first && (first == area.rows.count || text_area_row(area.rows, first).y > y)) --first;
    return first;
}

void __fastcall scroll_text_area_004152f0(Ref view, void*, DWORD change) {
    auto& area = text_area_state(view);
    auto& geometry = text_area_geometry(view);
    const bool snap = (area.options & TextAreaSnapRows) != 0;
    auto& padding = field<LONG, 0x108>(view);
    padding = 0;
    if (snap && geometry.viewHeight < geometry.contentHeight) {
        const auto limit = subtract_text_width(geometry.contentHeight, geometry.viewHeight);
        const auto index = find_text_area_row_00416050(area, limit);
        if (index < area.rows.count) {
            const auto& row = text_area_row(area.rows, index);
            padding = (std::max)(0L, subtract_text_width(add_text_width(row.y, row.height), limit));
        }
    }
    apply_scroll_position_004127d0(view, nullptr, change);
    area.firstVisible = find_text_area_row_00416050(area, geometry.y); // 004160F0
    if (snap && area.firstVisible < area.rows.count) {
        const auto& row = text_area_row(area.rows, area.firstVisible);
        geometry.y = row.y;
        field<LONG, 0x110>(view) = row.height;
        if (area.firstVisible)
            field<LONG, 0x10c>(view) = text_area_row(area.rows, area.firstVisible - 1).height;
        apply_scroll_position_004127d0(view, nullptr, 1);
    }
}

void __fastcall paint_text_area_rows_00415f70(Ref view, void*, ImageGraphics* graphics) {
    const auto& area = text_area_state(view);
    using Paint = void (__thiscall*)(TextAreaSegment*, ImageGraphics*, Ref);
    for (auto index = area.firstVisible; index < area.rows.count; ++index) {
        const auto& row = text_area_row(area.rows, index);
        if (!text_area_row_visible_00415f20(view, row)) break;
        translate_container_graphics(graphics, row.x, row.y);
        for (auto* node = row.segments.head->next; node != row.segments.head; node = node->next) {
            auto* const segment = node->segment;
            method<Paint, 0x14>(segment)(segment, graphics, view);
        }
        translate_container_graphics(graphics, 0u - static_cast<DWORD>(row.x), 0u - static_cast<DWORD>(row.y));
    }
}

// The native auxiliary tree owns the reference at node +0C. The ordinary
// TextSegment insertion path does not populate it; clear still walks owners.
void clear_text_area_index_branch(TextAreaIndex::Node* node, const TextAreaIndex::Node* nil) {
    while (node != nil) {
        clear_text_area_index_branch(node->right, nil);
        auto* const left = node->left;
        release(node->key);
        crt_free_0048f17d(node);
        node = left;
    }
}
void clear_text_area_index(TextAreaIndex& index) {
    clear_text_area_index_branch(index.header->parent, index.nil);
    index.header->parent = index.nil;
    index.header->left = index.header->right = index.header;
    index.count = 0;
}
void destroy_text_area_index(TextAreaIndex& index) {
    if (index.header) clear_text_area_index(index);
    crt_free_0048f17d(index.header);
    crt_free_0048f17d(index.nil);
}

// 00415040 distinguishes a model reset from just discarding display rows.
void clear_text_area_00415040(Ref view, BYTE keepSources) {
    auto& area = text_area_state(view);
    auto& geometry = text_area_geometry(view);
    clear_text_area_rows(area.rows);
    clear_text_area_index(area.index);
    if (!keepSources) {
        clear_text_area_nodes(area.sources);
        area.selecting = area.anchorOnRight = 0;
        area.selectionStart = area.selectionEnd = 0;
        geometry.x = geometry.y = geometry.contentWidth = geometry.contentHeight = 0;
        notify_text_area_scroll(view);
    }
    area.lineCount = 0;
    area.firstVisible = 0;
    geometry.contentWidth = geometry.contentHeight = 0;
    area.hoverLink = area.hitCache = nullptr;
}

void __fastcall resize_text_area_00415250(Ref view, void*) {
    auto& area = text_area_state(view);
    auto& geometry = text_area_geometry(view);
    const LONG oldWidth = geometry.viewWidth;
    resize_scroll_area_004128e0(view, nullptr);
    const bool followEnd = text_area_follow_end_00415890(view);
    if ((area.options & TextAreaWrap) && area.sources.count && geometry.viewWidth != oldWidth) {
        clear_text_area_00415040(view, 1);
        for (auto* node = area.sources.head->next; node != area.sources.head; node = node->next)
            place_text_area_source_004157b0(view, node->segment);
    }
    if (followEnd) geometry.y = add_text_width(subtract_text_width(field<LONG, 0x108>(view), geometry.viewHeight),
                                               geometry.contentHeight);
    notify_text_area_scroll(view);
}

// 00415AA0: normalize the surviving physical rows and logical text ranges
// independently after prefix pruning. Only the latter moves selection indices.
void rebase_text_area_00415aa0(Ref view) {
    auto& area = text_area_state(view);
    auto& geometry = text_area_geometry(view);
    geometry.contentWidth = geometry.contentHeight = area.lineCount = 0;
    if (!area.rows.count || !area.sources.count) return;
    const auto origin = text_area_row(area.rows, 0).y;
    for (DWORD i = 0; i != area.rows.count; ++i) {
        auto& row = text_area_row(area.rows, i);
        row.y = subtract_text_width(row.y, origin);
        geometry.contentWidth = (std::max)(geometry.contentWidth, row.width);
        geometry.contentHeight = add_text_width(geometry.contentHeight, row.height);
    }
    auto* const head = area.sources.head;
    const auto first = head->next->segment->begin;
    for (auto* node = head->next; node != head; node = node->next) {
        auto* const segment = node->segment;
        segment->begin = subtract_text_width(segment->begin, first);
        segment->end = subtract_text_width(segment->end, first);
        if (segment->lineEnd) ++area.lineCount;
    }
    area.selectionStart = (std::max)(0L, subtract_text_width(area.selectionStart, first));
    area.selectionEnd = (std::max)(0L, subtract_text_width(area.selectionEnd, first));
    geometry.y = subtract_text_width(geometry.y, origin);
}

TextAreaSegment* text_area_source(TextAreaSegment* display) {
    return method<TextAreaGetWhole, 0x30>(display)(display);
}
void prune_text_area_00415bf0(Ref view, TextAreaSegment* cutoff) {
    auto& area = text_area_state(view);
    area.hitCache = nullptr;
    DWORD drop = 0;
    bool reachedCutoff = false;
    for (; drop != area.rows.count; ++drop) {
        auto& row = text_area_row(area.rows, drop);
        reachedCutoff = reachedCutoff || &row == cutoff->row;
        if (reachedCutoff && row.segments.count &&
            text_area_source(row.segments.head->previous->segment) != cutoff) {
            cutoff->row = &row;
            break;
        }
    }
    const bool keepRows = drop != area.rows.count;
    while (drop--) pop_text_area_row(area.rows, keepRows);
    TextAreaSegment* first = nullptr;
    if (area.rows.count) {
        const auto& row = text_area_row(area.rows, 0);
        if (row.segments.count) first = text_area_source(row.segments.head->next->segment);
    }
    auto* const head = area.sources.head;
    while (head->next != head && head->next->segment != first) {
        auto* const node = head->next;
        if (node->segment == area.hoverLink) area.hoverLink = nullptr;
        head->next = node->next;
        node->next->previous = head;
        release(node->segment);
        crt_free_0048f17d(node);
        --area.sources.count;
    }
    rebase_text_area_00415aa0(view);
    notify_text_area_scroll(view);
}

void limit_text_area_characters_00415e70(Ref view) {
    const auto& area = text_area_state(view);
    if (area.maxCharacters <= 0 || !area.sources.count) return;
    auto* const head = area.sources.head;
    auto* cutoff = head->previous->segment;
    const auto excess = subtract_text_width(cutoff->end, area.maxCharacters);
    if (excess <= 0) return;
    for (auto* node = head->next; node != head; node = node->next) {
        cutoff = node->segment;
        if (add_text_width(cutoff->end, 1) >= excess) break;
    }
    prune_text_area_00415bf0(view, cutoff);
}
void limit_text_area_lines_00415ec0(Ref view) {
    const auto& area = text_area_state(view);
    if (area.maxLines <= 0 || !area.sources.count) return;
    const auto excess = subtract_text_width(area.lineCount, area.maxLines);
    if (excess <= 0) return;
    auto* const head = area.sources.head;
    auto* cutoff = head->previous->segment;
    LONG lines = 0;
    for (auto* node = head->next; node != head; node = node->next) {
        cutoff = node->segment;
        if (cutoff->lineEnd) ++lines;
        if (lines >= excess) break;
    }
    prune_text_area_00415bf0(view, cutoff);
}

void append_text_area_source_00415940(Ref view, TextAreaSegment* segment) {
    auto& area = text_area_state(view);
    if (area.sources.count) segment->begin = area.sources.head->previous->segment->end;
    segment->end = add_text_width(segment->begin,
        method<LONG (__thiscall*)(TextAreaSegment*), 4>(segment)(segment));
    const bool followEnd = text_area_follow_end_00415890(view);
    append_text_area_node(area.sources, segment);
    method<void (__thiscall*)(TextAreaSegment*), 8>(segment)(segment);
    place_text_area_source_004157b0(view, segment);
    limit_text_area_characters_00415e70(view);
    limit_text_area_lines_00415ec0(view);
    if (followEnd) {
        auto& geometry = text_area_geometry(view);
        geometry.y = add_text_width(subtract_text_width(field<LONG, 0x108>(view), geometry.viewHeight),
                                     geometry.contentHeight);
    }
    notify_text_area_scroll(view);
}

void append_colored_text_area_line_00416ae0(Ref view, const Ref* text, DWORD color, BYTE lineEnd) {
    auto* const segment = retain(allocate_view(sizeof(TextAreaText), construct_text_area_text_00414000));
    UpdaterCleanup owner{[&] { release(segment); }};
    auto& payload = text_area_text(segment);
    assign_reference(payload.text, *text);
    payload.color = color;
    assign_reference(payload.font, text_area_state(view).font);
    segment->lineEnd = lineEnd;
    append_text_area_source_00415940(view, segment);
}
void append_text_area_line_00416ac0(Ref view, const Ref* text, BYTE lineEnd) {
    append_colored_text_area_line_00416ae0(view, text, text_area_state(view).textColor, lineEnd);
}

// 00416C00: counted UTF-16; CRLF forms one hard break. A terminal separator
// completes the last segment and does not emit an additional empty segment.
void append_text_area_00416c00(Ref view, const Ref* text, BYTE lineEnd) {
    const auto& source = *reinterpret_cast<const WideText*>(*text);
    for (unsigned first = 0; first < source.length;) {
        unsigned last = first;
        while (last < source.length && source.units[last] != L'\r' && source.units[last] != L'\n') ++last;
        unsigned next = last;
        const bool separated = last != source.length;
        if (separated) {
            ++next;
            if (source.units[last] == L'\r' && next < source.length && source.units[next] == L'\n') ++next;
        }
        ScopedText line{retain(make_text_area_slice(source, static_cast<WORD>(first), static_cast<WORD>(last - first)))};
        append_text_area_line_00416ac0(view, &line.object, separated ? BYTE{1} : lineEnd);
        first = next;
    }
}

// 00416130: use closed intervals for the borrowed hit cache. For a new
// hit use the first piece whose right edge reaches x, or the last piece.
TextAreaSegment* hit_text_area_00416130(Ref view, LONG x, LONG y, bool clamp) {
    auto& area = text_area_state(view);
    const auto& geometry = text_area_geometry(view);
    if (!area.rows.count) return nullptr;
    if (clamp) {
        if (geometry.contentWidth && geometry.contentWidth <= x) x = geometry.contentWidth - 1;
        x = (std::max)(0L, x);
        if (geometry.contentHeight <= y) y = geometry.contentHeight - 1;
        y = (std::max)(0L, y);
    }
    if (auto* const cached = area.hitCache) {
        const auto& row = *cached->row;
        const auto rowX = subtract_text_width(x, row.x);
        if (row.y <= y && y <= add_text_width(row.y, row.height) &&
            cached->x <= rowX && rowX <= add_text_width(cached->x, cached->width)) return cached;
    }
    const auto& row = text_area_row(area.rows, find_text_area_row_00416050(area, y));
    if (!clamp && add_text_width(row.y, row.height) < y) return nullptr;
    const auto rowX = subtract_text_width(x, row.x);
    TextAreaSegment* hit = nullptr;
    for (auto* node = row.segments.head->next; node != row.segments.head; node = node->next) {
        hit = node->segment;
        if (rowX <= add_text_width(hit->x, hit->width)) break;
    }
    if (hit && !clamp && rowX < hit->x) hit = nullptr;
    return area.hitCache = hit;
}

void __fastcall select_text_area_at_00416270(Ref view, void*, LONG x, LONG y, BYTE newAnchor) {
    auto& area = text_area_state(view);
    auto* const hit = hit_text_area_00416130(view, x, y, true);
    if (!hit) return;
    using CharacterAt = LONG (__thiscall*)(TextAreaSegment*, LONG);
    const auto index = method<CharacterAt, 0x18>(hit)(hit, subtract_text_width(x, hit->row->x));
    if (newAnchor) {
        area.selectionStart = area.selectionEnd = index;
        area.anchorOnRight = 0;
    } else {
        (area.anchorOnRight ? area.selectionStart : area.selectionEnd) = index;
        if (area.selectionEnd < area.selectionStart) {
            std::swap(area.selectionStart, area.selectionEnd);
            area.anchorOnRight = !area.anchorOnRight;
        }
    }
    invalidate_text_area(view);
}

Window* text_area_window(Ref view) {
    return reinterpret_cast<Window*>(resolve_view_context_00406190(view, nullptr));
}
Ref text_area_default_cursor(Ref view) {
    return (text_area_state(view).options & TextAreaSelect) ? guarded_reference_004c8970 : nullptr;
}
void set_text_area_pointer(Ref view, Ref cursor) {
    auto* const parent = field<Ref, 8>(view);
    method<void (__thiscall*)(Ref, Ref), 0x74>(parent)(parent, cursor);
}
bool text_area_is_link(TextAreaSegment* segment) {
    return segment && method<TextAreaLinkState, 0x20>(segment)(segment);
}

BYTE __fastcall text_area_timer_00416320(Ref view, void*, Ref) {
    auto& area = text_area_state(view);
    if (!area.selecting) {
        update_button_timer_00406080(view, false);
        return 0;
    }
    const auto* const window = text_area_window(view);
    LONG x = static_cast<LONG>(window->pointerX), y = static_cast<LONG>(window->pointerY);
    for (auto* relative = view; relative; relative = field<Ref, 8>(relative)) {
        x = subtract_text_width(x, field<LONG, 0x10>(relative));
        y = subtract_text_width(y, field<LONG, 0x14>(relative));
    }
    const auto width = field<LONG, 0x18>(view), height = field<LONG, 0x1c>(view);
    if (0 <= x && x <= width && 0 <= y && y <= height) return 1;
    auto& geometry = text_area_geometry(view);
    if (y > height) {
        auto delta = subtract_text_width(y, height);
        if (area.options & TextAreaSnapRows) delta = (std::max)(delta, field<LONG, 0x110>(view));
        geometry.y = add_text_width(geometry.y, delta);
    } else if (y < 0) {
        auto delta = subtract_text_width(0, y);
        if (area.options & TextAreaSnapRows) delta = (std::max)(delta, field<LONG, 0x10c>(view));
        geometry.y = subtract_text_width(geometry.y, delta);
    }
    if (x > width) geometry.x = add_text_width(geometry.x, subtract_text_width(x, width));
    else if (x < 0) geometry.x = add_text_width(geometry.x, x);
    notify_text_area_scroll(view);
    translate_scroll_coordinates_00412a90(view, x, y);
    method<TextAreaSelectAt, 0xbc>(view)(view, x, y, 0);
    return 1;
}

void __fastcall text_area_down_00416420(Ref view, void*, LONG x, LONG y, DWORD button) {
    container_button_down_00406c80(view, nullptr, x, y, button);
    if (button) return;
    auto& area = text_area_state(view);
    translate_scroll_coordinates_00412a90(view, x, y);
    request_component_focus_00406100(view);
    if (auto* const link = area.hoverLink) {
        method<void (__thiscall*)(TextAreaSegment*), 0x24>(link)(link);
        invalidate_text_area(view);
        area.selecting = 0;
    } else if (area.options & TextAreaSelect) {
        area.selecting = 1;
        update_button_timer_00406080(view, true);
        const auto reset = !(text_area_window(view)->word18 & 1u);
        method<TextAreaSelectAt, 0xbc>(view)(view, x, y, reset);
    }
}

// 004A8C8C extends ComponentEvent by the retained segment at +20.
class TextAreaLinkActivatedEvent final : public WONAPI::ComponentEvent {
public:
    TextAreaLinkActivatedEvent(nr2003::runtime::sierraup::Ref view, TextAreaSegment* link)
        : ComponentEvent(view, 0x11), segment(retain(link)) {}
    ~TextAreaLinkActivatedEvent() noexcept(false) override { release(segment); }
    TextAreaSegment* segment;
};
static_assert(sizeof(TextAreaLinkActivatedEvent) == 0x24);

void __fastcall text_area_up_004164c0(Ref view, void*, LONG x, LONG y, DWORD button) {
    container_button_up_00406c40(view, nullptr, x, y, button);
    if (button) return;
    auto& area = text_area_state(view);
    translate_scroll_coordinates_00412a90(view, x, y);
    auto* hit = hit_text_area_00416130(view, x, y, false);
    if (auto* const link = area.hoverLink) {
        if (method<TextAreaLinkState, 0x28>(link)(link) && hit == link) {
            assign_reference(area.activeLink, *method<TextAreaLinkText, 0x2c>(link)(link));
            auto* const event = allocate_view(sizeof(TextAreaLinkActivatedEvent), [&](void* storage) {
                return ::new (storage) TextAreaLinkActivatedEvent(view, link);
            });
            route_view_event_00405d90(view, event, false);
        }
    }
    if (area.hoverLink) {
        if (!text_area_is_link(hit)) {
            hit = nullptr;
            set_text_area_pointer(view, text_area_default_cursor(view));
        }
        area.hoverLink = hit;
        invalidate_text_area(view);
    }
    area.selecting = 0;
}

void __fastcall text_area_leave_00416720(Ref view, void*) {
    container_pointer_leave_00406b20(view, nullptr);
    auto& area = text_area_state(view);
    if (auto* const link = area.hoverLink) {
        method<TextAreaLinkState, 0x28>(link)(link);
        area.hoverLink = nullptr;
        invalidate_text_area(view);
    }
    area.selecting = 0;
}
void __fastcall text_area_move_00416760(Ref view, void*, LONG x, LONG y) {
    container_pointer_move_00406b70(view, nullptr, x, y);
    translate_scroll_coordinates_00412a90(view, x, y);
    auto& area = text_area_state(view);
    auto* const hit = hit_text_area_00416130(view, x, y, false);
    if (hit == area.hoverLink) return;
    area.hoverLink = text_area_is_link(hit) ? hit : nullptr;
    set_text_area_pointer(view, area.hoverLink ? guarded_reference_004c8960 : text_area_default_cursor(view));
}
void __fastcall text_area_enter_00416800(Ref view, void*, LONG x, LONG y) {
    container_pointer_enter_00406af0(view, nullptr, x, y);
    set_text_area_pointer(view, text_area_default_cursor(view));
    method<void (__thiscall*)(Ref, LONG, LONG), 0x30>(view)(view, x, y);
}
void __fastcall text_area_drag_00416850(Ref view, void*, LONG x, LONG y) {
    container_drag_00406c10(view, nullptr, x, y);
    translate_scroll_coordinates_00412a90(view, x, y);
    if (text_area_state(view).selecting) method<TextAreaSelectAt, 0xbc>(view)(view, x, y, 0);
}

BYTE __fastcall text_area_key_down_004168a0(Ref view, void*, DWORD key) {
    if (container_key_down_004079e0(view, nullptr, key)) return 1;
    auto& geometry = text_area_geometry(view);
    switch (key) {
    case VK_PRIOR: geometry.y = subtract_text_width(geometry.y, geometry.viewHeight); break;
    case VK_NEXT: geometry.y = add_text_width(geometry.y, geometry.viewHeight); break;
    case VK_LEFT: geometry.x = subtract_text_width(geometry.x, 10); break;
    case VK_UP: geometry.y = subtract_text_width(geometry.y, field<LONG, 0x10c>(view)); break;
    case VK_RIGHT: geometry.x = add_text_width(geometry.x, 10); break;
    case VK_DOWN: geometry.y = add_text_width(geometry.y, field<LONG, 0x110>(view)); break;
    default: return 0;
    }
    notify_text_area_scroll(view);
    return 1;
}

// 004350A0 probes CF_UNICODETEXT once; its ANSI projection writes '?' for
// each non-byte code unit, independent of the active ANSI code page.
void publish_text_area_clipboard_004350a0(const WideText& text) {
    if (!OpenClipboard(nullptr)) return;
    UpdaterCleanup close{[] { CloseClipboard(); }};
    EmptyClipboard();
    static bool probed, unicode;
    if (!probed) {
        probed = true;
        if (auto* probe = GlobalAlloc(GMEM_MOVEABLE | GMEM_DDESHARE, sizeof(wchar_t))) {
            if (auto* value = static_cast<wchar_t*>(GlobalLock(probe))) {
                *value = 0;
                unicode = SetClipboardData(CF_UNICODETEXT, probe) != nullptr;
                GlobalUnlock(probe);
            }
            if (!unicode) GlobalFree(probe);
        }
    }
    const auto count = static_cast<unsigned>(text.length) + 1;
    auto* const data = GlobalAlloc(GMEM_MOVEABLE | GMEM_DDESHARE, count * (unicode ? sizeof(wchar_t) : 1));
    if (!data) return;
    UpdaterCleanup free{[&] { GlobalFree(data); }};
    auto* const bytes = GlobalLock(data);
    if (!bytes) return;
    if (unicode) {
        std::memcpy(bytes, text.units, count * sizeof(wchar_t));
    } else {
        auto* const target = static_cast<char*>(bytes);
        for (unsigned i = 0; i < text.length; ++i)
            target[i] = text.units[i] < 0x100 ? static_cast<char>(text.units[i]) : '?';
        target[text.length] = 0;
    }
    GlobalUnlock(data);
    if (SetClipboardData(unicode ? CF_UNICODETEXT : CF_TEXT, data)) free.dismiss();
}
void copy_text_area_selection_004169c0(Ref view) {
    const auto& area = text_area_state(view);
    ScopedText selection{retain(get_command_seed())};
    using Copy = void (__thiscall*)(TextAreaSegment*, Ref, Ref*);
    for (auto* node = area.sources.head->next; node != area.sources.head; node = node->next) {
        auto* const segment = node->segment;
        method<Copy, 0x10>(segment)(segment, view, &selection.object);
    }
    publish_text_area_clipboard_004350a0(*reinterpret_cast<const WideText*>(selection.object));
}
BYTE __fastcall text_area_key_char_00416a80(Ref view, void*, DWORD key) {
    if (container_forward_key_char_00407a50(view, nullptr, key)) return 1;
    if (key != 3) return 0;
    copy_text_area_selection_004169c0(view);
    return 1;
}

void destroy_text_area_00414e40(Ref view) {
    auto& area = text_area_state(view);
    field<NativeMethod const*, 0>(view) = text_area_vtable_004a8bc8;
    UpdaterCleanup base{[&] { destroy_scroll_area_0040a400(view); }};
    UpdaterCleanup sources{[&] {
        clear_text_area_nodes(area.sources);
        free_updater_list_head(area.sources);
    }};
    UpdaterCleanup rows{[&] { clear_text_area_rows(area.rows); }};
    UpdaterCleanup activeLink{[&] { release(area.activeLink); }};
    UpdaterCleanup searchRow{[&] { release(area.searchRow); }};
    UpdaterCleanup font{[&] { release(area.font); }};
    UpdaterCleanup linkFont{[&] { release(area.linkFont); }};
    destroy_text_area_index(area.index);
}
Ref __fastcall delete_text_area_00414d50(Ref view, void*, unsigned flags) {
    destroy_text_area_00414e40(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

NativeMethod const text_area_vtable_004a8bc8[48]{
    reinterpret_cast<NativeMethod>(delete_text_area_00414d50), /* 00 */
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0),
    reinterpret_cast<NativeMethod>(resize_text_area_00415250),
    reinterpret_cast<NativeMethod>(component_apply_layout_004059f0),
    reinterpret_cast<NativeMethod>(component_needs_paint_00405a00), /* 10 */
    reinterpret_cast<NativeMethod>(container_restore_00406810),
    reinterpret_cast<NativeMethod>(paint_scroll_area_004129d0),
    reinterpret_cast<NativeMethod>(container_accept_point_00406980),
    reinterpret_cast<NativeMethod>(text_area_enter_00416800), /* 20 */
    reinterpret_cast<NativeMethod>(text_area_leave_00416720),
    reinterpret_cast<NativeMethod>(text_area_down_00416420),
    reinterpret_cast<NativeMethod>(text_area_up_004164c0),
    reinterpret_cast<NativeMethod>(text_area_move_00416760), /* 30 */
    reinterpret_cast<NativeMethod>(text_area_drag_00416850),
    reinterpret_cast<NativeMethod>(scroll_area_wheel_00412ad0),
    reinterpret_cast<NativeMethod>(container_forward_pointer_notice_00406bf0),
    reinterpret_cast<NativeMethod>(text_area_timer_00416320), /* 40 */
    reinterpret_cast<NativeMethod>(container_gain_focus_00407730),
    reinterpret_cast<NativeMethod>(container_lose_focus_00407750),
    reinterpret_cast<NativeMethod>(text_area_key_char_00416a80),
    reinterpret_cast<NativeMethod>(text_area_key_down_004168a0), /* 50 */
    reinterpret_cast<NativeMethod>(container_forward_key_up_00407a30),
    reinterpret_cast<NativeMethod>(container_approve_children_00407a70),
    reinterpret_cast<NativeMethod>(component_forward_bounds_00405b30), // 004126F0
    reinterpret_cast<NativeMethod>(component_invalidate_00405b60), /* 60: 00412700 */
    reinterpret_cast<NativeMethod>(container_mark_dirty_00406d40),
    reinterpret_cast<NativeMethod>(container_attach_00406d80), // 00412710
    reinterpret_cast<NativeMethod>(container_drop_snapshots_00406da0),
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0), /* 70 */
    reinterpret_cast<NativeMethod>(container_set_cursor_00407690),
    reinterpret_cast<NativeMethod>(update_control_event_00442510),
    reinterpret_cast<NativeMethod>(container_hovered_00401100),
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0), /* 80 */
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0),
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0),
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0),
    reinterpret_cast<NativeMethod>(container_hit_test_004069c0), /* 90 */
    reinterpret_cast<NativeMethod>(container_forward_hit_004010e0),
    reinterpret_cast<NativeMethod>(container_focus_child_00407770),
    reinterpret_cast<NativeMethod>(container_track_owner_004074f0),
    reinterpret_cast<NativeMethod>(container_child_visibility_004077f0), /* A0 */
    reinterpret_cast<NativeMethod>(container_invalidate_behind_00406cc0),
    reinterpret_cast<NativeMethod>(container_remove_child_00407070),
    reinterpret_cast<NativeMethod>(container_find_tag_00407aa0),
    reinterpret_cast<NativeMethod>(scroll_text_area_004152f0), /* B0 */
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0),
    reinterpret_cast<NativeMethod>(paint_text_area_rows_00415f70),
    reinterpret_cast<NativeMethod>(select_text_area_at_00416270),
};

Ref construct_text_area_004149c0(void* storage) {
    auto& area = *::new (storage) TextAreaStorage;
    const auto view = static_cast<Ref>(storage);
    construct_scroll_area_00412550(storage);
    UpdaterCleanup base{[&] { destroy_scroll_area_0040a400(view); }};
    construct_updater_list(area.sources, 0);
    UpdaterCleanup sources{[&] { free_updater_list_head(area.sources); }};
    area.rows = {};
    area.activeLink = retain(get_command_seed());
    UpdaterCleanup activeLink{[&] { release(area.activeLink); }};
    area.searchRow = nullptr;
    area.font = area.linkFont = nullptr;
    area.index = {};
    UpdaterCleanup searchRow{[&] { release(area.searchRow); }};
    UpdaterCleanup font{[&] { release(area.font); }};
    UpdaterCleanup linkFont{[&] { release(area.linkFont); }};
    UpdaterCleanup index{[&] { destroy_text_area_index(area.index); }};
    construct_window_index(area.index);
    field<NativeMethod const*, 0>(view) = text_area_vtable_004a8bc8;
    area.searchRow = retain(allocate_view(sizeof(TextAreaRow), construct_text_area_row_004148a0));
    area.options = TextAreaWrap | TextAreaSelect | TextAreaFollowEnd | TextAreaPartialLastRow;
    auto* const window = text_area_window(view);
    const auto* const colors = reinterpret_cast<const ManagerColorScheme*>(window->manager->colorScheme)->colors;
    area.textColor = colors[14];
    area.selection = {colors[7], colors[8], 2};
    field<ScrollBackground, 0xf4>(view).fill = colors[13];
    {
        ScopedCountedString name([](CountedString& value) {
            value = {};
            fill_counted_text(value, "TextArea");
        });
        area.font = retain(lookup_component_font_004061f0(view, nullptr, &name.value));
    }
    area.linkColor = 0xff;
    {
        ScopedCountedString name([](CountedString& value) {
            value = {};
            fill_counted_text(value, "TextAreaLink");
        });
        area.linkFont = retain(lookup_component_font_004061f0(view, nullptr, &name.value));
    }
    if (area.linkFont == window->manager->defaultFont) {
        const auto& fontDescription = field<const FontDescription, 8>(area.font);
        FontDescription description;
        copy_font_description(description, fontDescription);
        UpdaterCleanup face{[&] { release_string(description.face); }};
        description.style |= 4u;
        ScopedText fontCandidate{nullptr};
        cached_window_font_0041da60(window, nullptr, &fontCandidate.object, &description);
        assign_reference(area.linkFont, fontCandidate.object);
    }
    set_view_flags_00405eb0(view, 8, true);
    area.maxCharacters = 160000;
    area.maxLines = area.indent = area.alignment = 0;
    auto& geometry = text_area_geometry(view);
    geometry.left = geometry.right = geometry.top = geometry.bottom = 5;
    clear_text_area_00415040(view, 0);
    index.dismiss();
    linkFont.dismiss();
    font.dismiss();
    searchRow.dismiss();
    activeLink.dismiss();
    sources.dismiss();
    base.dismiss();
    return view;
}

} // namespace
