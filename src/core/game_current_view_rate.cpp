#include "../platform/msvc_alias.h"
#include "game_current_view_rate.h"

#include "crt_integer_math.h"
#include "crt_startup.h"
#include "game_main.h"
#include "network/model_auxiliary_math.h"
#include "network/session_transition.h"
#include "session_model_lifecycle.h"

#include <cmath>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#include "recorded_model_activation.h"
#include "session_model_geometry.h"
#define VIEW_NAMESPACE nr2003::server
#define VIEW_EDITION(main, server) server
#else
#include "menus/sound_curves.h"
#include "network/communication.h"
#include "network/socket_service.h"
#include "physics/track_initialization.h"
#include "vehicle_state_startup.h"
#define VIEW_NAMESPACE nr2003::core
#define VIEW_EDITION(main, server) main
namespace nr2003::menus {
void __cdecl pure_call_006c4ac0();
}
namespace nr2003::network {
extern std::uint8_t session_transition_destroyed_00c5c279;
}
#endif

#define VIEW_ROWS VIEW_EDITION(current_view_rows_00ebbd28, current_view_rows_00ebad98)
#define VIEW_SELECTOR VIEW_EDITION(current_view_selector_00ebbd78, current_view_selector_00ebade8)
#define VIEW_EPOCH VIEW_EDITION(current_view_epoch_00ebbd04, current_view_epoch_00ebad74)
#define VIEW_PRIMARY VIEW_EDITION(current_view_rate_primary_00ebbd7c, current_view_rate_primary_00ebadec)
#define VIEW_SECONDARY VIEW_EDITION(current_view_rate_secondary_00ebbd80, current_view_rate_secondary_00ebadf0)
#define VIEW_VALID VIEW_EDITION(current_view_rate_valid_00ebbd84, current_view_rate_valid_00ebadf4)
#define VIEW_ZERO VIEW_EDITION(track_zero_006ea454, session_zero_006e9454)
#define VIEW_ONE VIEW_EDITION(track_one_006e97d8, session_one_006e87d8)
#define VIEW_NEGATIVE_ONE VIEW_EDITION(exponential_curve_negative_one_006ea4a8, bank_negative_one_006e94a8)
#define VIEW_SELECTED VIEW_EDITION(selected_current_view_row_005b9e70, selected_current_view_row_005b9980)
#define VIEW_OTHER VIEW_EDITION(other_current_view_row_005b9e90, other_current_view_row_005b99a0)
#define VIEW_TICK_DELTA VIEW_EDITION(difference10_005ceb90, difference10_005ce6a0)
#define VIEW_TIMESTAMP VIEW_EDITION(rdtsc_005cfcfc, rdtsc_005cf80c)
#define VIEW_CAMERA_SELECTED VIEW_EDITION(selected_row_0056b720, selected_row_0056b230)
#define VIEW_CAMERA_READY VIEW_EDITION(background_view_snapshot_ready_0056b710, background_view_snapshot_ready_0056b220)
#define VIEW_CAMERA_RECEIVER VIEW_EDITION(main_zero_state_00761000, server_zero_state_00760000) + camera_singleton
#define VIEW_CAMERA_TABLE VIEW_EDITION(playback_camera_table_006f6de0, playback_camera_table_006f5de0)
#define VIEW_EPOCH_MATCH VIEW_EDITION(matches_005ba080, matches_005b9b90)
#define VIEW_EPOCH_CLEAR VIEW_EDITION(clear_005ba0c0, clear_005b9bd0)
#define VIEW_EPOCH_STAMP VIEW_EDITION(stamp_005ba070, stamp_005b9b80)
#define VIEW_DIRECT_SELECTED VIEW_EDITION(selected_row_direct_005ba150, selected_row_direct_005b9c60)
#define VIEW_ROW_TRANSFORM VIEW_EDITION(network::transform_auxiliary_snapshot_005f5c10, network::transform_auxiliary_snapshot_005f5720)
#define VIEW_TASK_RATE VIEW_EDITION(network::task_rate_005f7c50, task_get_rate_005f7760)
#define VIEW_ROW_PI VIEW_EDITION(track_constant_006e97f8, snapshot_pi_006e87f8)
#define VIEW_ROW_NEGATIVE_PI VIEW_EDITION(track_constant_006f4638, snapshot_negative_pi_006f3638)
#define VIEW_ROW_TURN32 VIEW_EDITION(auxiliary_turn_006ee484, snapshot_turn_006ed484)
#define VIEW_ROW_TURN64 VIEW_EDITION(track_constant_006efb78, snapshot_turn_006eeb78)
#define MODEL_VIEW_ARENA VIEW_EDITION(main_zero_state_00761000, server_zero_state_00760000)
#define MODEL_VIEW_BASE_PRIMARY VIEW_EDITION(model_view_base_primary_006f6900, model_view_base_primary_006f5900)
#define MODEL_VIEW_BASE_SECONDARY VIEW_EDITION(model_view_base_secondary_006f68fc, model_view_base_secondary_006f58fc)
#define MODEL_VIEW_PRIMARY VIEW_EDITION(model_view_primary_006f68e0, model_view_primary_006f58e0)
#define MODEL_VIEW_SECONDARY VIEW_EDITION(model_view_secondary_006f68dc, model_view_secondary_006f58dc)
#define MODEL_VIEW_PURE_CALL VIEW_EDITION(menus::pure_call_006c4ac0, pure_call_006c45d0)
#define MODEL_VIEW_REGISTER_EXIT VIEW_EDITION(register_exit_006c4f40, register_exit_006c4a50)
#define MODEL_VIEW_INCREMENT VIEW_EDITION(increment_current_view_refcount_005869b0, increment_current_view_refcount_005864c0)
#define MODEL_VIEW_DECREMENT VIEW_EDITION(decrement_current_view_refcount_005869c0, decrement_current_view_refcount_005864d0)
#define MODEL_VIEW_CONSTRUCT VIEW_EDITION(construct_model_view_bank_00584cd0, construct_model_view_bank_005847e0)
#define MODEL_VIEW_REGISTER VIEW_EDITION(register_model_view_exit_00584d30, register_model_view_exit_00584840)
#define MODEL_VIEW_FINISH VIEW_EDITION(finish_model_view_bank_00584d40, finish_model_view_bank_00584850)

#pragma runtime_checks("", off)

namespace VIEW_NAMESPACE {

#if defined(NR2003_SERVER_FOREGROUND)
using core::divide_signed64_006c6b50;
using model_bank_property_detail::bank_negative_one_006e94a8;
std::int32_t __cdecl difference10_005ce6a0(std::uint32_t, std::uint32_t);
std::int32_t __cdecl task_get_rate_005f7760();
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(core::ExitFunction);
void __cdecl pure_call_006c45d0();
#else
extern std::uint8_t main_zero_state_00761000[0x84f000];
using menus::exponential_curve_negative_one_006ea4a8;
using network::difference10_005ceb90;
using nr::physics::track_constant_006e97f8;
using nr::physics::track_constant_006efb78;
using nr::physics::track_constant_006f4638;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
#endif

std::uint8_t __fastcall VIEW_CAMERA_READY(const void*);

namespace {

enum : unsigned {
    row_stride = sizeof(current_view_rate::Row),
    stamp_high = offsetof(current_view_rate::Row, timestamp_high),
    row_tick = offsetof(current_view_rate::Row, tick),
    row_tail = offsetof(current_view_rate::Row, comparison),
    tail_size = row_stride - row_tail,
    first_generation = offsetof(CurrentViewEpoch, generation),

    // Local homes measured from ESP before the saved registers. The tick
    // difference and then the rounded elapsed time use the same dword home.
    elapsed32_home = 0,
    elapsed64_home = 4,
    interval64_home = 12,
    frame_size = 20,
    row_saves = 8,    // ESI, EDI
    match_saves = 8,  // EBX, EBP (only after a matching comparison)
    early_tick = elapsed32_home + row_saves + match_saves,
    early_elapsed = elapsed64_home + row_saves + match_saves,
    early_interval = interval64_home + row_saves + match_saves,
    late_elapsed = elapsed64_home + row_saves,
    late_interval = interval64_home + row_saves,
    divide_args = 16,
};

enum : unsigned {
    camera_kind = offsetof(CurrentViewCamera, kind),
    camera_row = offsetof(CurrentViewCamera, rows),
    camera_other_row = camera_row + sizeof(current_view_rate::CameraRow),
    camera_presented = offsetof(CurrentViewCamera, presented),
    interpolation_frame = 0x18,
    interpolation_factor = interpolation_frame + 0x0c, // ESI, EDI, return address
    vector_factor = interpolation_factor + 4,          // saved EBX
    server_transition_destroyed_offset = 0x00c5b2e9 - 0x00760000,
};

enum : unsigned {
    snapshot_interpolation = offsetof(CurrentViewSnapshotOwner, interpolation),
    snapshot_stride = sizeof(current_view_rate::SnapshotRow),
    snapshot_first = 0xf4, // Relative to the adjusted interpolation receiver.
    snapshot_second = snapshot_first + snapshot_stride,
    snapshot_output = snapshot_second + snapshot_stride,
    snapshot_outer_first = snapshot_interpolation + snapshot_first,
    snapshot_outer_output = snapshot_interpolation + snapshot_output,
    snapshot_selected_slot = 0x18,
    snapshot_phase_rates = 0x50,
    snapshot_frame = 0x28,
    snapshot_call_args = 0x10, // Four cdecl arguments to the transform worker.
    snapshot_saved_receiver = 0x10, // Four saved registers above the local frame.
    snapshot_products = 0x2c, // Three rounded dwords for each vector.
    snapshot_factor = snapshot_frame + snapshot_saved_receiver + 4,
};
static_assert(snapshot_stride == 4 * ((1 << 6) - 1));

// Paired image bytes. The scalar wraps use a different precision for the
// step than the phase reduction, and the midpoint tests use binary32 bounds.
const std::uint32_t snapshot_negative_midpoint = 0xbfc90fdb; // 006F59CC / 006F49CC
const std::uint32_t snapshot_positive_midpoint = 0x3fc90fdb; // 006EE480 / 006ED480
const std::uint64_t snapshot_inverse_turn = 0x3fc45f306dc9d611ULL; // 006F7598 / 006F6598
#if defined(NR2003_SERVER_FOREGROUND)
const std::uint64_t snapshot_pi_006e87f8 = 0x400921fb54441c5fULL;
const std::uint64_t snapshot_negative_pi_006f3638 = 0xc00921fb54441c5fULL;
const std::uint32_t snapshot_turn_006ed484 = 0x40c90fdb;
const std::uint64_t snapshot_turn_006eeb78 = 0x401921fb54441c5fULL;
#endif

// Helper functions for readable C++ conversions of view-rate and snapshot routines.
inline float read_const_f32(const void* p) {
    float v;
    std::memcpy(&v, p, sizeof(v));
    return v;
}
inline double read_const_f64(const void* p) {
    double v;
    std::memcpy(&v, p, sizeof(v));
    return v;
}
template <class T>
inline volatile T& byte_field(void* base, std::ptrdiff_t offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(base) + offset);
}
template <class T>
inline const volatile T& byte_field(const void* base, std::ptrdiff_t offset) {
    return *reinterpret_cast<const volatile T*>(static_cast<const std::uint8_t*>(base) + offset);
}

inline void lerp_vec3_camera(void* dst, const void* other, const void* sel, float factor) {
    const double d0 = static_cast<double>(byte_field<float>(sel, 0)) -
                      static_cast<double>(byte_field<float>(other, 0));
    const double d1 = static_cast<double>(byte_field<float>(sel, 4)) -
                      static_cast<double>(byte_field<float>(other, 4));
    const float d2 = static_cast<float>(static_cast<double>(byte_field<float>(sel, 8)) -
                                        static_cast<double>(byte_field<float>(other, 8)));
    const float p0 = static_cast<float>(d0 * static_cast<double>(factor));
    const float p1 = static_cast<float>(d1 * static_cast<double>(factor));
    const float p2 = static_cast<float>(static_cast<double>(d2) * static_cast<double>(factor));
    const double r0 = static_cast<double>(byte_field<float>(other, 0)) + static_cast<double>(p0);
    const double r1 = static_cast<double>(byte_field<float>(other, 4)) + static_cast<double>(p1);
    const double r2 = static_cast<double>(byte_field<float>(other, 8)) + static_cast<double>(p2);
    byte_field<float>(dst, 0) = static_cast<float>(r0);
    byte_field<float>(dst, 4) = static_cast<float>(r1);
    byte_field<float>(dst, 8) = static_cast<float>(r2);
}

inline void lerp_vec3_snapshot(void* dst, const void* other, const void* sel, float factor) {
    const float d0 = static_cast<float>(static_cast<double>(byte_field<float>(sel, 0)) -
                                        static_cast<double>(byte_field<float>(other, 0)));
    const float d1 = static_cast<float>(static_cast<double>(byte_field<float>(sel, 4)) -
                                        static_cast<double>(byte_field<float>(other, 4)));
    const double d2 = static_cast<double>(byte_field<float>(sel, 8)) -
                      static_cast<double>(byte_field<float>(other, 8));
    const float p0 = static_cast<float>(static_cast<double>(d0) * static_cast<double>(factor));
    const float p1 = static_cast<float>(static_cast<double>(d1) * static_cast<double>(factor));
    const float p2 = static_cast<float>(d2 * static_cast<double>(factor));
    const double r0 = static_cast<double>(byte_field<float>(other, 0)) + static_cast<double>(p0);
    const double r1 = static_cast<double>(byte_field<float>(other, 4)) + static_cast<double>(p1);
    const double r2 = static_cast<double>(byte_field<float>(other, 8)) + static_cast<double>(p2);
    byte_field<float>(dst, 0) = static_cast<float>(r0);
    byte_field<float>(dst, 4) = static_cast<float>(r1);
    byte_field<float>(dst, 8) = static_cast<float>(r2);
}

inline float wrap_lerp_angle(float other_val, float sel_val, float factor) {
    const double pi = read_const_f64(&VIEW_ROW_PI);
    const double neg_pi = read_const_f64(&VIEW_ROW_NEGATIVE_PI);
    const double turn32 = static_cast<double>(read_const_f32(&VIEW_ROW_TURN32));
    double angle = (static_cast<double>(sel_val) - static_cast<double>(other_val)) *
                       static_cast<double>(factor) +
                   static_cast<double>(other_val);
    if (angle > pi) {
        do {
            angle -= turn32;
        } while (angle > pi);
    } else if (angle < neg_pi) {
        do {
            angle += turn32;
        } while (angle < neg_pi);
    }
    return static_cast<float>(angle);
}

} // namespace

// The reader passes its rounded binary32 stack value and consumes signed AL.
std::int8_t __cdecl
VIEW_EDITION(classify_playback_scalar_0059a900, classify_playback_scalar_0059a410)(float value) {
    const float zero = read_const_f32(&VIEW_ZERO);
    const float one = read_const_f32(&VIEW_ONE);
    const float neg_one = read_const_f32(&VIEW_NEGATIVE_ONE);
    if (value == zero) return 0;
    if (value >= one) return 2;
    if (value <= neg_one) return -2;
    if (value > zero) return 1;
    return -1;
}

volatile current_view_rate::Row* __cdecl VIEW_SELECTED() {
    return &VIEW_ROWS[VIEW_SELECTOR];
}

volatile current_view_rate::Row* __cdecl VIEW_OTHER() {
    return &VIEW_ROWS[1u - VIEW_SELECTOR];
}

// Camera row stride is 32 bytes.
current_view_rate::CameraRow* __thiscall
CurrentViewCamera::VIEW_CAMERA_SELECTED() {
    return &rows[VIEW_SELECTOR];
}

current_view_rate::CameraSample* __thiscall
CurrentViewCamera::VIEW_EDITION(presented_row_0056b730, presented_row_0056b240)() {
    if (reinterpret_cast<CurrentViewEpoch*>(this)->VIEW_EPOCH_MATCH()) {
        return &presented;
    }
    return reinterpret_cast<current_view_rate::CameraSample*>(VIEW_CAMERA_SELECTED());
}

// Main 0056B750..0056B89C / Server 0056B260..0056B3AC.
void __thiscall
CurrentViewCamera::VIEW_EDITION(interpolate_0056b750, interpolate_0056b260)(float factor) {
    if (!reinterpret_cast<CurrentViewEpoch*>(this)->VIEW_EPOCH_MATCH()) return;
    const std::uint32_t selector = VIEW_SELECTOR;
    const auto* sel = reinterpret_cast<const std::uint8_t*>(&rows[selector]);
    const auto* other = reinterpret_cast<const std::uint8_t*>(&rows[1u - selector]);
    auto* out = reinterpret_cast<std::uint8_t*>(&presented);
    const double scalar =
        (static_cast<double>(byte_field<float>(sel, 0)) -
         static_cast<double>(byte_field<float>(other, 0))) *
            static_cast<double>(factor) +
        static_cast<double>(byte_field<float>(other, 0));
    byte_field<float>(out, 0) = static_cast<float>(scalar);
    if (kind != 0x10u) {
        for (std::ptrdiff_t offset = 4; offset <= 0x18; offset += 4) {
            byte_field<std::uint32_t>(out, offset) = 0;
        }
        return;
    }
    lerp_vec3_camera(out + 4, other + 4, sel + 4, factor);
    lerp_vec3_camera(out + 0x10, other + 0x10, sel + 0x10, factor);
}

namespace {

enum : unsigned {
    camera_singleton = VIEW_EDITION(0x00d956b0 - 0x00761000, 0x00d94720 - 0x00760000),
};
NR_ASSERT_LAYOUT_32((camera_singleton + sizeof(CurrentViewCamera) <=
              sizeof(VIEW_EDITION(main_zero_state_00761000, server_zero_state_00760000))), "");

// The one-slot table takes the singleton itself in ECX and a stack float.
const decltype(&CurrentViewCamera::VIEW_EDITION(interpolate_0056b750, interpolate_0056b260))
    VIEW_CAMERA_TABLE[1]{&CurrentViewCamera::VIEW_EDITION(interpolate_0056b750, interpolate_0056b260)};
NR_ASSERT_LAYOUT_32((sizeof(VIEW_CAMERA_TABLE) == 4), "");

// CRT row 2992: publish the base table during epoch clear, then replace
// only the dispatch word. The adjacent 48-row bank belongs to row 2993.
void __cdecl
VIEW_EDITION(initialize_playback_camera_00599a10, initialize_playback_camera_00599520)() {
    auto* receiver = VIEW_CAMERA_RECEIVER;
    *reinterpret_cast<const void* volatile*>(receiver) = MODEL_VIEW_BASE_SECONDARY;
    reinterpret_cast<CurrentViewEpoch*>(receiver)->VIEW_EPOCH_CLEAR();
    *reinterpret_cast<const void* volatile*>(receiver) = VIEW_CAMERA_TABLE;
}

} // namespace

void __cdecl VIEW_EDITION(cpp_initializer_00599a00, cpp_initializer_00599510)() {
    VIEW_EDITION(initialize_playback_camera_00599a10, initialize_playback_camera_00599520)();
}

// The transition merge caller uses these predicates for model-view flags.
bool __cdecl
VIEW_EDITION(camera_kind_allows_flag_02_0056bb00, camera_kind_allows_flag_02_0056b610)(std::int32_t kind) {
    return kind == 0x0a || kind == 4 || kind == 5 || kind == 0x0d;
}

bool __cdecl
VIEW_EDITION(camera_kind_clears_flag_20_0056bb30, camera_kind_clears_flag_20_0056b640)(std::int32_t kind) {
    return kind == 0x0a || kind == 0x0e || kind == 0x0b || kind == 0x0f;
}

std::uint32_t __cdecl
VIEW_EDITION(rotate_current_view_005b9eb0, rotate_current_view_005b99c0)() {
    VIEW_SELECTOR = VIEW_SELECTOR ^ 1u;
    const std::uint32_t epoch = VIEW_EPOCH + 1u;
    VIEW_EPOCH = epoch;
    return epoch;
}

// Main 005B9ED0..005BA066 / Server 005B99E0..005B9B76.
void __cdecl
VIEW_EDITION(refresh_current_view_rate_005b9ed0, refresh_current_view_rate_005b99e0)() {
    VIEW_VALID = 0;
    const auto* other = reinterpret_cast<const volatile std::uint8_t*>(VIEW_OTHER());
    const auto* selected = reinterpret_cast<const volatile std::uint8_t*>(VIEW_SELECTED());
    for (unsigned i = 0; i < tail_size; ++i) {
        if (selected[row_tail + i] != other[row_tail + i]) return;
    }

    auto* sel_row = VIEW_SELECTED();
    const std::uint64_t counter = VIEW_TIMESTAMP();
    const std::uint64_t sel_ts =
        (static_cast<std::uint64_t>(sel_row->timestamp_high) << 32) | sel_row->timestamp_low;
    std::int64_t elapsed = static_cast<std::int64_t>(sel_ts - counter);

    auto* other_row = VIEW_OTHER();
    sel_row = VIEW_SELECTED();
    const std::uint64_t other_ts =
        (static_cast<std::uint64_t>(other_row->timestamp_high) << 32) | other_row->timestamp_low;
    const std::uint64_t sel_ts2 =
        (static_cast<std::uint64_t>(sel_row->timestamp_high) << 32) | sel_row->timestamp_low;
    const std::int64_t interval = static_cast<std::int64_t>(sel_ts2 - other_ts);

    const std::uint32_t other_tick = VIEW_OTHER()->tick;
    const std::uint32_t sel_tick = VIEW_SELECTED()->tick;
    const std::int32_t tick_delta = VIEW_TICK_DELTA(sel_tick, other_tick);

    const std::int64_t lower = divide_signed64_006c6b50(interval, -8);
    if (elapsed < lower) {
        elapsed = lower;
    } else {
        const std::int64_t upper = interval + divide_signed64_006c6b50(interval, 8);
        if (elapsed > upper) {
            elapsed = upper;
        }
    }

    const float one = read_const_f32(&VIEW_ONE);
    if (tick_delta > 0 && tick_delta <= 32) {
        const float elapsed32 = static_cast<float>(elapsed);
        VIEW_PRIMARY = static_cast<float>(
            static_cast<double>(one) -
            static_cast<double>(elapsed32) / static_cast<double>(interval));
        const std::int64_t sub_interval = divide_signed64_006c6b50(interval, tick_delta);
        VIEW_VALID = 1;
        VIEW_SECONDARY = static_cast<float>(
            static_cast<double>(one) -
            static_cast<double>(elapsed32) / static_cast<double>(sub_interval));
        return;
    }
    if (tick_delta < 0 && tick_delta >= -32) {
        const float elapsed32 = static_cast<float>(elapsed);
        VIEW_PRIMARY = static_cast<float>(
            static_cast<double>(one) -
            static_cast<double>(elapsed32) / static_cast<double>(interval));
        const std::int64_t sub_interval = divide_signed64_006c6b50(interval, -tick_delta);
        VIEW_VALID = 1;
        VIEW_SECONDARY = static_cast<float>(
            static_cast<double>(elapsed32) / static_cast<double>(sub_interval));
        return;
    }
    VIEW_PRIMARY = 1.0f;
    VIEW_SECONDARY = 1.0f;
    VIEW_VALID = 1;
}

void __thiscall CurrentViewEpoch::VIEW_EDITION(stamp_005ba070, stamp_005b9b80)() {
    generation[VIEW_SELECTOR] = VIEW_EPOCH;
}

bool __thiscall CurrentViewEpoch::VIEW_EDITION(matches_005ba080, matches_005b9b90)() const {
    if (!VIEW_VALID) return false;
    const std::uint32_t selector = VIEW_SELECTOR;
    const std::uint32_t epoch = VIEW_EPOCH;
    return (epoch - 1u) == generation[1u - selector] && epoch == generation[selector];
}

void __thiscall CurrentViewEpoch::VIEW_EDITION(clear_005ba0c0, clear_005b9bd0)() {
    generation[VIEW_SELECTOR] = 0;
    generation[1u - VIEW_SELECTOR] = 0;
}

// Main 005BA0F0 / Server 005B9C00. Misses dispatch the selected getter
// through the outer receiver's real vtable, not the adjacent direct getter.
current_view_rate::SnapshotRow* __thiscall
CurrentViewSnapshotOwner::VIEW_EDITION(presented_row_005ba0f0, presented_row_005b9c00)() {
    auto* base = reinterpret_cast<std::uint8_t*>(this);
    if (reinterpret_cast<CurrentViewEpoch*>(base + snapshot_interpolation)->VIEW_EPOCH_MATCH()) {
        return reinterpret_cast<current_view_rate::SnapshotRow*>(base + snapshot_outer_output);
    }
    using SelectedMethod = current_view_rate::SnapshotRow* (__thiscall*)(void*);
    auto* vtable = *reinterpret_cast<SelectedMethod* const*>(base);
    return vtable[snapshot_selected_slot / 4](base);
}

current_view_rate::SnapshotRow* __thiscall
CurrentViewSnapshotOwner::VIEW_EDITION(selected_row_005ba110, selected_row_005b9c20)() {
    auto* base = reinterpret_cast<std::uint8_t*>(this);
    return reinterpret_cast<current_view_rate::SnapshotRow*>(
        base + snapshot_outer_first + VIEW_SELECTOR * snapshot_stride);
}

current_view_rate::SnapshotRow* __thiscall
CurrentViewSnapshotOwner::VIEW_EDITION(presented_row_direct_005ba130, presented_row_direct_005b9c40)() {
    auto* base = reinterpret_cast<std::uint8_t*>(this);
    if (reinterpret_cast<CurrentViewEpoch*>(base + snapshot_interpolation)->VIEW_EPOCH_MATCH()) {
        return reinterpret_cast<current_view_rate::SnapshotRow*>(base + snapshot_outer_output);
    }
    return VIEW_DIRECT_SELECTED();
}

// Same body as the virtual selected-row entry, but a distinct target.
__declspec(noinline) current_view_rate::SnapshotRow* __thiscall
CurrentViewSnapshotOwner::VIEW_DIRECT_SELECTED() {
    auto* base = reinterpret_cast<std::uint8_t*>(this);
    return reinterpret_cast<current_view_rate::SnapshotRow*>(
        base + snapshot_outer_first + VIEW_SELECTOR * snapshot_stride);
}

// Main 005BA170..005BA6C4 / Server 005B9C80..005BA1D4.
void __thiscall
CurrentViewSnapshotInterpolation::VIEW_EDITION(interpolate_005ba170, interpolate_005b9c80)(float factor) {
    auto* self = reinterpret_cast<std::uint8_t*>(this);
    if (!reinterpret_cast<CurrentViewEpoch*>(self)->VIEW_EPOCH_MATCH()) return;

    const std::uint32_t selector = VIEW_SELECTOR;
    const auto* sel = self + snapshot_first + selector * snapshot_stride;
    const auto* other = self + snapshot_second - selector * snapshot_stride;
    auto* out = self + snapshot_output;

    VIEW_ROW_TRANSFORM(out, factor, other, sel);

    lerp_vec3_snapshot(out + 0x98, other + 0x98, sel + 0x98, factor);

    for (std::ptrdiff_t offset = 0xa4; offset <= 0xb0; offset += 4) {
        const double val =
            (static_cast<double>(byte_field<float>(sel, offset)) -
             static_cast<double>(byte_field<float>(other, offset))) *
                static_cast<double>(factor) +
            static_cast<double>(byte_field<float>(other, offset));
        byte_field<float>(out, offset) = static_cast<float>(val);
    }

    byte_field<float>(out, 0xb4) =
        wrap_lerp_angle(byte_field<float>(other, 0xb4), byte_field<float>(sel, 0xb4), factor);
    byte_field<float>(out, 0xb8) =
        wrap_lerp_angle(byte_field<float>(other, 0xb8), byte_field<float>(sel, 0xb8), factor);
    byte_field<float>(out, 0xbc) =
        wrap_lerp_angle(byte_field<float>(other, 0xbc), byte_field<float>(sel, 0xbc), factor);

    lerp_vec3_snapshot(out + 0xc0, other + 0xc0, sel + 0xc0, factor);

    byte_field<float>(out, 0xcc) =
        wrap_lerp_angle(byte_field<float>(other, 0xcc), byte_field<float>(sel, 0xcc), factor);
    byte_field<float>(out, 0xd0) =
        wrap_lerp_angle(byte_field<float>(other, 0xd0), byte_field<float>(sel, 0xd0), factor);

    {
        const double neg_mid = static_cast<double>(read_const_f32(&snapshot_negative_midpoint));
        const double pos_mid = static_cast<double>(read_const_f32(&snapshot_positive_midpoint));
        const double turn32 = static_cast<double>(read_const_f32(&VIEW_ROW_TURN32));
        const double pi = read_const_f64(&VIEW_ROW_PI);
        const double neg_pi = read_const_f64(&VIEW_ROW_NEGATIVE_PI);
        const double other_d4 = static_cast<double>(byte_field<float>(other, 0xd4));
        double sel_d4 = static_cast<double>(byte_field<float>(sel, 0xd4));
        if (other_d4 < neg_mid) {
            if (sel_d4 > pos_mid) {
                do {
                    sel_d4 -= turn32;
                } while (sel_d4 > pos_mid);
            }
        } else if (other_d4 > pos_mid) {
            if (sel_d4 < neg_mid) {
                do {
                    sel_d4 += turn32;
                } while (sel_d4 < neg_mid);
            }
        }
        double blended = (sel_d4 - other_d4) * static_cast<double>(factor) + other_d4;
        if (blended > pi) {
            do {
                blended -= turn32;
            } while (blended > pi);
        } else if (blended < neg_pi) {
            do {
                blended += turn32;
            } while (blended < neg_pi);
        }
        byte_field<float>(out, 0xd4) = static_cast<float>(blended);
    }

    const double inv_rate =
        static_cast<double>(static_cast<float>(
            static_cast<double>(read_const_f32(&VIEW_ONE)) /
            static_cast<double>(VIEW_TASK_RATE())));
    const double inv_turn = read_const_f64(&snapshot_inverse_turn);
    const double turn64 = read_const_f64(&VIEW_ROW_TURN64);
    for (unsigned ch = 0; ch < 4; ++ch) {
        const std::ptrdiff_t linear_off = 0xd8 + static_cast<std::ptrdiff_t>(ch * 4u);
        const std::ptrdiff_t phase_off = 0xe8 + static_cast<std::ptrdiff_t>(ch * 4u);
        const double linear_val =
            (static_cast<double>(byte_field<float>(sel, linear_off)) -
             static_cast<double>(byte_field<float>(other, linear_off))) *
                static_cast<double>(factor) +
            static_cast<double>(byte_field<float>(other, linear_off));
        byte_field<float>(out, linear_off) = static_cast<float>(linear_val);

        const double rate_val = static_cast<double>(
            byte_field<float>(self, snapshot_phase_rates + static_cast<std::ptrdiff_t>(ch * 4u)));
        const double phase_ext =
            inv_rate * rate_val * static_cast<double>(factor) +
            static_cast<double>(byte_field<float>(other, phase_off));
        const float phase_rounded = static_cast<float>(phase_ext);
        const float turns_f = static_cast<float>(phase_ext * inv_turn);
        const std::int32_t turns = static_cast<std::int32_t>(std::lrint(turns_f));
        if (turns != 0) {
            byte_field<float>(out, phase_off) = static_cast<float>(
                static_cast<double>(phase_rounded) - static_cast<double>(turns) * turn64);
        } else {
            byte_field<float>(out, phase_off) = phase_rounded;
        }
    }

    const double tail_val =
        (static_cast<double>(byte_field<float>(sel, 0xf8)) -
         static_cast<double>(byte_field<float>(other, 0xf8))) *
            static_cast<double>(factor) +
        static_cast<double>(byte_field<float>(other, 0xf8));
    byte_field<float>(out, 0xf8) = static_cast<float>(tail_val);
}

void __fastcall
VIEW_EDITION(increment_current_view_refcount_005869b0, increment_current_view_refcount_005864c0)(void* object) {
    byte_field<std::int32_t>(object, 0x10) = byte_field<std::int32_t>(object, 0x10) + 1;
}

std::uint8_t __fastcall
VIEW_EDITION(decrement_current_view_refcount_005869c0, decrement_current_view_refcount_005864d0)(void* object) {
    const std::int32_t next = byte_field<std::int32_t>(object, 0x10) - 1;
    byte_field<std::int32_t>(object, 0x10) = next;
    return next <= 0 ? 1u : 0u;
}

const current_view_rate::ModelViewBaseSlot MODEL_VIEW_BASE_SECONDARY[1]{MODEL_VIEW_PURE_CALL};
const current_view_rate::ModelViewBaseSlot MODEL_VIEW_BASE_PRIMARY[5]{
    MODEL_VIEW_PURE_CALL, MODEL_VIEW_PURE_CALL, MODEL_VIEW_PURE_CALL,
    MODEL_VIEW_PURE_CALL, MODEL_VIEW_PURE_CALL,
};

namespace {

enum : unsigned {
    model_view_count = 32,
    model_view_stride = 0x20a,
    model_view_rows = VIEW_EDITION(0x00d77610 - 0x00761000, 0x00d76680 - 0x00760000),
    model_view_used = model_view_rows + model_view_count * model_view_stride,
    model_view_marks = model_view_used + model_view_count,
    model_view_free = model_view_marks + model_view_count,
    model_view_epoch = 4,
    model_view_resource = offsetof(core::SessionModelRecord, resource),
    model_view_first_sample = 0x42,
    model_view_sample_stride = 0x98,
    model_view_second_sample = model_view_first_sample + model_view_sample_stride,
    model_view_output_sample = model_view_second_sample + model_view_sample_stride,
};
NR_ASSERT_LAYOUT_32((model_view_free + sizeof(std::uint32_t) <= sizeof(MODEL_VIEW_ARENA)), "");

void invoke_model_view_float_slot(void* target, float value) {
    using Method = void (__thiscall*)(void*, float);
    auto* vtable = *reinterpret_cast<Method* const*>(target);
    vtable[0](target, value);
}

void invoke_model_view_word_slot(void* target, std::uint32_t value) {
    using Method = void (__thiscall*)(void*, std::uint32_t);
    auto* vtable = *reinterpret_cast<Method* const*>(target);
    vtable[0](target, value);
}

// The primary table's mode callbacks receive the outer record. The linked
// object's slots are optional and its pointer is reloaded after each call.
void __fastcall
VIEW_EDITION(dispatch_model_view_005867c0, dispatch_model_view_005862d0)(void* record, void*, std::uint32_t) {
    const auto mode = byte_field<std::uint32_t>(record, 0x24);
    if (mode != 1 && mode != 2) return;
    auto* linked = byte_field<std::uint8_t*>(record, 0x3a);
    if (!linked) return;

    if (auto* target = byte_field<void*>(linked, 0xe8)) {
        if (const auto arg = byte_field<std::uint32_t>(record, 0x2e)) {
            invoke_model_view_word_slot(target, arg);
        }
    }
    linked = byte_field<std::uint8_t*>(record, 0x3a);
    if (auto* target = byte_field<void*>(linked, 0x2dc)) {
        invoke_model_view_float_slot(target, static_cast<float>(byte_field<std::int32_t>(record, 0x32)));
    }
    linked = byte_field<std::uint8_t*>(record, 0x3a);
    if (auto* target = byte_field<void*>(linked, 0xd4)) {
        invoke_model_view_float_slot(target, mode == 1 ? 1.0f : 0.0f);
    }
    linked = byte_field<std::uint8_t*>(record, 0x3a);
    const std::ptrdiff_t encoded_offset = (mode == 1) ? 0xdc : 0xd8;
    if (auto* target = byte_field<void*>(linked, encoded_offset)) {
        const std::uint32_t encoded = (byte_field<std::uint16_t>(record, 0x28) >> 7) & 0xfu;
        invoke_model_view_float_slot(target, static_cast<float>(static_cast<std::int32_t>(encoded)));
    }
}

std::uint8_t __fastcall
VIEW_EDITION(dispatch_model_view_status_005868d0, dispatch_model_view_status_005863e0)(void* record, void*, std::uint32_t) {
    const auto mode = byte_field<std::uint32_t>(record, 0x24);
    if (mode == 1 || mode == 2) {
        if (auto* linked = byte_field<std::uint8_t*>(record, 0x3a)) {
            if (auto* target = byte_field<void*>(linked, 0x30c)) {
                invoke_model_view_float_slot(target, static_cast<float>(byte_field<std::int32_t>(record, 0x32)));
            }
            linked = byte_field<std::uint8_t*>(record, 0x3a);
            if (auto* target = byte_field<void*>(linked, 0x374)) {
                invoke_model_view_float_slot(target, mode == 1 ? 1.0f : 0.0f);
            }
            linked = byte_field<std::uint8_t*>(record, 0x3a);
            const std::ptrdiff_t encoded_offset = (mode == 1) ? 0x37c : 0x378;
            if (auto* target = byte_field<void*>(linked, encoded_offset)) {
                const std::uint32_t encoded = (byte_field<std::uint16_t>(record, 0x28) >> 7) & 0xfu;
                invoke_model_view_float_slot(target, static_cast<float>(static_cast<std::int32_t>(encoded)));
            }
        }
    }
    return 1;
}

std::uint8_t __fastcall
VIEW_EDITION(reject_model_view_005869d0, reject_model_view_005864e0)(void*, void*, std::uint32_t) {
    return 0;
}

std::uint8_t* __fastcall
VIEW_EDITION(presented_model_view_005869e0, presented_model_view_005864f0)(void* record) {
    auto* base = static_cast<std::uint8_t*>(record);
    if (reinterpret_cast<CurrentViewEpoch*>(base + model_view_epoch)->VIEW_EPOCH_MATCH()) {
        return base + model_view_output_sample;
    }
    using SelectedMethod = std::uint8_t* (__thiscall*)(void*);
    auto* vtable = *reinterpret_cast<SelectedMethod* const*>(base);
    return vtable[0x18 / 4](base);
}

std::uint8_t* __fastcall
VIEW_EDITION(selected_model_view_00586a00, selected_model_view_00586510)(void* record) {
    auto* base = static_cast<std::uint8_t*>(record);
    return base + model_view_first_sample + VIEW_SELECTOR * model_view_sample_stride;
}

// The secondary table receives the +4 adjusted receiver. Its samples have
// a different layout from the 0xfc-stride snapshots above.
void __fastcall
VIEW_EDITION(interpolate_model_view_00586a10, interpolate_model_view_00586520)(void* receiver, void*, float factor) {
    auto* self = static_cast<std::uint8_t*>(receiver);
    if (!reinterpret_cast<CurrentViewEpoch*>(self)->VIEW_EPOCH_MATCH()) return;
    const std::uint32_t selector = VIEW_SELECTOR;
    const auto* sel = self + (model_view_first_sample - model_view_epoch) + selector * model_view_sample_stride;
    const auto* other = self + (model_view_second_sample - model_view_epoch) - selector * model_view_sample_stride;
    auto* out = self + (model_view_output_sample - model_view_epoch);
    VIEW_ROW_TRANSFORM(out, factor, other, sel);
}

struct ModelViewMethods {
    void (__fastcall* increment)(void*);
    std::uint8_t (__fastcall* decrement)(void*);
    void (__fastcall* dispatch)(void*, void*, std::uint32_t);
    std::uint8_t (__fastcall* dispatch_status)(void*, void*, std::uint32_t);
    std::uint8_t (__fastcall* reject)(void*, void*, std::uint32_t);
    std::uint8_t* (__fastcall* presented)(void*);
    std::uint8_t* (__fastcall* selected)(void*);
};
NR_ASSERT_LAYOUT_32((sizeof(ModelViewMethods) == 0x1c && offsetof(ModelViewMethods, selected) == 0x18), "");

constexpr ModelViewMethods MODEL_VIEW_PRIMARY{
    MODEL_VIEW_INCREMENT, MODEL_VIEW_DECREMENT,
    VIEW_EDITION(dispatch_model_view_005867c0, dispatch_model_view_005862d0),
    VIEW_EDITION(dispatch_model_view_status_005868d0, dispatch_model_view_status_005863e0),
    VIEW_EDITION(reject_model_view_005869d0, reject_model_view_005864e0),
    VIEW_EDITION(presented_model_view_005869e0, presented_model_view_005864f0),
    VIEW_EDITION(selected_model_view_00586a00, selected_model_view_00586510),
};
constexpr void (__fastcall* MODEL_VIEW_SECONDARY[1])(void*, void*, float){
    VIEW_EDITION(interpolate_model_view_00586a10, interpolate_model_view_00586520),
};

// CRT row 2843, in the same loader-zero arena that the session and
// background model resets use.
void __cdecl MODEL_VIEW_CONSTRUCT() {
    auto* row = MODEL_VIEW_ARENA + model_view_rows;
    for (unsigned i = 0; i < model_view_count; ++i, row += model_view_stride) {
        byte_field<const void*>(row, 0) = MODEL_VIEW_BASE_PRIMARY;
        byte_field<const void*>(row, model_view_epoch) = MODEL_VIEW_BASE_SECONDARY;
        reinterpret_cast<CurrentViewEpoch*>(row + model_view_epoch)->VIEW_EPOCH_CLEAR();
        byte_field<const void*>(row, 0) = &MODEL_VIEW_PRIMARY;
        byte_field<const void*>(row, model_view_epoch) = MODEL_VIEW_SECONDARY;
        byte_field<std::uint32_t>(row, model_view_resource) = 0;
    }
    for (unsigned i = 0; i < model_view_count; ++i) {
        MODEL_VIEW_ARENA[model_view_marks + i] = 0;
        MODEL_VIEW_ARENA[model_view_used + i] = 0;
    }
    byte_field<std::uint32_t>(MODEL_VIEW_ARENA, model_view_free) = 0;
}

// Teardown visits all rows in reverse order, not just the used ones.
void __cdecl MODEL_VIEW_FINISH() {
    using ReleaseMethod = void (__thiscall*)(void*);
    for (int i = static_cast<int>(model_view_count) - 1; i >= 0; --i) {
        auto* row = MODEL_VIEW_ARENA + model_view_rows + static_cast<unsigned>(i) * model_view_stride;
        auto* resource = byte_field<void*>(row, model_view_resource);
        byte_field<const void*>(row, 0) = &MODEL_VIEW_PRIMARY;
        byte_field<const void*>(row, model_view_epoch) = MODEL_VIEW_SECONDARY;
        if (resource != nullptr) {
            auto* vtable = *reinterpret_cast<ReleaseMethod* const*>(resource);
            vtable[1](resource);
        }
    }
}

void __cdecl MODEL_VIEW_REGISTER() {
    MODEL_VIEW_REGISTER_EXIT(MODEL_VIEW_FINISH);
}

} // namespace

void __cdecl VIEW_EDITION(cpp_initializer_00584cc0, cpp_initializer_005847d0)() {
    MODEL_VIEW_CONSTRUCT();
    MODEL_VIEW_REGISTER();
}

std::uint8_t __fastcall
VIEW_EDITION(current_view_always_accept_0059b2f0, current_view_always_accept_0059ae00)(void*, void*, std::uint32_t) {
    return 1;
}

} // namespace VIEW_NAMESPACE

// Main 0056B8A0..0056B950 / Server 0056B3B0..0056B460.
std::uint32_t __thiscall
VIEW_EDITION(nr2003::network::SessionTransition::merge_current_view_0056b8a0,
             nr2003::server::RecordingTransition::merge_current_view_0056b3b0)(VIEW_NAMESPACE::CurrentViewCamera* camera) {
    using namespace VIEW_NAMESPACE;
    auto* transition = reinterpret_cast<std::uint8_t*>(this);
    if (!VIEW_NAMESPACE::VIEW_CAMERA_READY(transition)) {
#if defined(NR2003_SERVER_FOREGROUND)
        server_zero_state_00760000[server_transition_destroyed_offset] = 0;
#else
        nr2003::network::session_transition_destroyed_00c5c279 = 0;
#endif
        return 0;
    }
    auto* cam_bytes = reinterpret_cast<std::uint8_t*>(camera);
    const auto kind = byte_field<std::int32_t>(transition, 4);
    byte_field<std::int32_t>(cam_bytes, camera_kind) = kind;
    byte_field<std::uint32_t>(cam_bytes, 0x10) = byte_field<std::uint32_t>(transition, 0x0c);
    const auto reloaded_kind = byte_field<std::int32_t>(cam_bytes, camera_kind);
    if (reloaded_kind >= 0x13 && reloaded_kind <= 0x15) {
        const auto slot = reloaded_kind - 0x13;
        byte_field<std::int32_t>(cam_bytes, 0x14) = slot;
        byte_field<std::uint32_t>(cam_bytes, 0x18) =
            byte_field<std::uint32_t>(transition, 0x165 + slot * 4);
    }

    auto* row = reinterpret_cast<std::uint8_t*>(camera->VIEW_CAMERA_SELECTED());
    byte_field<float>(row, 0) = static_cast<float>(
        static_cast<double>(byte_field<float>(transition, 0x350)) *
        static_cast<double>(byte_field<float>(transition, 0x34c)));
    byte_field<std::uint32_t>(row, 0x1c) = byte_field<std::uint32_t>(transition, 0x354);
    if (byte_field<std::int32_t>(transition, 4) == 0x10) {
        byte_field<std::uint32_t>(row, 4) = byte_field<std::uint32_t>(transition, 0x171);
        byte_field<std::uint32_t>(row, 8) = byte_field<std::uint32_t>(transition, 0x175);
        byte_field<std::uint32_t>(row, 0x0c) = byte_field<std::uint32_t>(transition, 0x179);
        byte_field<std::uint32_t>(row, 0x10) = byte_field<std::uint32_t>(transition, 0x17d);
        byte_field<std::uint32_t>(row, 0x14) = byte_field<std::uint32_t>(transition, 0x181);
        byte_field<std::uint32_t>(row, 0x18) = byte_field<std::uint32_t>(transition, 0x185);
        reinterpret_cast<CurrentViewEpoch*>(camera)->VIEW_EPOCH_STAMP();
    }
    return 1;
}

#pragma runtime_checks("", restore)
