#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include <cstddef>

#include "track_path_geometry.h"
#include "track_path_startup_state.h"
#include "coefficient_table.h"
#include "core/x87_integer.h"
#include "core/x87_trig.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "runtime/rts_startup.h"
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
long double __cdecl track_position_wrap_00516b1a(std::uint32_t);
struct TrackPathSpline { void __thiscall release_00526680(); };
}
#else
namespace nr2003::core {
long double __cdecl spline_wrap_0051700a(std::uint32_t)
    NR_MSVC_ALIAS("?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");
}
namespace nr::physics {
extern std::uint8_t track_path_field_00bd7914[];
}
#endif

#pragma STDC FENV_ACCESS ON

namespace {
using Word = std::uint32_t;
using nr2003::core::X87Order;
using nr2003::core::binding_add_float;
using nr2003::core::binding_compare_float;
using nr2003::core::binding_load_float;
using nr2003::core::binding_store_rounded_integer;
using nr2003::core::binding_subtract_float;

constexpr unsigned drafting_distance_coefficient = 86;
constexpr unsigned distance_pad_coefficient = 88;
constexpr unsigned squeeze_coefficient = 90;

struct PathSample {
    float distance, field_04, speed, field_0c, curvature, lateral, scaled_distance;
};

struct SplineRow {
    float width, left_fraction, inverse_left_fraction, right_fraction, inverse_right_fraction;
    float left_delta_0c, right_delta_0c, left_delta_curvature, right_delta_curvature;
    float left_delta_speed_squared, right_delta_speed_squared;
    float drafting_distance, distance_adjustment;
    std::int16_t next_boundary[4];
    Word flags;
};

struct SplineState {
    Word prefix[3];
    const PathSample* volatile base;
    const PathSample* volatile right;
    const PathSample* volatile left;
    void* volatile rows;
};

NR_ASSERT_LAYOUT_32((sizeof(PathSample) == 0x1c && offsetof(PathSample, lateral) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(SplineRow) == 0x40 && offsetof(SplineRow, flags) == 0x3c), "");
NR_ASSERT_LAYOUT_32((offsetof(SplineState, base) == 0xc && offsetof(SplineState, rows) == 0x18), "");

constexpr float one = 1.0f;
constexpr float zero = 0.0f;
constexpr float sample_spacing = 3.0f;
constexpr float look_ahead = 144.0f;
constexpr float distance_gain = 4.0f;
constexpr float min_fraction = 0.005f;
constexpr float max_left_fraction = -min_fraction;
constexpr float distance_scale = 0x1.ef954ep-8f;
constexpr float default_drafting_distance = 0x1.419d88p+2f;
constexpr float boundary_margin = 0x1.6d78d4p+1f;
constexpr double corner_threshold = 0x1.ef954ep-10;
constexpr double negative_corner_threshold = -corner_threshold;
constexpr double braking_threshold = -0x1.73affa8p-8;

#if defined(NR2003_SERVER_FOREGROUND)
using nr2003::server::coefficient_records_00749ad8;
using nr2003::server::server_zero_state_00760000;
const auto& coefficients = coefficient_records_00749ad8;
constexpr auto wrap_position = nr2003::server::track_position_wrap_00516b1a;

__forceinline std::uint8_t* row_count_storage() {
    return server_zero_state_00760000 + (0x00b8eb10 - 0x00760000);
}
__forceinline const volatile float& inverse_spacing() {
    return *reinterpret_cast<const volatile float*>(server_zero_state_00760000 + (0x00bd6984 - 0x00760000));
}
__forceinline void release_rows(void* receiver) {
    static_cast<nr2003::server::TrackPathSpline*>(receiver)->release_00526680();
}
__forceinline bool allocate_rows(void** slot, Word bytes) {
    return static_cast<int>(::_memAlloc(slot, bytes)) != 0;
}
#else
const auto& coefficients = nr::physics::coefficient_records_0074aa70;
constexpr auto wrap_position = nr2003::core::spline_wrap_0051700a;

__forceinline std::uint8_t* row_count_storage() {
    return nr2003::core::track_frame_row_00b8faa0;
}
__forceinline const volatile float& inverse_spacing() {
    return *reinterpret_cast<const volatile float*>(nr::physics::track_path_field_00bd7914);
}
__forceinline void release_rows(void* receiver) {
    static_cast<nr::physics::TrackPathSpline*>(receiver)->release_00526b70();
}
__forceinline bool allocate_rows(void** slot, Word bytes) {
    return nr2003::menus::mem_allocate_005cfce4(slot, bytes) != 0;
}
#endif

__forceinline std::int32_t row_count() {
    return *reinterpret_cast<const volatile std::int32_t*>(row_count_storage());
}

__forceinline std::int32_t row_limit() {
    return static_cast<std::int32_t>(static_cast<Word>(row_count()) + 2u);
}

template<class T>
__forceinline T& indexed(T* first, std::int32_t index) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(first) +
        static_cast<std::uintptr_t>(index) * sizeof(T));
}

__forceinline volatile SplineRow& spline_row(const SplineState& spline, std::int32_t index) {
    return indexed(static_cast<volatile SplineRow*>(spline.rows), index);
}

__forceinline const volatile float& coefficient(unsigned index) {
    return static_cast<const volatile nr::physics::CoefficientRecord&>(coefficients[index]).value;
}

__forceinline long double multiply(long double left, const volatile float& right) {
    return left * static_cast<long double>(right);
}

__forceinline long double divide(long double left, const volatile float& right) {
    return left / static_cast<long double>(right);
}

__forceinline X87Order compare_double(long double left, const double& right) {
    const long double rhs = right;
    if (left < rhs) return X87Order::less;
    if (left > rhs) return X87Order::greater;
    if (left == rhs) return X87Order::equal;
    return X87Order::unordered;
}

__forceinline void store(volatile float& output, long double value) {
    output = static_cast<float>(value);
}

__forceinline float round_float(long double value) {
    float rounded;
    store(rounded, value);
    return rounded;
}

__forceinline long double difference(const volatile float& left, const volatile float& right) {
    return binding_subtract_float(binding_load_float(left), right);
}

__forceinline long double squared_speed_difference(const volatile float& left, const volatile float& right) {
    const auto a = binding_load_float(left);
    const auto b = binding_load_float(right);
    return a * a - b * b;
}

void build_cross_sections(const SplineState& spline, const PathSample* base,
    const PathSample* right, const PathSample* left) {
    const auto initial_width = difference(right->lateral, left->lateral);
    float previous_width = round_float(initial_width);
    const auto initial_order = binding_compare_float(initial_width, one);
    if (initial_order == X87Order::less || initial_order == X87Order::equal) previous_width = one;

    for (std::int32_t i = 0; i < row_limit(); ++i) {
        const auto& center = indexed(base, i);
        const auto& r = indexed(right, i);
        const auto& l = indexed(left, i);
        auto& row = spline_row(spline, i);
        auto width = difference(r.lateral, l.lateral);
        const auto width_order = binding_compare_float(width, one);
        if (width_order == X87Order::less || width_order == X87Order::equal) width = 1.0L;
        store(row.width, width);
        const auto inverse = 1.0L / width;
        const auto inverse_width = round_float(inverse);
        const auto negative_inverse_width = round_float(-inverse);

        store(row.left_fraction, multiply(difference(center.lateral, l.lateral), negative_inverse_width));
        if (binding_compare_float(binding_load_float(row.left_fraction), max_left_fraction) == X87Order::greater)
            row.left_fraction = max_left_fraction;
        store(row.inverse_left_fraction, divide(1.0L, row.left_fraction));
        store(row.right_fraction, multiply(difference(r.lateral, center.lateral), inverse_width));
        if (binding_compare_float(binding_load_float(row.right_fraction), min_fraction) == X87Order::less)
            row.right_fraction = min_fraction;
        store(row.inverse_right_fraction, divide(1.0L, row.right_fraction));

        auto squeeze = divide(binding_subtract_float(width, previous_width), sample_spacing);
        if (binding_compare_float(squeeze, zero) == X87Order::greater) squeeze = 0.0L;
        const auto squeeze_adjustment = round_float(binding_load_float(coefficient(squeeze_coefficient)) * squeeze);
        previous_width = round_float(width);

        const auto left_change = difference(center.field_0c, l.field_0c);
        const auto left_squeeze = multiply(binding_load_float(row.left_fraction), squeeze_adjustment);
        store(row.left_delta_0c, multiply(left_change + left_squeeze, negative_inverse_width));
        const auto right_change = difference(r.field_0c, center.field_0c);
        const auto right_squeeze = multiply(binding_load_float(row.right_fraction), squeeze_adjustment);
        store(row.right_delta_0c, multiply(right_change - right_squeeze, inverse_width));
        store(row.left_delta_curvature, multiply(difference(center.curvature, l.curvature), negative_inverse_width));
        store(row.right_delta_curvature, multiply(difference(r.curvature, center.curvature), inverse_width));
        store(row.left_delta_speed_squared, multiply(squared_speed_difference(center.speed, l.speed), negative_inverse_width));
        store(row.right_delta_speed_squared, multiply(squared_speed_difference(r.speed, center.speed), inverse_width));
        row.flags = 0;
        for (auto& event : row.next_boundary) event = -1;
    }
}

void build_drafting_distances(const SplineState& spline) {
    for (std::int32_t i = 0; i < row_limit(); ++i) {
        const auto distance = round_float(binding_load_float(indexed(spline.base, i).scaled_distance));
        const auto advance = round_float(multiply(binding_load_float(look_ahead), distance));
        const auto query = round_float(binding_add_float(multiply(static_cast<long double>(i), sample_spacing), advance));
        const auto wrapped = wrap_position(__builtin_bit_cast(Word, query));
        const auto scale = binding_load_float(inverse_spacing());
        const auto* const wrapped_base = spline.base;
        const auto sample = round_float(scale * wrapped);
        Word rounded;
        binding_store_rounded_integer(rounded, binding_load_float(sample));
        const auto* const base = spline.base;
        const auto next = static_cast<std::int32_t>(static_cast<Word>(i) + 1u);
        auto span = difference(indexed(wrapped_base, static_cast<std::int32_t>(rounded + 1u)).distance,
            indexed(base, next).distance);
        if (binding_compare_float(span, zero) == X87Order::less)
            span = binding_add_float(span, indexed(base, row_count()).distance);

        auto& row = spline_row(spline, i);
        const auto relative = binding_subtract_float(binding_load_float(advance) / span, distance);
        store(row.distance_adjustment, multiply(divide(relative, look_ahead), distance_gain));
        const auto limit = multiply(binding_load_float(coefficient(distance_pad_coefficient)), distance_scale);
        auto fraction = binding_subtract_float(limit, row.distance_adjustment) / limit;
        if (binding_compare_float(fraction, one) == X87Order::less) fraction = 1.0L;
        const auto extra = binding_subtract_float(multiply(binding_load_float(coefficient(drafting_distance_coefficient)),
            default_drafting_distance), default_drafting_distance);
        store(row.drafting_distance, binding_add_float(extra * fraction, default_drafting_distance));
    }
}

__forceinline bool near_right(const PathSample& base, const PathSample& right) {
    return binding_compare_float(binding_add_float(binding_load_float(base.lateral), boundary_margin),
        right.lateral) == X87Order::greater;
}

__forceinline bool near_left(const PathSample& base, const PathSample& left) {
    return binding_compare_float(binding_subtract_float(binding_load_float(base.lateral), boundary_margin),
        left.lateral) == X87Order::less;
}

void build_circular_flags(const SplineState& spline, const PathSample* base,
    const PathSample* right, const PathSample* left) {
    constexpr Word turn_mask = 3;
    constexpr Word brake_mask = 4;
    Word turn = static_cast<Word>(-1);
    Word brake = static_cast<Word>(-1);
    std::int32_t turn_anchor = -1;
    std::int32_t brake_anchor = -1;
    std::int32_t brake_samples = 0;
    std::int32_t events[] = {-1, -1, -1, -1};
    for (auto i = row_limit(); i >= 0; --i) {
        const auto current = i % row_count();
        const auto next = static_cast<std::int32_t>(static_cast<Word>(i) + 1u) % row_count();
        const auto& sample = indexed(base, current);
        const auto& r = indexed(right, current);
        const auto& l = indexed(left, current);
        if (compare_double(binding_load_float(sample.curvature), corner_threshold) == X87Order::greater
            && near_right(sample, r)) {
            turn = 1;
            if (turn_anchor < 0) turn_anchor = i;
        } else if (compare_double(binding_load_float(sample.curvature), negative_corner_threshold) == X87Order::less
            && near_left(sample, l)) {
            turn = 2;
            if (turn_anchor < 0) turn_anchor = i;
        }

        if (compare_double(difference(indexed(base, next).scaled_distance, sample.scaled_distance),
            braking_threshold) == X87Order::less) {
            brake_samples = 5;
            if (brake_anchor < 0) brake_anchor = i;
        }
        brake = brake_samples-- > 0 ? brake_mask : 0;
        events[near_right(sample, r) ? 0 : 2] = current;
        events[near_left(sample, l) ? 1 : 3] = current;

        auto& row = spline_row(spline, i);
        if (turn_anchor >= 0) row.flags = (row.flags & ~turn_mask) | turn;
        if (brake_anchor >= 0) row.flags = (row.flags & ~brake_mask) | brake;
        for (unsigned j = 0; j < 4; ++j) row.next_boundary[j] = static_cast<std::int16_t>(events[j]);
    }

    // Carry events across the lap seam and fill missing boundaries half a lap away.
    for (auto i = row_limit(); i >= 0; --i) {
        auto& row = spline_row(spline, i);
        if (i > turn_anchor) row.flags = (row.flags & ~turn_mask) | turn;
        brake = brake_samples-- > 0 && brake == 0 ? brake_mask : 0;
        if (i > brake_anchor) row.flags = (row.flags & ~brake_mask) | brake;
        for (unsigned j = 0; j < 4; ++j) {
            if (events[j] < 0) {
                const auto half_lap = row_count() >> 1;
                const auto opposite = static_cast<std::int32_t>(static_cast<Word>(i) + static_cast<Word>(half_lap));
                row.next_boundary[j] = static_cast<std::int16_t>(opposite % row_count());
            } else if (row.next_boundary[j] < 0) {
                row.next_boundary[j] = static_cast<std::int16_t>(events[j]);
            }
        }
    }
}

Word build_spline(void* receiver, Word base_word, Word right_word, Word left_word) {
    auto& spline = *static_cast<SplineState*>(receiver);
    if (spline.rows) release_rows(receiver);
    const Word bytes = (static_cast<Word>(row_count()) + 3u) * sizeof(SplineRow);
    if (!allocate_rows(const_cast<void**>(&spline.rows), bytes)) return 0;

    const auto* const base = reinterpret_cast<const PathSample*>(base_word);
    const auto* const right = reinterpret_cast<const PathSample*>(right_word);
    const auto* const left = reinterpret_cast<const PathSample*>(left_word);
    spline.base = base;
    spline.right = right;
    spline.left = left;

    build_cross_sections(spline, base, right, left);
    build_drafting_distances(spline);
    build_circular_flags(spline, base, right, left);
    return 1;
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
// Server 005266A0. EDX is unused and the caller reads AL.
Word __fastcall build_track_path_spline_005266a0(void* receiver, void*, Word base, Word right, Word left) {
    return build_spline(receiver, base, right, left);
}
}
#else
namespace nr::physics {
// Main 00526B90 uses the same row layout and formulas.
Word __fastcall build_track_path_spline_00526b90(void* receiver, void*, Word base, Word right, Word left) {
    return build_spline(receiver, base, right, left);
}
}
#endif

namespace {
struct OffsetRow {
    Word prefix[2];
    Word input;
    Word intermediate[3];
    Word offset;
};

NR_ASSERT_LAYOUT_32((sizeof(OffsetRow) == 0x1c && offsetof(OffsetRow, input) == 0x08 &&
    offsetof(OffsetRow, offset) == 0x18), "");

using OffsetFloat = float __attribute__((may_alias));

__forceinline volatile OffsetFloat& offset_float(volatile Word& word) {
    return reinterpret_cast<volatile OffsetFloat&>(word);
}

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto path_response = nr2003::server::evaluate_track_path_response_0050b600;
__forceinline std::uint8_t* offset_export_storage() {
    return server_zero_state_00760000 + (0x00b8eb20 - 0x00760000);
}
#else
constexpr auto path_response = nr::physics::evaluate_track_path_response_0050baf0;
__forceinline std::uint8_t* offset_export_storage() {
    return nr::physics::track_path_field_00b8fab0;
}
#endif

// Both images use the same binary32 scale and binary64 smoothing factor.
constexpr float response_scale = 36.0f;
constexpr double offset_average = 0x1.2492492492492p-3;

__forceinline long double evaluate_offset(void* receiver, std::int32_t row, volatile Word& running) {
    const auto argument = round_float(multiply(binding_load_float(offset_float(running)), response_scale));
    return path_response(nr::platform::ptr_to_u32(receiver), static_cast<Word>(row), argument);
}

void derive_offsets(void* receiver, Word mode) {
    auto* const rows = static_cast<volatile OffsetRow*>(receiver);
    auto count = row_count();
    Word running = rows->input;

    if (mode != 11) {
        for (std::int32_t i = 0; i < count; ++i) {
            auto& row = indexed(rows, i);
            if (binding_compare_float(binding_load_float(offset_float(running)),
                offset_float(row.input)) == X87Order::greater)
                running = row.input;

            const auto response = evaluate_offset(receiver, i, running);
            const auto next = binding_add_float(response, offset_float(running));
            row.offset = running;
            count = row_count();
            store(offset_float(running), next);
        }

        for (std::int32_t i = 0; i < count; ++i) {
            auto& row = indexed(rows, i);
            if (binding_compare_float(binding_load_float(offset_float(running)),
                offset_float(row.offset)) != X87Order::less)
                break;

            const auto response = evaluate_offset(receiver, i, running);
            const auto next = binding_add_float(response, offset_float(running));
            row.offset = running;
            count = row_count();
            store(offset_float(running), next);
        }

        // Add the seventh sample, publish the center, then remove the oldest sample.
        // At the seam both input and outgoing reads see any values already published.
        long double sum = 0.0L;
        for (std::int32_t i = 0; i < 6; ++i)
            sum = binding_add_float(sum, offset_float(indexed(rows, i).offset));
        for (std::int32_t i = 6; i < count; ++i) {
            sum = binding_add_float(sum, offset_float(indexed(rows, i).offset));
            store(offset_float(indexed(rows, i - 3).offset), offset_average * sum);
            count = row_count();
            sum = binding_subtract_float(sum, offset_float(indexed(rows, i - 6).offset));
        }
        for (std::int32_t outgoing = -6; outgoing < 0; ++outgoing) {
            const auto center = outgoing + 3;
            const auto wrapped_center = center < 0
                ? static_cast<std::int32_t>(static_cast<Word>(center) + static_cast<Word>(count)) : center;
            sum = binding_add_float(sum, offset_float(indexed(rows, outgoing + 6).offset));
            store(offset_float(indexed(rows, wrapped_center).offset), offset_average * sum);
            count = row_count();
            const auto wrapped_outgoing = static_cast<std::int32_t>(
                static_cast<Word>(outgoing) + static_cast<Word>(count));
            sum = binding_subtract_float(sum, offset_float(indexed(rows, wrapped_outgoing).offset));
        }
        if (mode != 1 && mode != 2) return;
    } else {
        for (std::int32_t i = 0; i < count; ++i) {
            auto& row = indexed(rows, i);
            row.offset = row.input;
            count = row_count();
        }
        mode = 0;
    }

    auto* const export_table = reinterpret_cast<const volatile Word*>(offset_export_storage());
    for (std::int32_t i = 0; i < count; ++i) {
        auto* const output = reinterpret_cast<volatile Word*>(indexed(export_table, static_cast<std::int32_t>(mode)));
        indexed(output, i) = indexed(rows, i).offset;
        count = row_count();
    }
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
// Server 0050B940: ECX receiver, unused EDX, one callee-popped stack argument.
void __fastcall derive_track_path_offsets_0050b940(void* receiver, void*, Word mode) {
    derive_offsets(receiver, mode);
}
}
#else
namespace nr::physics {
// Main 0050BE30 has the same native ABI and row layout.
void __fastcall derive_track_path_offsets_0050be30(void* receiver, void*, Word mode) {
    derive_offsets(receiver, mode);
}
}
#endif
