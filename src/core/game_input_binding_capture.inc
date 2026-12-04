#if defined(NR2003_SERVER_FOREGROUND)
std::int32_t __cdecl task_get_rate_005f7760();
#endif

namespace {

constexpr std::uint32_t capture_address = INPUT_IMAGE(0x00d37c18, 0x00d36c88);
constexpr std::int32_t capture_axis_limit = 16;
// Main 006EF640/006F664C and Server 006EE640/006F564C.
constexpr float capture_axis_threshold = 0.3f;
constexpr std::uint32_t escape_key = 0x1b;
constexpr std::uint32_t enter_key = 0x0d;

enum class CaptureNotice : std::uint32_t {
    none = 0,
    disallowed_key = 0x858,
    fixed_binding_conflict = 0x859,
    first_axis_pair_requires_bipolar = 0x85a,
    second_axis_pair_requires_bipolar = 0x85b,
};

#pragma pack(push, 1)
struct BindingCapture {
    float axis_at_start[capture_axis_limit];
    std::int32_t index;
    std::int32_t mode;
    InputProfile original;
    InputProfile pending;
    std::uint32_t notice_ticks;
    std::int32_t conflict_index;
    CaptureNotice notice;
    std::uint8_t active;
};
#pragma pack(pop)
static_assert(offsetof(BindingCapture, index) == 0x40 && offsetof(BindingCapture, original) == 0x48);
static_assert(offsetof(BindingCapture, pending) == 0x65 && offsetof(BindingCapture, notice_ticks) == 0x82);
static_assert(offsetof(BindingCapture, conflict_index) == 0x86 && offsetof(BindingCapture, notice) == 0x8a);
static_assert(offsetof(BindingCapture, active) == 0x8e && sizeof(BindingCapture) == 0x8f);

volatile BindingCapture& binding_capture() { return image_cell<BindingCapture>(capture_address); }

void copy_input_binding(volatile InputProfile& destination, const volatile InputProfile& source) {
    std::memcpy(const_cast<InputProfile*>(&destination), const_cast<const InputProfile*>(&source), sizeof(InputProfile));
}

void clear_capture_notice(volatile BindingCapture& capture) {
    capture.notice_ticks = 0;
    capture.conflict_index = 0;
    capture.notice = CaptureNotice::none;
}

void show_capture_notice(volatile BindingCapture& capture, CaptureNotice notice, std::int32_t conflict = 0) {
#if defined(NR2003_SERVER_FOREGROUND)
    const auto rate = task_get_rate_005f7760();
#else
    const auto rate = network::task_rate_005f7c50();
#endif
    capture.notice_ticks = static_cast<std::uint32_t>(rate) * 5u;
    capture.conflict_index = conflict;
    capture.notice = notice;
}

// Main 0057C410 / Server 0057BF20 return the first overlapping binding, excluding the row itself.
__declspec(noinline) bool __cdecl INPUT_SYMBOL(find_input_binding_conflict, 0057c410, 0057bf20)(
    std::int32_t* result, std::int32_t first, const volatile InputProfile* binding) {
    for (auto index = first; index < profile_count; ++index) {
        const auto& candidate = profile_at(index);
        if (&candidate == binding || !(candidate.filters & binding->filters)) continue;
        const auto type = candidate.type;
        if (type != binding->type) continue;
        switch (type) {
        case BindingType::axis:
            if (candidate.code != binding->code || candidate.positive_axis != binding->positive_axis) continue;
            break;
        case BindingType::buttons:
        case BindingType::key:
            if (candidate.code != binding->code || candidate.modifiers != binding->modifiers) continue;
            break;
        default:
            continue;
        }
        *result = index;
        return true;
    }
    return false;
}

bool ignore_capture_key(std::uint32_t key) {
    switch (key) {
    case 0x10: case 0xc0: // Shift
    case 0x11: case 0xc1: // Ctrl
    case 0x12: case 0xc2: // Alt
    case 0x13: case 0x2c: // Pause and Print Screen
        return true;
    default:
        return false;
    }
}

bool key_allowed_for_capture(const volatile InputProfile& original, std::uint32_t key) {
    if (image_cell<std::uint8_t>(INPUT_IMAGE(0x00d3b02c, 0x00d3a09c)) || !(original.filters & 1u))
        return true;
    return (key >= 0xc5 && key <= 0xd0) || (key >= 0xb0 && key <= 0xbe) || key == 0x0c;
}

} // namespace

// Main 0057A870 / Server 0057A380. Mode 0 accepts the first binding; mode 1 waits for Enter.
__declspec(noinline) void __cdecl INPUT_SYMBOL(begin_input_binding_capture, 0057a870, 0057a380)(
    std::int32_t index, std::int32_t mode) {
    auto& capture = binding_capture();
    if (!input_mode() || capture.active) return;
    const auto& profile = profile_at(index);
    if (!profile.editable) return;

    copy_input_binding(capture.original, profile);
    clear_binding(index);
    for (std::int32_t axis = 0; axis < input_axis_count() && axis < capture_axis_limit; ++axis)
        capture.axis_at_start[axis] = axis_value(axis);
    copy_input_binding(capture.pending, capture.original);
    const auto sources = capture.original.allowed_sources;
    capture.pending.type = BindingType::none;
    if (sources & 2u) reset_capture_buttons();
    if (capture.original.allowed_sources & 4u) {
        reset_capture_keys();
    } else {
        if (mode == 1) take_key_edge(enter_key);
        take_key_edge(escape_key);
    }
    clear_profile_samples();
    capture.mode = mode;
    capture.index = index;
    capture.active = 1;
    clear_capture_notice(capture);
}

namespace {

void capture_moved_axis(volatile BindingCapture& capture) {
    for (std::int32_t axis = 0; axis < input_axis_count() && axis < capture_axis_limit; ++axis) {
        const auto sample = axis_value(axis);
        const auto delta = static_cast<long double>(sample) - capture.axis_at_start[axis];
        if (delta > capture_axis_threshold || delta < -capture_axis_threshold) {
            capture.pending.type = BindingType::axis;
            capture.pending.code = static_cast<std::uint32_t>(axis);
            capture.pending.modifiers = 0;
            capture.pending.positive_axis = 1;
            if (!(sample > 0.0f)) capture.pending.positive_axis = 0;
            return;
        }
    }
}

// A successful scan consumes the edge. Keep Escape or Enter as the last key
// so that the caller can still act on it after the edge has been cleared.
std::uint32_t capture_keys(volatile BindingCapture& capture) {
    std::uint32_t key = 0;
    std::uint32_t modifiers;
    while (take_next_key_edge(key, modifiers)) {
        if (key == escape_key || key == enter_key) break;
        if (ignore_capture_key(key)) continue;
        if (!key_allowed_for_capture(capture.original, key)) {
            show_capture_notice(capture, CaptureNotice::disallowed_key);
            continue;
        }
        capture.pending.type = BindingType::key;
        capture.pending.code = key;
        capture.pending.modifiers = normalize_modifiers(modifiers);
        clear_capture_notice(capture);
        break;
    }
    return key;
}

bool pending_binding_is_held(const volatile InputProfile& pending, std::uint32_t held) {
    const auto type = pending.type;
    if (type == BindingType::buttons) {
        if (pending.code != held) return false;
    } else if (type != BindingType::key || !key_pressed(pending.code)) {
        return false;
    }
    const auto modifiers = normalize_modifiers(input_modifiers());
    return pending.modifiers == modifiers;
}

void finish_capture_pair(volatile BindingCapture& capture, std::int32_t first, CaptureNotice invalid_axis) {
    const auto second = first + 1;
    const auto& profile = profile_at(first);
    if (profile.type != BindingType::axis) {
        INPUT_SYMBOL(begin_input_binding_capture, 0057a870, 0057a380)(second, capture.mode);
    } else if (input_axis_uses_unipolar_curve(static_cast<std::uint8_t>(profile.code))) {
        INPUT_SYMBOL(begin_input_binding_capture, 0057a870, 0057a380)(first, capture.mode);
        show_capture_notice(capture, invalid_axis);
    } else {
        const bool positive = !profile.positive_axis;
        const auto modifiers = profile.modifiers;
        bind_input_axis_0057c6b0(second, static_cast<std::int32_t>(profile.code), modifiers, positive);
        std::int32_t conflict;
        if (INPUT_SYMBOL(find_input_binding_conflict, 0057c410, 0057bf20)(&conflict, 0, &profile_at(second))) {
            if (profile_at(conflict).editable) {
                clear_binding(conflict);
            } else {
                INPUT_SYMBOL(begin_input_binding_capture, 0057a870, 0057a380)(first, capture.mode);
                clear_binding(second);
                show_capture_notice(capture, CaptureNotice::fixed_binding_conflict, conflict);
            }
        }
    }
    profiles_changed() = 1;
    INPUT_SYMBOL(rebuild_input_key_filter, 0057c790, 0057c2a0)();
}

// Main 0057BDD0 / Server 0057B8E0. Sources overwrite the pending binding in axis, button, key order.
__declspec(noinline) void update_binding_capture() {
    auto& capture = binding_capture();
    const auto remaining = capture.notice_ticks - 1u;
    capture.notice_ticks = remaining;
    if (static_cast<std::int32_t>(remaining) <= 0) {
        capture.conflict_index = 0;
        capture.notice = CaptureNotice::none;
    }

    if (capture.original.allowed_sources & 1u) capture_moved_axis(capture);
    std::uint32_t held = 0;
    if (capture.original.allowed_sources & 2u) {
        std::uint32_t pressed = 0;
        read_button_masks(pressed, held);
        if (pressed) {
            capture.pending.type = BindingType::buttons;
            capture.pending.code = pressed;
            capture.pending.modifiers = normalize_modifiers(input_modifiers());
        }
    }
    const auto key = capture.original.allowed_sources & 4u ? capture_keys(capture) : 0u;
    const bool cancel = take_key_edge(escape_key) || key == escape_key;
    const bool confirm = !cancel && capture.mode == 1 && (take_key_edge(enter_key) || key == enter_key);
    const bool accept = !cancel && (confirm || capture.mode == 0) && capture.pending.type != BindingType::none;

    if (accept) {
        std::int32_t conflict;
        const bool clashes = INPUT_SYMBOL(find_input_binding_conflict, 0057c410, 0057bf20)(&conflict, 0, &capture.pending);
        if (clashes && !profile_at(conflict).editable) {
            show_capture_notice(capture, CaptureNotice::fixed_binding_conflict, conflict);
        } else {
            if (clashes) clear_binding(conflict);
            if (capture.mode == 1) capture.pending.event_mode = pending_binding_is_held(capture.pending, held) ? 0u : 1u;
            copy_input_binding(profile_at(capture.index), capture.pending);
            capture.active = 0;
        }
    } else if (cancel || confirm) {
        copy_input_binding(profile_at(capture.index), capture.original);
        capture.active = 0;
    }

    if (capture.active) return;
    if (capture.index == 7) {
        finish_capture_pair(capture, 7, CaptureNotice::first_axis_pair_requires_bipolar);
        if (capture.active) return;
    }
    if (capture.index == 0x54) {
        finish_capture_pair(capture, 0x54, CaptureNotice::second_axis_pair_requires_bipolar);
        if (capture.active) return;
    }
    profiles_changed() = 1;
    INPUT_SYMBOL(rebuild_input_button_masks, 0057c7f0, 0057c300)();
    INPUT_SYMBOL(rebuild_input_key_filter, 0057c790, 0057c2a0)();
}

} // namespace
