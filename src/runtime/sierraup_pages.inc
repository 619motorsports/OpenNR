// Private SierraUp page providers.
namespace {

// 0042EDF0: each collection gets both chances before the next collection.
// Unlike 0042EB60 this returns null if neither image exists in any collection.
[[maybe_unused]] Ref* get_page_side_image_0042edf0(ResourceReader& reader, Ref* output, DWORD id) {
    using Lookup = Ref* (__thiscall*)(ResourceCollection*, Ref*, DWORD);
    for (auto* collection : {&reader.customResources, &reader.languageResources, &reader.builtInResources}) {
        const auto lookup = method<Lookup, 0xc>(collection);
        for (const DWORD candidate : {id, DWORD{0x516}}) {
            ScopedText image{nullptr};
            lookup(collection, &image.object, candidate);
            if (image.object) {
                *output = std::exchange(image.object, nullptr);
                return output;
            }
        }
    }
    *output = nullptr;
    return output;
}

// 0042FEA0: only empty entries and exactly one space are omitted. Preserve
// every other counted code unit, including embedded nulls and other whitespace.
void append_page_text_0042fea0(ResourceReader& reader, Ref& text, DWORD id) {
    ScopedText paragraph{nullptr};
    reader.get_resource_text_0042f210(&paragraph.object, id);
    const auto& source = *reinterpret_cast<const WideText*>(paragraph.object);
    if (!source.length || (source.length == 1 && source.units[0] == L' ')) return;
    detach_shared_text(text);
    auto& target = *reinterpret_cast<WideText*>(text);
    const auto initialLength = target.length;
    const unsigned paragraphStart = initialLength ? initialLength + 2u : 0u;
    reserve_wide_text(target, paragraphStart + source.length);
    if (initialLength) {
        target.units[initialLength] = L'\n';
        target.units[initialLength + 1] = L'\n';
    }
    std::memcpy(target.units + paragraphStart, source.units, source.length * sizeof(wchar_t));
    target.length = static_cast<WORD>(paragraphStart + source.length);
    target.units[target.length] = 0;
}

// 00430080: return an owning counted string made from exactly six consecutive IDs.
[[maybe_unused]] Ref* get_page_text_00430080(ResourceReader& reader, Ref* output, DWORD firstId) {
    ScopedText text{make_resource_text(reader_tag_text_004c8950)};
    for (DWORD i = 0; i != 6; ++i) append_page_text_0042fea0(reader, text.object, firstId + i);
    *output = std::exchange(text.object, nullptr);
    return output;
}

// 0040DBC0: paint the inherited Component first, then the two bevel lines.
void __fastcall paint_page_separator_0040dbc0(Ref view, void*, ImageGraphics* graphics) {
    component_draw_00405a70(view, nullptr, graphics);
    auto* const window = reinterpret_cast<Window*>(resolve_view_context_00406190(view, nullptr));
    const auto* const scheme = reinterpret_cast<const ManagerColorScheme*>(window->manager->colorScheme);
    const auto y = (std::max)(0L, field<LONG, 0x1c>(view) / 2 - 1);
    const auto right = field<LONG, 0x18>(view) - 1;
    set_button_paint_color(graphics, scheme->colors[3]);
    draw_button_edge(graphics, 0, y, right, y);
    set_button_paint_color(graphics, scheme->colors[2]);
    draw_button_edge(graphics, 0, y + 1, right, y + 1);
}

[[maybe_unused]] Ref construct_page_separator_0040db60(void* storage, LONG height) {
    auto* const view = initialize_root_handler(static_cast<Ref>(storage));
    field<NativeMethod const*, 0>(view) = page_separator_vtable_004a8124;
    UpdaterCleanup base{[&] { destroy_root_handler_base_004056c0(view); }};
    set_view_extent_004057f0(view, field<LONG, 0x18>(view), height, true);
    base.dismiss();
    return view;
}

// ScrollArea's live and last applied scroll geometry, starting at +A8.
struct ScrollGeometry {
    LONG y, x, contentHeight, contentWidth;
    LONG appliedY, appliedX, appliedHeight, appliedWidth, appliedViewWidth, appliedViewHeight;
    LONG left, right, top, bottom;
    Ref scroller; // Borrowed; the Scroller retains the area.
    LONG viewX, viewY, viewWidth, viewHeight;
};
static_assert(sizeof(ScrollGeometry) == 0x4c && offsetof(ScrollGeometry, scroller) == 0x38 &&
              offsetof(ScrollGeometry, viewX) == 0x3c);

using ScrollChange = void (__thiscall*)(Ref, DWORD);

void position_scroll_content_00412720(Ref area) {
    const auto& g = field<ScrollGeometry, 0xa8>(area);
    set_view_frame_00405840(field<Ref, 0x94>(area), subtract_screen_coordinate(g.viewX, g.x),
                           subtract_screen_coordinate(g.viewY, g.y), g.contentWidth, g.contentHeight, true);
}

// Clamp before notifying the scroller, then apply the resulting live geometry.
[[maybe_unused]] void __fastcall apply_scroll_position_004127d0(Ref area, void*, DWORD change) {
    auto& g = field<ScrollGeometry, 0xa8>(area);
    const auto fullHeight = add_screen_coordinate(g.contentHeight, field<LONG, 0x108>(area));
    if (add_screen_coordinate(g.viewHeight, g.y) > fullHeight)
        g.y = subtract_screen_coordinate(fullHeight, g.viewHeight);
    if (g.y < 0) g.y = 0;
    if (add_screen_coordinate(g.viewWidth, g.x) > g.contentWidth)
        g.x = subtract_screen_coordinate(g.contentWidth, g.viewWidth);
    if (g.x < 0) g.x = 0;
    if (g.scroller) method<ScrollChange, 0xb0>(g.scroller)(g.scroller, change);
    g.appliedY = g.y;
    g.appliedX = g.x;
    g.appliedHeight = g.contentHeight;
    g.appliedWidth = g.contentWidth;
    g.appliedViewWidth = g.viewWidth;
    g.appliedViewHeight = g.viewHeight;
    position_scroll_content_00412720(area);
    method<Method, 0x60>(area)(area);
}

[[maybe_unused]] void set_scroll_horizontal_004128c0(Ref area, LONG offset) {
    field<ScrollGeometry, 0xa8>(area).x = offset;
    method<ScrollChange, 0xb0>(area)(area, 0);
}

[[maybe_unused]] void __fastcall resize_scroll_area_004128e0(Ref area, void*) {
    container_resize_004067e0(area, nullptr);
    auto& g = field<ScrollGeometry, 0xa8>(area);
    g.viewX = g.left;
    g.viewY = g.top;
    const auto width = subtract_screen_coordinate(subtract_screen_coordinate(field<LONG, 0x18>(area), g.right), g.left);
    const auto height = subtract_screen_coordinate(subtract_screen_coordinate(field<LONG, 0x1c>(area), g.bottom), g.top);
    g.viewWidth = (std::max)(0L, width);
    g.viewHeight = (std::max)(0L, height);
    method<Method, 0xb4>(area)(area);
    method<ScrollChange, 0xb0>(area)(area, 0);
}

[[maybe_unused]] void set_scroll_insets_00412970(Ref area, LONG left, LONG top, LONG right, LONG bottom) {
    auto& g = field<ScrollGeometry, 0xa8>(area);
    if (g.left == left && g.right == right && g.top == top && g.bottom == bottom) return;
    g.left = left;
    g.top = top;
    g.right = right;
    g.bottom = bottom;
    method<Method, 8>(area)(area);
}

[[maybe_unused]] void translate_scroll_coordinates_00412a90(Ref area, LONG& x, LONG& y) {
    const auto& g = field<ScrollGeometry, 0xa8>(area);
    x = add_screen_coordinate(x, subtract_screen_coordinate(g.x, g.viewX));
    y = add_screen_coordinate(y, subtract_screen_coordinate(g.y, g.viewY));
}

struct ScrollBackground {
    Ref image;
    DWORD fill, border;
    BYTE scroll, reserved;
    Ref overlay;
};
static_assert(sizeof(ScrollBackground) == 0x14 && offsetof(ScrollBackground, overlay) == 0x10);

// 00430E10 supplies the standard image and color fallbacks to 00430B80.
void set_text_area_background_00430e10(ResourceReader& reader, Ref area, DWORD id) {
    ScopedText image{nullptr};
    lookup_resource_image_0042e980(reader, &image.object, id);
    if (!image.object) lookup_resource_image_0042e980(reader, &image.object, 0x518);
    DWORD fill = 0xffffffffu;
    if (!image.object) {
        ScopedText color{nullptr};
        reader.get_resource_text_0042f210(&color.object, 0x4bf);
        if (has_palette_components_0043b7b0(color.object)) {
            fill = pack_palette_components_0043b9e0(color.object);
        } else {
            set_view_flags_00405eb0(area, 0x100, true);
        }
    }
    auto& background = field<ScrollBackground, 0xf4>(area);
    assign_reference(background.image, image.object);
    background.fill = fill;
    background.border = 0xffffffffu;
    background.scroll = 1;
    assign_reference(background.overlay, static_cast<Ref>(nullptr));
}

// 00423270 paints fill, border, an optional tiled image, then the overlay.
void paint_scroll_background_00423270(const ScrollBackground& background, ImageGraphics* graphics,
                                      LONG x, LONG y, LONG width, LONG height, LONG scrollX, LONG scrollY) {
    translate_container_graphics(graphics, x, y);
    if (background.fill != 0xffffffffu) {
        set_button_paint_color(graphics, background.fill);
        draw_button_rectangle<0x1c>(graphics, width, height);
    }
    if (background.border != 0xffffffffu) {
        set_button_paint_color(graphics, background.border);
        draw_button_rectangle<0x14>(graphics, width, height);
    }
    if (const auto image = background.image) {
        const auto tileWidth = field<WORD, 8>(image);
        const auto tileHeight = field<WORD, 0xa>(image);
        if (tileWidth && tileHeight) {
            push_container_clip(graphics, 0, 0, width, height);
            const LONG startX = background.scroll ? -(scrollX % tileWidth) : 0;
            LONG tileY = background.scroll ? -(scrollY % tileHeight) : 0;
            for (; tileY < height; tileY += tileHeight) {
                for (LONG tileX = startX; tileX < width; tileX += tileWidth) {
                    blit_image_to_graphics(graphics, image, tileX, tileY);
                }
            }
            pop_container_clip(graphics);
        }
    }
    if (background.overlay) {
        set_view_extent_004057f0(background.overlay, width, height, true);
        method<Method, 0x60>(background.overlay)(background.overlay);
        method<ContainerPaint, 0x18>(background.overlay)(background.overlay, graphics);
    }
    translate_container_graphics(graphics, 0u - static_cast<DWORD>(x), 0u - static_cast<DWORD>(y));
}

[[maybe_unused]] void __fastcall paint_scroll_area_004129d0(Ref area, void*, ImageGraphics* graphics) {
    const auto& g = field<ScrollGeometry, 0xa8>(area);
    paint_scroll_background_00423270(field<ScrollBackground, 0xf4>(area), graphics, 0, 0,
        field<LONG, 0x18>(area), field<LONG, 0x1c>(area), g.x, g.y);
    push_container_clip(graphics, g.viewX, g.viewY, g.viewWidth, g.viewHeight);
    container_paint_004068e0(area, nullptr, graphics);
    LONG x = 0, y = 0;
    translate_scroll_coordinates_00412a90(area, x, y);
    translate_container_graphics(graphics, 0u - static_cast<DWORD>(x), 0u - static_cast<DWORD>(y));
    method<ContainerPaint, 0xb8>(area)(area, graphics);
    translate_container_graphics(graphics, x, y);
    pop_container_clip(graphics);
}

void invalidate_scroll_inner_00413010(Ref child, RECT bounds) {
    Ref area;
    for (;;) {
        const auto parent = field<Ref, 8>(child);
        area = field<Ref, 0x94>(child);
        if (parent == area) break;
        if (!parent) return;
        bounds.left = add_screen_coordinate(bounds.left, field<LONG, 0x10>(child));
        bounds.top = add_screen_coordinate(bounds.top, field<LONG, 0x14>(child));
        child = parent;
    }
    const auto& g = field<ScrollGeometry, 0xa8>(area);
    if (add_screen_coordinate(bounds.left, bounds.right) >= g.x &&
        bounds.left < add_screen_coordinate(g.x, g.viewWidth) &&
        add_screen_coordinate(bounds.top, bounds.bottom) >= g.y &&
        bounds.top < add_screen_coordinate(g.y, g.viewHeight)) {
        method<Method, 0x60>(area)(area);
    }
}

BYTE __fastcall invalidate_scroll_child_00413070(Ref inner, void*, Ref child) {
    invalidate_scroll_inner_00413010(inner, field<const RECT, 0x10>(child));
    return 0;
}

void __fastcall set_scroll_inner_cursor_004130e0(Ref inner, void*, Ref cursor) {
    const auto area = field<Ref, 0x94>(inner);
    method<void (__thiscall*)(Ref, Ref), 0x74>(area)(area, cursor);
}

BYTE __fastcall scroll_area_wheel_00412ad0(Ref area, void*, DWORD delta, DWORD x, DWORD y) {
    if (!container_forward_wheel_00406bb0(area, nullptr, delta, x, y)) {
        auto& g = field<ScrollGeometry, 0xa8>(area);
        g.y = subtract_screen_coordinate(g.y, static_cast<LONG>(delta));
        method<ScrollChange, 0xb0>(area)(area, 0);
    }
    return 1;
}

void destroy_scroll_area_0040a400(Ref area) {
    UpdaterCleanup base{[&] { destroy_container_00406550(reinterpret_cast<RootView*>(area)); }};
    UpdaterCleanup inner{[&] { release(field<Ref, 0x94>(area)); }};
    auto& back = field<ScrollBackground, 0xf4>(area);
    UpdaterCleanup image{[&] { release(back.image); }};
    release(back.overlay);
}

void* __fastcall delete_scroll_area_004126d0(Ref area, void*, unsigned flags) {
    destroy_scroll_area_0040a400(area);
    if (flags & 1u) crt_free_0048f17d(area);
    return area;
}

// 004233F0 is the shared RET 4 used by the two base slots.
void __fastcall ignore_scroll_argument_004233f0(Ref, void*, void*) {}

#define SIERRAUP_SCROLL_SLOTS(deleter, resize, paint, down, drag, wheel, cursor, event, visibility, behind) \
    reinterpret_cast<NativeMethod>(deleter), /* 00 */ \
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0), \
    reinterpret_cast<NativeMethod>(resize), \
    reinterpret_cast<NativeMethod>(component_apply_layout_004059f0), \
    reinterpret_cast<NativeMethod>(component_needs_paint_00405a00), /* 10 */ \
    reinterpret_cast<NativeMethod>(container_restore_00406810), \
    reinterpret_cast<NativeMethod>(paint), \
    reinterpret_cast<NativeMethod>(container_accept_point_00406980), \
    reinterpret_cast<NativeMethod>(container_pointer_enter_00406af0), /* 20 */ \
    reinterpret_cast<NativeMethod>(container_pointer_leave_00406b20), \
    reinterpret_cast<NativeMethod>(down), \
    reinterpret_cast<NativeMethod>(container_button_up_00406c40), \
    reinterpret_cast<NativeMethod>(container_pointer_move_00406b70), /* 30 */ \
    reinterpret_cast<NativeMethod>(drag), \
    reinterpret_cast<NativeMethod>(wheel), \
    reinterpret_cast<NativeMethod>(container_forward_pointer_notice_00406bf0), \
    reinterpret_cast<NativeMethod>(container_scan_owners_004075b0), /* 40 */ \
    reinterpret_cast<NativeMethod>(container_gain_focus_00407730), \
    reinterpret_cast<NativeMethod>(container_lose_focus_00407750), \
    reinterpret_cast<NativeMethod>(container_forward_key_char_00407a50), \
    reinterpret_cast<NativeMethod>(container_key_down_004079e0), /* 50 */ \
    reinterpret_cast<NativeMethod>(container_forward_key_up_00407a30), \
    reinterpret_cast<NativeMethod>(container_approve_children_00407a70), \
    reinterpret_cast<NativeMethod>(component_forward_bounds_00405b30), \
    reinterpret_cast<NativeMethod>(component_invalidate_00405b60), /* 60 */ \
    reinterpret_cast<NativeMethod>(container_mark_dirty_00406d40), \
    reinterpret_cast<NativeMethod>(container_attach_00406d80), \
    reinterpret_cast<NativeMethod>(container_drop_snapshots_00406da0), \
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0), /* 70 */ \
    reinterpret_cast<NativeMethod>(cursor), \
    reinterpret_cast<NativeMethod>(event), \
    reinterpret_cast<NativeMethod>(container_hovered_00401100), \
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0), /* 80 */ \
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0), \
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0), \
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0), \
    reinterpret_cast<NativeMethod>(container_hit_test_004069c0), /* 90 */ \
    reinterpret_cast<NativeMethod>(container_forward_hit_004010e0), \
    reinterpret_cast<NativeMethod>(container_focus_child_00407770), \
    reinterpret_cast<NativeMethod>(container_track_owner_004074f0), \
    reinterpret_cast<NativeMethod>(visibility), /* A0 */ \
    reinterpret_cast<NativeMethod>(behind), \
    reinterpret_cast<NativeMethod>(container_remove_child_00407070), \
    reinterpret_cast<NativeMethod>(container_find_tag_00407aa0)

NativeMethod const scroll_inner_vtable_004a86ac[44]{
    SIERRAUP_SCROLL_SLOTS(delete_container_00406380, container_resize_004067e0, container_paint_004068e0,
        container_button_down_00406c80, container_drag_00406c10,
        container_forward_wheel_00406bb0, set_scroll_inner_cursor_004130e0, component_event_00405ea0,
        ignore_scroll_argument_004233f0, invalidate_scroll_child_00413070)
};

NativeMethod const scroll_area_vtable_004a8850[47]{
    SIERRAUP_SCROLL_SLOTS(delete_scroll_area_004126d0, resize_scroll_area_004128e0, paint_scroll_area_004129d0,
        container_button_down_00406c80, container_drag_00406c10,
        scroll_area_wheel_00412ad0, container_set_cursor_00407690, update_control_event_00442510,
        container_child_visibility_004077f0, container_invalidate_behind_00406cc0),
    reinterpret_cast<NativeMethod>(apply_scroll_position_004127d0), /* B0 */
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0),
    reinterpret_cast<NativeMethod>(ignore_scroll_argument_004233f0),
};

[[maybe_unused]] Ref construct_scroll_area_00412550(void* storage) {
    auto* const base = construct_root_view_00406210(storage);
    auto* const area = static_cast<Ref>(storage);
    UpdaterCleanup lifetime{[&] { destroy_scroll_area_0040a400(area); }};
    auto& inner = field<Ref, 0x94>(area);
    inner = nullptr;
    field<RECT, 0x98>(area) = {};
    field<RECT, 0xe4>(area) = {};
    auto& back = field<ScrollBackground, 0xf4>(area);
    back.image = back.overlay = nullptr;
    back.fill = 0xffffff;
    back.border = 0xffffffffu;
    back.scroll = 1;
    field<NativeMethod const*, 0>(area) = scroll_area_vtable_004a8850;
    inner = retain(allocate_view(0x98, [&](void* childStorage) {
        construct_root_view_00406210(childStorage);
        auto* const child = static_cast<Ref>(childStorage);
        field<Ref, 0x94>(child) = area;
        field<NativeMethod const*, 0>(child) = scroll_inner_vtable_004a86ac;
        return child;
    }));
    select_root_handler_00406e40(base, nullptr, inner);
    auto& g = field<ScrollGeometry, 0xa8>(area);
    g.y = g.x = g.contentHeight = g.contentWidth = 0;
    g.appliedY = g.appliedX = g.appliedHeight = g.appliedWidth = 0;
    field<LONG, 0x108>(area) = 0;
    g.appliedViewWidth = g.appliedViewHeight = 0;
    g.left = g.right = g.top = g.bottom = 0;
    g.scroller = nullptr;
    field<RECT, 0x10c>(area) = {10, 10, 10, 10};
    lifetime.dismiss();
    return area;
}

} // namespace
