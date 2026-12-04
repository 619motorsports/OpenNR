#pragma once

#include <cstdint>

namespace nr2003::core::sdl3_input {

inline constexpr std::uint32_t kMaxDevices = 8;
inline constexpr std::uint32_t kMaxAxes = 16;
inline constexpr std::uint32_t kMaxButtons = 32;
inline constexpr std::uint32_t kRawAxisMin = 0u;
inline constexpr std::uint32_t kRawAxisCenter = 32768u;
inline constexpr std::uint32_t kRawAxisMax = 65535u;

struct DeviceSummary {
    std::uint32_t instance_id;
    std::uint32_t first_axis;
    std::uint32_t axis_count;
    std::uint32_t first_button;
    std::uint32_t button_count;
    std::uint32_t first_hat_bit;
    std::uint32_t hat_count;
    bool has_haptic;
    bool has_constant_force;
};

// Initialize SDL3 joystick and haptic subsystems and open all connected controllers.
bool initialize();

// Close all opened SDL3 joystick/haptic handles and shut down SDL3 input subsystems.
void shutdown();

// Re-enumerate connected SDL3 joysticks/wheels/pedals if needed.
void refresh_devices();

// Poll SDL3 joystick state and fill raw [0..65535] axis values for masked slots.
void query_axes(std::uint32_t* out_axes, std::uint32_t mask);

// Poll SDL3 joystick buttons and hats (mapped to 4 bits per hat: UP, RIGHT, DOWN, LEFT).
// Pass update_joysticks=false when SDL_UpdateJoysticks() was already called in the same poll.
std::uint32_t query_buttons(std::uint32_t mask, bool update_joysticks = true);

// Query whether the device owning the given global axis index supports constant-force FFB.
bool axis_supports_haptic(std::int32_t axis);

// Prepare/activate FFB on the device owning the given global axis index (disables autocenter).
bool open_axis_feedback(std::int32_t axis);

// Stop FFB on the device owning the given global axis index and restore autocenter.
void release_axis_feedback(std::int32_t axis);

// Track window activation state so Alt-Tab silences background DirectInput FFB.
void set_app_focused(bool focused);

// Submit a normalized constant-force value in [-1.0, 1.0] for the given global axis index.
void set_constant_force(std::int32_t axis, float magnitude);

// Submit a condition (spring/damper) effect update for the given global axis index.
void set_condition_effect(std::int32_t axis, float offset, float primary_coefficient, float secondary_coefficient);

// Pause/stop all active SDL3 haptic effects.
void stop_all_effects();

// Resume/start all created SDL3 haptic effects.
void play_all_effects();

// Query currently open SDL3 input device count and summary metadata.
std::uint32_t device_count();
bool get_device_summary(std::uint32_t index, DeviceSummary& out_summary);

} // namespace nr2003::core::sdl3_input
