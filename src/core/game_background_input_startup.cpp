#if !defined(NR2003_SERVER_FOREGROUND)
#include "platform_input.h"
#include "window_input_startup.h"
#include "network/socket_service.h"
#endif

#include "network/rts_ring.h"
#include "runtime/rts.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>

// The two images use identical instructions once addresses are matched.
#if defined(NR2003_SERVER_FOREGROUND)
#define INPUT_IMAGE(main, server) server
#define INPUT_SYMBOL(name, main, server) name##_##server
namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
extern volatile std::uint8_t platform_active_00f5c560;
extern volatile std::uint32_t input_count_00f5c278;
extern volatile std::uint32_t input_curve_mask_00f5c3c0;
extern volatile std::uint32_t input_key_filter_codes_00f5b9f8[];
extern volatile std::uint32_t input_key_state_00f5be00[256];
extern volatile std::uint32_t input_modifiers_00f5c21c;
extern volatile std::uint32_t input_button_changes_00f5c55c, input_buttons_00f5c558;
extern volatile std::uint32_t input_samples_00f5c488[16];
extern network::RtsRingDescriptor game_foreground_ring_00c0658c;
void __cdecl clear_keyboard_input_005cfb00();
void __cdecl input_reset_005d01a0();
#else
#define INPUT_IMAGE(main, server) main
#define INPUT_SYMBOL(name, main, server) name##_##main
namespace nr2003::core {

extern std::uint8_t main_zero_state_00761000[0x84f000];
extern std::uint8_t session_input_mode_00d3b024;
extern std::uint8_t game_foreground_ring_00c0751c[];
#endif

volatile std::uint32_t INPUT_SYMBOL(renderer_gamma, 0072c860, 0072b860) = 100;
volatile std::uint8_t INPUT_SYMBOL(renderer_gamma_enabled, 0072c864, 0072b864) = 1;
volatile float INPUT_SYMBOL(cockpit_look_smoothing, 0074eb94, 0074dbfc) = 0x1.c71c72p-5f;
volatile float INPUT_SYMBOL(cockpit_look_dead_zone, 0074eb98, 0074dc00) = 0.05f;

// The DirectInput providers resolve the axis to a device (Main 005D2370,
// Server 005D1E80), then update that device's effect at its local axis.
void __cdecl INPUT_SYMBOL(set_direct_input_condition, 005d2210, 005d1d20)(
    std::int32_t axis, float offset, float primary_coefficient, float secondary_coefficient);
void __cdecl INPUT_SYMBOL(set_direct_input_constant_force, 005d2260, 005d1d70)(
    std::int32_t axis, float magnitude);

namespace {

constexpr auto* image_storage = INPUT_IMAGE(main_zero_state_00761000, server_zero_state_00760000);
constexpr std::uint32_t image_base = INPUT_IMAGE(0x00761000, 0x00760000);
constexpr std::uint32_t profiles_address = INPUT_IMAGE(0x00d37cb8, 0x00d36d28);
constexpr std::uint32_t values_address = INPUT_IMAGE(0x00d35b18, 0x00d34b88);
constexpr std::int32_t profile_count = 215;

constexpr std::uint32_t shift = 0x030000;
constexpr std::uint32_t control = 0x0c0000;
constexpr std::uint32_t alt = 0x300000;

enum class BindingType : std::int32_t { none = 0, axis = 1, buttons = 2, key = 4 };

#pragma pack(push, 1)
struct InputProfile {
    std::uint32_t event_mode;
    std::uint32_t allowed_sources;
    std::uint32_t filters;
    std::uint32_t editable;
    BindingType type;
    std::uint32_t code;
    std::uint32_t modifiers;
    std::uint8_t positive_axis;
};
struct InputValue {
    float value;
    std::uint8_t seen;
    std::uint8_t axis_latch;
    std::uint32_t overlapping_buttons;
};
#pragma pack(pop)

static_assert(sizeof(InputProfile) == 0x1d && sizeof(InputValue) == 10);
static_assert(offsetof(InputProfile, type) == 0x10 && offsetof(InputProfile, positive_axis) == 0x1c);
static_assert(offsetof(InputValue, overlapping_buttons) == 6);

constexpr auto image_bytes(std::uint32_t address) {
    return image_storage + (address - image_base);
}

template<class T>
volatile T& image_cell(std::uint32_t address) {
    return *reinterpret_cast<volatile T*>(image_bytes(address));
}

volatile InputProfile& profile_at(std::int32_t index) {
    return *reinterpret_cast<volatile InputProfile*>(image_bytes(profiles_address) +
        static_cast<std::ptrdiff_t>(index) * static_cast<std::ptrdiff_t>(sizeof(InputProfile)));
}

volatile InputValue& value_at(std::int32_t index) {
    return reinterpret_cast<volatile InputValue*>(image_bytes(values_address))[index];
}

volatile std::uint8_t& profiles_changed() {
    return image_cell<std::uint8_t>(INPUT_IMAGE(0x00d3b025, 0x00d3a095));
}

volatile std::uint32_t& active_filters() {
    return image_cell<std::uint32_t>(INPUT_IMAGE(0x00d3b028, 0x00d3a098));
}

volatile std::uint8_t& input_mode() {
#if defined(NR2003_SERVER_FOREGROUND)
    return image_cell<std::uint8_t>(0x00d3a094);
#else
    return session_input_mode_00d3b024;
#endif
}

volatile std::uint8_t& platform_active() {
    return INPUT_IMAGE(platform_active_00f5d4f0, platform_active_00f5c560);
}

// Main 005D0420 / Server 005CFF30 always read the count, even if input is inactive.
std::int32_t input_axis_count() {
    const auto active = platform_active();
    const auto count = INPUT_IMAGE(input_count_00f5d208, input_count_00f5c278);
    return active ? static_cast<std::int32_t>(count) : 0;
}

// Main 005D0770 / Server 005D0280 use the low five bits for the mask shift.
bool input_axis_uses_unipolar_curve(std::uint8_t axis) {
    return platform_active() &&
           (INPUT_IMAGE(input_curve_mask_00f5d350, input_curve_mask_00f5c3c0) & (1u << (axis & 31))) != 0;
}

// Main 0057C4E0 / Server 0057BFF0.
std::uint32_t normalize_modifiers(std::uint32_t modifiers) {
    return ((modifiers & shift) != 0 ? shift : 0u) |
           ((modifiers & control) != 0 ? control : 0u) |
           ((modifiers & alt) != 0 ? alt : 0u);
}

// Main 005D0140 / Server 005CFC50 publish the zero-terminated list for the message pump.
void set_suppressed_keys(std::int32_t count, const std::uint32_t* keys) {
#if defined(NR2003_SERVER_FOREGROUND)
    auto* const output = input_key_filter_codes_00f5b9f8;
#else
    auto* const output = reinterpret_cast<volatile std::uint32_t*>(input_previous_event_00f5c988);
#endif
    if (count && keys) std::memcpy(const_cast<std::uint32_t*>(output), keys, count * sizeof(*keys));
    output[count] = 0;
}

} // namespace

// Main 0057C790 / Server 0057C2A0 list unique keys from the enabled filters.
__declspec(noinline) void __cdecl INPUT_SYMBOL(rebuild_input_key_filter, 0057c790, 0057c2a0)() {
    std::uint32_t keys[profile_count];
    std::int32_t count = 0;
    const auto filters = active_filters();
    for (std::int32_t index = 0; index < profile_count; ++index) {
        const auto& profile = profile_at(index);
        if (profile.type != BindingType::key || !(profile.filters & filters)) continue;
        const auto key = profile.code;
        std::int32_t found = 0;
        while (found < count && keys[found] != key) ++found;
        if (found == count) keys[count++] = key;
    }
    set_suppressed_keys(count, keys);
}

// Main 0057C7F0 / Server 0057C300 match against the original mask, not the union.
__declspec(noinline) void __cdecl INPUT_SYMBOL(rebuild_input_button_masks, 0057c7f0, 0057c300)() {
    for (std::int32_t index = 0; index < profile_count; ++index) {
        const auto& profile = profile_at(index);
        const auto type = profile.type;
        auto& value = value_at(index);
        value.overlapping_buttons = 0;
        if (type != BindingType::buttons) continue;
        const auto buttons = profile.code;
        value.overlapping_buttons = buttons;
        for (std::int32_t other = 0; other < profile_count; ++other) {
            if (index == other) continue;
            const auto& candidate = profile_at(other);
            if (candidate.type != BindingType::buttons || candidate.event_mode != profile.event_mode) continue;
            const auto candidate_buttons = candidate.code;
            if (candidate_buttons & buttons) value.overlapping_buttons |= candidate_buttons;
        }
    }
}

namespace {

// Main 0057C620 / Server 0057C130 set the fields in this order.
void __cdecl configure_binding_0057c620(std::int32_t index, std::uint32_t event_mode,
    std::uint32_t sources, std::uint32_t filters, bool editable) {
    auto& profile = profile_at(index);
    profile.event_mode = event_mode;
    profile.allowed_sources = sources;
    profiles_changed() = 1;
    profile.filters = filters;
    INPUT_SYMBOL(rebuild_input_key_filter, 0057c790, 0057c2a0)();
    profile.editable = editable;
}

// Main 0057C680 / Server 0057C190.
void clear_binding(std::int32_t index) {
    profiles_changed() = 1;
    profile_at(index).type = BindingType::none;
    INPUT_SYMBOL(rebuild_input_key_filter, 0057c790, 0057c2a0)();
}

// Main 0057C6B0 / Server 0057C1C0 do not use the third argument.
void __cdecl bind_input_axis_0057c6b0(std::int32_t index, std::int32_t axis, std::uint32_t,
    std::uint8_t positive) {
    if (axis < 0 || axis >= input_axis_count()) return;
    auto& profile = profile_at(index);
    profiles_changed() = 1;
    profile.type = BindingType::axis;
    profile.code = static_cast<std::uint32_t>(axis);
    profile.modifiers = 0;
    profile.positive_axis = positive;
}

// Main 0057C700 / Server 0057C210.
void __cdecl bind_input_buttons_0057c700(std::int32_t index, std::uint32_t buttons, std::uint32_t modifiers) {
    auto& profile = profile_at(index);
    profile.type = BindingType::buttons;
    profile.code = buttons;
    profile.modifiers = normalize_modifiers(modifiers);
    profiles_changed() = 1;
}

// Main 0057C740 / Server 0057C250.
void __cdecl bind_input_key_0057c740(std::int32_t index, std::uint32_t key, std::uint32_t modifiers = 0) {
    auto& profile = profile_at(index);
    profile.type = BindingType::key;
    profile.code = key;
    profile.modifiers = normalize_modifiers(modifiers);
    profiles_changed() = 1;
    INPUT_SYMBOL(rebuild_input_key_filter, 0057c790, 0057c2a0)();
}

void configure_key(std::int32_t index, std::uint32_t event_mode, std::uint32_t sources,
    std::uint32_t filters, bool editable, std::uint32_t key, std::uint32_t modifiers = 0) {
    configure_binding_0057c620(index, event_mode, sources, filters, editable);
    bind_input_key_0057c740(index, key, modifiers);
}

// Main 0057B220 / Server 0057AD30 use the same defaults and publish order.
void load_default_input_bindings() {
    configure_key(0x1b, 1, 6, 2, false, 'R', shift);
    configure_key(0x1c, 1, 6, 2, false, 'T', control);
    configure_key(0x03, 0, 6, 2, false, 'T', shift);
    configure_key(0x04, 0, 7, 2, true, 0xb9);
    for (const auto index : {7, 8, 5, 6}) configure_binding_0057c620(index, 0, 7, 3, true);
    for (const auto index : {0x0d, 0x0c}) configure_binding_0057c620(index, 1, 7, 2, true);
    for (auto index = 0x0e; index <= 0x15; ++index) configure_binding_0057c620(index, 1, 7, 0, true);
    configure_binding_0057c620(0x54, 0, 7, 2, true);
    configure_binding_0057c620(0x55, 0, 7, 2, true);
    constexpr std::uint8_t keypad_keys[]{0xb8, 0x0c, 0xb3, 0xb2, 0xb5, 0xb7, 0xb0, 0xb1};
    for (auto index = 0x0e; index <= 0x15; ++index) bind_input_key_0057c740(index, keypad_keys[index - 0x0e]);

    if (!input_axis_count()) {
        bind_input_key_0057c740(7, 0xb4);
        bind_input_key_0057c740(8, 0xb6);
        bind_input_key_0057c740(5, 0xb5);
        bind_input_key_0057c740(6, 0xb7);
    } else {
        bind_input_axis_0057c6b0(7, 0, 0, 0);
        bind_input_axis_0057c6b0(8, 0, 0, 1);
        bind_input_buttons_0057c700(5, 1, 0);
        bind_input_buttons_0057c700(6, 2, 0);
    }
    bind_input_key_0057c740(0x0d, 0xbd);
    bind_input_key_0057c740(0x0c, 0xbc);
    bind_input_key_0057c740(4, 0xb9);

    configure_key(0x1d, 1, 7, 2, false, 0x6c);
    configure_key(0x1e, 1, 7, 2, false, 0x72);
    for (auto digit = 0; digit < 10; ++digit)
        configure_key(0x27 + digit, 1, 6, 2, false, '0' + (digit + 1) % 10);
    for (auto key = 0; key < 10; ++key)
        configure_key(0x31 + key, 1, 6, 2, false, 0xc5 + key);

    constexpr std::uint8_t navigation_keys[]{0x27, 0x25, 0x28, 0x26, 0x20, 'M', 'O', 'S'};
    for (auto index = 0x3b; index <= 0x42; ++index)
        configure_key(index, 1, 6, 2, false, navigation_keys[index - 0x3b]);
    configure_key(0x43, 1, 4, 2, false, 'G');
    configure_key(0x44, 1, 4, 2, false, 'N');
    configure_key(0x45, 1, 6, 6, false, 'C', control);
    configure_key(0x46, 1, 6, 6, false, 'F');
    configure_key(0x47, 1, 6, 2, false, 'I', control);
    configure_key(0x48, 1, 6, 2, false, 'R');
    configure_key(0x49, 1, 6, 2, false, 'L', control);
    configure_key(0x4a, 1, 6, 6, false, 'L');
    configure_key(0x4b, 1, 6, 2, false, 'H');
    configure_key(0x4c, 1, 6, 2, false, 'T');
    configure_key(0x4e, 1, 6, 2, false, 0xc6, shift);
    configure_key(0x4f, 1, 6, 2, false, 0xc7, shift);
    configure_key(0x50, 1, 7, 6, false, 'V');
    configure_key(0x51, 1, 7, 6, false, 'V', shift);
    configure_key(0x52, 1, 7, 6, false, 'V', control);
    configure_key(0x53, 1, 4, 4, false, 'N', control);
    bind_input_key_0057c740(0x54, 'Z');
    bind_input_key_0057c740(0x55, 'X');
    configure_key(0x56, 1, 6, 2, false, 0x21);
    configure_key(0x57, 1, 6, 2, false, 0x22);
    configure_key(0x58, 1, 4, 4, false, 'C');
    configure_key(0x59, 1, 4, 4, false, 'C', shift);

    struct Key { std::uint8_t code; std::uint32_t modifiers; };
    constexpr Key camera_keys[]{
        {0xb3, 0}, {0xb4, alt}, {0xb4, control}, {0xb4, shift}, {0xb4, 0},
        {0x0c, 0}, {0xb9, 0}, {0xb5, 0}, {0xb6, 0}, {0xb6, shift},
        {0xb6, control}, {0xb6, alt}, {0xb2, 0},
    };
    for (auto index = 0x5a; index <= 0x66; ++index) configure_binding_0057c620(index, 1, 4, 4, false);
    for (auto index = 0x5a; index <= 0x66; ++index) {
        const auto& key = camera_keys[index - 0x5a];
        bind_input_key_0057c740(index, key.code, key.modifiers);
    }

    configure_key(0x69, 1, 6, 4, false, 0x27);
    configure_key(0x68, 1, 6, 4, false, 0x25);
    configure_key(0x6b, 1, 6, 4, false, 0x28);
    configure_key(0x6a, 1, 6, 4, false, 0x26);
    configure_key(0x67, 1, 6, 4, false, 'S');
    configure_key(0x6c, 1, 4, 4, false, 0x7b);
    configure_key(0x6f, 1, 6, 2, false, 0xcf);
    configure_key(0x70, 1, 6, 2, false, 0xd0);
    configure_key(0x6d, 0, 4, 2, false, 'F', control);
    configure_key(0x6e, 0, 4, 2, false, 'F', alt);
    configure_key(0x71, 1, 6, 6, false, 'G', alt);
    configure_key(0x72, 1, 6, 6, false, 'G', control);

    constexpr Key command_keys[]{
        {0x7b, shift | control | alt}, {'R', alt}, {0x6e, control}, {0x6e, 0},
        {0x76, 0}, {0x78, 0}, {0x77, 0}, {0x76, control}, {0x78, control},
        {0x6c, control}, {0x72, control}, {0x6e, alt}, {0x77, control},
    };
    for (auto index = 0x7d; index <= 0x95; ++index) configure_binding_0057c620(index, 1, 4, 6, false);
    for (auto index = 0x7d; index <= 0x89; ++index) {
        const auto& key = command_keys[index - 0x7d];
        bind_input_key_0057c740(index, key.code, key.modifiers);
    }
    for (auto digit = 0; digit < 10; ++digit) bind_input_key_0057c740(0x8a + digit, '0' + digit, control);
    bind_input_key_0057c740(0x94, 0x7b, control);
    bind_input_key_0057c740(0x95, 0x66);
    configure_key(0xd4, 1, 4, 6, false, 'R', shift | control);
}

// Main 005D08A0/005D08D0 and Server 005D03B0/005D03E0 check both flags.
bool force_feedback_enabled() {
    return platform_active() && image_cell<std::uint8_t>(INPUT_IMAGE(0x00f5d414, 0x00f5c484));
}

} // namespace

// Mode 1 of Main 00550070 and Server 0054FB80 suspends force feedback.
void __cdecl INPUT_SYMBOL(suspend_recording_force_feedback, 00550070, 0054fb80)() {
    if (image_cell<std::uint8_t>(INPUT_IMAGE(0x00bf6ebb, 0x00bf5f2b))) {
        // Main 00550030 / Server 0054FB40 reload the axis between calls.
        constexpr auto axis_address = INPUT_IMAGE(0x00bf6ebc, 0x00bf5f2c);
        const auto condition_axis = image_cell<std::int32_t>(axis_address);
        if (force_feedback_enabled())
            INPUT_SYMBOL(set_direct_input_condition, 005d2210, 005d1d20)(condition_axis, 0.0f, 0.0f, 0.75f);
        const auto force_axis = image_cell<std::int32_t>(axis_address);
        if (force_feedback_enabled())
            INPUT_SYMBOL(set_direct_input_constant_force, 005d2260, 005d1d70)(force_axis, 0.0f);
    }
    image_cell<std::uint8_t>(INPUT_IMAGE(0x00bf6eb8, 0x00bf5f28)) = 1;
}

// Restore the defaults without clearing either profile table.
__declspec(noinline) void __cdecl INPUT_SYMBOL(reset_input_profile_bindings, 0057a500, 0057a010)() {
    load_default_input_bindings();
    profiles_changed() = 1;
    INPUT_SYMBOL(rebuild_input_button_masks, 0057c7f0, 0057c300)();
    INPUT_SYMBOL(rebuild_input_key_filter, 0057c790, 0057c2a0)();
}

// Drop invalid editable axis bindings, including paired controls.
__declspec(noinline) void __cdecl INPUT_SYMBOL(clear_invalid_input_axis_bindings, 0057a740, 0057a250)() {
    for (std::int32_t index = 0; index < profile_count; ++index) {
        const auto& profile = profile_at(index);
        if (profile.type != BindingType::axis) continue;
        const auto axis = static_cast<std::int32_t>(profile.code);
        if (axis >= 0 && axis < input_axis_count() &&
            (profile.positive_axis || !input_axis_uses_unipolar_curve(static_cast<std::uint8_t>(axis))))
            continue;
        if (!profile.editable) continue;
        clear_binding(index);
        switch (index) {
        case 7: clear_binding(8); break;
        case 8: clear_binding(7); break;
        case 0x54: clear_binding(0x55); break;
        case 0x55: clear_binding(0x54); break;
        }
    }
}

// Return an AL Boolean and write the result only on a match.
__declspec(noinline) bool __cdecl INPUT_SYMBOL(find_unbound_input_profile, 0057aa20, 0057a530)(
    std::int32_t* result, std::int32_t first) {
    for (auto index = first; index < profile_count; ++index) {
        const auto& profile = profile_at(index);
        if (profile.filters && profile.type == BindingType::none) {
            *result = index;
            return true;
        }
    }
    return false;
}

// Both images clear exactly 0x185b and 0x866 bytes before restoring bindings.
__declspec(noinline) void __cdecl INPUT_SYMBOL(initialize_input_profiles, 0057a470, 00579f80)() {
    std::memset(image_bytes(profiles_address), 0, profile_count * sizeof(InputProfile));
    std::memset(image_bytes(values_address), 0, profile_count * sizeof(InputValue));
    INPUT_SYMBOL(reset_input_profile_bindings, 0057a500, 0057a010)();
    image_cell<std::uint8_t>(INPUT_IMAGE(0x00d37ca6, 0x00d36d16)) = 0;
    active_filters() = 0;
    input_mode() = 1;
    INPUT_SYMBOL(clear_invalid_input_axis_bindings, 0057a740, 0057a250)();
    std::int32_t index = 0;
    while (INPUT_SYMBOL(find_unbound_input_profile, 0057aa20, 0057a530)(&index, index)) ++index;
    profiles_changed() = 1;
    INPUT_SYMBOL(rebuild_input_button_masks, 0057c7f0, 0057c300)();
    INPUT_SYMBOL(rebuild_input_key_filter, 0057c790, 0057c2a0)();
}

__declspec(noinline) void __cdecl INPUT_SYMBOL(clear_input_profile_filters, 0057ab90, 0057a6a0)(std::uint32_t mask) {
    if (mask & 1) INPUT_SYMBOL(suspend_recording_force_feedback, 00550070, 0054fb80)();
    active_filters() &= ~mask;
    INPUT_SYMBOL(rebuild_input_key_filter, 0057c790, 0057c2a0)();
}

namespace {

auto* key_state() {
    return INPUT_IMAGE(static_cast<volatile std::uint32_t*>(menus::profile_input_keys_00f5cd90),
                       input_key_state_00f5be00);
}

std::uint32_t input_modifiers() {
    return INPUT_IMAGE(*reinterpret_cast<const volatile std::uint32_t*>(menus::profile_input_buttons_00f5d1ac),
                       input_modifiers_00f5c21c);
}

bool key_pressed(std::uint32_t key) {
    return (key_state()[key] & 1u) != 0;
}

bool take_key_edge(std::uint32_t key) {
    auto& state = key_state()[key];
    const auto word = state;
    if (!(word & 2u)) return false;
    state = word & ~2u;
    return true;
}

bool take_next_key_edge(std::uint32_t& key, std::uint32_t& modifiers) {
    for (unsigned index = 0; index != 256; ++index) {
        auto& state = key_state()[index];
        if (!(state & 2u)) continue;
        modifiers = 0;
        key = index;
        modifiers |= state & 0x01ff0000u;
        state &= ~2u;
        return true;
    }
    return false;
}

float axis_value(std::int32_t axis) {
    if (!platform_active()) return 0.0f;
    const auto bits = INPUT_IMAGE(input_samples_00f5d418, input_samples_00f5c488)[axis];
    float value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

void read_button_masks(std::uint32_t& pressed, std::uint32_t& held) {
    auto& edges = INPUT_IMAGE(input_button_changes_00f5d4ec, input_button_changes_00f5c55c);
    const auto& down = INPUT_IMAGE(input_buttons_00f5d4e8, input_buttons_00f5c558);
    pressed = 0;
    held = 0;
    for (unsigned index = 0; index != 32; ++index) {
        const auto mask = 1u << index;
        if (platform_active()) {
            const auto value = edges;
            pressed |= value & mask;
            edges = value & ~mask;
        }
        if (platform_active()) held |= down & mask;
    }
}

void clear_profile_samples() {
    for (int index = 0; index != profile_count; ++index) {
        auto& value = value_at(index);
        value.seen = 0;
        value.value = 0.0f;
    }
}

void reset_capture_buttons() {
    INPUT_IMAGE(input_reset_005d0690, input_reset_005d01a0)();
}

void reset_capture_keys() {
    INPUT_IMAGE(menus::clear_profile_input_state_005cfff0, clear_keyboard_input_005cfb00)();
}

bool modifiers_match(std::uint32_t wanted) {
    return wanted == normalize_modifiers(input_modifiers() & 0x003f0000u);
}

// 0057C540 / 0057C050 apply a consumed edge to each later match.
void apply_remaining_key_profiles(std::int32_t first, std::uint32_t key) {
    for (auto index = first; index < profile_count; ++index) {
        const auto& profile = profile_at(index);
        if (!(profile.filters & active_filters()) || profile.type != BindingType::key || profile.code != key) continue;
        auto& value = value_at(index);
        if (modifiers_match(profile.modifiers)) value.value = 1.0f;
        value.seen = 1;
    }
}

void sample_axis(const volatile InputProfile& profile, volatile InputValue& result) {
    const auto axis = static_cast<std::int32_t>(profile.code);
    const auto value = axis < input_axis_count() ? axis_value(axis) : 0.0f;
    const auto direction = profile.positive_axis;
    if (profile.event_mode == 0) {
        if (direction ? value > 0.0f : value < 0.0f) result.value = direction ? value : -value;
    } else if (profile.event_mode == 1) {
        if (!result.axis_latch) {
            if (direction ? value > 0.5f : value < -0.5f) {
                result.axis_latch = 1;
                result.value = 1.0f;
            }
        } else if (direction ? value < 0.25f : value > -0.25f) {
            result.axis_latch = 0;
        }
    }
}

// Main 0057ABC0 / Server 0057A6D0 normal gameplay path.
void sample_input_profiles() {
    clear_profile_samples();
    std::uint32_t pressed, held;
    read_button_masks(pressed, held);
    for (int index = 0; index != profile_count; ++index) {
        const auto& profile = profile_at(index);
        auto& value = value_at(index);
        if (!(profile.filters & active_filters()) || value.seen) continue;
        switch (profile.type) {
        case BindingType::axis:
            sample_axis(profile, value);
            break;
        case BindingType::buttons:
            if ((value.overlapping_buttons & (profile.event_mode ? pressed : held)) == profile.code)
                value.value = 1.0f;
            break;
        case BindingType::key: {
            const auto matches = modifiers_match(profile.modifiers);
            if (profile.event_mode) {
                if (take_key_edge(profile.code)) {
                    if (matches) value.value = 1.0f;
                    apply_remaining_key_profiles(index + 1, profile.code);
                }
            } else if (key_pressed(profile.code) && matches) {
                value.value = 1.0f;
            }
            break;
        }
        default:
            break;
        }
        value.seen = 1;
    }
    auto* const ring = INPUT_IMAGE(static_cast<void*>(game_foreground_ring_00c0751c),
                                  static_cast<void*>(&game_foreground_ring_00c0658c));
    for (int index = 0; index != profile_count; ++index) {
        const auto& profile = profile_at(index);
        if (!(profile.filters & active_filters()) || profile.event_mode != 1 || value_at(index).value != 1.0f) continue;
        if (ringbufAvail(ring) < 2) return;
        ringbufWrite(ring, 1, &index);
    }
}

} // namespace

#include "game_input_binding_capture.inc"

void __cdecl INPUT_SYMBOL(update_game_session, 0057abc0, 0057a6d0)() {
    if (binding_capture().active) {
        update_binding_capture();
    } else {
        sample_input_profiles();
    }
}

// Main 0057AF30..0057AF3E / Server 0057AA40..0057AA4E.
float __cdecl INPUT_SYMBOL(sampled_input_value, 0057af30, 0057aa40)(std::int32_t index) {
    return value_at(index).value;
}

// Main 0057AF40..0057AF5C / Server 0057AA50..0057AA6C.
std::uint32_t __cdecl INPUT_SYMBOL(sampled_input_is_one, 0057af40, 0057aa50)(std::int32_t index) {
#pragma pack(push, 1)
    struct InputValueBits { std::uint32_t word; };
#pragma pack(pop)
    const auto* const bits = reinterpret_cast<const volatile InputValueBits*>(&value_at(index));
    return bits->word == 0x3f800000u;
}

// Main 0057AF60..0057AF80 / Server 0057AA70..0057AA90.
bool __cdecl INPUT_SYMBOL(input_binding_is_not_axis, 0057af60, 0057aa70)(std::int32_t index) {
    return profile_at(index).type != BindingType::axis;
}

} // namespace nr2003::core or nr2003::server

#undef INPUT_SYMBOL
#undef INPUT_IMAGE
