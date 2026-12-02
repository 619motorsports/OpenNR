#include "pit_lane_query.h"
#include "track_frame.h"

#include <cmath>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
using nr::physics::PitLaneSegment;
extern std::uint8_t server_zero_state_00760000[0x84f000];
struct TrackRangeFrame;
void __cdecl calculate_track_range_frame_005f5470(TrackRangeFrame *,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t);

std::uint8_t __cdecl track_refresh_enabled_0050f2f0() {
  return *static_cast<const volatile std::uint8_t *>(
      server_zero_state_00760000 + (0xbce7a0 - 0x760000));
}

float __cdecl track_length_0051692a() {
  return *reinterpret_cast<const volatile float *>(server_zero_state_00760000 +
                                                   (0xbac988 - 0x760000));
}

#define PIT_REFRESH_ENABLED track_refresh_enabled_0050f2f0
#define PIT_TRACK_LENGTH track_length_0051692a
#define PIT_TRACK_FRAME calculate_track_range_frame_005f5470
using PitFrameArg = TrackRangeFrame *;
#else
namespace nr::physics {
#define PIT_REFRESH_ENABLED track_refresh_enabled_0050f7e0
#define PIT_TRACK_LENGTH track_length_00516e1a
#define PIT_TRACK_FRAME calculate_track_frame_005f5960
using PitFrameArg = void *;
#endif

namespace {
using Word = std::uint32_t;
using Entry = const volatile Word *(__thiscall *)(PitLaneSegment *,
                                                  std::int32_t);
using Distance = float(__thiscall *)(PitLaneSegment *, std::int32_t);
using Frame = Word[22];

constexpr float radius_limit = 100.0f;
constexpr float bound_offset = 3.0f;

const volatile Word *entry(PitLaneSegment *segment, std::int32_t index) {
  const auto method = reinterpret_cast<Entry>(segment->table[0]);
  return method(segment, index);
}

float word_to_float(Word w) {
  float v{};
  std::memcpy(&v, &w, sizeof(v));
  return v;
}

void sample_frame(PitLaneSegment *segment, std::int32_t index, Frame &frame) {
  const auto *const x_source = entry(segment, index);
  const Word y = entry(segment, index)[1];
  const Word x = x_source[0];
#if defined(NR2003_SERVER_FOREGROUND)
  PIT_TRACK_FRAME(reinterpret_cast<PitFrameArg>(frame), x, y, 0);
#else
  PIT_TRACK_FRAME(reinterpret_cast<PitFrameArg>(frame), word_to_float(x),
                  word_to_float(y), 0);
#endif
}

// Both calls use the same frame so the second sees the first's hint.
void limit_radius(PitLaneSegment *segment, std::int32_t index,
                  std::int32_t neighbor, Frame &frame, float &radius) {
  sample_frame(segment, index, frame);
  const float old_x = word_to_float(frame[0]);
  const float old_y = word_to_float(frame[1]);
  sample_frame(segment, neighbor, frame);
  const float dx = word_to_float(frame[0]) - old_x;
  const float dy = word_to_float(frame[1]) - old_y;
  const float dist = std::sqrt(dx * dx + dy * dy);
  if (dist < radius)
    radius = dist;
}

bool unused_radius(const float &radius) { return radius == radius_limit; }

void publish_bounds(PitLaneSegment *segment) {
  auto *const bounds = segment->unknown_08;
  const std::int32_t last_index = segment->count - 1;
  const auto *const last = entry(segment, last_index);
  const float dist_val =
      reinterpret_cast<Distance>(segment->table[1])(segment, last_index);
  float start_bound = word_to_float(last[0]) - dist_val;
  if (start_bound < 0.0f)
    start_bound += PIT_TRACK_LENGTH();
  std::memcpy(bounds + 3, &start_bound, sizeof(start_bound));

  const auto *const first = entry(segment, 0);
  float end_bound = word_to_float(first[0]) + bound_offset;
  if (PIT_TRACK_LENGTH() <= end_bound)
    end_bound -= PIT_TRACK_LENGTH();
  std::memcpy(bounds + 7, &end_bound, sizeof(end_bound));

  bounds[2] = (start_bound > end_bound) ? 1u : 0u;
}

void refresh_pit_lane(PitLaneSegment *segment) {
  // The previous and next calculations retain separate frame hints.
  Frame previous{}, next{};
  auto *const radii = reinterpret_cast<Word *>(segment->unknown_08 + 0x294);
  for (std::int32_t i = 0; i < segment->count; ++i) {
    float radius = radius_limit;
    if (PIT_REFRESH_ENABLED()) {
      if (i > 0)
        limit_radius(segment, i, i - 1, previous, radius);
      if (i < segment->count - 1)
        limit_radius(segment, i, i + 1, next, radius);
      if (unused_radius(radius))
        radius = 10.0f;
    } else {
      radius = 10.0f;
    }
    std::memcpy(radii + i, &radius, sizeof(radius));
  }
  if (segment->count > 0)
    publish_bounds(segment);
}
} // namespace

// Main 00535DB0 and Server 005358C0 share the native radius and bound rules.
#if defined(NR2003_SERVER_FOREGROUND)
void __fastcall refresh_pit_lane_segment_005358c0(PitLaneSegment *segment) {
#else
void __fastcall refresh_pit_lane_segment_00535db0(PitLaneSegment *segment) {
#endif
  refresh_pit_lane(segment);
}
} // namespace
