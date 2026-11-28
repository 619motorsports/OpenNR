// SierraUp's WON MSListCtrl, MultiListArea, MSListHeader and list items.
struct HostReportList {
    MSScrollContainerStorage base;
    HostReportHeader* header;
};
struct ReportColumn {
    Ref container;
    LONG x, width;
    int (__cdecl* compare)(HostReportArea*, Ref, Ref);
    BYTE sizing;
};
struct ReportCaption { Ref button; DWORD sort; };
struct HostReportHeader {
    alignas(4) std::byte container[0x94];
    BYTE allocator;
    ReportCaption *captions, *end, *capacity;
    HostReportArea* area; // Borrowed. The report owns both controls.
    int dragging;
    Ref dragButton;
    LONG dragOrigin;
    unsigned sortedColumn;
    DWORD alignment;
};
struct HostReportArea {
    alignas(4) std::byte scrollArea[0x11c];
    BYTE rowsAllocator;
    HostPatchRow **rows, **end, **capacity;
    unsigned firstVisible;
    DWORD flags;
    int updates;
    LONG selectionWidth;
    DWORD sort;
    Ref font;
    DWORD color, selectionBackground, selectionForeground, selectionMode;
    HostPatchRow *selected, *anchor, *hover;
    int searchIndex;
    Ref searchItem;
    int (__cdecl* compare)(HostReportArea*, HostPatchRow*, HostPatchRow*);
    BYTE columnsAllocator;
    ReportColumn *columns, *columnsEnd, *columnsCapacity;
    int (__cdecl* compareCells)(HostReportArea*, Ref, Ref);
    int paintingColumn;
    LONG totalWidth;
    unsigned sortColumn;
    LONG cellMargin;
    int stretchColumn;
    Ref hoverCell;
    unsigned hoverColumn;
    LONG maxWidth;
    HostReportHeader* header; // Borrowed; header changes follow horizontal scroll.
};
static_assert(sizeof(HostReportList) == 0xb8 && offsetof(HostReportList, header) == 0xb4);
static_assert(sizeof(ReportColumn) == 0x14 && sizeof(ReportCaption) == 8);
static_assert(sizeof(HostReportHeader) == 0xbc && offsetof(HostReportHeader, alignment) == 0xb8);
static_assert(sizeof(HostReportArea) == 0x1a4 && offsetof(HostReportArea, selected) == 0x154 &&
              offsetof(HostReportArea, color) == 0x144 && offsetof(HostReportArea, columns) == 0x170);

namespace {
struct ReportTextCell {
    NativeMethod const* methods;
    LONG references;
    BYTE selected, visible;
    LONG y, width, height;
    Ref text;
    DWORD color;
    Ref font, image;
};
static_assert(sizeof(ReportTextCell) == 0x28);
using ItemPaint = void (__thiscall*)(Ref, ImageGraphics*, HostReportArea*);
using ItemMeasure = void (__thiscall*)(Ref, HostReportArea*);
using ItemAttach = void (__thiscall*)(Ref, HostReportArea*, Ref);
using ItemCompare = int (__thiscall*)(Ref, Ref, HostReportArea*);
using ItemPosition = void (__thiscall*)(Ref, LONG, LONG);
using ItemPoint = BYTE (__thiscall*)(Ref, LONG, LONG);
using ItemMouse = BYTE (__thiscall*)(Ref, HostReportArea*, LONG, LONG);
using ItemLeave = void (__thiscall*)(Ref, HostReportArea*);
using ItemClick = void (__thiscall*)(Ref, HostReportArea*, LONG, LONG, DWORD);

template<class T> Ref report_ref(T* item) { return reinterpret_cast<Ref>(item); }
template<class T> unsigned report_count(T* begin, T* end) {
    return begin ? static_cast<unsigned>(end - begin) : 0u;
}
template<class T>
void reserve_report_entries(T*& begin, T*& end, T*& limit, unsigned count) {
    const auto capacity = report_count(begin, limit);
    if (capacity >= count) return;
    const auto size = report_count(begin, end);
    const auto next = (std::max)(count, capacity * 2);
    if (next > SIZE_MAX / sizeof(T)) throw std::bad_alloc();
    auto* const storage = static_cast<T*>(cpp_allocate_0048c65e(next * sizeof(T)));
    if (!storage) throw std::bad_alloc();
    if (size) std::memcpy(storage, begin, size * sizeof(T));
    crt_free_0048f17d(begin);
    begin = storage;
    end = storage + size;
    limit = storage + next;
}

ScrollGeometry& report_geometry(HostReportArea* area) { return field<ScrollGeometry, 0xa8>(area); }
unsigned report_column_count(const HostReportArea* area) { return report_count(area->columns, area->columnsEnd); }
void invalidate_report(HostReportArea* area) { method<Method, 0x60>(area)(area); }
void layout_report_scroll(HostReportArea* area) { method<ScrollChange, 0xb0>(area)(report_ref(area), 0); }

Ref report_cell(HostPatchRow* row, unsigned column) {
    return column < report_count(row->cells, row->end) ? row->cells[column] : nullptr;
}
unsigned report_column_at(HostReportArea* area, LONG x) {
    for (auto* column = area->columns; column != area->columnsEnd; ++column) {
        if (x <= column->x + column->width) return static_cast<unsigned>(column - area->columns);
    }
    return report_column_count(area) - 1;
}
LONG report_column_x(HostReportArea* area, unsigned column) {
    return column < report_column_count(area) ? area->columns[column].x : -1;
}
HostPatchRow** report_row_at(HostReportArea* area, LONG y) {
    auto* first = area->rows;
    for (unsigned count = report_count(first, area->end); count;) {
        const auto half = count / 2;
        if (static_cast<LONG>(first[half]->rowY) < y) {
            first += half + 1;
            count -= half + 1;
        } else count = half;
    }
    if (first == area->rows || (first != area->end && static_cast<LONG>((*first)->rowY) <= y)) return first;
    return first - 1;
}

void __fastcall position_report_item(Ref item, void*, LONG x, LONG y) {
    field<LONG, 0xc>(item) = y;
    (void)x;
}
BYTE __fastcall report_item_contains(Ref item, void*, LONG, LONG y) {
    const auto top = field<LONG, 0xc>(item);
    return y >= top && y < top + field<LONG, 0x14>(item);
}
void __fastcall attach_report_row(HostPatchRow* row, void*, HostReportArea* area, Ref) {
    const auto count = (std::min)(report_column_count(area), report_count(row->cells, row->end));
    for (unsigned i = 0; i < count; ++i) {
        if (auto cell = row->cells[i])
            method<ItemAttach, 0xc>(cell)(cell, area, i ? area->columns[i].container : nullptr);
    }
}
void __fastcall measure_report_row(HostPatchRow* row, void*, HostReportArea* area) {
    row->rowHeight = 0;
    for (auto* cell = row->cells; cell != row->end; ++cell) {
        if (!*cell) continue;
        method<ItemMeasure, 8>(*cell)(*cell, area);
        row->rowHeight = (std::max)(row->rowHeight, field<DWORD, 0x14>(*cell));
    }
    row->rowWidth = area->totalWidth;
}
void __fastcall position_report_row(HostPatchRow* row, void*, LONG, LONG y) {
    row->rowY = y;
    for (auto* cell = row->cells; cell != row->end; ++cell)
        if (*cell) method<ItemPosition, 0x18>(*cell)(*cell, 0, y);
}
void* __fastcall delete_report_item(HostPatchRow* row, void*, unsigned flags) {
    for (auto* cell = row->cells; cell != row->end; ++cell) release(*cell);
    crt_free_0048f17d(row->cells);
    row->cells = row->end = row->capacity = nullptr;
    row->methods = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(row);
    return row;
}
int __fastcall compare_report_rows(HostPatchRow* row, void*, HostPatchRow* other, HostReportArea* area) {
    auto lhs = report_cell(row, area->sortColumn), rhs = report_cell(other, area->sortColumn);
    if (lhs == rhs) return 0;
    if (!lhs) return -1;
    if (!rhs) return 1;
    if (area->compareCells) return area->compareCells(area, lhs, rhs);
    return method<ItemCompare, 0x10>(lhs)(lhs, rhs, area);
}
void __fastcall paint_report_row(HostPatchRow* row, void*, ImageGraphics* graphics, HostReportArea* area) {
    const auto column = area->paintingColumn;
    if (column < 0) {
        if (!row->selected) return;
        set_button_paint_color(graphics, area->selectionBackground);
        LONG x = 0;
        for (auto* col = area->columns; col != area->columnsEnd; ++col) {
            x += col->width;
            fill_scroll_rect(graphics, x - area->cellMargin, 0, area->cellMargin, row->rowHeight);
        }
        return;
    }
    if (const auto cell = report_cell(row, static_cast<unsigned>(column))) {
        field<LONG, 0x14>(cell) = row->rowHeight;
        field<BYTE, 8>(cell) = row->selected && ((area->flags & 0x10) || column == 0);
        method<ItemPaint, 4>(cell)(cell, graphics, area);
    }
}
Ref track_report_cell(HostPatchRow* row, HostReportArea* area, LONG& x, LONG y) {
    const auto column = report_column_at(area, x);
    x -= report_column_x(area, column);
    const auto cell = report_cell(row, column);
    if (area->hoverCell) {
        if (area->hoverCell == cell && method<ItemPoint, 0x1c>(cell)(cell, x, row->rowY + y)) return cell;
        method<ItemLeave, 0x24>(area->hoverCell)(area->hoverCell, area);
        method<void (__thiscall*)(Ref, Ref), 0x74>(area)(report_ref(area), nullptr);
        area->hoverCell = nullptr;
    } else if (cell && method<ItemPoint, 0x1c>(cell)(cell, x, row->rowY + y)) {
        area->hoverCell = cell;
        area->hoverColumn = column;
        method<ItemMouse, 0x20>(cell)(cell, area, x, y);
    }
    return area->hoverCell;
}
BYTE __fastcall accept_report_row(HostPatchRow* row, void*, HostReportArea* area, LONG x, LONG y) {
    if (!row->visible) return 0;
    const auto cell = track_report_cell(row, area, x, y);
    return !cell || method<ItemMouse, 0x14>(cell)(cell, area, x, y);
}
Ref __fastcall enter_report_row(HostPatchRow* row, void*, HostReportArea* area, LONG x, LONG y) {
    return track_report_cell(row, area, x, y);
}
void __fastcall leave_report_row(HostPatchRow*, void*, HostReportArea* area) {
    if (!area->hoverCell) return;
    method<ItemLeave, 0x24>(area->hoverCell)(area->hoverCell, area);
    area->hover = nullptr;
}
void __fastcall move_report_row(HostPatchRow* row, void*, HostReportArea* area, LONG x, LONG y) {
    if (auto cell = track_report_cell(row, area, x, y)) method<ItemMouse, 0x28>(cell)(cell, area, x, y);
}
void __fastcall drag_report_row(HostPatchRow*, void*, HostReportArea* area, LONG x, LONG y) {
    if (auto cell = area->hoverCell)
        method<ItemMouse, 0x2c>(cell)(cell, area, x - report_column_x(area, area->hoverColumn), y);
}
template<unsigned Slot>
void __fastcall click_report_row(HostPatchRow* row, void*, HostReportArea* area, LONG x, LONG y, DWORD button) {
    if (auto cell = track_report_cell(row, area, x, y)) method<ItemClick, Slot>(cell)(cell, area, x, y, button);
}

Ref __fastcall delete_report_text(ReportTextCell* cell, void*, unsigned flags) {
    release(cell->image);
    release(cell->font);
    release(cell->text);
    cell->methods = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(cell);
    return report_ref(cell);
}
LONG report_font_height(Ref font) { return method<LONG (__thiscall*)(Ref), 0x14>(font)(font); }
void __fastcall measure_report_text(ReportTextCell* cell, void*, HostReportArea* area) {
    if (!cell->font) assign_reference(cell->font, area->font);
    if (cell->color == 0xffffffffu) cell->color = area->color;
    cell->width = 2 + method<TextAreaMeasure, 0xc>(cell->font)(cell->font, &cell->text, 0,
                                                                field<WORD, 0xc>(cell->text));
    cell->height = report_font_height(cell->font);
    if (cell->image) {
        cell->width += field<WORD, 8>(cell->image) + 2;
        cell->height = (std::max)(cell->height, static_cast<LONG>(field<WORD, 0xa>(cell->image)));
    }
}
void __fastcall paint_report_text(ReportTextCell* cell, void*, ImageGraphics* graphics, HostReportArea* area) {
    DWORD color = cell->color;
    LONG x = 2;
    if (cell->selected) {
        auto width = area->flags & 0x10 ? area->selectionWidth : cell->width;
        LONG left = 0;
        if (cell->image && !(area->flags & 0x20)) {
            left = field<WORD, 8>(cell->image) + 2;
            width -= left;
        }
        set_button_paint_color(graphics, area->selectionBackground);
        fill_scroll_rect(graphics, left, 0, width, cell->height);
        color = area->selectionMode == 0 ? color : area->selectionMode == 1 ? color ^ 0xffffffu :
                area->selectionMode == 2 ? area->selectionForeground : 0xffffffu;
    }
    set_button_paint_color(graphics, color);
    if (graphics->font != cell->font) {
        assign_reference(graphics->font, cell->font);
        method<void (__thiscall*)(Ref, ImageDisplay*), 4>(cell->font)(cell->font, graphics->display);
    }
    if (cell->image) {
        blit_image_to_graphics(graphics, cell->image, 2,
            (std::max)(0L, (cell->height - field<WORD, 0xa>(cell->image)) / 2));
        x = field<WORD, 8>(cell->image) + 4;
    }
    using Draw = void (__thiscall*)(Ref, ImageDisplay*, const Ref*, WORD, WORD, LONG, LONG);
    method<Draw, 8>(cell->font)(cell->font, graphics->display, &cell->text, 0,
        field<WORD, 0xc>(cell->text), graphics->x + x,
        graphics->y + (cell->height - report_font_height(cell->font)) / 2);
}
int __fastcall compare_report_text(ReportTextCell* cell, void*, ReportTextCell* other, HostReportArea*) {
    const auto& lhs = field<WideText, 0>(cell->text);
    const auto& rhs = field<WideText, 0>(other->text);
    const auto count = (std::min)(lhs.length, rhs.length);
    for (unsigned i = 0; i != count; ++i) {
        const int a = upper_wide_0048d772(lhs.units[i]), b = upper_wide_0048d772(rhs.units[i]);
        if (a != b) return a - b;
    }
    return (lhs.length > rhs.length) - (lhs.length < rhs.length);
}
void __fastcall attach_report_text(Ref, void*, HostReportArea*, Ref) {} // 00401E70
BYTE __fastcall accept_report_text(Ref item, void*, HostReportArea*, LONG, LONG) { return field<BYTE, 9>(item); }
void __fastcall report_text_point(Ref, void*, HostReportArea*, LONG, LONG) {} // 00401E60
void __fastcall report_text_leave(Ref, void*, HostReportArea*) {} // 00401EE0
void __fastcall report_text_click(Ref, void*, HostReportArea*, LONG, LONG, DWORD) {} // 00426F80

#define REPORT_SLOT(fn) reinterpret_cast<NativeMethod>(fn)
NativeMethod const report_text_vtable_004a7b14[14]{
    REPORT_SLOT(delete_report_text), REPORT_SLOT(paint_report_text), REPORT_SLOT(measure_report_text),
    REPORT_SLOT(attach_report_text), REPORT_SLOT(compare_report_text), REPORT_SLOT(accept_report_text),
    REPORT_SLOT(position_report_item), REPORT_SLOT(report_item_contains), REPORT_SLOT(report_text_point),
    REPORT_SLOT(report_text_leave), REPORT_SLOT(report_text_point), REPORT_SLOT(report_text_point),
    REPORT_SLOT(report_text_click), REPORT_SLOT(report_text_click),
};

void format_report_rows(HostReportArea* area) {
    if (area->updates) return;
    auto& geometry = report_geometry(area);
    geometry.contentHeight = geometry.contentWidth = 0;
    for (auto* row = area->rows; row != area->end; ++row) {
        const auto item = report_ref(*row);
        method<ItemPosition, 0x18>(item)(item, 0, geometry.contentHeight);
        geometry.contentHeight += (*row)->rowHeight;
        geometry.contentWidth = (std::max)(geometry.contentWidth, static_cast<LONG>((*row)->rowWidth));
    }
    layout_report_scroll(area);
}
int compare_sorted_report_rows(HostReportArea* area, HostPatchRow* lhs, HostPatchRow* rhs) {
    const auto order = area->compare ? area->compare(area, lhs, rhs) :
        method<ItemCompare, 0x10>(lhs)(report_ref(lhs), report_ref(rhs), area);
    return area->sort == 0 ? order : -order;
}
void sort_report_rows(HostReportArea* area) {
    if (area->sort == 2) return;
    if (report_count(area->rows, area->end) > 1) {
        std::sort(area->rows, area->end, [area](HostPatchRow* a, HostPatchRow* b) {
            return compare_sorted_report_rows(area, a, b) < 0;
        });
    }
    format_report_rows(area);
}

void report_selection_callback(HostReportArea* area) { method<Method, 0xc0>(area)(report_ref(area)); }
int clear_report_selection(HostReportArea* area, bool notify) {
    if (!area->selected) return 0;
    int count = 0;
    if (!(area->flags & 0x400u)) { area->selected->selected = 0; count = 1; }
    else for (auto* row = area->rows; row != area->end; ++row) {
        if ((*row)->selected) { (*row)->selected = 0; ++count; }
    }
    area->selected = nullptr;
    invalidate_report(area);
    if (notify) {
        dispatch_view_event_00405d20(report_ref(area), nullptr, 0x16, 0);
        report_selection_callback(area);
    }
    return count;
}
void change_report_selection(HostReportArea* area, HostPatchRow* row, bool preserve, bool notify) {
    if (!row) { clear_report_selection(area, notify); return; }
    const auto previous = area->selected;
    if (row != previous) {
        if (previous && (!(area->flags & 0x400u) || !preserve)) {
            const BYTE selected = row->selected;
            clear_report_selection(area, false);
            row->selected = selected;
        }
        area->selected = row;
    }
    if (!row->selected) area->selected = nullptr;
    if (row != previous) invalidate_report(area);
    if (area->selected != previous) {
        auto& focus = field<Ref, 0x40>(area);
        if (focus) { method<Method, 0x48>(focus)(focus); focus = nullptr; }
        if (notify) dispatch_view_event_00405d20(report_ref(area), nullptr, 0x16, 0);
        report_selection_callback(area);
    }
}

void refresh_report_header(HostReportHeader* header) {
    auto x = -report_geometry(header->area).x;
    const auto height = field<LONG, 0x1c>(header);
    const auto count = report_count(header->captions, header->end);
    for (unsigned i = 0; i < count; ++i) {
        LONG width = i < report_column_count(header->area) ? header->area->columns[i].width : -1;
        if (auto button = header->captions[i].button) {
            set_scroll_component_enabled_00405f30(button, width != -1);
            if (width == -1) width = 0;
            set_component_visible_00405ee0(button, width != 0);
            set_view_frame_00405840(button, x, 0, width, height, true);
        }
        x += width;
    }
    if (count && header->end[-1].button) {
        const auto button = header->end[-1].button;
        set_component_visible_00405ee0(button, 1);
        set_view_frame_00405840(button, field<LONG, 0x10>(button), 0, field<LONG, 0x18>(header), height, true);
    }
    method<Method, 0x60>(header)(report_ref(header));
}
void __fastcall apply_report_scroll(HostReportArea* area, void*, DWORD change) {
    auto& geometry = report_geometry(area);
    geometry.contentWidth = area->totalWidth;
    auto& extra = field<LONG, 0x108>(area);
    extra = 0;
    if ((area->flags & 0x40) && geometry.viewHeight < geometry.contentHeight) {
        auto* row = report_row_at(area, geometry.contentHeight - geometry.viewHeight + 1);
        if (row != area->end) extra = (std::max)(0L, static_cast<LONG>((*row)->rowY + (*row)->rowHeight) -
                                                               geometry.contentHeight + geometry.viewHeight);
    }
    apply_scroll_position_004127d0(report_ref(area), nullptr, change);
    auto* row = report_row_at(area, geometry.y);
    area->firstVisible = report_count(area->rows, row);
    if ((area->flags & 0x40) && row != area->end) {
        geometry.y = (*row)->rowY;
        field<LONG, 0x110>(area) = (*row)->rowHeight;
        if (row != area->rows) field<LONG, 0x10c>(area) = row[-1]->rowHeight;
        apply_scroll_position_004127d0(report_ref(area), nullptr, 1);
    }
    if (area->header) refresh_report_header(area->header);
}
void __fastcall resize_report_area(HostReportArea* area, void*) {
    const auto previous = report_geometry(area).viewWidth;
    resize_scroll_area_004128e0(report_ref(area), nullptr);
    layout_report_scroll(area);
    const auto column = area->stretchColumn;
    if (column >= 0 && static_cast<unsigned>(column) < report_column_count(area)) {
        const auto current = report_geometry(area).viewWidth;
        auto delta = current - previous;
        if (area->totalWidth + delta > current) delta = current - area->totalWidth;
        if (delta > 0) set_report_column_width_004110f0(area, nullptr, column, area->columns[column].width + delta);
    }
}
bool report_row_in_view(const HostReportArea* area, const HostPatchRow* row,
                        const ScrollGeometry& geometry) {
    const LONG top = row->rowY, bottom = row->rowY + row->rowHeight;
    return bottom >= geometry.y &&
        ((area->flags & 0x80) ? top : bottom) <= geometry.y + geometry.viewHeight;
}
void paint_visible_report_rows(HostReportArea* area, ImageGraphics* graphics) {
    const auto& geometry = report_geometry(area);
    auto* row = area->rows ? area->rows + area->firstVisible : nullptr;
    if (area->selectionWidth == -1)
        area->selectionWidth = (std::max)(geometry.contentWidth, geometry.viewWidth);
    for (; row != area->end; ++row) {
        if (!report_row_in_view(area, *row, geometry)) break;
        translate_container_graphics(graphics, 0, (*row)->rowY);
        method<ItemPaint, 4>(*row)(report_ref(*row), graphics, area);
        translate_container_graphics(graphics, 0, 0u - (*row)->rowY);
    }
    area->selectionWidth = -1;
}
void __fastcall paint_report_columns(HostReportArea* area, void*, ImageGraphics* graphics) {
    area->paintingColumn = -1;
    area->selectionWidth = area->totalWidth;
    paint_visible_report_rows(area, graphics);
    const auto& geometry = report_geometry(area);
    LONG x = 0;
    int i = 0;
    for (auto* col = area->columns; col != area->columnsEnd; ++col, ++i) {
        area->paintingColumn = i;
        area->selectionWidth = col->width - area->cellMargin;
        push_container_clip(graphics, x, geometry.y, area->selectionWidth, geometry.viewHeight);
        translate_container_graphics(graphics, x, 0);
        paint_visible_report_rows(area, graphics);
        translate_container_graphics(graphics, -x, 0);
        pop_container_clip(graphics);
        x += col->width;
    }
    area->paintingColumn = -1;
}
void __fastcall reset_report_hover(HostReportArea* area, void*) { area->hover = nullptr; area->hoverCell = nullptr; }
void __fastcall paint_report_background(Ref area, void*, ImageGraphics* graphics) {
    const auto& g = field<ScrollGeometry, 0xa8>(area);
    paint_scroll_background_00423270(field<ScrollBackground, 0xf4>(area), graphics, 0, 0,
        field<LONG, 0x18>(area), field<LONG, 0x1c>(area), g.x, g.y);
    push_container_clip(graphics, g.viewX, g.viewY, g.viewWidth, g.viewHeight);
    container_paint_004068e0(area, nullptr, graphics);
    const auto x = g.viewX - g.x, y = g.viewY - g.y;
    translate_container_graphics(graphics, x, y);
    method<ContainerPaint, 0xb8>(area)(area, graphics);
    translate_container_graphics(graphics, -x, -y);
    pop_container_clip(graphics);
}

// 004A7B08 has the ComponentEvent base, then button, double-click and retained row.
struct ReportClickEvent {
    NativeMethod const* methods;
    LONG references;
    DWORD type;
    Ref window, owner;
    DWORD code;
    BYTE broadcast;
    Ref source;
    DWORD button;
    BYTE doubleClick;
    HostPatchRow* item;
};
static_assert(sizeof(ReportClickEvent) == 0x2c && offsetof(ReportClickEvent, item) == 0x28);
ReportClickEvent* __fastcall delete_report_click(ReportClickEvent* event, void*, unsigned flags) {
    release(event->item);
    release(event->owner);
    event->methods = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(event);
    return event;
}
void __fastcall deliver_report_click(ReportClickEvent* event, void*) {
    auto* const component = reinterpret_cast<ComponentEvent*>(event);
    if (event->broadcast) broadcast_view_event_00420ba0(field<void*, 0x78>(event->window), component);
    else bubble_view_event_00405e40(event->source, component);
}
void dispatch_report_click(HostReportArea* area, DWORD code, DWORD button) {
    const auto view = report_ref(area);
    const auto window = resolve_view_context_00406190(view, nullptr);
    auto* const event = allocate_view(sizeof(ReportClickEvent), [&](void* storage) {
        return ::new (storage) ReportClickEvent{list_item_clicked_event_vtable_004a7b08, 0, 0, nullptr,
            retain(view), code, 0, view, button, (&field<BYTE, 0x38>(window))[button], retain(area->hover)};
    });
    route_view_event_00405d90(view, reinterpret_cast<ComponentEvent*>(event), false);
}
void translate_report_hit(HostReportArea* area, LONG& x, LONG& y) {
    translate_scroll_coordinates_00412a90(report_ref(area), x, y);
    if (area->hover && (!method<ItemPoint, 0x1c>(area->hover)(report_ref(area->hover), x, y) ||
        (static_cast<BYTE>(x) && static_cast<LONG>(area->hover->rowWidth) < x))) {
        method<ItemLeave, 0x24>(area->hover)(report_ref(area->hover), area);
        method<void (__thiscall*)(Ref, Ref), 0x74>(area)(report_ref(area), field<Ref, 0x34>(area));
        reset_report_hover(area, nullptr);
    }
    if (area->hover) return;
    auto* row = report_row_at(area, y);
    if (row == area->end || !method<ItemPoint, 0x1c>(*row)(report_ref(*row), x, y) ||
        (static_cast<BYTE>(x) && static_cast<LONG>((*row)->rowWidth) < x)) return;
    area->hover = *row;
    method<ItemMouse, 0x20>(*row)(report_ref(*row), area, x, y - (*row)->rowY);
}
void select_report_range(HostReportArea* area, HostPatchRow* first, HostPatchRow* last) {
    const auto a = std::find(area->rows, area->end, first);
    const auto b = std::find(area->rows, area->end, last);
    clear_report_selection(area, false);
    if (a == area->end || b == area->end) return;
    for (auto* row = (std::min)(a, b), *stop = (std::max)(a, b) + 1; row != stop; ++row)
        (*row)->selected = 1;
    change_report_selection(area, first, false, true);
}
void select_report_at(HostReportArea* area, LONG x, LONG y) {
    auto* const row = area->hover;
    if (!row) {
        if (area->flags & 4) clear_report_selection(area, true);
        return;
    }
    if (!report_row_in_view(area, row, report_geometry(area))) return;
    if (!method<ItemMouse, 0x14>(row)(report_ref(row), area, x, y - row->rowY)) {
        if (area->flags & 4) clear_report_selection(area, true);
        return;
    }
    area->anchor = row;
    if (area->flags & 0x400) {
        const auto window = resolve_view_context_00406190(report_ref(area), nullptr);
        const auto modifiers = field<DWORD, 0x18>(window);
        if (modifiers & 4) {
            row->selected = !row->selected;
            invalidate_report(area);
            change_report_selection(area, row, true, true);
            return;
        }
        if ((modifiers & 1) && area->selected) {
            select_report_range(area, area->selected, row);
            return;
        }
        if (area->selected == row && clear_report_selection(area, false) == 1) area->selected = row;
        row->selected = 1;
    } else row->selected = (area->flags & 0xa) == 8 ? !row->selected : 1;
    change_report_selection(area, row, false, true);
}
void __fastcall report_area_down(Ref view, void*, LONG x, LONG y, DWORD button) {
    container_button_down_00406c80(view, nullptr, x, y, button);
    auto* const area = reinterpret_cast<HostReportArea*>(view);
    translate_report_hit(area, x, y);
    if (button != 1) {
        request_component_focus_00406100(view);
        select_report_at(area, x, y);
    }
    if (auto row = area->hover) {
        method<ItemClick, 0x30>(row)(report_ref(row), area, x, y - row->rowY, button);
        dispatch_report_click(area, 0x17, button);
    }
}
void __fastcall report_area_up(Ref view, void*, LONG x, LONG y, DWORD button) {
    container_button_up_00406c40(view, nullptr, x, y, button);
    auto* const area = reinterpret_cast<HostReportArea*>(view);
    translate_report_hit(area, x, y);
    if (auto row = area->hover) {
        method<ItemClick, 0x34>(row)(report_ref(row), area, x, y - row->rowY, button);
        dispatch_report_click(area, 0x18, button);
    }
}
void __fastcall report_area_enter(Ref view, void*, LONG x, LONG y) {
    container_pointer_enter_00406af0(view, nullptr, x, y);
    translate_report_hit(reinterpret_cast<HostReportArea*>(view), x, y);
}
void __fastcall report_area_leave(Ref view, void*) {
    container_pointer_leave_00406b20(view, nullptr);
    auto* const area = reinterpret_cast<HostReportArea*>(view);
    if (auto row = area->hover) {
        method<ItemLeave, 0x24>(row)(report_ref(row), area);
        reset_report_hover(area, nullptr);
    }
    if (area->flags & 4) clear_report_selection(area, true);
}
void __fastcall report_area_move(Ref view, void*, LONG x, LONG y) {
    container_pointer_move_00406b70(view, nullptr, x, y);
    auto* const area = reinterpret_cast<HostReportArea*>(view);
    translate_report_hit(area, x, y);
    if (area->flags & 2) select_report_at(area, x, y);
    if (auto row = area->hover) method<ItemMouse, 0x28>(row)(report_ref(row), area, x, y - row->rowY);
}
void __fastcall report_area_drag(Ref view, void*, LONG x, LONG y) {
    container_drag_00406c10(view, nullptr, x, y);
    auto* const area = reinterpret_cast<HostReportArea*>(view);
    if (area->flags & 2) {
        translate_report_hit(area, x, y);
        select_report_at(area, x, y);
    } else translate_scroll_coordinates_00412a90(view, x, y);
    if (auto row = area->hover) method<ItemMouse, 0x2c>(row)(report_ref(row), area, x, y - row->rowY);
}
BYTE __fastcall report_area_key(Ref view, void*, DWORD key) {
    if (container_key_down_004079e0(view, nullptr, key)) return 1;
    auto* const area = reinterpret_cast<HostReportArea*>(view);
    auto& g = report_geometry(area);
    const bool backward = key == VK_UP || key == VK_PRIOR;
    const bool vertical = backward || key == VK_DOWN || key == VK_NEXT;
    if (!area->anchor && !vertical) return 0;
    if (key == VK_LEFT || key == VK_RIGHT) {
        g.x += key == VK_LEFT ? -10 : 10;
        layout_report_scroll(area);
        return 1;
    }
    if (!vertical) return 0;
    LONG y = g.y;
    if (auto anchor = area->anchor) {
        y = anchor->rowY;
        if (key == VK_UP) --y;
        else if (key == VK_DOWN) y += anchor->rowHeight + 1;
        else if (key == VK_NEXT) y += g.viewHeight;
        else y += static_cast<LONG>(anchor->rowHeight) + 1 - g.viewHeight;
        if (area->flags & 0x800) {
            if (y < 0) y = g.contentHeight;
            else if (y >= g.contentHeight) y = 0;
        } else if (y == -1) { layout_report_scroll(area); return 1; }
    }
    auto* first = report_row_at(area, y);
    if (first == area->end) return 0;
    if (!area->anchor && g.y > static_cast<LONG>((*first)->rowY + (*first)->rowHeight)) return 0;
    const auto count = static_cast<int>(report_count(area->rows, area->end));
    const auto start = static_cast<int>(first - area->rows);
    const int step = backward ? -1 : 1;
    HostPatchRow* chosen = nullptr;
    for (int i = start; i >= 0 && i < count && !chosen; i += step)
        if (area->rows[i]->visible) chosen = area->rows[i];
    for (int i = start - step; i >= 0 && i < count && !chosen; i -= step)
        if (area->rows[i]->visible) chosen = area->rows[i];
    if (chosen) {
        const auto window = resolve_view_context_00406190(view, nullptr);
        if (area->selected && (area->flags & 0x400) && (field<DWORD, 0x18>(window) & 1))
            select_report_range(area, area->selected, chosen);
        else {
            chosen->selected = 1;
            change_report_selection(area, chosen, false, true);
        }
        area->anchor = chosen;
        const auto bottom = static_cast<LONG>(chosen->rowY + chosen->rowHeight);
        if (g.viewHeight + g.y < bottom) g.y = field<LONG, 0x108>(area) - g.viewHeight + bottom;
        if (static_cast<LONG>(chosen->rowY) < g.y) g.y = chosen->rowY;
    }
    layout_report_scroll(area);
    return 1;
}

Ref find_report_header_edge(HostReportHeader* header, LONG x) {
    header->dragging = -1;
    const auto count = report_count(header->captions, header->end);
    for (unsigned i = 0; i < count; ++i) {
        auto button = header->captions[i].button;
        if (!button) continue;
        const auto left = field<LONG, 0x10>(button), width = field<LONG, 0x18>(button);
        if (x < left || x > left + width) continue;
        const auto edge = (std::min)(5L, width / 4);
        if (i && x - left < edge) --i;
        else if (edge <= width - x + left) return nullptr;
        if (i >= report_column_count(header->area) || !header->area->columns[i].sizing) return nullptr;
        header->dragging = static_cast<int>(i);
        header->dragOrigin = x - header->area->columns[i].width;
        return header->dragButton = header->captions[i].button;
    }
    return nullptr;
}
void __fastcall report_header_down(Ref view, void*, LONG x, LONG y, DWORD button) {
    if (!button && find_report_header_edge(reinterpret_cast<HostReportHeader*>(view), x)) return;
    container_button_down_00406c80(view, nullptr, x, y, button);
}
void __fastcall report_header_up(Ref view, void*, LONG x, LONG y, DWORD button) {
    auto* const header = reinterpret_cast<HostReportHeader*>(view);
    if (!button && header->dragging != -1) { header->dragging = -1; return; }
    container_button_up_00406c40(view, nullptr, x, y, button);
}
void __fastcall report_header_leave(Ref view, void*) {
    reinterpret_cast<HostReportHeader*>(view)->dragging = -1;
    container_pointer_leave_00406b20(view, nullptr);
}
void __fastcall report_header_move(Ref view, void*, LONG x, LONG y) {
    container_pointer_move_00406b70(view, nullptr, x, y);
    using Cursor = void (__thiscall*)(Ref, Ref);
    if (find_report_header_edge(reinterpret_cast<HostReportHeader*>(view), x))
        method<Cursor, 0x74>(view)(view, guarded_reference_004c896c);
    else if (field<Ref, 0x84>(view) == guarded_reference_004c896c) method<Cursor, 0x74>(view)(view, nullptr);
}
void __fastcall report_header_drag(Ref view, void*, LONG x, LONG y) {
    auto* const header = reinterpret_cast<HostReportHeader*>(view);
    if (header->dragging < 0) { container_drag_00406c10(view, nullptr, x, y); return; }
    set_report_column_width_004110f0(header->area, nullptr, header->dragging, (std::max)(0L, x - header->dragOrigin));
    method<void (__thiscall*)(Ref, Ref), 0x74>(view)(view, guarded_reference_004c896c);
}
void __fastcall report_header_event(Ref view, void*, ComponentEvent* event) {
    auto* const header = reinterpret_cast<HostReportHeader*>(view);
    if (event->code == 0xf && event->source &&
        field<unsigned, 0x24>(event->source) < report_column_count(header->area) &&
        field<unsigned, 0x24>(event->source) < report_count(header->captions, header->end)) {
        const auto column = field<unsigned, 0x24>(event->source);
        auto& order = header->captions[column].sort;
        if (header->sortedColumn == column || order == 2) order = order == 0;
        header->sortedColumn = column;
        auto* area = header->area;
        area->sortColumn = column;
        area->sort = order;
        area->compareCells = area->columns[column].compare;
        sort_report_rows(area);
        return;
    }
    component_event_00405ea0(view, nullptr, event);
}
void __fastcall resize_report_header(Ref view, void*) {
    container_resize_004067e0(view, nullptr);
    refresh_report_header(reinterpret_cast<HostReportHeader*>(view));
}
void destroy_report_header(HostReportHeader* header) {
    crt_free_0048f17d(header->captions); // Caption entries borrow their buttons from the container.
    destroy_container_00406550(reinterpret_cast<RootView*>(header));
}
Ref __fastcall delete_report_header(Ref view, void*, unsigned flags) {
    destroy_report_header(reinterpret_cast<HostReportHeader*>(view));
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}
void destroy_report_area(HostReportArea* area) {
    for (auto* col = area->columns; col != area->columnsEnd; ++col) release(col->container);
    crt_free_0048f17d(area->columns);
    release(area->searchItem);
    release(area->font);
    for (auto* row = area->rows; row != area->end; ++row) release(*row);
    crt_free_0048f17d(area->rows);
    destroy_scroll_area_0040a400(report_ref(area));
}
Ref __fastcall delete_report_area(Ref view, void*, unsigned flags) {
    destroy_report_area(reinterpret_cast<HostReportArea*>(view));
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}
Ref __fastcall delete_report_list(Ref view, void*, unsigned flags) {
    release(field<HostReportHeader*, 0xb4>(view));
    destroy_scrollbar_scroller(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}
void __fastcall resize_report_list(Ref view, void*) {
    resize_ms_scroll_container_0040d880(view, nullptr);
    const auto area = field<Ref, 0x94>(view);
    const auto height = field<LONG, 0xac>(view);
    set_view_frame_00405840(field<Ref, 0xb4>(view), field<LONG, 0x10>(area),
        field<LONG, 0x14>(area) - height, field<LONG, 0x18>(area), height, true);
}

NativeMethod const report_list_vtable_004a8300[45]{
    SIERRAUP_SCROLL_SLOTS(delete_report_list, resize_report_list, paint_ms_scroll_container_0040d970,
        scroller_button_down_00412bf0, container_drag_00406c10, container_forward_wheel_00406bb0,
        container_set_cursor_00407690, scrollbar_scroller_event_00412e00,
        container_child_visibility_004077f0, container_invalidate_behind_00406cc0),
    REPORT_SLOT(sync_scrollbar_scroller_00412e50),
};
NativeMethod const report_header_vtable_004a824c[44] = {
    REPORT_SLOT(delete_report_header), REPORT_SLOT(component_position_changed_004036a0),
    REPORT_SLOT(resize_report_header), REPORT_SLOT(component_apply_layout_004059f0),
    REPORT_SLOT(component_needs_paint_00405a00), REPORT_SLOT(container_restore_00406810),
    REPORT_SLOT(container_paint_004068e0), REPORT_SLOT(container_accept_point_00406980),
    REPORT_SLOT(container_pointer_enter_00406af0), REPORT_SLOT(report_header_leave),
    REPORT_SLOT(report_header_down), REPORT_SLOT(report_header_up), REPORT_SLOT(report_header_move),
    REPORT_SLOT(report_header_drag), REPORT_SLOT(container_forward_wheel_00406bb0),
    REPORT_SLOT(container_forward_pointer_notice_00406bf0), REPORT_SLOT(container_scan_owners_004075b0),
    REPORT_SLOT(container_gain_focus_00407730), REPORT_SLOT(container_lose_focus_00407750),
    REPORT_SLOT(container_forward_key_char_00407a50), REPORT_SLOT(container_key_down_004079e0),
    REPORT_SLOT(container_forward_key_up_00407a30), REPORT_SLOT(container_approve_children_00407a70),
    REPORT_SLOT(component_forward_bounds_00405b30), REPORT_SLOT(component_invalidate_00405b60),
    REPORT_SLOT(container_mark_dirty_00406d40), REPORT_SLOT(container_attach_00406d80),
    REPORT_SLOT(container_drop_snapshots_00406da0), REPORT_SLOT(base_manager_bounds_00401ee0),
    REPORT_SLOT(container_set_cursor_00407690), REPORT_SLOT(report_header_event),
    REPORT_SLOT(container_hovered_00401100), REPORT_SLOT(component_default_zero_00401ec0),
    REPORT_SLOT(component_default_zero_00401ec0), REPORT_SLOT(component_default_ffff_004010d0),
    REPORT_SLOT(component_default_ffff_004010d0), REPORT_SLOT(container_hit_test_004069c0),
    REPORT_SLOT(container_forward_hit_004010e0), REPORT_SLOT(container_focus_child_00407770),
    REPORT_SLOT(container_track_owner_004074f0), REPORT_SLOT(container_child_visibility_004077f0),
    REPORT_SLOT(container_invalidate_behind_00406cc0), REPORT_SLOT(container_remove_child_00407070),
    REPORT_SLOT(container_find_tag_00407aa0),
};
NativeMethod const report_area_vtable_004a85e4[49] = {
    REPORT_SLOT(delete_report_area), REPORT_SLOT(component_position_changed_004036a0),
    REPORT_SLOT(resize_report_area), REPORT_SLOT(component_apply_layout_004059f0),
    REPORT_SLOT(component_needs_paint_00405a00), REPORT_SLOT(container_restore_00406810),
    REPORT_SLOT(paint_report_background), REPORT_SLOT(container_accept_point_00406980),
    REPORT_SLOT(report_area_enter), REPORT_SLOT(report_area_leave),
    REPORT_SLOT(report_area_down), REPORT_SLOT(report_area_up), REPORT_SLOT(report_area_move),
    REPORT_SLOT(report_area_drag), REPORT_SLOT(scroll_area_wheel_00412ad0),
    REPORT_SLOT(container_forward_pointer_notice_00406bf0), REPORT_SLOT(container_scan_owners_004075b0),
    REPORT_SLOT(container_gain_focus_00407730), REPORT_SLOT(container_lose_focus_00407750),
    REPORT_SLOT(container_forward_key_char_00407a50), REPORT_SLOT(report_area_key),
    REPORT_SLOT(container_forward_key_up_00407a30), REPORT_SLOT(container_approve_children_00407a70),
    REPORT_SLOT(component_forward_bounds_00405b30), REPORT_SLOT(component_invalidate_00405b60),
    REPORT_SLOT(container_mark_dirty_00406d40), REPORT_SLOT(container_attach_00406d80),
    REPORT_SLOT(container_drop_snapshots_00406da0), REPORT_SLOT(base_manager_bounds_00401ee0),
    REPORT_SLOT(container_set_cursor_00407690), REPORT_SLOT(update_control_event_00442510),
    REPORT_SLOT(container_hovered_00401100), REPORT_SLOT(component_default_zero_00401ec0),
    REPORT_SLOT(component_default_zero_00401ec0), REPORT_SLOT(component_default_ffff_004010d0),
    REPORT_SLOT(component_default_ffff_004010d0), REPORT_SLOT(container_hit_test_004069c0),
    REPORT_SLOT(container_forward_hit_004010e0), REPORT_SLOT(container_focus_child_00407770),
    REPORT_SLOT(container_track_owner_004074f0), REPORT_SLOT(container_child_visibility_004077f0),
    REPORT_SLOT(container_invalidate_behind_00406cc0), REPORT_SLOT(container_remove_child_00407070),
    REPORT_SLOT(container_find_tag_00407aa0), REPORT_SLOT(apply_report_scroll),
    REPORT_SLOT(component_position_changed_004036a0), REPORT_SLOT(paint_report_columns),
    REPORT_SLOT(reset_report_hover), REPORT_SLOT(component_position_changed_004036a0),
};

HostReportArea* construct_report_area(void* storage) {
    auto* const area = ::new (storage) HostReportArea{};
    const auto view = construct_scroll_area_00412550(storage);
    UpdaterCleanup base{[&] { destroy_report_area(area); }};
    field<NativeMethod const*, 0>(area) = report_area_vtable_004a85e4;
    area->flags = 0xb0;
    area->searchIndex = -1;
    area->sort = 2;
    area->cellMargin = 5;
    area->stretchColumn = -1;
    area->selectionWidth = -1;
    const auto& colors = scroll_widget_colors(view).colors;
    area->color = colors[14];
    area->selectionBackground = colors[7];
    area->selectionForeground = colors[8];
    area->selectionMode = 2;
    field<ScrollBackground, 0xf4>(area).fill = colors[13];
    const ScopedCountedString name([](CountedString& value) {
        initialize_updater_string(value);
        fill_startup_text(value, "ListArea");
    });
    area->font = retain(lookup_component_font_004061f0(view, nullptr, &name.value));
    set_view_flags_00405eb0(view, 8, true);
    auto& geometry = report_geometry(area);
    geometry.left = geometry.top = geometry.right = geometry.bottom = 2;
    reserve_report_entries(area->rows, area->end, area->capacity, 11000);
    set_report_columns_00410ec0(area, nullptr, 1);
    base.dismiss();
    return area;
}
HostReportHeader* construct_report_header(void* storage, HostReportArea* area) {
    auto* const header = ::new (storage) HostReportHeader{};
    construct_root_view_00406210(storage);
    field<NativeMethod const*, 0>(header) = report_header_vtable_004a824c;
    set_view_flags_00405eb0(report_ref(header), 0x2000, true);
    header->area = area;
    area->header = header;
    header->dragging = -1;
    header->sortedColumn = static_cast<unsigned>(-1);
    return header;
}
} // namespace

NativeMethod const report_multi_list_item_vtable_004a8760[14]{
    REPORT_SLOT(delete_report_item), REPORT_SLOT(paint_report_row), REPORT_SLOT(measure_report_row),
    REPORT_SLOT(attach_report_row), REPORT_SLOT(compare_report_rows), REPORT_SLOT(accept_report_row),
    REPORT_SLOT(position_report_row), REPORT_SLOT(report_item_contains), REPORT_SLOT(enter_report_row),
    REPORT_SLOT(leave_report_row), REPORT_SLOT(move_report_row), REPORT_SLOT(drag_report_row),
    REPORT_SLOT(click_report_row<0x30>), REPORT_SLOT(click_report_row<0x34>),
};
NativeMethod const list_item_clicked_event_vtable_004a7b08[2]{
    REPORT_SLOT(delete_report_click), REPORT_SLOT(deliver_report_click),
};
#undef REPORT_SLOT

HostReportList* __fastcall construct_ms_report_list_0040de30(void* storage) {
    const ScopedText area{retain(report_ref(allocate_view(sizeof(HostReportArea), construct_report_area)))};
    auto* const view = static_cast<Ref>(storage);
    construct_ms_scroll_container_0040d4c0(view, nullptr, area.object);
    field<Ref, 0xb4>(view) = nullptr;
    UpdaterCleanup base{[&] { delete_report_list(view, nullptr, 0); }};
    field<NativeMethod const*, 0>(view) = report_list_vtable_004a8300;
    assign_reference(field<Ref, 0xb4>(view), allocate_view(sizeof(HostReportHeader), [&](void* p) {
        return report_ref(construct_report_header(p, reinterpret_cast<HostReportArea*>(area.object)));
    }));
    select_root_handler_00406e40(reinterpret_cast<RootView*>(view), nullptr, field<Ref, 0xb4>(view));
    field<LONG, 0xac>(view) = 15;
    base.dismiss();
    return reinterpret_cast<HostReportList*>(view);
}

void __fastcall set_report_column_caption_0040dd60(HostReportHeader* header, void*, unsigned column, const Ref* text) {
    const ScopedText button{retain(allocate_view(0x7c, [&](void* p) {
        return construct_ms_button_0040c600(static_cast<Ref>(p), nullptr, text);
    }))};
    set_view_flags_00405eb0(button.object, 8, false);
    field<BYTE, 0x6a>(button.object) = 0;
    field<BYTE, 0x68>(button.object) = 0;
    field<BYTE, 0x2d>(field<Ref, 0x60>(button.object)) = 0;
    field<BYTE, 0x6e>(button.object) = 0;
    field<BYTE, 0x6d>(button.object) = static_cast<BYTE>(header->alignment + 2);
    field<BYTE, 0x78>(button.object) = 1;
    header->dragging = -1;
    reserve_report_entries(header->captions, header->end, header->capacity, column + 1);
    while (report_count(header->captions, header->end) <= column) *header->end++ = {nullptr, 2};
    auto& entry = header->captions[column];
    if (entry.button) method<void (__thiscall*)(Ref, Ref), 0xa8>(header)(report_ref(header), entry.button);
    field<unsigned, 0x24>(button.object) = column;
    entry.button = button.object;
    select_root_handler_00406e40(reinterpret_cast<RootView*>(header), nullptr, button.object);
    refresh_report_header(header);
}

void __fastcall begin_report_update_0040a640(HostReportArea* area) { ++area->updates; }
void __fastcall end_report_update_0040a650(HostReportArea* area) {
    if (--area->updates >= 1) return;
    area->updates = 0;
    format_report_rows(area);
    sort_report_rows(area);
}
void __fastcall clear_report_rows_0040a680(HostReportArea* area) {
    auto& g = report_geometry(area);
    g.contentHeight = g.contentWidth = g.x = g.y = 0;
    clear_report_selection(area, true);
    area->selected = area->anchor = nullptr;
    if (area->hover) reset_report_hover(area, nullptr);
    for (auto* row = area->rows; row != area->end; ++row) release(*row);
    area->end = area->rows;
    layout_report_scroll(area);
}
void __fastcall select_report_row_0040afa0(HostReportArea* area, void*, int index, BYTE notify) {
    if (static_cast<unsigned>(index) < report_count(area->rows, area->end)) {
        auto* row = area->rows[index];
        row->selected = 1;
        area->anchor = row;
        change_report_selection(area, row, false, notify != 0);
    } else {
        change_report_selection(area, nullptr, false, notify != 0);
        area->anchor = nullptr;
    }
}
void __fastcall set_report_columns_00410ec0(HostReportArea* area, void*, unsigned count) {
    reserve_report_entries(area->columns, area->columnsEnd, area->columnsCapacity, count);
    auto size = report_column_count(area);
    while (size > count) { release((--area->columnsEnd)->container); --size; }
    while (size < count) { *area->columnsEnd++ = {nullptr, 0, 0, nullptr, 1}; ++size; }
    area->totalWidth = 0;
    for (auto* col = area->columns; col != area->columnsEnd; ++col) {
        if (!col->container) {
            assign_reference(col->container, allocate_view(0x98, [&](void* p) {
                construct_root_view_00406210(p);
                field<NativeMethod const*, 0>(p) = scroll_inner_vtable_004a86ac;
                field<Ref, 0x94>(p) = report_ref(area);
                return static_cast<Ref>(p);
            }));
            select_root_handler_00406e40(field<RootView*, 0x94>(area), nullptr, col->container);
        }
        area->totalWidth += col->width;
    }
    if (area->header) refresh_report_header(area->header);
    layout_report_scroll(area);
}
void __fastcall set_report_column_width_004110f0(HostReportArea* area, void*, unsigned index, int width) {
    if (index >= report_column_count(area)) return;
    auto& column = area->columns[index];
    auto delta = (std::max)(0L, static_cast<LONG>(width)) - column.width;
    if (column.sizing == 2) {
        auto* next = &column + 1;
        while (next != area->columnsEnd && next->sizing != 2) ++next;
        if (next == area->columnsEnd) return;
        delta = (std::min)(delta, next->width);
        next->width -= delta;
    } else {
        if (area->maxWidth > 0 && delta > 0 && area->totalWidth + delta > area->maxWidth)
            delta = (std::max)(0L, area->maxWidth - area->totalWidth);
        area->totalWidth += delta;
    }
    column.width += delta;
    LONG x = 0;
    for (auto* col = area->columns; col != area->columnsEnd; ++col) {
        if (col->container) set_view_position_004057b0(col->container, x, 0, true);
        col->x = x;
        x += col->width;
    }
    if (area->header) refresh_report_header(area->header);
    layout_report_scroll(area);
}
HostPatchRow* __fastcall insert_report_row_00411680(HostReportArea* area, void*, HostPatchRow* row, int index) {
    const ScopedText owner{retain(report_ref(row))};
    const auto size = report_count(area->rows, area->end);
    auto position = static_cast<unsigned>(index) <= size ? static_cast<unsigned>(index) : size;
    if (!area->updates && area->sort != 2 && size) {
        position = static_cast<unsigned>(std::lower_bound(area->rows, area->end, row,
            [area](HostPatchRow* lhs, HostPatchRow* rhs) { return compare_sorted_report_rows(area, lhs, rhs) < 0; }) - area->rows);
    }
    const auto item = report_ref(row);
    method<ItemAttach, 0xc>(row)(item, area, field<Ref, 0x94>(area));
    method<ItemMeasure, 8>(row)(item, area);
    row->rowHeight = (std::max)(DWORD{1}, row->rowHeight);
    row->selected = 0;
    reserve_report_entries(area->rows, area->end, area->capacity, size + 1);
    auto* const slot = area->rows + position;
    std::memmove(slot + 1, slot, (size - position) * sizeof(*slot));
    *slot = retain(row);
    ++area->end;
    if (static_cast<int>(position) <= area->searchIndex) ++area->searchIndex;
    auto& g = report_geometry(area);
    if (position == size) {
        method<ItemPosition, 0x18>(row)(item, 0, g.contentHeight);
        g.contentHeight += row->rowHeight;
        g.contentWidth = (std::max)(g.contentWidth, static_cast<LONG>(row->rowWidth));
        layout_report_scroll(area);
    } else {
        if (position <= area->firstVisible && g.viewHeight < g.contentHeight) g.y += row->rowHeight;
        if (!area->updates) format_report_rows(area);
        else row->rowY = (std::min)(position ? slot[-1]->rowY + 1 : 1u, slot[1]->rowY);
    }
    return row;
}
Ref __fastcall set_report_cell_text_00411720(HostReportArea* area, void*, unsigned row, unsigned column,
                                           const Ref* text, Ref image) {
    const ScopedText cell{retain(report_ref(allocate_view(sizeof(ReportTextCell), [&](void* p) {
        return ::new (p) ReportTextCell{report_text_vtable_004a7b14, 0, 0, 1, 0, 0, 0,
            retain(*text), area->color, retain(area->font), retain(image)};
    })))};
    if (column >= report_column_count(area) || row >= report_count(area->rows, area->end)) return nullptr;
    auto* const item = area->rows[row];
    reserve_report_entries(item->cells, item->end, item->capacity, column + 1);
    while (report_count(item->cells, item->end) <= column) *item->end++ = nullptr;
    assign_reference(item->cells[column], cell.object);
    const auto oldHeight = item->rowHeight;
    method<ItemAttach, 0xc>(item)(report_ref(item), area, field<Ref, 0x94>(area));
    method<ItemMeasure, 8>(item)(report_ref(item), area);
    item->rowHeight = (std::max)(DWORD{1}, item->rowHeight);
    if (!area->updates) {
        auto& g = report_geometry(area);
        if (static_cast<LONG>(item->rowY) <= g.y && g.viewHeight < g.contentHeight)
            g.y += static_cast<LONG>(item->rowHeight - oldHeight);
        format_report_rows(area);
    }
    return report_ref(item);
}
