#include "../platform/msvc_alias.h"
#include "platform_input_sdl3.h"
#include "platform_input.h"

#include <atomic>
#include <cstdint>

#if !defined(NR2003_SERVER_FOREGROUND)
#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <mutex>

#include "application.h"
#include "crt_startup.h"
#include "network/socket_startup.h"
#include "physics/track_coordinates.h"
#include "physics/track_edges.h"
#include "physics/track_initialization.h"
#include "../menus/audio_backend_two.h"

namespace nr2003::core::sdl3_input {
namespace {

struct SdlDeviceSlot {
    SDL_JoystickID instance_id = 0;
    SDL_Joystick* joystick = nullptr;
    SDL_Haptic* haptic = nullptr;
    int constant_effect_id = -1;
    SDL_HapticEffect constant_effect{};
    bool constant_running = false;
    int spring_effect_id = -1;
    SDL_HapticEffect spring_effect{};
    bool spring_running = false;
    int damper_effect_id = -1;
    SDL_HapticEffect damper_effect{};
    bool damper_running = false;
    bool has_constant_force = false;
    bool has_spring = false;
    bool has_damper = false;
    std::uint32_t first_axis = 0;
    std::uint32_t axis_count = 0;
    std::uint32_t first_button = 0;
    std::uint32_t button_count = 0;
    std::uint32_t first_hat_bit = 0;
    std::uint32_t hat_count = 0;
};

struct BackendState {
    std::mutex mutex;
    bool joystick_subsys_init = false;
    bool haptic_subsys_init = false;
    bool initialized = false;
    bool app_focused = true;
    std::int32_t active_ffb_axis = -1;
    std::uint32_t count = 0;
    SdlDeviceSlot devices[kMaxDevices]{};
};

BackendState& state() {
    static BackendState instance;
    return instance;
}

float clamp_unit(float value) {
    if (!std::isfinite(value)) return 0.0f;
    if (value > 1.0f) return 1.0f;
    if (value < -1.0f) return -1.0f;
    return value;
}

Sint16 scale_signed_16(float normalized) {
    const float clamped = clamp_unit(normalized);
    const long rounded = std::lround(static_cast<double>(clamped) * 32767.0);
    if (rounded > 32767L) return 32767;
    if (rounded < -32767L) return -32767;
    return static_cast<Sint16>(rounded);
}

Uint16 scale_unsigned_16(float normalized) {
    const float clamped = std::fabs(clamp_unit(normalized));
    const long rounded = std::lround(static_cast<double>(clamped) * 65535.0);
    if (rounded > 65535L) return 65535u;
    if (rounded < 0L) return 0u;
    return static_cast<Uint16>(rounded);
}

void close_device_slot(SdlDeviceSlot& slot) {
    if (slot.haptic) {
        SDL_StopHapticEffects(slot.haptic);
        if (slot.constant_effect_id >= 0) {
            SDL_DestroyHapticEffect(slot.haptic, slot.constant_effect_id);
        }
        if (slot.spring_effect_id >= 0) {
            SDL_DestroyHapticEffect(slot.haptic, slot.spring_effect_id);
        }
        if (slot.damper_effect_id >= 0) {
            SDL_DestroyHapticEffect(slot.haptic, slot.damper_effect_id);
        }
        SDL_CloseHaptic(slot.haptic);
    }
    if (slot.joystick) {
        SDL_CloseJoystick(slot.joystick);
    }
    slot = SdlDeviceSlot{};
}

void close_all_devices_locked(BackendState& s) {
    for (std::uint32_t i = 0; i < s.count && i < kMaxDevices; ++i) {
        close_device_slot(s.devices[i]);
    }
    s.count = 0;
}

int create_steering_effect(SDL_Haptic* haptic, SDL_HapticEffect& eff) {
    // Prefer SDL_HAPTIC_STEERING_AXIS: on Windows DirectInput this sets cAxes = 1,
    // DIEFF_OBJECTOFFSETS | DIEFF_CARTESIAN, and rglDirection[0] = 0, matching stock
    // NR2003's 1-axis wheel DIEFFECT even on wheels that report 2 FF actuators.
    eff.constant.direction.type = SDL_HAPTIC_STEERING_AXIS;
    eff.constant.direction.dir[0] = 0;
    eff.constant.direction.dir[1] = 0;
    eff.constant.direction.dir[2] = 0;
    int id = SDL_CreateHapticEffect(haptic, &eff);
    if (id >= 0) {
        return id;
    }

    eff.constant.direction.type = SDL_HAPTIC_CARTESIAN;
    eff.constant.direction.dir[0] = 1;
    eff.constant.direction.dir[1] = 0;
    eff.constant.direction.dir[2] = 0;
    return SDL_CreateHapticEffect(haptic, &eff);
}

void init_device_haptics(SdlDeviceSlot& slot, bool haptic_ready) {
    if (!haptic_ready || !slot.joystick || !SDL_IsJoystickHaptic(slot.joystick)) {
        return;
    }
    SDL_Haptic* const haptic = SDL_OpenHapticFromJoystick(slot.joystick);
    if (!haptic) {
        return;
    }
    slot.haptic = haptic;
    const Uint32 features = SDL_GetHapticFeatures(haptic);
    if (features & SDL_HAPTIC_GAIN) {
        SDL_SetHapticGain(haptic, 100);
    }
    // Keep driver autocenter enabled until open_axis_feedback() activates FFB
    // (matching stock NR2003's DIPROP_AUTOCENTER lifecycle).
    if (features & SDL_HAPTIC_AUTOCENTER) {
        SDL_SetHapticAutocenter(haptic, 100);
    }

    if (features & SDL_HAPTIC_CONSTANT) {
        SDL_HapticEffect eff{};
        eff.type = SDL_HAPTIC_CONSTANT;
        eff.constant.length = SDL_HAPTIC_INFINITY;
        eff.constant.delay = 0;
        eff.constant.button = 0;
        eff.constant.interval = 0;
        eff.constant.level = 0;
        eff.constant.attack_length = 0;
        eff.constant.attack_level = 0;
        eff.constant.fade_length = 0;
        eff.constant.fade_level = 0;
        const int id = create_steering_effect(haptic, eff);
        if (id >= 0) {
            slot.constant_effect_id = id;
            slot.constant_effect = eff;
            slot.has_constant_force = true;
        }
    }

    if (features & SDL_HAPTIC_SPRING) {
        SDL_HapticEffect eff{};
        eff.type = SDL_HAPTIC_SPRING;
        eff.condition.length = SDL_HAPTIC_INFINITY;
        eff.condition.right_sat[0] = 0xffffu;
        eff.condition.left_sat[0] = 0xffffu;
        const int id = create_steering_effect(haptic, eff);
        if (id >= 0) {
            slot.spring_effect_id = id;
            slot.spring_effect = eff;
            slot.has_spring = true;
        }
    }

    if (features & SDL_HAPTIC_DAMPER) {
        SDL_HapticEffect eff{};
        eff.type = SDL_HAPTIC_DAMPER;
        eff.condition.length = SDL_HAPTIC_INFINITY;
        eff.condition.right_sat[0] = 0xffffu;
        eff.condition.left_sat[0] = 0xffffu;
        const int id = create_steering_effect(haptic, eff);
        if (id >= 0) {
            slot.damper_effect_id = id;
            slot.damper_effect = eff;
            slot.has_damper = true;
        }
    }
}

void enumerate_devices_locked(BackendState& s) {
    close_all_devices_locked(s);
    if (!s.joystick_subsys_init) {
        return;
    }

    SDL_UpdateJoysticks();

    int raw_count = 0;
    SDL_JoystickID* const ids = SDL_GetJoysticks(&raw_count);
    if (!ids || raw_count <= 0) {
        if (ids) SDL_free(ids);
        return;
    }

    std::uint32_t next_axis = 0;
    std::uint32_t next_button = 0;

    // First pass: open joysticks and allocate axes + buttons in NR2003 order.
    for (int i = 0; i < raw_count && s.count < kMaxDevices; ++i) {
        SDL_Joystick* const joy = SDL_OpenJoystick(ids[i]);
        if (!joy) {
            continue;
        }

        SdlDeviceSlot& slot = s.devices[s.count];
        slot = SdlDeviceSlot{};
        slot.instance_id = ids[i];
        slot.joystick = joy;

        const int axes = SDL_GetNumJoystickAxes(joy);
        const int buttons = SDL_GetNumJoystickButtons(joy);
        const int hats = SDL_GetNumJoystickHats(joy);

        slot.first_axis = next_axis;
        if (axes > 0 && next_axis < kMaxAxes) {
            const std::uint32_t avail = kMaxAxes - next_axis;
            slot.axis_count = (std::min)(static_cast<std::uint32_t>(axes), avail);
            next_axis += slot.axis_count;
        }

        slot.first_button = next_button;
        if (buttons > 0 && next_button < kMaxButtons) {
            const std::uint32_t avail = kMaxButtons - next_button;
            slot.button_count = (std::min)(static_cast<std::uint32_t>(buttons), avail);
            next_button += slot.button_count;
        }

        slot.hat_count = hats > 0 ? static_cast<std::uint32_t>(hats) : 0u;

        init_device_haptics(slot, s.haptic_subsys_init);
        ++s.count;
    }

    // Second pass: allocate 4 button bits per hat (UP, RIGHT, DOWN, LEFT) after all
    // regular buttons, matching NR2003 PlatformInputContext::prepare_005d24a0.
    for (std::uint32_t d = 0; d < s.count; ++d) {
        SdlDeviceSlot& slot = s.devices[d];
        slot.first_hat_bit = next_button;
        std::uint32_t accepted_hats = 0;
        for (std::uint32_t h = 0; h < slot.hat_count; ++h) {
            if (next_button + 4 <= kMaxButtons) {
                next_button += 4;
                ++accepted_hats;
            }
        }
        slot.hat_count = accepted_hats;
    }

    // Preserve autocenter-off state on the active FFB device across device refreshes.
    if (s.active_ffb_axis >= 0) {
        const auto target = static_cast<std::uint32_t>(s.active_ffb_axis);
        for (std::uint32_t d = 0; d < s.count; ++d) {
            SdlDeviceSlot& slot = s.devices[d];
            if (target >= slot.first_axis && target < slot.first_axis + slot.axis_count) {
                if (slot.haptic && (SDL_GetHapticFeatures(slot.haptic) & SDL_HAPTIC_AUTOCENTER)) {
                    SDL_SetHapticAutocenter(slot.haptic, 0);
                }
                break;
            }
        }
    }

    SDL_free(ids);
}

SdlDeviceSlot* find_device_for_axis_locked(BackendState& s, std::int32_t axis) {
    if (axis < 0) return nullptr;
    const auto target = static_cast<std::uint32_t>(axis);
    for (std::uint32_t d = 0; d < s.count; ++d) {
        SdlDeviceSlot& slot = s.devices[d];
        if (target >= slot.first_axis && target < slot.first_axis + slot.axis_count) {
            return &slot;
        }
    }
    return nullptr;
}

} // namespace

bool initialize() {
    BackendState& s = state();
    std::lock_guard<std::mutex> lock(s.mutex);

    if (!s.joystick_subsys_init) {
        SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
        if (SDL_InitSubSystem(SDL_INIT_JOYSTICK | SDL_INIT_HAPTIC)) {
            s.joystick_subsys_init = true;
            s.haptic_subsys_init = true;
        } else if (SDL_InitSubSystem(SDL_INIT_JOYSTICK)) {
            s.joystick_subsys_init = true;
            s.haptic_subsys_init = false;
        } else {
            s.initialized = false;
            return false;
        }
        // NR2003 polls joystick state directly via SDL_GetJoystick* and never pumps
        // SDL_PollEvent; disable joystick event queueing to prevent SDL_EventQ from
        // filling up to SDL_MAX_QUEUED_EVENTS (65535) during wheel rotation.
        SDL_SetJoystickEventsEnabled(false);
        SDL_SetEventEnabled(SDL_EVENT_JOYSTICK_UPDATE_COMPLETE, false);
    }

    enumerate_devices_locked(s);
    s.initialized = true;
    return true;
}

void shutdown() {
    BackendState& s = state();
    std::lock_guard<std::mutex> lock(s.mutex);

    close_all_devices_locked(s);
    if (s.haptic_subsys_init) {
        SDL_QuitSubSystem(SDL_INIT_HAPTIC);
        s.haptic_subsys_init = false;
    }
    if (s.joystick_subsys_init) {
        SDL_QuitSubSystem(SDL_INIT_JOYSTICK);
        s.joystick_subsys_init = false;
    }
    s.active_ffb_axis = -1;
    s.initialized = false;
}

void refresh_devices() {
    BackendState& s = state();
    std::lock_guard<std::mutex> lock(s.mutex);
    if (!s.joystick_subsys_init) {
        return;
    }
    enumerate_devices_locked(s);
}

void query_axes(std::uint32_t* out_axes, std::uint32_t mask) {
    if (!out_axes) return;

    // Stage into a local buffer so concurrent readers (e.g., calibration extrema on
    // the UI thread while the 288Hz timer thread polls) never observe transient
    // 0xffffffffu (-1) sentinels in out_axes while SDL_UpdateJoysticks() runs.
    std::uint32_t staged[kMaxAxes];
    for (std::uint32_t i = 0; i < kMaxAxes; ++i) {
        staged[i] = 0xffffffffu;
    }

    {
        BackendState& s = state();
        std::lock_guard<std::mutex> lock(s.mutex);
        if (s.initialized && s.joystick_subsys_init) {
            SDL_UpdateJoysticks();

            for (std::uint32_t d = 0; d < s.count; ++d) {
                const SdlDeviceSlot& slot = s.devices[d];
                if (!slot.joystick) continue;
                for (std::uint32_t a = 0; a < slot.axis_count; ++a) {
                    const std::uint32_t global_idx = slot.first_axis + a;
                    if (global_idx >= kMaxAxes) break;
                    if ((mask & (1u << global_idx)) == 0u) continue;
                    // Map SDL3 [-32768, 32767] -> NR2003 [0, 65535] with exact center 32768.
                    const Sint16 raw16 = SDL_GetJoystickAxis(slot.joystick, static_cast<int>(a));
                    staged[global_idx] =
                        static_cast<std::uint32_t>(static_cast<std::int32_t>(raw16) + 32768);
                }
            }
        }
    }

    for (std::uint32_t i = 0; i < kMaxAxes; ++i) {
        if (mask & (1u << i)) {
            out_axes[i] = staged[i];
        }
    }
}

std::uint32_t query_buttons(std::uint32_t mask, bool update_joysticks) {
    BackendState& s = state();
    std::lock_guard<std::mutex> lock(s.mutex);
    if (!s.initialized || !s.joystick_subsys_init) {
        return 0u;
    }

    if (update_joysticks) {
        SDL_UpdateJoysticks();
    }

    std::uint32_t result = 0u;
    for (std::uint32_t d = 0; d < s.count; ++d) {
        const SdlDeviceSlot& slot = s.devices[d];
        if (!slot.joystick) continue;

        for (std::uint32_t b = 0; b < slot.button_count; ++b) {
            const std::uint32_t bit = slot.first_button + b;
            if (bit >= kMaxButtons) break;
            const std::uint32_t selected = 1u << bit;
            if ((mask & selected) != 0u && SDL_GetJoystickButton(slot.joystick, static_cast<int>(b))) {
                result |= selected;
            }
        }

        for (std::uint32_t h = 0; h < slot.hat_count; ++h) {
            const std::uint32_t base_bit = slot.first_hat_bit + h * 4u;
            if (base_bit + 3u >= kMaxButtons) break;
            const Uint8 hat = SDL_GetJoystickHat(slot.joystick, static_cast<int>(h));
            if (hat & SDL_HAT_UP)    result |= 1u << (base_bit + 0u);
            if (hat & SDL_HAT_RIGHT) result |= 1u << (base_bit + 1u);
            if (hat & SDL_HAT_DOWN)  result |= 1u << (base_bit + 2u);
            if (hat & SDL_HAT_LEFT)  result |= 1u << (base_bit + 3u);
        }
    }
    return result;
}

bool axis_supports_haptic(std::int32_t axis) {
    BackendState& s = state();
    std::lock_guard<std::mutex> lock(s.mutex);
    if (!s.initialized || !s.haptic_subsys_init) {
        return false;
    }
    SdlDeviceSlot* const slot = find_device_for_axis_locked(s, axis);
    return slot && slot->haptic && slot->has_constant_force && slot->constant_effect_id >= 0;
}

bool open_axis_feedback(std::int32_t axis) {
    BackendState& s = state();
    std::lock_guard<std::mutex> lock(s.mutex);
    if (!s.initialized || !s.haptic_subsys_init) {
        return false;
    }
    SdlDeviceSlot* const slot = find_device_for_axis_locked(s, axis);
    if (!slot || !slot->haptic || !slot->has_constant_force || slot->constant_effect_id < 0) {
        return false;
    }

    s.active_ffb_axis = axis;
    const Uint32 features = SDL_GetHapticFeatures(slot->haptic);
    if (features & SDL_HAPTIC_AUTOCENTER) {
        SDL_SetHapticAutocenter(slot->haptic, 0);
    }

    slot->constant_effect.constant.level = 0;
    if (SDL_UpdateHapticEffect(slot->haptic, slot->constant_effect_id, &slot->constant_effect)) {
        if (s.app_focused &&
            SDL_RunHapticEffect(slot->haptic, slot->constant_effect_id, SDL_HAPTIC_INFINITY)) {
            slot->constant_running = true;
        }
    }
    return true;
}

void release_axis_feedback(std::int32_t axis) {
    BackendState& s = state();
    std::lock_guard<std::mutex> lock(s.mutex);
    s.active_ffb_axis = -1;
    if (!s.initialized || !s.haptic_subsys_init) {
        return;
    }
    SdlDeviceSlot* const slot = find_device_for_axis_locked(s, axis);
    if (!slot || !slot->haptic) {
        return;
    }
    SDL_StopHapticEffects(slot->haptic);
    slot->constant_running = false;
    slot->spring_running = false;
    slot->damper_running = false;
    if (SDL_GetHapticFeatures(slot->haptic) & SDL_HAPTIC_AUTOCENTER) {
        SDL_SetHapticAutocenter(slot->haptic, 100);
    }
}

void set_app_focused(bool focused) {
    BackendState& s = state();
    std::lock_guard<std::mutex> lock(s.mutex);
    s.app_focused = focused;
    if (!focused && s.initialized && s.haptic_subsys_init) {
        for (std::uint32_t d = 0; d < s.count; ++d) {
            SdlDeviceSlot& slot = s.devices[d];
            if (!slot.haptic) continue;
            SDL_StopHapticEffects(slot.haptic);
            slot.constant_running = false;
            slot.spring_running = false;
            slot.damper_running = false;
        }
    }
}

void set_constant_force(std::int32_t axis, float magnitude) {
    BackendState& s = state();
    std::lock_guard<std::mutex> lock(s.mutex);
    if (!s.initialized || !s.haptic_subsys_init || !s.app_focused) {
        return;
    }

    SdlDeviceSlot* const slot = find_device_for_axis_locked(s, axis);
    if (!slot || !slot->haptic || !slot->has_constant_force || slot->constant_effect_id < 0) {
        return;
    }

    const Sint16 level = scale_signed_16(magnitude);
    if (slot->constant_running && slot->constant_effect.constant.level == level) {
        return;
    }

    slot->constant_effect.constant.level = level;
    if (SDL_UpdateHapticEffect(slot->haptic, slot->constant_effect_id, &slot->constant_effect)) {
        if (!slot->constant_running) {
            if (SDL_RunHapticEffect(slot->haptic, slot->constant_effect_id, SDL_HAPTIC_INFINITY)) {
                slot->constant_running = true;
            }
        }
    }
}

void set_condition_effect(
    std::int32_t axis, float offset, float primary_coefficient, float secondary_coefficient) {
    BackendState& s = state();
    std::lock_guard<std::mutex> lock(s.mutex);
    if (!s.initialized || !s.haptic_subsys_init || !s.app_focused) {
        return;
    }

    SdlDeviceSlot* const slot = find_device_for_axis_locked(s, axis);
    if (!slot || !slot->haptic) {
        return;
    }

    if (slot->has_spring && slot->spring_effect_id >= 0) {
        const Sint16 center = scale_signed_16(offset);
        const Sint16 coeff = scale_signed_16(primary_coefficient);
        const Uint16 sat = scale_unsigned_16(1.0f);
        if (!slot->spring_running ||
            slot->spring_effect.condition.center[0] != center ||
            slot->spring_effect.condition.right_coeff[0] != coeff ||
            slot->spring_effect.condition.left_coeff[0] != coeff) {
            slot->spring_effect.condition.center[0] = center;
            slot->spring_effect.condition.right_coeff[0] = coeff;
            slot->spring_effect.condition.left_coeff[0] = coeff;
            slot->spring_effect.condition.right_sat[0] = sat;
            slot->spring_effect.condition.left_sat[0] = sat;
            if (SDL_UpdateHapticEffect(slot->haptic, slot->spring_effect_id, &slot->spring_effect)) {
                if (!slot->spring_running) {
                    if (SDL_RunHapticEffect(slot->haptic, slot->spring_effect_id, SDL_HAPTIC_INFINITY)) {
                        slot->spring_running = true;
                    }
                }
            }
        }
    }

    if (slot->has_damper && slot->damper_effect_id >= 0) {
        const Sint16 coeff = scale_signed_16(secondary_coefficient);
        if (!slot->damper_running ||
            slot->damper_effect.condition.right_coeff[0] != coeff ||
            slot->damper_effect.condition.left_coeff[0] != coeff) {
            slot->damper_effect.condition.center[0] = 0;
            slot->damper_effect.condition.right_coeff[0] = coeff;
            slot->damper_effect.condition.left_coeff[0] = coeff;
            if (SDL_UpdateHapticEffect(slot->haptic, slot->damper_effect_id, &slot->damper_effect)) {
                if (!slot->damper_running) {
                    if (SDL_RunHapticEffect(slot->haptic, slot->damper_effect_id, SDL_HAPTIC_INFINITY)) {
                        slot->damper_running = true;
                    }
                }
            }
        }
    }
}

void stop_all_effects() {
    BackendState& s = state();
    std::lock_guard<std::mutex> lock(s.mutex);
    if (!s.initialized || !s.haptic_subsys_init) {
        return;
    }
    for (std::uint32_t d = 0; d < s.count; ++d) {
        SdlDeviceSlot& slot = s.devices[d];
        if (!slot.haptic) continue;
        SDL_StopHapticEffects(slot.haptic);
        slot.constant_running = false;
        slot.spring_running = false;
        slot.damper_running = false;
    }
}

void play_all_effects() {
    BackendState& s = state();
    std::lock_guard<std::mutex> lock(s.mutex);
    if (!s.initialized || !s.haptic_subsys_init || !s.app_focused) {
        return;
    }
    for (std::uint32_t d = 0; d < s.count; ++d) {
        SdlDeviceSlot& slot = s.devices[d];
        if (!slot.haptic) continue;
        if (slot.has_constant_force && slot.constant_effect_id >= 0) {
            if (SDL_RunHapticEffect(slot.haptic, slot.constant_effect_id, SDL_HAPTIC_INFINITY)) {
                slot.constant_running = true;
            }
        }
        if (slot.has_spring && slot.spring_effect_id >= 0) {
            if (SDL_RunHapticEffect(slot.haptic, slot.spring_effect_id, SDL_HAPTIC_INFINITY)) {
                slot.spring_running = true;
            }
        }
        if (slot.has_damper && slot.damper_effect_id >= 0) {
            if (SDL_RunHapticEffect(slot.haptic, slot.damper_effect_id, SDL_HAPTIC_INFINITY)) {
                slot.damper_running = true;
            }
        }
    }
}

std::uint32_t device_count() {
    BackendState& s = state();
    std::lock_guard<std::mutex> lock(s.mutex);
    return s.count;
}

bool get_device_summary(std::uint32_t index, DeviceSummary& out_summary) {
    BackendState& s = state();
    std::lock_guard<std::mutex> lock(s.mutex);
    if (index >= s.count) return false;
    const SdlDeviceSlot& slot = s.devices[index];
    out_summary.instance_id = slot.instance_id;
    out_summary.first_axis = slot.first_axis;
    out_summary.axis_count = slot.axis_count;
    out_summary.first_button = slot.first_button;
    out_summary.button_count = slot.button_count;
    out_summary.first_hat_bit = slot.first_hat_bit;
    out_summary.hat_count = slot.hat_count;
    out_summary.has_haptic = (slot.haptic != nullptr);
    out_summary.has_constant_force = slot.has_constant_force;
    return true;
}

} // namespace nr2003::core::sdl3_input

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

namespace {
volatile std::uint32_t& word(std::uintptr_t base, unsigned offset) {
    return *reinterpret_cast<volatile std::uint32_t*>(base + offset);
}

float axis_float(std::uint32_t bits) {
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

std::uint32_t axis_bits(float value) {
    std::uint32_t bits = 0u;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

double load_f64(const void* ptr) {
    double value = 0.0;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

bool small_span(std::int32_t span, std::int32_t center) {
    return (static_cast<double>(span) / static_cast<double>(center)) <
           static_cast<double>(axis_float(input_span_threshold_006e9824));
}

std::int32_t magnitude_i32(std::uint32_t value) {
    const std::uint32_t sign = 0u - (value >> 31);
    return static_cast<std::int32_t>((value ^ sign) - sign);
}

std::mutex& input_state_mutex() {
    static std::mutex mutex;
    return mutex;
}

void __cdecl dispose_input_driver_005d1b50() {
    sdl3_input::shutdown();
    input_device_00f5d500.destroy_006c38d2();
}
} // namespace

// Legacy constants retained for binary-layout and calibration parity.
const GUID input_device_iid_006fb700 = {
    0x5944e682, 0xc92e, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0, 0}};
const std::uint32_t input_span_threshold_006e9824 = 0x3e4ccccdu;
const double input_calibration_margin_006f85a0 = 0.02;

void* const input_context_table_006f85c8[1] = {
    reinterpret_cast<void*>(delete_input_context_005d3140)};
void* const input_device_table_006f85cc[1] = {
    reinterpret_cast<void*>(delete_input_device_005d3120)};
NR_ASSERT_LAYOUT_32((sizeof(input_context_table_006f85c8) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(input_device_table_006f85cc) == 4), "");

// NR2003.exe 005D0950: clear each source slot before compacting available SDL3 axes.
void __cdecl platform_initialize_005d0950() {
    std::lock_guard<std::mutex> state_lock(input_state_mutex());
    for (unsigned i = 0; i < 16; ++i) {
        input_raw_centers_00f5d460[i] = 0xffffffffu;
    }
    input_count_00f5d208 = 0;
    input_mask_00f5d20c = 0;

    if (input_initialized_00f5e845 == 0) {
        sdl3_input::initialize();
        input_direct_mode_00f5e844 = 1;
        input_initialized_00f5e845 = 1;
    } else {
        sdl3_input::refresh_devices();
    }

    input_query_axes_005d1ff0(const_cast<std::uint32_t*>(input_raw_centers_00f5d460), 0xffffu);

    std::uint32_t mask = 0;
    std::uint32_t count = 0;
    for (unsigned index = 0; index < 16; ++index) {
        const std::uint32_t center = input_raw_centers_00f5d460[index];
        input_minimum_00f5d210[index] = 0;
        input_low_limit_00f5d250[index] = 0;
        input_center_00f5d290[index] = 0;
        input_maximum_00f5d2d0[index] = 0;
        input_high_limit_00f5d310[index] = 0;
        input_quadratic_00f5d354[index] = 0;
        input_linear_00f5d394[index] = 0;
        input_constant_00f5d3d4[index] = 0;
        input_samples_00f5d418[index] = 0;

        if (center != 0xffffffffu) {
            input_center_00f5d290[count] = center;
            input_axis_indices_00f5d4a8[count] = index;
            mask |= 1u << index;
            // Seed the SDL3 hardware span [0, 65535] so uncalibrated controllers produce
            // live samples immediately while controls.cfg or joystick.win can refine it.
            input_minimum_00f5d210[count] = sdl3_input::kRawAxisMin;
            input_maximum_00f5d2d0[count] = sdl3_input::kRawAxisMax;
            input_calibrate_axis_005d0a40(static_cast<std::int32_t>(count));
            ++count;
        }
    }

    input_count_00f5d208 = count;
    input_mask_00f5d20c = mask;
    // Stock 005D0A26: clear curve mask after the initialization loop.
    input_curve_mask_00f5d350 = 0;
    input_reset_005d0690();
}

// NR2003.exe 005D0690: reset button edge latches.
void __cdecl input_reset_005d0690() {
    if (platform_active_00f5d4f0 != 0) {
        input_sample_tick_00f5d458 = 0;
        input_start_tick_00f5d4a4 = input_query_buttons_005d20a0();
        input_buttons_00f5d4e8 = 0;
        input_button_changes_00f5d4ec = 0;
        input_previous_buttons_00f5d4a0 = 0;
    }
}

// NR2003.exe 005D1FF0: query raw axis positions from SDL3.
void __cdecl input_query_axes_005d1ff0(std::uint32_t* centers, std::uint32_t mask) {
    sdl3_input::query_axes(centers, mask);
}

// NR2003.exe 005D20A0: query button and hat bitmask from SDL3.
std::uint32_t __cdecl input_query_buttons_005d20a0() {
    return sdl3_input::query_buttons(0xffffffffu);
}

// NR2003.exe 005D1BA0: initialize SDL3 input backend (replaces DirectInput8 / VJOY).
void __cdecl platform_option_005d1ba0(std::uint8_t) {
    input_direct_mode_00f5e844 = 1;
    input_nt_driver_00f5e846 = 0;
    input_direct_interface_00f5e848 = nullptr;

    if (*reinterpret_cast<const volatile std::uint32_t*>(input_context_00f5d508.storage) == 0u) {
        input_context_00f5d508.initialize_005d2320();
    }

    sdl3_input::initialize();
    input_initialized_00f5e845 = 1;
}

// NR2003.exe 005D1FA0: shut down SDL3 input backend.
void __cdecl platform_shutdown_005d1fa0() {
    sdl3_input::shutdown();
    input_context_00f5d508.release_005d2520();
    input_direct_interface_00f5e848 = nullptr;
    input_initialized_00f5e845 = 0;
}

// NR2003.exe 005D0A40: fit quadratic calibration curve or fall back to unipolar linear.
void __cdecl input_calibrate_axis_005d0a40(std::int32_t axis) {
    if (axis < 0 || axis >= 16) return;

    const double half_bias = load_f64(nr::physics::track_edge_constant_006ea668);
    const double min_slope = load_f64(nr::physics::track_constant_006ea4b0);
    const std::int32_t min_val = static_cast<std::int32_t>(input_minimum_00f5d210[axis]);
    const std::int32_t max_val = static_cast<std::int32_t>(input_maximum_00f5d2d0[axis]);
    const std::int32_t low = static_cast<std::int32_t>(
        static_cast<double>(max_val - min_val) * input_calibration_margin_006f85a0 +
        static_cast<double>(min_val) + half_bias);
    input_low_limit_00f5d250[axis] = static_cast<std::uint32_t>(low);

    double low_d = static_cast<double>(low);
    const std::int32_t center_val = static_cast<std::int32_t>(input_center_00f5d290[axis]);
    const double center_d = static_cast<double>(center_val);
    const std::int32_t max_val2 = static_cast<std::int32_t>(input_maximum_00f5d2d0[axis]);
    const std::int32_t min_val2 = static_cast<std::int32_t>(input_minimum_00f5d210[axis]);
    const std::int32_t high = static_cast<std::int32_t>(
        (static_cast<double>(max_val2) + half_bias) -
        static_cast<double>(max_val2 - min_val2) * input_calibration_margin_006f85a0);
    input_high_limit_00f5d310[axis] = static_cast<std::uint32_t>(high);

    float high_f = static_cast<float>(high);
    const float d_hc = static_cast<float>(center_d - static_cast<double>(high));
    const float d_cl = static_cast<float>(center_d - low_d);

    double denom = (low_d - static_cast<double>(high_f)) *
                   static_cast<double>(d_cl) *
                   static_cast<double>(d_hc);
    if (denom < static_cast<double>(nr::physics::track_one_006e97d8)) {
        denom = static_cast<double>(nr::physics::track_one_006e97d8);
    }
    const double inv_denom = static_cast<double>(nr::physics::track_one_006e97d8) / denom;

    const float quad = static_cast<float>(
        ((center_d + center_d) - low_d - static_cast<double>(high_f)) * inv_denom);
    input_quadratic_00f5d354[axis] = axis_bits(quad);

    const double high_sq = static_cast<double>(high_f) * static_cast<double>(high_f);
    const double low_sq = low_d * low_d;
    const double center_sq = center_d * center_d;
    const float lin = static_cast<float>(
        ((low_sq + high_sq) - (center_sq + center_sq)) * inv_denom);
    input_linear_00f5d394[axis] = axis_bits(lin);

    const float cnst = static_cast<float>(
        (((static_cast<double>(high_f) + low_d) * center_d) - low_sq - high_sq) *
        inv_denom * center_d);
    input_constant_00f5d3d4[axis] = axis_bits(cnst);

    const double deriv_low = 2.0 * static_cast<double>(quad) * low_d + static_cast<double>(lin);
    const double deriv_high = 2.0 * static_cast<double>(quad) * static_cast<double>(high_f) + static_cast<double>(lin);
    const std::uint32_t bit = 1u << (static_cast<std::uint32_t>(axis) & 31u);

    if (!(deriv_low < min_slope) && !(deriv_high < min_slope)) {
        input_curve_mask_00f5d350 &= ~bit;
        input_update_axis_005d04d0(axis);
        return;
    }

    input_curve_mask_00f5d350 |= bit;
    const std::int32_t cur_center = static_cast<std::int32_t>(input_center_00f5d290[axis]);
    if (static_cast<double>(d_hc) * static_cast<double>(d_hc) >
        static_cast<double>(d_cl) * static_cast<double>(d_cl)) {
        const std::int32_t new_low = static_cast<std::int32_t>(
            static_cast<double>(static_cast<std::int32_t>(input_maximum_00f5d2d0[axis]) - cur_center) *
                input_calibration_margin_006f85a0 +
            static_cast<double>(cur_center) + half_bias);
        input_low_limit_00f5d250[axis] = static_cast<std::uint32_t>(new_low);
        low_d = static_cast<double>(new_low);
    } else {
        const std::int32_t new_high = static_cast<std::int32_t>(
            (static_cast<double>(cur_center) + half_bias) -
            static_cast<double>(cur_center - static_cast<std::int32_t>(input_minimum_00f5d210[axis])) *
                input_calibration_margin_006f85a0);
        input_high_limit_00f5d310[axis] = static_cast<std::uint32_t>(new_high);
        high_f = static_cast<float>(new_high);
    }

    const double slope =
        static_cast<double>(high_f) > low_d
            ? static_cast<double>(nr::physics::track_one_006e97d8) / (static_cast<double>(high_f) - low_d)
            : static_cast<double>(nr::physics::track_zero_006ea454);
    input_quadratic_00f5d354[axis] = 0u;
    input_linear_00f5d394[axis] = axis_bits(static_cast<float>(slope));
    input_constant_00f5d3d4[axis] = axis_bits(static_cast<float>(-(slope * low_d)));
    input_update_axis_005d04d0(axis);
}

// NR2003.exe 005D04D0: evaluate calibrated curve and clamp to [-1, 1] or [0, 1].
void __cdecl input_update_axis_005d04d0(std::int32_t axis) {
    if (axis < 0 || axis >= 16) return;

    const auto mapped = input_axis_indices_00f5d4a8[axis];
    if (mapped >= 16u) {
        input_samples_00f5d418[axis] = 0;
        return;
    }

    const auto maximum = input_maximum_00f5d2d0[axis];
    auto sample = input_raw_centers_00f5d460[mapped];
    std::uint32_t minimum = 0;
    bool is_small_span = false;

    if (static_cast<std::int32_t>(maximum) >= 0) {
        minimum = input_minimum_00f5d210[axis];
        if (static_cast<std::int32_t>(minimum) >= 0) {
            const auto center = input_center_00f5d290[axis];
            is_small_span = small_span(static_cast<std::int32_t>(maximum - minimum),
                static_cast<std::int32_t>(center ? center : 1u));
            goto span_ready;
        }
        if (static_cast<std::int32_t>(maximum) > 0) goto crossed_zero;
    }
    minimum = input_minimum_00f5d210[axis];
    if (static_cast<std::int32_t>(minimum) > 0) {
    crossed_zero:
        minimum = input_minimum_00f5d210[axis];
        is_small_span = static_cast<std::int32_t>(maximum - minimum) < 32;
    } else {
        const auto center = input_center_00f5d290[axis];
        is_small_span = small_span(static_cast<std::int32_t>(minimum - maximum),
            static_cast<std::int32_t>(center ? center : 1u));
    }

span_ready:
    if (sample == 0xffffffffu || is_small_span) {
        input_samples_00f5d418[axis] = 0;
        return;
    }

    const auto low = input_low_limit_00f5d250[axis];
    if (static_cast<std::int32_t>(sample) < static_cast<std::int32_t>(low)) sample = low;
    const auto high = input_high_limit_00f5d310[axis];
    if (static_cast<std::int32_t>(sample) > static_cast<std::int32_t>(high)) sample = high;

    const double input = static_cast<double>(static_cast<std::int32_t>(sample));
    double quadratic = input * static_cast<double>(axis_float(input_quadratic_00f5d354[axis]));
    quadratic += static_cast<double>(axis_float(input_linear_00f5d394[axis]));
    const double curve = quadratic * input + static_cast<double>(axis_float(input_constant_00f5d3d4[axis]));
    const float result = static_cast<float>(curve);
    input_samples_00f5d418[axis] = axis_bits(result);

    const bool flip = (input_curve_mask_00f5d350 & (1u << (static_cast<unsigned>(axis) & 31u))) != 0u;
    if (flip) {
        const auto center = input_center_00f5d290[axis];
        if (magnitude_i32(maximum - center) < magnitude_i32(minimum - center)) {
            input_samples_00f5d418[axis] = axis_bits(static_cast<float>(1.0 - static_cast<double>(result)));
        }
    }

    const float output = axis_float(input_samples_00f5d418[axis]);
    if (output > 1.0f) {
        input_samples_00f5d418[axis] = axis_bits(1.0f);
    } else if (output < (flip ? 0.0f : -1.0f)) {
        input_samples_00f5d418[axis] = axis_bits(flip ? 0.0f : -1.0f);
    }
}

// NR2003.exe 005D0440: re-entrancy-safe poll of SDL3 axes and buttons.
void __cdecl poll_platform_input_005d0440() {
    if (!platform_active_00f5d4f0) return;

    std::unique_lock<std::mutex> state_lock(input_state_mutex(), std::try_to_lock);
    if (!state_lock.owns_lock()) return;

    input_query_axes_005d1ff0(const_cast<std::uint32_t*>(input_raw_centers_00f5d460), input_mask_00f5d20c);
    for (std::int32_t axis = 0; axis < static_cast<std::int32_t>(input_count_00f5d208) && axis < 16; ++axis) {
        input_update_axis_005d04d0(axis);
    }

    const std::uint32_t previous = input_buttons_00f5d4e8;
    const std::uint32_t raw = sdl3_input::query_buttons(0xffffffffu, false);
    const std::uint32_t seen = input_sample_tick_00f5d458 | (input_start_tick_00f5d4a4 ^ raw);
    const std::uint32_t buttons = raw & seen;
    input_sample_tick_00f5d458 = seen;
    input_buttons_00f5d4e8 = buttons;
    const std::uint32_t changed = previous ^ buttons;
    input_button_changes_00f5d4ec |= changed & buttons;
    input_previous_buttons_00f5d4a0 |= changed & previous;
}

// NR2003.exe 005D0CD0..005D0D50: expand live calibration min/max extrema for each axis.
void __cdecl input_update_calibration_extrema_005d0cd0() {
    if (!platform_active_00f5d4f0) return;
    std::lock_guard<std::mutex> state_lock(input_state_mutex());
    for (std::int32_t axis = 0; axis < static_cast<std::int32_t>(input_count_00f5d208) && axis < 16; ++axis) {
        const auto mapped = input_axis_indices_00f5d4a8[axis];
        if (mapped >= 16u) continue;
        const auto sample = static_cast<std::int32_t>(input_raw_centers_00f5d460[mapped]);
        if (sample == -1) {
            input_mask_00f5d20c &= ~(1u << (mapped & 31u));
        } else {
            if (sample < static_cast<std::int32_t>(input_minimum_00f5d210[axis])) {
                input_minimum_00f5d210[axis] = static_cast<std::uint32_t>(sample);
                input_calibrate_axis_005d0a40(axis);
            }
            if (sample > static_cast<std::int32_t>(input_maximum_00f5d2d0[axis])) {
                input_maximum_00f5d2d0[axis] = static_cast<std::uint32_t>(sample);
                input_calibrate_axis_005d0a40(axis);
            }
        }
    }
}

// NR2003.exe 005D0D60..005D0D9E: capture current raw axis positions as calibration centers.
void __cdecl input_capture_centers_005d0d60() {
    if (!platform_active_00f5d4f0) return;
    std::lock_guard<std::mutex> state_lock(input_state_mutex());
    for (std::int32_t axis = 0; axis < static_cast<std::int32_t>(input_count_00f5d208) && axis < 16; ++axis) {
        const auto mapped = input_axis_indices_00f5d4a8[axis];
        if (mapped < 16u) {
            input_center_00f5d290[axis] = input_raw_centers_00f5d460[mapped];
        }
        input_calibrate_axis_005d0a40(axis);
    }
}

float __cdecl input_axis_calibrated_005d0750(std::int32_t axis) {
    if (!platform_active_00f5d4f0 || axis < 0 || axis >= 16) return 0.0f;
    return axis_float(input_samples_00f5d418[axis]);
}

bool __cdecl input_axis_is_unipolar_005d0770(std::int32_t axis) {
    if (!platform_active_00f5d4f0) return false;
    return (input_curve_mask_00f5d350 & (1u << (static_cast<std::uint32_t>(axis) & 31u))) != 0u;
}

std::int32_t __cdecl input_axis_raw_005d07a0(std::int32_t axis) {
    if (!platform_active_00f5d4f0 || axis < 0 || axis >= 16) return 0;
    const auto mapped = input_axis_indices_00f5d4a8[axis];
    if (mapped >= 16u) return 0;
    return static_cast<std::int32_t>(input_raw_centers_00f5d460[mapped]);
}

std::int32_t __cdecl input_axis_min_005d07c0(std::int32_t axis) {
    if (!platform_active_00f5d4f0 || axis < 0 || axis >= 16) return 1;
    return static_cast<std::int32_t>(input_minimum_00f5d210[axis]);
}

std::int32_t __cdecl input_axis_max_005d07e0(std::int32_t axis) {
    if (!platform_active_00f5d4f0 || axis < 0 || axis >= 16) return 3;
    return static_cast<std::int32_t>(input_maximum_00f5d2d0[axis]);
}

std::int32_t __cdecl input_axis_center_005d0800(std::int32_t axis) {
    if (!platform_active_00f5d4f0 || axis < 0 || axis >= 16) return 2;
    return static_cast<std::int32_t>(input_center_00f5d290[axis]);
}

// Force feedback entry points routed to SDL3 haptics.
void __cdecl set_direct_input_condition_005d2210(
    std::int32_t axis, float offset, float primary_coefficient, float secondary_coefficient) {
    sdl3_input::set_condition_effect(axis, offset, primary_coefficient, secondary_coefficient);
}

void __cdecl set_direct_input_constant_force_005d2260(std::int32_t axis, float magnitude) {
    sdl3_input::set_constant_force(axis, magnitude);
}

void __cdecl input_stop_effects_005d22e0() {
    sdl3_input::stop_all_effects();
}

void __cdecl input_play_effects_005d2300() {
    sdl3_input::play_all_effects();
}

void __cdecl set_focused_input_condition_005d08a0(
    std::int32_t axis, float offset, float primary_coefficient, float secondary_coefficient) {
    if (static_cast<const volatile std::uint8_t&>(platform_active_00f5d4f0) &&
        static_cast<const volatile std::uint8_t&>(main_zero_state_00761000[0x00f5d414 - 0x00761000])) {
        set_direct_input_condition_005d2210(axis, offset, primary_coefficient, secondary_coefficient);
    }
}

void __cdecl set_focused_input_constant_force_005d08d0(std::int32_t axis, float magnitude) {
    if (static_cast<const volatile std::uint8_t&>(platform_active_00f5d4f0) &&
        static_cast<const volatile std::uint8_t&>(main_zero_state_00761000[0x00f5d414 - 0x00761000])) {
        set_direct_input_constant_force_005d2260(axis, magnitude);
    }
}

void __cdecl stop_focused_input_effects_005d0910() {
    if (static_cast<const volatile std::uint8_t&>(platform_active_00f5d4f0) &&
        static_cast<const volatile std::uint8_t&>(main_zero_state_00761000[0x00f5d414 - 0x00761000])) {
        input_stop_effects_005d22e0();
    }
}

void __cdecl play_focused_input_effects_005d0930() {
    if (static_cast<const volatile std::uint8_t&>(platform_active_00f5d4f0) &&
        static_cast<const volatile std::uint8_t&>(main_zero_state_00761000[0x00f5d414 - 0x00761000])) {
        input_play_effects_005d2300();
    }
}

// Legacy PlatformInputContext / PlatformInputDevice ABI compatibility wrappers.
// Keep the legacy COM device count at 0 so legacy DirectInput COM callers never
// dereference non-COM handles while routing all queries/effects through SDL3.
PlatformInputContext* __thiscall PlatformInputContext::initialize_005d2320() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    for (unsigned index = 0; index < 8; ++index) {
        word(base, 4 + index * 0x262) = reinterpret_cast<std::uintptr_t>(input_device_table_006f85cc);
    }
    word(base, 0) = reinterpret_cast<std::uintptr_t>(input_context_table_006f85c8);
    word(base, 0x1314) = 0;
    word(base, 0x1318) = 0;
    return this;
}

void __thiscall PlatformInputContext::dispose_005d2350() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    word(base, 0) = reinterpret_cast<std::uintptr_t>(input_context_table_006f85c8);
    for (unsigned index = 8; index != 0;) {
        word(base, 4 + --index * 0x262) = reinterpret_cast<std::uintptr_t>(input_device_table_006f85cc);
    }
}

void __thiscall PlatformInputContext::prepare_005d24a0() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    word(base, 0x1314) = 0;
    word(base, 0x1318) = 0xffffffffu;
    sdl3_input::refresh_devices();
}

void __thiscall PlatformInputContext::release_005d2520() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    word(base, 0x1314) = 0;
    sdl3_input::shutdown();
}

std::uint32_t __thiscall PlatformInputContext::add_device_005d2450(void*) {
    return 0;
}

void __thiscall PlatformInputContext::refresh_005d2670(std::uint32_t) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    word(base, 0x1318) = static_cast<std::uint32_t>(nr2003::network::interrupt_count_005f7cd0());
}

void __thiscall PlatformInputContext::query_axes_005d2560(std::uint32_t* output, std::uint32_t mask) {
    sdl3_input::query_axes(output, mask);
}

std::uint32_t __thiscall PlatformInputContext::query_buttons_005d2600(std::uint32_t mask) {
    return sdl3_input::query_buttons(mask);
}

void __thiscall PlatformInputContext::stop_effects_005d23f0() {
    sdl3_input::stop_all_effects();
}

void __thiscall PlatformInputContext::play_effects_005d2420() {
    sdl3_input::play_all_effects();
}

void __thiscall PlatformInputDevice::calibrate_005d27b0(std::uint32_t*, std::uint32_t*) {}
void __thiscall PlatformInputDevice::begin_poll_005d2920(std::uint32_t*) {}
void __thiscall PlatformInputDevice::release_005d29e0() {}
std::uint32_t __thiscall PlatformInputDevice::initialize_005d2710(void*) { return 0; }
void __thiscall PlatformInputDevice::poll_005d2a20(std::uint32_t) {}
void __thiscall PlatformInputDevice::read_axes_005d2a80(std::uint32_t*, std::uint32_t) {}
std::uint32_t __thiscall PlatformInputDevice::read_buttons_005d2ae0(std::uint32_t) { return 0; }
void __thiscall PlatformInputDevice::stop_effects_005d2e10() { sdl3_input::stop_all_effects(); }
void __thiscall PlatformInputDevice::play_effects_005d2e70() { sdl3_input::play_all_effects(); }

std::uint32_t __cdecl configure_input_device_005d1db0(void*) { return 0; }
BOOL __stdcall input_enumeration_005d1cf0(const void*, void*) { return 1; }
BOOL __stdcall input_axis_enumeration_005d2870(const void*, void*) { return 1; }

PlatformInputDevice* __fastcall delete_input_device_005d3120(
    PlatformInputDevice* device, void*, std::uint8_t flags) {
    *reinterpret_cast<void* const* volatile*>(device->storage) = input_device_table_006f85cc;
    if (flags & 1) menus::delete_no_track_object_00401cf0(device);
    return device;
}

PlatformInputContext* __fastcall delete_input_context_005d3140(
    PlatformInputContext* context, void*, std::uint8_t flags) {
    context->dispose_005d2350();
    if (flags & 1) menus::delete_no_track_object_00401cf0(context);
    return context;
}

void __cdecl cpp_initializer_005d1b20() {
    input_device_00f5d500.construct_006c38cc();
    register_exit_006c4f40(dispose_input_driver_005d1b50);
}

PlatformInputContext* __cdecl initialize_input_context_005d1b70() {
    return input_context_00f5d508.initialize_005d2320();
}

void __cdecl dispose_input_context_005d1b90() {
    input_context_00f5d508.dispose_005d2350();
}

std::int32_t __cdecl register_input_context_exit_005d1b80() {
    return register_exit_006c4f40(dispose_input_context_005d1b90);
}

std::int32_t __cdecl start_input_context_005d1b60() {
    initialize_input_context_005d1b70();
    return register_input_context_exit_005d1b80();
}

} // namespace nr2003::core

#else

namespace nr2003::server {

extern volatile std::uint8_t platform_active_00f5c560;
extern volatile std::uint32_t input_count_00f5c278;
extern volatile std::uint32_t input_mask_00f5c27c;
extern volatile std::uint32_t input_sample_tick_00f5c4c8;
extern std::uint32_t input_raw_centers_00f5c4d0[16];
extern volatile std::uint32_t input_previous_buttons_00f5c510;
extern volatile std::uint32_t input_start_tick_00f5c514;
extern volatile std::uint32_t input_buttons_00f5c558;
extern volatile std::uint32_t input_button_changes_00f5c55c;
extern volatile std::uint8_t input_direct_mode_00f5d8b4;
extern std::uint8_t server_zero_state_00760000[0x84f000];

void __cdecl input_query_axes_005d1b00(std::uint32_t*, std::uint32_t);
void __cdecl input_update_axis_005cffe0(std::int32_t);
std::uint32_t __cdecl input_query_buttons_005d1bb0();

void __cdecl set_direct_input_condition_005d1d20(
    std::int32_t axis, float offset, float primary_coefficient, float secondary_coefficient) {
    nr2003::core::sdl3_input::set_condition_effect(
        axis, offset, primary_coefficient, secondary_coefficient);
}

void __cdecl set_direct_input_constant_force_005d1d70(std::int32_t axis, float magnitude) {
    nr2003::core::sdl3_input::set_constant_force(axis, magnitude);
}

void __cdecl stop_focused_input_effects_005d0420() {
    if (platform_active_00f5c560 &&
        static_cast<const volatile std::uint8_t&>(
            server_zero_state_00760000[0x00f5c484 - 0x00760000]) &&
        input_direct_mode_00f5d8b4) {
        nr2003::core::sdl3_input::stop_all_effects();
    }
}

void __cdecl input_play_effects_005d1e10() {
    if (input_direct_mode_00f5d8b4) {
        nr2003::core::sdl3_input::play_all_effects();
    }
}

void __cdecl play_focused_input_effects_005d0440() {
    if (platform_active_00f5c560 &&
        static_cast<const volatile std::uint8_t&>(
            server_zero_state_00760000[0x00f5c484 - 0x00760000])) {
        input_play_effects_005d1e10();
    }
}

// Server.exe 005CFF50: re-entrancy-safe poll ignoring buttons held at reset until first transition.
void __cdecl poll_platform_input_005cff50() {
    if (!platform_active_00f5c560) return;

    static std::atomic_flag poll_busy = ATOMIC_FLAG_INIT;
    if (poll_busy.test_and_set(std::memory_order_acquire)) return;

    input_query_axes_005d1b00(input_raw_centers_00f5c4d0, input_mask_00f5c27c);
    for (std::int32_t axis = 0; axis < static_cast<std::int32_t>(input_count_00f5c278) && axis < 16; ++axis) {
        input_update_axis_005cffe0(axis);
    }

    const std::uint32_t previous = input_buttons_00f5c558;
    const std::uint32_t raw = input_query_buttons_005d1bb0();
    const std::uint32_t reset_buttons = input_start_tick_00f5c514;
    const std::uint32_t seen = input_sample_tick_00f5c4c8 | (reset_buttons ^ raw);
    const std::uint32_t buttons = raw & seen;
    input_sample_tick_00f5c4c8 = seen;
    input_buttons_00f5c558 = buttons;
    const std::uint32_t changed = previous ^ buttons;
    input_button_changes_00f5c55c |= changed & buttons;
    input_previous_buttons_00f5c510 |= changed & previous;

    poll_busy.clear(std::memory_order_release);
}

} // namespace nr2003::server

#endif
