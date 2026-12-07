#include "../platform/msvc_alias.h"
#include "core/session_model_geometry.h"
#include "physics/track_coordinates.h"
#include "physics/track_edges.h"
#include "physics/track_initialization.h"

#include <cstring>
#include <cmath>
#include <cstdint>
#include <cstring>

#if !defined(NR2003_SERVER_FOREGROUND)
#include "core/physical_model_contact_pass.h"
#include "physics/session_collision_link_lifetime.h"

namespace nr2003::physics::main_collision_primitives {
void __fastcall collision_no_contacts_00434860(void *, void *, std::uint32_t,
                                               std::uint32_t, std::uint32_t,
                                               std::uint32_t, std::uint32_t);
}
#endif

#define QUERY_TRACK_SEGMENTS                                                   \
  SESSION_MODEL_PROFILE(track_segments_00bcf734, track_segments_00bce7a4)
#define QUERY_TRACK_LENGTH                                                     \
  SESSION_MODEL_PROFILE(track_length_value_00bad918, track_length_00bac988)
#define QUERY_TRACK_SEGMENT_COUNT                                              \
  SESSION_MODEL_PROFILE(track_segment_count_00bad920,                          \
                        track_segment_count_00bac990)
#define QUERY_ADJUST_TRACK_SURFACE                                             \
  SESSION_MODEL_PROFILE(adjust_track_surface_00513eaa,                         \
                        adjust_track_surface_005139ba)
#define QUERY_SET_HOLDER_ID                                                    \
  SESSION_MODEL_PROFILE(set_holder_id_005756e0, set_holder_id_005751f0)
#define QUERY_SET_HOLDER_CONTACT                                               \
  SESSION_MODEL_PROFILE(set_holder_contact_00575720,                           \
                        set_holder_contact_00575230)

namespace SESSION_MODEL_NAMESPACE {
using U = std::uint32_t;

#if defined(NR2003_SERVER_FOREGROUND)
extern std::uint8_t *track_segments_00bce7a4;
extern float track_length_00bac988;
extern std::int32_t track_segment_count_00bac990;
void __cdecl adjust_track_surface_005139ba(void *, U, float, float, float,
                                           float *, float *);
#else
using nr::physics::adjust_track_surface_00513eaa;
using nr::physics::track_length_value_00bad918;
using nr::physics::track_segment_count_00bad920;
using nr::physics::track_segments_00bcf734;
std::uint8_t __fastcall query_holder_00434870(void *, void *, U, U, U);
std::uint8_t __fastcall holder_has_hit_005756d0(void *, void *, U, U, void *,
                                                U);
#endif

void __fastcall QUERY_SET_HOLDER_ID(void *, void *, U);
void __fastcall QUERY_SET_HOLDER_CONTACT(void *, void *, U, const U *, U);

using nr::physics::track_constant_006ea478;
using nr::physics::track_edge_constant_006ea668;
using nr::physics::track_half_006ea44c;
using nr::physics::track_one_006e97d8;
using nr::physics::track_three_halves_006ea494;
using nr::physics::track_zero_006ea454;

namespace {
constexpr std::size_t kTrackSegmentStride = 0x1550;
constexpr std::size_t kTrackBandStride = 0x48;
constexpr std::size_t kTrackBoundaryStride = 0x24;
constexpr std::size_t kTrackExtraStride = 0x108;

// Main 006EA4CC and Server 006E94CC store the same curved-segment margin.
template <class To, class From>
__forceinline To bit_copy(From src) {
  NR_ASSERT_LAYOUT_32((sizeof(To) == sizeof(From)), "");
  To dst{};
  std::memcpy(&dst, &src, sizeof(dst));
  return dst;
}
constexpr float gather_curve_margin = 0.1f; // 0x3dcccccdU

inline float read_f32(const std::uint8_t *base, std::size_t offset) {
  return *reinterpret_cast<const float *>(base + offset);
}

inline void write_f32(std::uint8_t *base, std::size_t offset, float value) {
  *reinterpret_cast<float *>(base + offset) = value;
}

inline U read_u32(const std::uint8_t *base, std::size_t offset) {
  return *reinterpret_cast<const U *>(base + offset);
}

inline void write_u32(std::uint8_t *base, std::size_t offset, U value) {
  *reinterpret_cast<U *>(base + offset) = value;
}

inline std::int32_t read_i32(const std::uint8_t *base, std::size_t offset) {
  return *reinterpret_cast<const std::int32_t *>(base + offset);
}

inline void write_i32(std::uint8_t *base, std::size_t offset,
                      std::int32_t value) {
  *reinterpret_cast<std::int32_t *>(base + offset) = value;
}

inline std::uint8_t *read_ptr(const std::uint8_t *base, std::size_t offset) {
  return *reinterpret_cast<std::uint8_t *const *>(base + offset);
}

inline std::uint8_t *segment_at(std::int32_t index) {
  return QUERY_TRACK_SEGMENTS + static_cast<std::size_t>(index) * kTrackSegmentStride;
}

inline double load_edge_double() {
  double value = 0.0;
  std::memcpy(&value, track_edge_constant_006ea668, sizeof(value));
  return value;
}

// Fast inverse square root with 4 Newton-Raphson iterations matching the
// 0xbe7ffffd seed used by the original x87 code.
inline double fast_rsqrt_4(float value) {
  const double half_val = static_cast<double>(value) * track_half_006ea44c;
  const U seed = (0xbe7ffffdU - bit_copy<U>(value)) >> 1;
  double y = static_cast<double>(bit_copy<float>(seed));
  y = y * (static_cast<double>(track_three_halves_006ea494) - half_val * y * y);
  y = y * (static_cast<double>(track_three_halves_006ea494) - half_val * y * y);
  y = y * (static_cast<double>(track_three_halves_006ea494) - half_val * y * y);
  y = y * (static_cast<double>(track_three_halves_006ea494) - half_val * y * y);
  return y;
}

// Evaluate degree-4 polynomial P(t) = c4*t^4 + c3*t^3 + c2*t^2 + c1*t + c0
// and its derivative P'(t) via Horner's method.
inline void eval_quartic(const std::uint8_t *coeffs, float t, double &out_val,
                         double &out_deriv) {
  const double c4 = read_f32(coeffs, 0x00);
  const double c3 = read_f32(coeffs, 0x04);
  const double c2 = read_f32(coeffs, 0x08);
  const double c1 = read_f32(coeffs, 0x0c);
  const double c0 = read_f32(coeffs, 0x10);
  const double dt = t;

  const double a = dt * c4;
  double b = a + c3;
  double d = a + b;
  b = b * dt + c2;
  d = d * dt + b;
  b = b * dt + c1;
  d = d * dt + b;

  out_val = b * dt + c0;
  out_deriv = d;
}

inline double eval_boundary_signed(const std::uint8_t *boundary, float px,
                                   float py, float u, float lateral) {
  if (read_u32(boundary, 0x08) != 0U) {
    return (static_cast<double>(px) - read_f32(boundary, 0x14)) *
               read_f32(boundary, 0x20) -
           (static_cast<double>(py) - read_f32(boundary, 0x18)) *
               read_f32(boundary, 0x1c);
  }
  return static_cast<double>(u) * read_f32(boundary, 0x10) +
         read_f32(boundary, 0x0c) - lateral;
}
} // namespace

// Main [005155BA, 005163EE), Server [005150CA, 00515EFE).
// Walk the track interval, recording each group
// length and its parallel part rows.
U __cdecl SESSION_MODEL_PROFILE(
    gather_physical_contact_geometry_005155ba,
    gather_physical_contact_geometry_005150ca)(
    U *out_group_count, U *out_group_lengths, U *out_kinds, U *out_planes,
    U *out_seg_ids, U *out_band_ids, U *out_part_ids, U *out_materials,
    U s_bits, U d0_bits, U d1_bits, U margin_bits, U hint) {
  const std::int32_t seg_count = QUERY_TRACK_SEGMENT_COUNT;
  std::int32_t seg_idx = static_cast<std::int32_t>(hint & 0x7fffU);
  const std::int32_t band_hint = static_cast<std::int32_t>((hint >> 16) & 0xffU);
  if (seg_idx == 0xffff) {
    seg_idx = seg_count - 1;
  } else if (seg_idx >= seg_count) {
    seg_idx = 0;
  }

  const float s = bit_copy<float>(s_bits);
  const float d0 = bit_copy<float>(d0_bits);
  const float d1 = bit_copy<float>(d1_bits);
  const float margin = bit_copy<float>(margin_bits);

  // Move from the packed segment hint to the segment at the query position.
  // Segment start distances (offset 0x04) are monotonically increasing, so use
  // an O(1) hint/neighbor check with O(log N) binary search fallback.
  std::uint8_t *seg = segment_at(seg_idx);
  if (s < read_f32(seg, 0x04)) {
    if (seg_idx > 0) {
      if (!(s < read_f32(segment_at(seg_idx - 1), 0x04))) {
        --seg_idx;
      } else {
        std::int32_t lo = 0;
        std::int32_t hi = seg_idx - 1;
        while (lo < hi) {
          const std::int32_t mid = lo + ((hi - lo + 1) >> 1);
          if (s < read_f32(segment_at(mid), 0x04)) {
            hi = mid - 1;
          } else {
            lo = mid;
          }
        }
        seg_idx = lo;
      }
      seg = segment_at(seg_idx);
    }
  }
  if (seg_idx < seg_count - 1 && !(s < read_f32(seg + kTrackSegmentStride, 0x04))) {
    if (seg_idx + 1 == seg_count - 1 || s < read_f32(segment_at(seg_idx + 2), 0x04)) {
      ++seg_idx;
    } else {
      std::int32_t lo = seg_idx + 1;
      std::int32_t hi = seg_count - 1;
      while (lo < hi) {
        const std::int32_t mid = lo + ((hi - lo + 1) >> 1);
        if (!(s < read_f32(segment_at(mid), 0x04))) {
          lo = mid;
        } else {
          hi = mid - 1;
        }
      }
      seg_idx = lo;
    }
    seg = segment_at(seg_idx);
  }

  // Project into the straight or curved segment frame.
  const double ds = static_cast<double>(s) - read_f32(seg, 0x04);
  const float u = static_cast<float>(ds * read_f32(seg, 0x0c));
  float world_x = 0.0f;
  float world_y = 0.0f;
  double s_scale = static_cast<double>(track_one_006e97d8);

  if (read_u32(seg, 0x00) == 1U) {
    const float ds_f = static_cast<float>(ds);
    const double d_sum = static_cast<double>(d0) + d1;
    world_x = static_cast<float>(
        static_cast<double>(read_f32(seg, 0x44)) * ds_f +
        d_sum * read_f32(seg, 0x40) * track_half_006ea44c +
        read_f32(seg, 0x30));
    world_y = static_cast<float>(
        -static_cast<double>(read_f32(seg, 0x40)) * ds_f +
        d_sum * read_f32(seg, 0x44) * track_half_006ea44c +
        read_f32(seg, 0x34));
  } else {
    const float angle = static_cast<float>(
        static_cast<double>(u) * read_f32(seg, 0x50) + read_f32(seg, 0x4c));
    const double sin_a = std::sin(static_cast<double>(angle));
    const double cos_a = std::cos(static_cast<double>(angle));
    const double radius = static_cast<double>(read_f32(seg, 0x44)) -
                          (static_cast<double>(d0) + d1) * track_half_006ea44c;
    world_x = static_cast<float>(sin_a * radius + read_f32(seg, 0x30));
    world_y = static_cast<float>(read_f32(seg, 0x34) - cos_a * radius);
    const float abs_radius = std::fabs(static_cast<float>(radius));
    const double inner_radius = static_cast<double>(abs_radius) - margin;
    if (inner_radius > static_cast<double>(gather_curve_margin)) {
      s_scale = static_cast<double>(read_f32(seg, 0x40)) / inner_radius;
    } else {
      s_scale = static_cast<double>(bit_copy<float>(track_constant_006ea478[0]));
    }
  }

  // Expand the lateral interval and find the extreme band indices.
  float d_min = 0.0f;
  float d_max = 0.0f;
  if (d0 > d1) {
    d_min = d1 - margin;
    d_max = d0 + margin;
  } else {
    d_min = d0 - margin;
    d_max = d1 + margin;
  }

  const std::int32_t max_band = read_i32(seg, 0x54);
  auto find_band = [&](float target_d) -> std::int32_t {
    std::int32_t b = (band_hint < max_band) ? band_hint : max_band;
    while (static_cast<double>(u) * read_f32(seg, 0x6c + static_cast<std::size_t>(b) * kTrackBandStride) +
               read_f32(seg, 0x68 + static_cast<std::size_t>(b) * kTrackBandStride) <
           static_cast<double>(target_d)) {
      ++b;
    }
    do {
      --b;
    } while (static_cast<double>(u) * read_f32(seg, 0x6c + static_cast<std::size_t>(b) * kTrackBandStride) +
                 read_f32(seg, 0x68 + static_cast<std::size_t>(b) * kTrackBandStride) >
             static_cast<double>(target_d));
    return b;
  };

  const std::int32_t band_lo = find_band(d_min);
  const std::int32_t band_hi = find_band(d_max);

  // Emit kind-0/1 rows for the selected bands.
  U row_count = 0U;
  U group_count = 0U;
  U cur_group_len = 0U;
  float prev_slope = bit_copy<float>(0xe753c21cU);

  for (std::int32_t b = band_lo; b <= band_hi; ++b) {
    const std::uint8_t *band = seg + 0x70 + static_cast<std::size_t>(b) * kTrackBandStride;
    out_seg_ids[row_count] = static_cast<U>(seg_idx);
    out_band_ids[row_count] = static_cast<U>(b);
    out_part_ids[row_count] = 0U;
    out_materials[row_count] = 0U;
    out_kinds[row_count] = 1U;

    const double poly =
        (((static_cast<double>(u) * read_f32(band, 0x28) + read_f32(band, 0x2c)) * u +
          read_f32(band, 0x30)) *
             u +
         read_f32(band, 0x34));
    const double denom = static_cast<double>(u) * read_f32(band, 0x04) + read_f32(band, 0x00);
    const double slope = -(poly * (static_cast<double>(track_one_006e97d8) / denom));

    if (slope - static_cast<double>(prev_slope) < static_cast<double>(gather_curve_margin)) {
      out_part_ids[row_count] = 1U;
      out_kinds[row_count] = 0U;
      out_group_lengths[group_count++] = cur_group_len + 1U;
      cur_group_len = 1U;
      ++row_count;

      out_seg_ids[row_count] = static_cast<U>(seg_idx);
      out_band_ids[row_count] = static_cast<U>(b);
      out_part_ids[row_count] = 0U;
      out_materials[row_count] = 0U;
      out_kinds[row_count] = 0U;
      ++row_count;

      out_seg_ids[row_count] = static_cast<U>(seg_idx);
      out_band_ids[row_count] = static_cast<U>(b);
      out_part_ids[row_count] = 0U;
      out_materials[row_count] = 0U;
      out_kinds[row_count] = 1U;
    }

    prev_slope = static_cast<float>(slope);
    ++cur_group_len;
    ++row_count;
  }

  // Publish the band group length and locate the interval endpoints.
  out_group_lengths[group_count++] = cur_group_len;

  const double s_margin = s_scale * margin;
  double s_hi = static_cast<double>(s) + s_margin;
  std::int32_t end_seg = seg_idx;
  if (!(s_hi < static_cast<double>(QUERY_TRACK_LENGTH))) {
    s_hi -= static_cast<double>(QUERY_TRACK_LENGTH);
    end_seg = 0;
  }
  while (end_seg < seg_count) {
    if (s_hi < static_cast<double>(read_f32(segment_at(end_seg), 0x04))) {
      break;
    }
    ++end_seg;
  }
  if (end_seg >= seg_count) {
    end_seg = 0;
  }

  double s_lo = static_cast<double>(s) - s_margin;
  std::int32_t start_seg = seg_idx;
  if (s_lo < static_cast<double>(track_zero_006ea454)) {
    s_lo += static_cast<double>(QUERY_TRACK_LENGTH);
    start_seg = seg_count - 1;
  }
  while (start_seg > 0) {
    if (!(s_lo < static_cast<double>(read_f32(segment_at(start_seg), 0x04)))) {
      break;
    }
    --start_seg;
  }

  const float half_width = static_cast<float>(
      std::fabs(static_cast<double>(d_max) - d_min) * load_edge_double());

  // Walk the selected segment interval, wrapping at the end of the track.
  float default_u = 1.0f;
  std::int32_t cur_seg = start_seg;
  auto *plane_floats = reinterpret_cast<float *>(out_planes);

  while (cur_seg != end_seg) {
    const std::int32_t next_seg = (cur_seg + 1 < seg_count) ? (cur_seg + 1) : 0;
    const std::uint8_t *cseg = segment_at(cur_seg);
    float eval_u = default_u;
    if (cur_seg == seg_idx) {
      default_u = 0.0f;
      eval_u = u;
    }

    const std::int32_t extra_count = read_i32(cseg, 0x5c);
    for (std::int32_t k = 0; k < extra_count; ++k) {
      const std::uint8_t *item = cseg + 0x8d8 + static_cast<std::size_t>(k) * kTrackExtraStride;

      double lx_val = 0.0, lx_p = 0.0;
      double ly_val = 0.0, ly_p = 0.0;
      eval_quartic(item + 0x58, eval_u, lx_val, lx_p);
      eval_quartic(item + 0x6c, eval_u, ly_val, ly_p);
      const float left_len_sq = static_cast<float>(ly_p * ly_p + lx_p * lx_p);
      const double left_rsqrt = fast_rsqrt_4(left_len_sq);

      const double left_dist =
          ((static_cast<double>(world_y) - ly_val) * lx_p -
           (static_cast<double>(world_x) - lx_val) * ly_p) *
          left_rsqrt;
      if (!(left_dist < static_cast<double>(half_width))) {
        continue;
      }

      double rx_val = 0.0, rx_p = 0.0;
      double ry_val = 0.0, ry_p = 0.0;
      eval_quartic(item + 0x94, eval_u, rx_val, rx_p);
      eval_quartic(item + 0xa8, eval_u, ry_val, ry_p);
      const float right_len_sq = static_cast<float>(ry_p * ry_p + rx_p * rx_p);
      const double right_rsqrt = fast_rsqrt_4(right_len_sq);

      const double right_dist =
          ((ry_val - static_cast<double>(world_y)) * rx_p -
           (rx_val - static_cast<double>(world_x)) * ry_p) *
          right_rsqrt;
      if (!(right_dist < static_cast<double>(half_width))) {
        continue;
      }

      std::int32_t item_band = read_i32(cseg, 0x54);
      const float threshold = read_f32(item, 0x50);
      while (item_band >= 0) {
        const std::uint8_t *b_ptr = cseg + 0x68 + static_cast<std::size_t>(item_band) * kTrackBandStride;
        const double b_val = static_cast<double>(read_f32(b_ptr, 0x04)) * track_zero_006ea454 +
                             read_f32(b_ptr, 0x00);
        if (!(b_val > static_cast<double>(threshold))) {
          break;
        }
        --item_band;
      }

      // Write the surviving extra row and its group metadata.
      const U group_start = row_count;
      const bool has_start_cap = (cur_seg != start_seg);
      const bool has_end_cap = (next_seg != end_seg);
      const U packed_seg =
          (((static_cast<U>(has_start_cap) << 1) | static_cast<U>(has_end_cap)) << 22) |
          static_cast<U>(cur_seg);
      const U item_mat = read_u32(item, 0x00);

      out_seg_ids[row_count] = packed_seg;
      out_band_ids[row_count] = static_cast<U>(item_band);
      out_part_ids[row_count] = static_cast<U>(k);
      out_materials[row_count] = item_mat | 0x80000000U;
      out_kinds[row_count] = 4U;
      ++row_count;

      if (has_start_cap) {
        out_seg_ids[row_count] = static_cast<U>(cur_seg);
        out_band_ids[row_count] = static_cast<U>(item_band);
        out_part_ids[row_count] = static_cast<U>(k);
        out_materials[row_count] =
            item_mat | (item[0x08] != 0U ? 0x80000000U : 0x40000000U);
        out_kinds[row_count] = 5U;
        float *dst = plane_floats + static_cast<std::size_t>(row_count) * 4;
        dst[0] = -read_f32(cseg, 0x20);
        dst[1] = -read_f32(cseg, 0x24);
        dst[2] = -read_f32(cseg, 0x28);
        dst[3] = -read_f32(cseg, 0x2c);
        ++row_count;

        for (std::size_t j = 0; j < 2; ++j) {
          if (item[0x0c + j] != 0U) {
            out_seg_ids[row_count] = static_cast<U>(cur_seg);
            out_band_ids[row_count] = static_cast<U>(item_band);
            out_part_ids[row_count] = static_cast<U>(k);
            out_materials[row_count] = item_mat | 0x40000000U;
            out_kinds[row_count] = 5U;
            std::memcpy(plane_floats + static_cast<std::size_t>(row_count) * 4,
                        item + 0x10 + j * 0x10, 16);
            ++row_count;
          }
        }
      }

      if (has_end_cap) {
        for (std::size_t j = 2; j < 4; ++j) {
          if (item[0x0c + j] != 0U) {
            out_seg_ids[row_count] = static_cast<U>(cur_seg);
            out_band_ids[row_count] = static_cast<U>(item_band);
            out_part_ids[row_count] = static_cast<U>(k);
            out_materials[row_count] = item_mat | 0x40000000U;
            out_kinds[row_count] = 5U;
            std::memcpy(plane_floats + static_cast<std::size_t>(row_count) * 4,
                        item + 0x10 + j * 0x10, 16);
            ++row_count;
          }
        }

        out_seg_ids[row_count] = static_cast<U>(cur_seg);
        out_band_ids[row_count] = static_cast<U>(item_band);
        out_part_ids[row_count] = static_cast<U>(k);
        out_materials[row_count] =
            item_mat | (item[0x09] != 0U ? 0x80000000U : 0x40000000U);
        out_kinds[row_count] = 5U;
        std::memcpy(plane_floats + static_cast<std::size_t>(row_count) * 4,
                    segment_at(next_seg) + 0x20, 16);
        ++row_count;
      }

      out_seg_ids[row_count] = static_cast<U>(cur_seg);
      out_band_ids[row_count] = static_cast<U>(item_band);
      out_part_ids[row_count] = static_cast<U>(k);
      out_materials[row_count] = item_mat | 0x80000000U;
      out_kinds[row_count] = 2U;
      ++row_count;

      out_seg_ids[row_count] = static_cast<U>(cur_seg);
      out_band_ids[row_count] = static_cast<U>(item_band);
      out_part_ids[row_count] = static_cast<U>(k);
      out_materials[row_count] = item_mat | 0x80000000U;
      out_kinds[row_count] = 3U;
      ++row_count;

      out_group_lengths[group_count++] = row_count - group_start;
    }

    cur_seg = next_seg;
  }

  // Publish the group count and repack the traversal hint.
  *out_group_count = group_count;
  return (hint & 0xff008000U) | (static_cast<U>(band_lo) << 16) |
         static_cast<U>(seg_idx) | 0x00008000U;
}

// Main [005176CA, 00517762), Server [005171DA, 00517272).
// Refresh the group height and propagate the ID.
void __fastcall SESSION_MODEL_PROFILE(set_collision_query_group_id_005176ca,
                                      set_collision_query_group_id_005171da)(
    void *self_ptr, void * /*edx*/, U holder_id) {
  auto *self = reinterpret_cast<std::uint8_t *>(self_ptr);
  std::uint8_t *seg = segment_at(read_i32(self, 0x14));
  auto *out_height = reinterpret_cast<float *>(self + 0x34);
  *out_height = 0.0f;

  float s = static_cast<float>(
      static_cast<double>(read_f32(seg, 0x08)) * read_f32(self, 0x18) +
      read_f32(seg, 0x04));
  if (s < track_zero_006ea454) {
    s = 0.0f;
  } else if (s > QUERY_TRACK_LENGTH) {
    s = QUERY_TRACK_LENGTH;
  }

  float holder_slot = bit_copy<float>(holder_id);
  QUERY_ADJUST_TRACK_SURFACE(seg, read_u32(self, 0x38), s, read_f32(self, 0x1c),
                             read_f32(self, 0x18), out_height, &holder_slot);
  QUERY_SET_HOLDER_ID(self_ptr, nullptr, bit_copy<U>(holder_slot));
}

// Main [0051776A, 00517B87), Server [0051727A, 00517697).
// Project the contact into track coordinates, then propagate it to the holder
// children.
void __fastcall SESSION_MODEL_PROFILE(update_collision_query_group_0051776a,
                                      update_collision_query_group_0051727a)(
    void *self_ptr, void * /*edx*/, U contact_id, const U *point_words,
    U flags) {
  auto *self = reinterpret_cast<std::uint8_t *>(self_ptr);
  const auto *pt = reinterpret_cast<const float *>(point_words);

  std::int32_t step_dir = 0;
  const std::int32_t orig_band_max = read_i32(self, 0x40);
  std::int32_t seg_idx = read_i32(self, 0x14);
  write_u32(self, 0x30, contact_id);

  for (;;) {
    std::uint8_t *seg = segment_at(seg_idx);
    const double dx = static_cast<double>(pt[0]) - read_f32(seg, 0x30);
    const double dy = static_cast<double>(pt[1]) - read_f32(seg, 0x34);

    if (read_u32(seg, 0x00) == 1U) {
      write_f32(self, 0x18,
                static_cast<float>(dy * read_f32(seg, 0x3c) +
                                   dx * read_f32(seg, 0x38)));
      write_f32(self, 0x1c,
                static_cast<float>(dy * read_f32(seg, 0x44) +
                                   dx * read_f32(seg, 0x40)));
      write_f32(self, 0x20, read_f32(seg, 0x44));
      write_f32(self, 0x24, -read_f32(seg, 0x40));
    } else {
      const float dist_sq = static_cast<float>(dy * dy + dx * dx);
      const double inv_dist = fast_rsqrt_4(dist_sq);
      const double num = dy * read_f32(seg, 0x38) - dx * read_f32(seg, 0x3c);
      const double den = dy * read_f32(seg, 0x3c) + dx * read_f32(seg, 0x38);
      write_f32(self, 0x18,
                static_cast<float>(std::atan2(num, den) * read_f32(seg, 0x48)));
      write_f32(self, 0x1c,
                static_cast<float>((static_cast<double>(read_f32(seg, 0x40)) -
                                    inv_dist * dist_sq) *
                                   read_f32(seg, 0x10)));
      const float signed_inv =
          static_cast<float>(inv_dist * read_f32(seg, 0x10));
      write_f32(self, 0x20, static_cast<float>(-(signed_inv * dy)));
      write_f32(self, 0x24, static_cast<float>(signed_inv * dx));
    }

    const float u = read_f32(self, 0x18);
    if (u < track_zero_006ea454) {
      if ((seg[0x18] & 0x2U) == 0U) {
        const std::int32_t b_min = read_i32(self, 0x3c);
        const std::int32_t prev_first =
            read_i32(seg, 0x7c + static_cast<std::size_t>(b_min) * kTrackBandStride);
        if (prev_first < 0) {
          break;
        }
        const std::int32_t b_max = read_i32(self, 0x40);
        std::int32_t cur = prev_first;
        bool contiguous = true;
        for (std::int32_t b = b_min + 1; b <= b_max; ++b) {
          const std::int32_t mapped =
              read_i32(seg, 0x7c + static_cast<std::size_t>(b) * kTrackBandStride);
          if (mapped != cur + 1) {
            contiguous = false;
            break;
          }
          cur = mapped;
        }
        if (!contiguous) {
          break;
        }
        write_i32(self, 0x3c, prev_first);
        write_i32(self, 0x40, cur);
      }

      const double s_delta = static_cast<double>(read_f32(seg, 0x08)) * u;
      --seg_idx;
      if (seg_idx < 0) {
        seg_idx = QUERY_TRACK_SEGMENT_COUNT - 1;
      }
      write_f32(self, 0x18,
                static_cast<float>(s_delta * read_f32(segment_at(seg_idx), 0x0c)));
      const std::int32_t prev_dir = step_dir;
      step_dir = 2;
      if ((step_dir | prev_dir) == 3) {
        break;
      }
    } else {
      if (!(u > read_f32(seg, 0x14))) {
        break;
      }
      if ((seg[0x18] & 0x1U) == 0U) {
        const std::int32_t b_min = read_i32(self, 0x3c);
        const std::int32_t next_first =
            read_i32(seg, 0x78 + static_cast<std::size_t>(b_min) * kTrackBandStride);
        if (next_first < 0) {
          break;
        }
        const std::int32_t b_max = read_i32(self, 0x40);
        std::int32_t cur = next_first;
        bool contiguous = true;
        for (std::int32_t b = b_min + 1; b <= b_max; ++b) {
          const std::int32_t mapped =
              read_i32(seg, 0x78 + static_cast<std::size_t>(b) * kTrackBandStride);
          if (mapped != cur + 1) {
            contiguous = false;
            break;
          }
          cur = mapped;
        }
        if (!contiguous) {
          break;
        }
        write_i32(self, 0x3c, next_first);
        write_i32(self, 0x40, cur);
      }

      const double s_delta =
          (static_cast<double>(u) - track_one_006e97d8) * read_f32(seg, 0x08);
      ++seg_idx;
      if (seg_idx >= QUERY_TRACK_SEGMENT_COUNT) {
        seg_idx = 0;
      }
      write_f32(self, 0x18,
                static_cast<float>(s_delta * read_f32(segment_at(seg_idx), 0x0c)));
      const std::int32_t prev_dir = step_dir;
      step_dir = 1;
      if ((step_dir | prev_dir) == 3) {
        break;
      }
    }
  }

  if (seg_idx != read_i32(self, 0x14)) {
    const std::int32_t band_delta = read_i32(self, 0x40) - orig_band_max;
    write_i32(self, 0x14, seg_idx);
    if (band_delta != 0) {
      for (std::uint8_t *child = read_ptr(self, 0x10); child != nullptr;
           child = read_ptr(child, 0x18)) {
        write_i32(child, 0x30, read_i32(child, 0x30) + band_delta);
      }
    }
  }

  std::uint8_t *seg = segment_at(seg_idx);
  const float px = pt[0];
  const float py = pt[1];
  const float u = read_f32(self, 0x18);
  const float lateral = read_f32(self, 0x1c);

  std::int32_t b_idx = static_cast<std::int32_t>(flags >> 24);
  const std::int32_t max_boundary = read_i32(seg, 0x58);
  if (b_idx >= max_boundary) {
    b_idx = max_boundary;
  }

  const std::uint8_t *boundary =
      seg + 0x578 + static_cast<std::size_t>(b_idx) * kTrackBoundaryStride;
  while (eval_boundary_signed(boundary, px, py, u, lateral) <
         static_cast<double>(track_zero_006ea454)) {
    boundary += kTrackBoundaryStride;
  }
  do {
    boundary -= kTrackBoundaryStride;
  } while (!(eval_boundary_signed(boundary, px, py, u, lateral) <
             static_cast<double>(track_zero_006ea454)));

  write_u32(self, 0x34, 0U);
  write_u32(self, 0x38, read_u32(boundary, 0x00));

  float s = static_cast<float>(
      static_cast<double>(read_f32(seg, 0x08)) * read_f32(self, 0x18) +
      read_f32(seg, 0x04));
  if (s < track_zero_006ea454) {
    s = 0.0f;
  } else if (s > QUERY_TRACK_LENGTH) {
    s = QUERY_TRACK_LENGTH;
  }

  QUERY_ADJUST_TRACK_SURFACE(seg, read_u32(self, 0x38), s, read_f32(self, 0x1c),
                             read_f32(self, 0x18),
                             reinterpret_cast<float *>(self + 0x34), &s);
  QUERY_SET_HOLDER_CONTACT(self_ptr, nullptr, contact_id, point_words, flags);
}

// Main [00517CAA, 00517D68), Server [005177BA, 00517878).
void __fastcall SESSION_MODEL_PROFILE(
    update_collision_query_variant_00517caa,
    update_collision_query_variant_005177ba)(void *self_ptr, void * /*edx*/,
                                             U contact_id,
                                             const U *point_words, U flags) {
  auto *self = reinterpret_cast<std::uint8_t *>(self_ptr);
  const auto *pt = reinterpret_cast<const float *>(point_words);
  write_u32(self, 0x24, contact_id);

  const std::uint8_t *seg = segment_at(read_i32(self, 0x14));
  if (read_u32(seg, 0x00) == 1U) {
    const float u = static_cast<float>(
        (static_cast<double>(pt[1]) - read_f32(seg, 0x34)) * read_f32(seg, 0x3c) +
        (static_cast<double>(pt[0]) - read_f32(seg, 0x30)) * read_f32(seg, 0x38));
    write_f32(self, 0x20, u);
  } else {
    const double dx = static_cast<double>(pt[0]) - read_f32(seg, 0x30);
    const double dy = static_cast<double>(pt[1]) - read_f32(seg, 0x34);
    const double num = dy * read_f32(seg, 0x38) - dx * read_f32(seg, 0x3c);
    const double den = dy * read_f32(seg, 0x3c) + dx * read_f32(seg, 0x38);
    float u = static_cast<float>(std::atan2(num, den) * read_f32(seg, 0x48));
    if (u < track_zero_006ea454) {
      u = 0.0f;
    }
    if (u > track_one_006e97d8) {
      u = 1.0f;
    }
    write_f32(self, 0x20, u);
  }

  QUERY_SET_HOLDER_CONTACT(self_ptr, nullptr, contact_id, point_words, flags);
}

#if !defined(NR2003_SERVER_FOREGROUND)
const void *const contact_group_table_006f4660[6] = {
    reinterpret_cast<const void *>(
        &physics::delete_collision_query_group_00519620),
    reinterpret_cast<const void *>(&query_holder_00434870),
    reinterpret_cast<const void *>(&holder_has_hit_005756d0),
    reinterpret_cast<const void *>(&update_collision_query_group_0051776a),
    reinterpret_cast<const void *>(&set_collision_query_group_id_005176ca),
    reinterpret_cast<const void *>(
        &physics::main_collision_primitives::collision_no_contacts_00434860),
};

const void *const contact_group_table_006f4678[6] = {
    reinterpret_cast<const void *>(
        &physics::delete_collision_query_group_00519640),
    reinterpret_cast<const void *>(&query_holder_00434870),
    reinterpret_cast<const void *>(&holder_has_hit_005756d0),
    reinterpret_cast<const void *>(&update_collision_query_variant_00517caa),
    reinterpret_cast<const void *>(&set_holder_id_005756e0),
    reinterpret_cast<const void *>(
        &physics::main_collision_primitives::collision_no_contacts_00434860),
};
#endif
} // namespace SESSION_MODEL_NAMESPACE

#undef QUERY_TRACK_SEGMENTS
#undef QUERY_TRACK_LENGTH
#undef QUERY_TRACK_SEGMENT_COUNT
#undef QUERY_ADJUST_TRACK_SURFACE
#undef QUERY_SET_HOLDER_ID
#undef QUERY_SET_HOLDER_CONTACT
