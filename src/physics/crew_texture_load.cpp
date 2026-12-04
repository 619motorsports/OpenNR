#include "crew_texture_load.h"

#include "graphics/renderer_texture_callers.h"
#include "track_model_resource_queries.h"

#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#include "core/session_model_geometry.h"
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern void *renderer_00f5d8e4;
#define CREW_STATE server_zero_state_00760000
#define CREW_RENDERER renderer_00f5d8e4
#define CREW_BIAS session_two_006e94a0
#else
#include "core/game_server_session_transition.h"
#include "menus/bff_input.h"
#include "track_coordinates.h"
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
using menus::renderer_00f5e874;
#define CREW_STATE main_zero_state_00761000
#define CREW_RENDERER renderer_00f5e874
#define CREW_BIAS session_packet_two_006ea4a0
#endif

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto *crew_textures = CREW_STATE + (0x008716f8 - 0x00760000);
enum : unsigned { crew_count_offset = 0x00875d7c - 0x00760000 };
constexpr auto bind_texture = bind_texture_image_005d34e0;
constexpr auto shared_texture = shared_track_model_resource_00525580;
constexpr auto retain_source = retain_graphics_object_005d3960;
constexpr float session_two_006e94a0 = 2.0f;
#else
constexpr auto *crew_textures = CREW_STATE + (0x00872688 - 0x00761000);
enum : unsigned { crew_count_offset = 0x00876d0c - 0x00761000 };
constexpr auto bind_texture = menus::bind_texture_image_005d39d0;
constexpr auto shared_texture =
    nr::physics::shared_track_model_resource_00525a70;
constexpr auto retain_source = menus::retain_graphics_object_005d3e50;
#endif

#pragma pack(push, 1)
struct ModelGate {
  std::uint32_t value;
};
#pragma pack(pop)
} // namespace

// Both images: 004288E0..004289A9.
__declspec(noinline) void *__cdecl
load_crew_texture_004288e0(std::uint8_t *row, std::uint8_t *model) {
  if (reinterpret_cast<const volatile ModelGate *>(model + 8)->value != 0) {
    std::int32_t key{};
    std::memcpy(&key, row + 0x9c, sizeof(key));
    const std::int32_t crew_count =
        *reinterpret_cast<const volatile std::int32_t *>(CREW_STATE +
                                                         crew_count_offset);
    const std::int32_t index = key % crew_count;
    const auto entry = reinterpret_cast<std::uintptr_t>(crew_textures) +
                       static_cast<std::uintptr_t>(index) * sizeof(void *);
    if (auto *const image = *reinterpret_cast<void *const volatile *>(entry)) {
      void *view = nullptr;
      retain_source(image);

      auto *const image_bytes = static_cast<std::uint8_t *>(image);
      float original_timestamp{};
      std::memcpy(&original_timestamp, image_bytes + 0x35,
                  sizeof(original_timestamp));

      void *const renderer = CREW_RENDERER;
      auto *const rvtbl = *reinterpret_cast<void *const *const *>(renderer);
      using QueryTime = float(__thiscall *)(void *);
      float binding_timestamp =
          reinterpret_cast<QueryTime>(rvtbl[0xf0 / 4])(renderer) - CREW_BIAS;
      if (binding_timestamp > 0.0f)
        binding_timestamp = 0.0f;
      std::memcpy(image_bytes + 0x35, &binding_timestamp,
                  sizeof(binding_timestamp));

      const auto bound = bind_texture(image, &view, 1);
      std::memcpy(image_bytes + 0x35, &original_timestamp,
                  sizeof(original_timestamp));
      if (bound != 0)
        return view;
    }
  }

  auto *const fallback = shared_texture();
  if (fallback != nullptr) {
    auto *const table = *static_cast<void **volatile *>(fallback);
    using Retain = void(__thiscall *)(void *);
    reinterpret_cast<Retain>(*static_cast<void *volatile *>(table))(fallback);
  }
  return fallback;
}

#undef CREW_BIAS
#undef CREW_RENDERER
#undef CREW_STATE
} // namespace
