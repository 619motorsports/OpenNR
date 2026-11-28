// SierraUp's native Scrollbar and Scroller families. ScrollArea is a borrowed
// ABI here: the Scroller owns a Ref and uses the area's actual virtual slots.
namespace {

extern NativeMethod const ms_arrow_button_vtable_004a7ca0[37];
extern NativeMethod const ms_scroll_thumb_vtable_004a7d38[36];
extern NativeMethod const scrollbar_vtable_004a89c8[44];
extern NativeMethod const ms_scrollbar_vtable_004a7f04[44];
extern NativeMethod const scrollbar_scroller_vtable_004a8910[45];
extern NativeMethod const ms_scroll_container_vtable_004a7fb8[45];

struct ScrollbarStorage {
    alignas(4) std::byte container[0x94];
    Ref decrement, increment, track, thumb;
    BYTE proportionalThumb, vertical;
    LONG position, page, total, decrementStep, incrementStep, pageStep;
    LONG dragX, dragY;
};
struct MSScrollbarStorage {
    ScrollbarStorage bar;
    BYTE suppressTrackFill;
};
struct ScrollbarScrollerStorage {
    alignas(4) std::byte container[0x94];
    Ref area, horizontal, vertical;
    int verticalRule, horizontalRule;
    BYTE resolvingRules;
};
struct MSScrollContainerStorage {
    ScrollbarScrollerStorage scroller;
    LONG headerHeight;
    BYTE recessedFrame, paintFrame;
};
static_assert(sizeof(ScrollbarStorage) == 0xc8 && offsetof(ScrollbarStorage, decrement) == 0x94 &&
              offsetof(ScrollbarStorage, track) == 0x9c && offsetof(ScrollbarStorage, thumb) == 0xa0 &&
              offsetof(ScrollbarStorage, vertical) == 0xa5 && offsetof(ScrollbarStorage, position) == 0xa8 &&
              offsetof(ScrollbarStorage, pageStep) == 0xbc && offsetof(ScrollbarStorage, dragX) == 0xc0);
static_assert(sizeof(MSScrollbarStorage) == 0xcc && offsetof(MSScrollbarStorage, suppressTrackFill) == 0xc8);
static_assert(sizeof(ScrollbarScrollerStorage) == 0xac && offsetof(ScrollbarScrollerStorage, area) == 0x94 &&
              offsetof(ScrollbarScrollerStorage, horizontal) == 0x98 && offsetof(ScrollbarScrollerStorage, vertical) == 0x9c &&
              offsetof(ScrollbarScrollerStorage, verticalRule) == 0xa0 && offsetof(ScrollbarScrollerStorage, resolvingRules) == 0xa8);
static_assert(sizeof(MSScrollContainerStorage) == 0xb4 && offsetof(MSScrollContainerStorage, headerHeight) == 0xac &&
              offsetof(MSScrollContainerStorage, recessedFrame) == 0xb0);

ScrollbarStorage& scroll_bar(Ref view) { return *reinterpret_cast<ScrollbarStorage*>(view); }
ScrollbarScrollerStorage& scroll_scroller(Ref view) { return *reinterpret_cast<ScrollbarScrollerStorage*>(view); }

bool scroll_widget_visible(Ref view) { return !(field<DWORD, 0x20>(view) & 1u); }
bool scroll_widget_enabled(Ref view) { return !(field<DWORD, 0x20>(view) & 0x80u); }

const ManagerColorScheme& scroll_widget_colors(Ref view) {
    const auto* window = reinterpret_cast<const Window*>(resolve_view_context_00406190(view, nullptr));
    return *reinterpret_cast<const ManagerColorScheme*>(window->manager->colorScheme);
}

// 0041B280: origin applies to position only, not extent.
void fill_scroll_rect(ImageGraphics* graphics, LONG x, LONG y, LONG w, LONG h) {
    method<GraphicsLine, 0x1c>(graphics)(graphics, add_text_width(graphics->x, x),
        add_text_width(graphics->y, y), w, h);
}

Ref construct_ms_arrow_button_0040c7a0(Ref view, DWORD direction) {
    construct_button_00404f60(view);
    field<NativeMethod const*, 0>(view) = ms_arrow_button_vtable_004a7ca0;
    field<DWORD, 0x60>(view) = direction;
    set_button_flags_00405050(view, ButtonRepeat, true);
    return view;
}

void destroy_ms_arrow_button_0040c820(Ref view) {
    field<NativeMethod const*, 0>(view) = ms_arrow_button_vtable_004a7ca0;
    destroy_button_00404fb0(view);
}

Ref __fastcall delete_ms_arrow_button_0040c800(Ref view, void*, unsigned flags) {
    destroy_ms_arrow_button_0040c820(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

// 0040C830: the marker is four lines. Disabled arrows add the stock bevel
// highlights; the final down/right point uses the color-specific pixel slot.
void __fastcall paint_ms_arrow_button_0040c830(Ref view, void*, ImageGraphics* graphics) {
    component_draw_00405a70(view, nullptr, graphics);
    const auto& scheme = scroll_widget_colors(view);
    const bool pressed = (button_flags(view) & ButtonPressed) != 0;
    const auto w = field<LONG, 0x18>(view), h = field<LONG, 0x1c>(view);
    set_button_paint_color(graphics, scheme.colors[1]);
    draw_button_rectangle<0x1c>(graphics, w, h);
    draw_button_alternate_bevel_0040bef0(graphics, 0, w, h, pressed, scheme);
    if (pressed) translate_button_paint(graphics, 1);
    const auto x = w / 2, y = h / 2;
    const bool disabled = !scroll_widget_enabled(view);
    set_button_paint_color(graphics, scheme.colors[disabled ? 6 : 5]);
    const auto line = [&](LONG x1, LONG y1, LONG x2, LONG y2) {
        draw_button_edge(graphics, x1, y1, x2, y2);
    };
    const auto highlight = [&](LONG px, LONG py) {
        using Pixel = void (__thiscall*)(ImageGraphics*, LONG, LONG, DWORD);
        method<Pixel, 0xc>(graphics)(graphics, add_text_width(graphics->x, px),
            add_text_width(graphics->y, py), scheme.colors[2]);
    };
    switch (field<DWORD, 0x60>(view)) {
    case 0: // up
        for (LONG i = 0; i != 4; ++i) line(x - i, y - 2 + i, x + i, y - 2 + i);
        if (disabled) {
            set_button_paint_color(graphics, scheme.colors[2]);
            line(x - 2, y + 2, x + 4, y + 2);
        }
        break;
    case 1: // down
        for (LONG i = 0; i != 4; ++i) {
            line(x - 3 + i, y - 2 + i, x + 3 - i, y - 2 + i);
            if (disabled && i > 0) {
                set_button_paint_color(graphics, scheme.colors[2]);
                line(x + 4 - i, y - 2 + i, x + 5 - i, y - 2 + i);
                set_button_paint_color(graphics, scheme.colors[6]);
            }
        }
        if (disabled) highlight(x + 1, y + 2);
        break;
    case 2: // right
        for (LONG i = 0; i != 4; ++i) {
            line(x + 1 - i, y - i, x + 1 - i, y + i);
            if (disabled && i < 3) {
                set_button_paint_color(graphics, scheme.colors[2]);
                line(x + 1 - i, y + i + 1, x + 1 - i, y + i + 2);
                set_button_paint_color(graphics, scheme.colors[6]);
            }
        }
        if (disabled) highlight(x + 2, y + 1);
        break;
    case 3: // left
        for (LONG i = 0; i != 4; ++i) line(x - 2 + i, y - i, x - 2 + i, y + i);
        if (disabled) {
            set_button_paint_color(graphics, scheme.colors[2]);
            line(x + 2, y - 2, x + 2, y + 4);
        }
        break;
    }
    if (pressed) translate_button_paint(graphics, -1);
}

Ref construct_ms_scroll_thumb_0040cbd0(Ref view) {
    initialize_root_handler(view);
    field<NativeMethod const*, 0>(view) = ms_scroll_thumb_vtable_004a7d38;
    return view;
}

void destroy_ms_scroll_thumb_0040cc10(Ref view) {
    field<NativeMethod const*, 0>(view) = ms_scroll_thumb_vtable_004a7d38;
    destroy_root_handler_base_004056c0(view);
}

Ref __fastcall delete_ms_scroll_thumb_0040cbf0(Ref view, void*, unsigned flags) {
    destroy_ms_scroll_thumb_0040cc10(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

void __fastcall paint_ms_scroll_thumb_0040cc20(Ref view, void*, ImageGraphics* graphics) {
    component_draw_00405a70(view, nullptr, graphics);
    const auto& scheme = scroll_widget_colors(view);
    const auto width = field<LONG, 0x18>(view), height = field<LONG, 0x1c>(view);
    set_button_paint_color(graphics, scheme.colors[1]);
    draw_button_rectangle<0x1c>(graphics, width, height);
    draw_button_alternate_bevel_0040bef0(graphics, 0, width, height, false, scheme);
}

Ref construct_scrollbar_00413100(Ref view, BYTE vertical) {
    construct_root_view_00406210(view);
    auto& bar = scroll_bar(view);
    bar.decrement = bar.increment = bar.track = bar.thumb = nullptr;
    bar.position = bar.page = bar.total = 0;
    bar.decrementStep = bar.incrementStep = 10;
    bar.pageStep = 50;
    bar.vertical = vertical;
    bar.proportionalThumb = 1;
    field<NativeMethod const*, 0>(view) = scrollbar_vtable_004a89c8;
    return view;
}

void destroy_scrollbar_00413190(Ref view) {
    auto& bar = scroll_bar(view);
    field<NativeMethod const*, 0>(view) = scrollbar_vtable_004a89c8;
    UpdaterCleanup base{[&] { destroy_container_00406550(reinterpret_cast<RootView*>(view)); }};
    UpdaterCleanup decrement{[&] { release(bar.decrement); }};
    UpdaterCleanup increment{[&] { release(bar.increment); }};
    UpdaterCleanup track{[&] { release(bar.track); }};
    release(bar.thumb);
}

Ref __fastcall delete_scrollbar_00413170(Ref view, void*, unsigned flags) {
    destroy_scrollbar_00413190(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

Ref __fastcall delete_ms_scrollbar_0040d3f0(Ref view, void*, unsigned flags) {
    destroy_scrollbar_00413190(view); // 0040D410 tail jumps to the base destructor.
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

Ref allocate_scroll_track() {
    return allocate_view(0x60, [](void* storage) { return construct_button_00404f60(static_cast<Ref>(storage)); });
}

void attach_scrollbar_children_00413280(Ref view) {
    auto& bar = scroll_bar(view);
    if (!bar.track) assign_reference(bar.track, allocate_scroll_track());
    field<LONG, 0x24>(bar.decrement) = 0;
    field<LONG, 0x24>(bar.increment) = 1;
    field<LONG, 0x24>(bar.thumb) = 2;
    field<LONG, 0x24>(bar.track) = 3;
    set_button_flags_00405050(bar.decrement, ButtonRepeat, true);
    set_button_flags_00405050(bar.increment, ButtonRepeat, true);
    set_button_flags_00405050(bar.track, ButtonRepeat, true);
    auto* const base = reinterpret_cast<RootView*>(view);
    select_root_handler_00406e40(base, nullptr, bar.track);
    select_root_handler_00406e40(base, nullptr, bar.thumb);
    select_root_handler_00406e40(base, nullptr, bar.decrement);
    select_root_handler_00406e40(base, nullptr, bar.increment);
}

Ref __fastcall construct_ms_scrollbar_0040d120(Ref view, void*, BYTE vertical) {
    auto& storage = *::new (view) MSScrollbarStorage;
    construct_scrollbar_00413100(view, vertical);
    UpdaterCleanup base{[&] { destroy_scrollbar_00413190(view); }};
    field<NativeMethod const*, 0>(view) = ms_scrollbar_vtable_004a7f04;
    storage.suppressTrackFill = 0;
    auto& bar = storage.bar;
    const auto makeArrow = [](DWORD direction) {
        return allocate_view(0x64, [direction](void* p) { return construct_ms_arrow_button_0040c7a0(static_cast<Ref>(p), direction); });
    };
    assign_reference(bar.decrement, makeArrow(vertical ? 0 : 3));
    assign_reference(bar.increment, makeArrow(vertical ? 1 : 2));
    set_view_extent_004057f0(bar.decrement, 15, 15, true);
    set_view_extent_004057f0(bar.increment, 15, 15, true);
    assign_reference(bar.thumb, allocate_view(0x3c, [](void* p) { return construct_ms_scroll_thumb_0040cbd0(static_cast<Ref>(p)); }));
    assign_reference(bar.track, allocate_scroll_track());
    attach_scrollbar_children_00413280(view);
    base.dismiss();
    return view;
}

LONG scroll_axis_position(Ref view, bool vertical) { return vertical ? field<LONG, 0x14>(view) : field<LONG, 0x10>(view); }
LONG scroll_axis_length(Ref view, bool vertical) { return vertical ? field<LONG, 0x1c>(view) : field<LONG, 0x18>(view); }

// 00413380 / 004133C0 / 00413400 take cross-axis geometry before along-axis geometry.
void set_scroll_axis_position_00413380(Ref view, bool vertical, LONG cross, LONG along) {
    set_view_position_004057b0(view, vertical ? cross : along, vertical ? along : cross, true);
}
void set_scroll_axis_extent_004133c0(Ref view, bool vertical, LONG cross, LONG along) {
    set_view_extent_004057f0(view, vertical ? cross : along, vertical ? along : cross, true);
}
void set_scroll_axis_frame_00413400(Ref view, bool vertical, LONG cross, LONG along, LONG width, LONG length) {
    if (vertical) set_view_frame_00405840(view, cross, along, width, length, true);
    else set_view_frame_00405840(view, along, cross, length, width, true);
}

LONG scroll_product(LONG lhs, LONG rhs) {
    return static_cast<LONG>(static_cast<DWORD>(lhs) * static_cast<DWORD>(rhs));
}

void update_scroll_thumb_00413450(Ref view, bool moveToPosition) {
    const auto& bar = scroll_bar(view);
    if (bar.total <= bar.page) {
        set_component_visible_00405ee0(bar.thumb, 0);
        return;
    }
    set_component_visible_00405ee0(bar.thumb, scroll_widget_enabled(view));
    const bool vertical = bar.vertical != 0;
    const LONG trackSize = scroll_axis_length(bar.track, vertical);
    const LONG trackStart = scroll_axis_position(bar.track, vertical);
    const LONG length = bar.proportionalThumb ? (std::max)(10L, scroll_product(bar.page, trackSize) / bar.total)
                                             : scroll_axis_length(bar.thumb, vertical);
    LONG start = moveToPosition ? add_text_width(trackStart, scroll_product(subtract_text_width(trackSize, length), bar.position) /
        subtract_text_width(bar.total, bar.page)) : scroll_axis_position(bar.thumb, vertical);
    if (start < trackStart) {
        start = trackStart;
        moveToPosition = true;
    }
    const auto trackEnd = add_text_width(trackStart, trackSize);
    if (trackEnd <= add_text_width(start, length)) {
        start = subtract_text_width(trackEnd, length);
        moveToPosition = true;
    }
    LONG width = scroll_axis_length(bar.thumb, !vertical);
    if (!width) width = scroll_axis_length(view, !vertical);
    if (moveToPosition) set_scroll_axis_frame_00413400(bar.thumb, vertical, scroll_axis_position(bar.thumb, !vertical), start, width, length);
    else set_scroll_axis_extent_004133c0(bar.thumb, vertical, width, length);
}

void __fastcall resize_scrollbar_00413600(Ref view, void*) {
    container_resize_004067e0(view, nullptr);
    const auto& bar = scroll_bar(view);
    const bool vertical = bar.vertical != 0;
    const auto width = scroll_axis_length(view, !vertical);
    if (!scroll_axis_length(bar.decrement, vertical)) set_scroll_axis_extent_004133c0(bar.decrement, vertical, width, width);
    if (!scroll_axis_length(bar.increment, vertical)) set_scroll_axis_extent_004133c0(bar.increment, vertical, width, width);
    const auto length = scroll_axis_length(view, vertical);
    set_scroll_axis_position_00413380(bar.increment, vertical, 0, subtract_text_width(length, scroll_axis_length(bar.increment, vertical)));
    const auto first = scroll_axis_length(bar.decrement, vertical);
    const auto last = scroll_axis_length(bar.increment, vertical);
    set_scroll_axis_frame_00413400(bar.track, vertical, 0, add_text_width(scroll_axis_position(bar.decrement, vertical), first),
        width, subtract_text_width(subtract_text_width(length, last), first));
    update_scroll_thumb_00413450(view, false);
}

void __fastcall paint_ms_scrollbar_0040d420(Ref view, void*, ImageGraphics* graphics) {
    const auto track = scroll_bar(view).track;
    if (field<BYTE, 0x28>(track) && !field<BYTE, 0xc8>(view)) {
        set_button_paint_color(graphics, scroll_widget_colors(view).colors[4]);
        fill_scroll_rect(graphics, field<LONG, 0x10>(track), field<LONG, 0x14>(track),
            field<LONG, 0x18>(track), field<LONG, 0x1c>(track));
    }
    container_paint_004068e0(view, nullptr, graphics);
}

void __fastcall scrollbar_button_down_00413740(Ref view, void*, DWORD x, DWORD y, DWORD button) {
    container_button_down_00406c80(view, nullptr, x, y, button);
    auto& bar = scroll_bar(view);
    if (!button && field<Ref, 0x3c>(view) == bar.thumb) {
        bar.dragX = subtract_text_width(static_cast<LONG>(x), field<LONG, 0x10>(bar.thumb));
        bar.dragY = subtract_text_width(static_cast<LONG>(y), field<LONG, 0x14>(bar.thumb));
    }
}

void __fastcall scrollbar_drag_00413790(Ref view, void*, DWORD x, DWORD y) {
    container_drag_00406c10(view, nullptr, x, y);
    auto& bar = scroll_bar(view);
    if (field<Ref, 0x3c>(view) != bar.thumb) return;
    const bool vertical = bar.vertical != 0;
    const auto trackStart = scroll_axis_position(bar.track, vertical);
    const auto trackSize = scroll_axis_length(bar.track, vertical);
    const auto thumbSize = scroll_axis_length(bar.thumb, vertical);
    auto start = (std::max)(trackStart, vertical ? subtract_text_width(static_cast<LONG>(y), bar.dragY)
                                                 : subtract_text_width(static_cast<LONG>(x), bar.dragX));
    const auto trackEnd = add_text_width(trackStart, trackSize);
    if (trackEnd < add_text_width(thumbSize, start)) start = subtract_text_width(trackEnd, thumbSize);
    const auto old = bar.position;
    bar.position = scroll_product(subtract_text_width(bar.total, bar.page), subtract_text_width(start, trackStart)) /
        subtract_text_width(trackSize, thumbSize);
    if (start != scroll_axis_position(bar.thumb, vertical)) {
        set_scroll_axis_position_00413380(bar.thumb, vertical, scroll_axis_position(bar.thumb, !vertical), start);
        method<Method, 0x60>(bar.track)(bar.track);
    }
    if (old != bar.position) dispatch_view_event_00405d20(view, nullptr, 0x10, 0);
}

LONG scroll_axis_mouse_position(Ref view, bool vertical) {
    // 00406020: convert one axis of the window pointer to local coordinates.
    auto* const window = resolve_view_context_00406190(view, nullptr);
    auto coord = scroll_axis_position(window, vertical);
    for (auto* parent = view; parent; parent = field<Ref, 8>(parent)) {
        coord = subtract_text_width(coord, scroll_axis_position(parent, vertical));
    }
    return coord;
}

void __fastcall scrollbar_event_00413900(Ref view, void*, ComponentEvent* event) {
    auto& bar = scroll_bar(view);
    const auto old = bar.position;
    switch (field<LONG, 0x24>(event->source)) {
    case 0: bar.position = subtract_text_width(old, bar.decrementStep); break;
    case 1: bar.position = add_text_width(old, bar.incrementStep); break;
    case 3: {
        const bool vertical = bar.vertical != 0;
        const auto mouse = scroll_axis_mouse_position(view, vertical);
        const auto start = scroll_axis_position(bar.thumb, vertical);
        if (mouse < start) bar.position = subtract_text_width(old, bar.pageStep);
        else if (add_text_width(start, scroll_axis_length(bar.thumb, vertical)) <= mouse)
            bar.position = add_text_width(old, bar.pageStep);
        break;
    }
    }
    bar.position = (std::max)(0L, (std::min)(bar.position, subtract_text_width(bar.total, bar.page)));
    if (bar.position != old) {
        update_scroll_thumb_00413450(view, true);
        method<Method, 0x60>(bar.track)(bar.track);
        dispatch_view_event_00405d20(view, nullptr, 0x10, 0);
    }
}

void set_scroll_component_enabled_00405f30(Ref view, BYTE enabled) {
    if (static_cast<BYTE>(scroll_widget_enabled(view)) == enabled) return;
    set_view_flags_00405eb0(view, 0x80, !enabled);
    method<void (__thiscall*)(Ref, DWORD), 0x70>(view)(view, enabled);
    if (auto* const parent = field<Ref, 8>(view)) method<LayoutNotice, 0xa0>(parent)(parent, view);
    method<Method, 0x60>(view)(view);
}

void set_scrollbar_enabled_00413a40(Ref view, BYTE enabled) {
    if (static_cast<BYTE>(scroll_widget_enabled(view)) == enabled) return;
    const auto& bar = scroll_bar(view);
    set_scroll_component_enabled_00405f30(view, enabled);
    set_scroll_component_enabled_00405f30(bar.decrement, enabled);
    set_scroll_component_enabled_00405f30(bar.increment, enabled);
    if (bar.page < bar.total) set_component_visible_00405ee0(bar.thumb, enabled);
}

Ref construct_scrollbar_scroller_00412c40(Ref view) {
    construct_root_view_00406210(view);
    auto& scroller = scroll_scroller(view);
    scroller.area = scroller.horizontal = scroller.vertical = nullptr;
    scroller.resolvingRules = 0;
    field<NativeMethod const*, 0>(view) = scrollbar_scroller_vtable_004a8910;
    scroller.horizontalRule = scroller.verticalRule = 1;
    return view;
}

void destroy_scrollbar_scroller(Ref view) {
    const auto& scroller = scroll_scroller(view);
    UpdaterCleanup base{[&] { destroy_container_00406550(reinterpret_cast<RootView*>(view)); }};
    UpdaterCleanup area{[&] { release(scroller.area); }};
    UpdaterCleanup horizontal{[&] { release(scroller.horizontal); }};
    release(scroller.vertical);
}

Ref __fastcall delete_scrollbar_scroller_00412c80(Ref view, void*, unsigned flags) {
    destroy_scrollbar_scroller(view); // 0040D670
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

Ref __fastcall delete_ms_scroll_container_0040d650(Ref view, void*, unsigned flags) {
    destroy_scrollbar_scroller(view); // 0040D7A0 has the same member/base destruction order.
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

void set_scroll_area_scroller_00412760(Ref area, Ref scroller) {
    field<Ref, 0xe0>(area) = scroller; // Backlink is borrowed, not a second owner.
    if (scroller) assign_reference(scroll_scroller(scroller).area, area);
}

void attach_scrolled_area_00412ca0(Ref view) {
    const auto& scroller = scroll_scroller(view);
    auto* const base = reinterpret_cast<RootView*>(view);
    set_scroll_area_scroller_00412760(scroller.area, view);
    select_root_handler_00406e40(base, nullptr, scroller.area);
    select_root_handler_00406e40(base, nullptr, scroller.vertical);
    select_root_handler_00406e40(base, nullptr, scroller.horizontal);
}

[[maybe_unused]] Ref __fastcall construct_ms_scroll_container_0040d4c0(Ref view, void*, Ref area) {
    auto& storage = *::new (view) MSScrollContainerStorage;
    construct_scrollbar_scroller_00412c40(view);
    UpdaterCleanup base{[&] { destroy_scrollbar_scroller(view); }};
    field<NativeMethod const*, 0>(view) = ms_scroll_container_vtable_004a7fb8;
    const auto makeBar = [](BYTE vertical) {
        return allocate_view(sizeof(MSScrollbarStorage), [vertical](void* p) {
            return construct_ms_scrollbar_0040d120(static_cast<Ref>(p), nullptr, vertical);
        });
    };
    assign_reference(storage.scroller.vertical, makeBar(1));
    assign_reference(storage.scroller.horizontal, makeBar(0));
    assign_reference(storage.scroller.area, area);
    storage.headerHeight = 0;
    storage.recessedFrame = storage.paintFrame = 1;
    attach_scrolled_area_00412ca0(view);
    base.dismiss();
    return view;
}

void set_scroller_offsets_00412b60(Ref view, LONG horizontal, LONG vertical) {
    const auto area = scroll_scroller(view).area;
    if (field<LONG, 0xac>(area) == horizontal && field<LONG, 0xa8>(area) == vertical) return;
    field<LONG, 0xac>(area) = horizontal;
    field<LONG, 0xa8>(area) = vertical;
    method<void (__thiscall*)(Ref, BYTE), 0xb0>(area)(area, 1);
}

void __fastcall scroller_button_down_00412bf0(Ref view, void*, DWORD x, DWORD y, DWORD button) {
    container_button_down_00406c80(view, nullptr, x, y, button);
    if (!button) request_component_focus_00406100(field<Ref, 0x40>(view) ? view : scroll_scroller(view).area);
}

void __fastcall scrollbar_scroller_event_00412e00(Ref view, void*, ComponentEvent* event) {
    if (event->code == 0x10) {
        const auto& scroller = scroll_scroller(view);
        const auto& bar = scroll_bar(event->source);
        if (bar.vertical ? event->source == scroller.vertical : event->source == scroller.horizontal) {
            const auto area = scroller.area;
            if (bar.vertical) set_scroller_offsets_00412b60(view, field<LONG, 0xac>(area), bar.position);
            else set_scroller_offsets_00412b60(view, bar.position, field<LONG, 0xa8>(area));
            return;
        }
    }
    component_event_00405ea0(view, nullptr, event);
}

bool apply_scrollbar_rule_00412ce0(Ref view, Ref bar, int rule) {
    if (!bar) return false;
    const auto& scroller = scroll_scroller(view);
    const bool visible = scroll_widget_visible(bar);
    if (scroller.resolvingRules && rule == 2 && visible) return false;
    if (rule == 0 || rule == 1) set_component_visible_00405ee0(bar, static_cast<BYTE>(rule));
    else if (rule == 2) {
        const auto area = scroller.area;
        const bool more = scroll_bar(bar).vertical ? field<LONG, 0xf0>(area) < field<LONG, 0xb0>(area)
                                                   : field<LONG, 0xec>(area) < field<LONG, 0xb4>(area);
        set_component_visible_00405ee0(bar, more);
    }
    return visible != scroll_widget_visible(bar);
}

void set_scroller_rules_00412d90(Ref view, int horizontal, int vertical) {
    auto& scroller = scroll_scroller(view);
    scroller.verticalRule = vertical;
    scroller.horizontalRule = horizontal;
    const bool h = apply_scrollbar_rule_00412ce0(view, scroller.horizontal, horizontal);
    const bool v = apply_scrollbar_rule_00412ce0(view, scroller.vertical, scroller.verticalRule);
    scroller.resolvingRules = 1;
    if (h || v) {
        method<Method, 0x60>(view)(view);
        method<Method, 8>(view)(view);
    }
    scroller.resolvingRules = 0;
}

// 00412E50 maps the ScrollArea viewport/range into both bars. A callback from
// the bars themselves keeps their current positions instead of feeding them back.
void __fastcall sync_scrollbar_scroller_00412e50(Ref view, void*, BYTE fromBar) {
    const auto& scroller = scroll_scroller(view);
    if (scroller.vertical) {
        auto& bar = scroll_bar(scroller.vertical);
        auto area = scroller.area;
        bar.total = add_text_width(field<LONG, 0xb0>(area), field<LONG, 0x108>(area));
        bar.page = bar.pageStep = field<LONG, 0xf0>(area);
        bar.decrementStep = field<LONG, 0x10c>(area);
        bar.incrementStep = field<LONG, 0x110>(area);
        if (!fromBar) bar.position = field<LONG, 0xa8>(area);
        update_scroll_thumb_00413450(scroller.vertical, !fromBar);
        area = scroller.area;
        set_scrollbar_enabled_00413a40(scroller.vertical,
            add_text_width(field<LONG, 0xb0>(area), field<LONG, 0x108>(area)) > field<LONG, 0xf0>(area));
        method<Method, 0x60>(scroller.vertical)(scroller.vertical);
    }
    if (scroller.horizontal) {
        auto& bar = scroll_bar(scroller.horizontal);
        auto area = scroller.area;
        bar.total = field<LONG, 0xb4>(area);
        bar.page = bar.pageStep = field<LONG, 0xec>(area);
        if (!fromBar) bar.position = field<LONG, 0xac>(area);
        update_scroll_thumb_00413450(scroller.horizontal, !fromBar);
        area = scroller.area;
        set_scrollbar_enabled_00413a40(scroller.horizontal, field<LONG, 0xb4>(area) > field<LONG, 0xec>(area));
        method<Method, 0x60>(scroller.horizontal)(scroller.horizontal);
    }
    set_scroller_rules_00412d90(view, scroller.horizontalRule, scroller.verticalRule);
}

[[maybe_unused]] void set_ms_scroll_container_frame_0040d860(Ref view, BYTE recessed) {
    auto& current = field<BYTE, 0xb0>(view);
    if (current == recessed) return;
    current = recessed;
    method<Method, 8>(view)(view);
}

void __fastcall resize_ms_scroll_container_0040d880(Ref view, void*) {
    container_resize_004067e0(view, nullptr);
    const auto& scroller = scroll_scroller(view);
    const bool horizontal = scroll_widget_visible(scroller.horizontal);
    const bool vertical = scroll_widget_visible(scroller.vertical);
    const LONG inset = field<BYTE, 0xb1>(view) && field<BYTE, 0xb0>(view) ? 2 : 0;
    const auto width = field<LONG, 0x18>(view), height = field<LONG, 0x1c>(view);
    const auto clientWidth = subtract_text_width(width, 2 * inset + (vertical ? 15 : 0));
    const auto clientHeight = subtract_text_width(height, 2 * inset + (horizontal ? 15 : 0));
    if (vertical) set_view_frame_00405840(scroller.vertical, subtract_text_width(width, inset + 15), inset, 15, clientHeight, true);
    if (horizontal) set_view_frame_00405840(scroller.horizontal, inset, subtract_text_width(height, inset + 15), clientWidth, 15, true);
    const auto header = field<LONG, 0xac>(view);
    set_view_frame_00405840(scroller.area, inset, add_text_width(header, inset), clientWidth, subtract_text_width(clientHeight, header), true);
}

void __fastcall paint_ms_scroll_container_0040d970(Ref view, void*, ImageGraphics* graphics) {
    container_paint_004068e0(view, nullptr, graphics);
    const auto& scheme = scroll_widget_colors(view);
    const auto& scroller = scroll_scroller(view);
    if (scroll_widget_visible(scroller.vertical) && scroll_widget_visible(scroller.horizontal)) {
        set_button_paint_color(graphics, scheme.colors[4]);
        const auto bar = scroller.vertical;
        fill_scroll_rect(graphics, field<LONG, 0x10>(bar), add_text_width(field<LONG, 0x14>(bar), field<LONG, 0x1c>(bar)),
            field<LONG, 0x18>(bar), field<LONG, 0x1c>(scroller.horizontal));
    }
    if (!field<BYTE, 0xb1>(view)) return;
    const auto width = field<LONG, 0x18>(view), height = field<LONG, 0x1c>(view);
    if (field<BYTE, 0xb0>(view)) draw_button_bevel_0040bdb0(graphics, 0, width, height, true, scheme);
    else {
        set_button_paint_color(graphics, scheme.colors[0]);
        draw_button_rectangle<0x14>(graphics, width, height);
    }
}

#define SIERRAUP_SCROLL_SLOT(fn) reinterpret_cast<NativeMethod>(fn)
#define SIERRAUP_SCROLL_CONTAINER_SLOTS(deleter, resize, paint, down, drag, event) \
    SIERRAUP_SCROLL_SLOTS(deleter, resize, paint, down, drag, container_forward_wheel_00406bb0, \
        container_set_cursor_00407690, event, container_child_visibility_004077f0, container_invalidate_behind_00406cc0)

NativeMethod const scrollbar_vtable_004a89c8[44]{
    SIERRAUP_SCROLL_CONTAINER_SLOTS(delete_scrollbar_00413170, resize_scrollbar_00413600, container_paint_004068e0,
        scrollbar_button_down_00413740, scrollbar_drag_00413790, scrollbar_event_00413900)
};
NativeMethod const ms_scrollbar_vtable_004a7f04[44]{
    SIERRAUP_SCROLL_CONTAINER_SLOTS(delete_ms_scrollbar_0040d3f0, resize_scrollbar_00413600, paint_ms_scrollbar_0040d420,
        scrollbar_button_down_00413740, scrollbar_drag_00413790, scrollbar_event_00413900)
};
NativeMethod const scrollbar_scroller_vtable_004a8910[45]{
    SIERRAUP_SCROLL_CONTAINER_SLOTS(delete_scrollbar_scroller_00412c80, container_resize_004067e0, container_paint_004068e0,
        scroller_button_down_00412bf0, container_drag_00406c10, scrollbar_scroller_event_00412e00),
    SIERRAUP_SCROLL_SLOT(sync_scrollbar_scroller_00412e50) // B0
};
NativeMethod const ms_scroll_container_vtable_004a7fb8[45]{
    SIERRAUP_SCROLL_CONTAINER_SLOTS(delete_ms_scroll_container_0040d650, resize_ms_scroll_container_0040d880, paint_ms_scroll_container_0040d970,
        scroller_button_down_00412bf0, container_drag_00406c10, scrollbar_scroller_event_00412e00),
    SIERRAUP_SCROLL_SLOT(sync_scrollbar_scroller_00412e50) // B0; +B4 is the next COL, not a method.
};
#undef SIERRAUP_SCROLL_CONTAINER_SLOTS

// 004A7CA0: Button 004A762C except for deletion and paint.
NativeMethod const ms_arrow_button_vtable_004a7ca0[37]{
    SIERRAUP_SCROLL_SLOT(delete_ms_arrow_button_0040c800),
    SIERRAUP_SCROLL_SLOT(component_position_changed_004036a0),
    SIERRAUP_SCROLL_SLOT(component_extent_changed_004059d0),
    SIERRAUP_SCROLL_SLOT(component_apply_layout_004059f0),
    SIERRAUP_SCROLL_SLOT(component_needs_paint_00405a00),
    SIERRAUP_SCROLL_SLOT(component_restore_snapshot_00405a50),
    SIERRAUP_SCROLL_SLOT(paint_ms_arrow_button_0040c830),
    SIERRAUP_SCROLL_SLOT(component_accept_point_00405aa0),
    SIERRAUP_SCROLL_SLOT(button_enter_00405270),
    SIERRAUP_SCROLL_SLOT(button_leave_004052e0),
    SIERRAUP_SCROLL_SLOT(button_down_004052a0),
    SIERRAUP_SCROLL_SLOT(button_up_004052c0),
    SIERRAUP_SCROLL_SLOT(component_ignore_two_00401e70),
    SIERRAUP_SCROLL_SLOT(button_drag_00405410),
    SIERRAUP_SCROLL_SLOT(component_reject_three_00401e80),
    SIERRAUP_SCROLL_SLOT(tick_button_tooltip_004055b0),
    SIERRAUP_SCROLL_SLOT(repeat_button_00405580),
    SIERRAUP_SCROLL_SLOT(button_gain_focus_00405470),
    SIERRAUP_SCROLL_SLOT(button_lose_focus_00405490),
    SIERRAUP_SCROLL_SLOT(component_reject_one_00401ea0),
    SIERRAUP_SCROLL_SLOT(button_key_down_004054c0),
    SIERRAUP_SCROLL_SLOT(button_key_up_00405560),
    SIERRAUP_SCROLL_SLOT(component_approve_00401eb0),
    SIERRAUP_SCROLL_SLOT(component_forward_bounds_00405b30),
    SIERRAUP_SCROLL_SLOT(component_invalidate_00405b60),
    SIERRAUP_SCROLL_SLOT(component_mark_dirty_00405c80),
    SIERRAUP_SCROLL_SLOT(attach_button_004050a0),
    SIERRAUP_SCROLL_SLOT(component_drop_snapshot_00405c60),
    SIERRAUP_SCROLL_SLOT(base_manager_bounds_00401ee0),
    SIERRAUP_SCROLL_SLOT(component_forward_cursor_004058b0),
    SIERRAUP_SCROLL_SLOT(component_event_00405ea0),
    SIERRAUP_SCROLL_SLOT(component_default_zero_00401ec0),
    SIERRAUP_SCROLL_SLOT(component_default_zero_00401ec0),
    SIERRAUP_SCROLL_SLOT(component_default_zero_00401ec0),
    SIERRAUP_SCROLL_SLOT(component_default_ffff_004010d0),
    SIERRAUP_SCROLL_SLOT(component_default_ffff_004010d0),
    SIERRAUP_SCROLL_SLOT(activate_button_00405110),
};

// 004A7D38: Component 004A76C4 except for deletion and paint.
NativeMethod const ms_scroll_thumb_vtable_004a7d38[36]{
    SIERRAUP_SCROLL_SLOT(delete_ms_scroll_thumb_0040cbf0),
    SIERRAUP_SCROLL_SLOT(component_position_changed_004036a0),
    SIERRAUP_SCROLL_SLOT(component_extent_changed_004059d0),
    SIERRAUP_SCROLL_SLOT(component_apply_layout_004059f0),
    SIERRAUP_SCROLL_SLOT(component_needs_paint_00405a00),
    SIERRAUP_SCROLL_SLOT(component_restore_snapshot_00405a50),
    SIERRAUP_SCROLL_SLOT(paint_ms_scroll_thumb_0040cc20),
    SIERRAUP_SCROLL_SLOT(component_accept_point_00405aa0),
    SIERRAUP_SCROLL_SLOT(component_enter_pointer_00405930),
    SIERRAUP_SCROLL_SLOT(worker_noop_00402370),
    SIERRAUP_SCROLL_SLOT(component_ignore_three_00401e60),
    SIERRAUP_SCROLL_SLOT(component_ignore_three_00401e60),
    SIERRAUP_SCROLL_SLOT(component_ignore_two_00401e70),
    SIERRAUP_SCROLL_SLOT(component_ignore_two_00401e70),
    SIERRAUP_SCROLL_SLOT(component_reject_three_00401e80),
    SIERRAUP_SCROLL_SLOT(base_manager_bounds_00401ee0),
    SIERRAUP_SCROLL_SLOT(component_accept_one_00401e90),
    SIERRAUP_SCROLL_SLOT(component_gain_focus_00406140),
    SIERRAUP_SCROLL_SLOT(component_lose_focus_00406150),
    SIERRAUP_SCROLL_SLOT(component_reject_one_00401ea0),
    SIERRAUP_SCROLL_SLOT(component_reject_one_00401ea0),
    SIERRAUP_SCROLL_SLOT(component_reject_one_00401ea0),
    SIERRAUP_SCROLL_SLOT(component_approve_00401eb0),
    SIERRAUP_SCROLL_SLOT(component_forward_bounds_00405b30),
    SIERRAUP_SCROLL_SLOT(component_invalidate_00405b60),
    SIERRAUP_SCROLL_SLOT(component_mark_dirty_00405c80),
    SIERRAUP_SCROLL_SLOT(component_attach_00405c10),
    SIERRAUP_SCROLL_SLOT(component_drop_snapshot_00405c60),
    SIERRAUP_SCROLL_SLOT(base_manager_bounds_00401ee0),
    SIERRAUP_SCROLL_SLOT(component_forward_cursor_004058b0),
    SIERRAUP_SCROLL_SLOT(component_event_00405ea0),
    SIERRAUP_SCROLL_SLOT(component_default_zero_00401ec0),
    SIERRAUP_SCROLL_SLOT(component_default_zero_00401ec0),
    SIERRAUP_SCROLL_SLOT(component_default_zero_00401ec0),
    SIERRAUP_SCROLL_SLOT(component_default_ffff_004010d0),
    SIERRAUP_SCROLL_SLOT(component_default_ffff_004010d0),
};
#undef SIERRAUP_SCROLL_SLOT

} // namespace
