#include "../platform/msvc_alias.h"
#include "model_material_force.h"

#include "core/model_frame_lookups.h"
#include "core/session_model_geometry.h"

#include <cmath>
#include <cstring>

#if defined(_WIN32) && (!defined(__clang__) || !defined(_M_IX86) || !defined(NR2003_EXTENDED_X87))
#error Server material force requires the Clang i686 x87 profile.
#endif
NR_ASSERT_X87_80();

namespace nr2003::server {

extern const std::uint32_t material_force_cap_006f5614 = 0x471c4000;
extern const std::uint32_t material_force_quarter_006e950c = 0x3e800000;

namespace {
float read_f32(const void *base, std::size_t offset = 0) {
  float v{};
  std::memcpy(&v, static_cast<const std::uint8_t *>(base) + offset, sizeof(v));
  return v;
}
void write_f32(void *base, std::size_t offset, float v) {
  std::memcpy(static_cast<std::uint8_t *>(base) + offset, &v, sizeof(v));
}
} // namespace

// Server 00579A20..00579C29 (matches Main 00579F10..0057A119).
long double __cdecl solve_material_force_00579a20(
    void *accumulated, void *normal_out, void *response_out,
    std::uint32_t channel, std::uint32_t kind, float load,
    const void *normal_dir, const void *response_dir, const void *force_dir,
    float normal_response, float tangent_response,
    std::uint32_t normal_force_bits, float tangent_force, float speed) {
  const float speed_sq =
      static_cast<float>(static_cast<long double>(speed) * speed);
  write_f32(normal_out, 0, 0.0f);

  float normal_force_f{};
  std::memcpy(&normal_force_f, &normal_force_bits, sizeof(normal_force_f));

  const long double ch_force =
      static_cast<long double>(model_frame_channel_00579990(channel, kind));
  const long double ch_resp =
      static_cast<long double>(model_frame_channel_005799b0(channel, kind));
  const long double normal_sum =
      ch_force * speed_sq * normal_force_f +
      ch_resp * normal_response * speed;
  const float normal_rounded = static_cast<float>(normal_sum);

  write_f32(accumulated, 0,
            static_cast<float>(normal_sum * read_f32(normal_dir, 0)));
  write_f32(accumulated, 4,
            static_cast<float>(static_cast<long double>(normal_rounded) *
                               read_f32(normal_dir, 4)));
  write_f32(accumulated, 8,
            static_cast<float>(static_cast<long double>(normal_rounded) *
                               read_f32(normal_dir, 8)));

  const long double ch_force2 =
      static_cast<long double>(model_frame_channel_00579990(channel, kind));
  const long double tangent_scale = ch_force2 * speed_sq * tangent_force;
  float tangent[3] = {
      static_cast<float>(tangent_scale * read_f32(force_dir, 0)),
      static_cast<float>(tangent_scale * read_f32(force_dir, 4)),
      static_cast<float>(tangent_scale * read_f32(force_dir, 8)),
  };

  const long double ch_resp2 =
      static_cast<long double>(model_frame_channel_005799b0(channel, kind));
  const long double damping_scale = ch_resp2 * tangent_response * speed;
  const float damping[3] = {
      static_cast<float>(damping_scale * read_f32(response_dir, 0)),
      static_cast<float>(damping_scale * read_f32(response_dir, 4)),
      static_cast<float>(damping_scale * read_f32(response_dir, 8)),
  };

  tangent[0] = static_cast<float>(static_cast<long double>(tangent[0]) +
                                  damping[0]);
  tangent[1] = static_cast<float>(static_cast<long double>(tangent[1]) +
                                  damping[1]);
  tangent[2] = static_cast<float>(static_cast<long double>(tangent[2]) +
                                  damping[2]);

  const long double mag_sq =
      static_cast<long double>(tangent[2]) * tangent[2] +
      static_cast<long double>(tangent[1]) * tangent[1] +
      static_cast<long double>(tangent[0]) * tangent[0];
  float tangent_mag =
      static_cast<float>(std::sqrt(static_cast<double>(mag_sq)));

  float limit = static_cast<float>(static_cast<long double>(normal_rounded) *
                                   load);
  if (limit < 0.0f)
    limit = -limit;
  float cap_f{};
  std::memcpy(&cap_f, &material_force_cap_006f5614, sizeof(cap_f));
  if (limit > cap_f)
    limit = cap_f;

  long double scale = 1.0L;
  if (tangent_mag > limit) {
    scale = static_cast<long double>(limit) / tangent_mag;
    tangent_mag = limit;
    tangent[0] = static_cast<float>(static_cast<long double>(tangent[0]) *
                                    scale);
    tangent[1] = static_cast<float>(static_cast<long double>(tangent[1]) *
                                    scale);
    tangent[2] = static_cast<float>(static_cast<long double>(tangent[2]) *
                                    scale);
  }

  write_f32(response_out, 0,
            static_cast<float>(scale * speed_sq * tangent_force));

  write_f32(accumulated, 0,
            static_cast<float>(
                static_cast<long double>(read_f32(accumulated, 0)) +
                tangent[0]));
  write_f32(accumulated, 4,
            static_cast<float>(
                static_cast<long double>(read_f32(accumulated, 4)) +
                tangent[1]));
  write_f32(accumulated, 8,
            static_cast<float>(
                static_cast<long double>(read_f32(accumulated, 8)) +
                tangent[2]));

  const float abs_normal =
      (normal_rounded < 0.0f) ? -normal_rounded : normal_rounded;
  return static_cast<long double>(tangent_mag) * 0.25L +
         static_cast<long double>(abs_normal);
}

} // namespace nr2003::server
