#include "crew_texture_load.h"

#include "graphics/renderer_texture_callers.h"
#include "track_model_resource_queries.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error The crew texture loader requires x86 MS inline assembly.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
#include "core/session_model_geometry.h"
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern void *renderer_00f5d8e4;
#define CREW_STATE server_zero_state_00760000
#define CREW_RENDERER renderer_00f5d8e4
#define CREW_BIAS session_two_006e94a0
#define CREW_ZERO session_zero_006e9454
#else
#include "core/game_server_session_transition.h"
#include "menus/bff_input.h"
#include "track_coordinates.h"
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
using menus::renderer_00f5e874;
using nr::physics::track_zero_006ea454;
#define CREW_STATE main_zero_state_00761000
#define CREW_RENDERER renderer_00f5e874
#define CREW_BIAS session_packet_two_006ea4a0
#define CREW_ZERO track_zero_006ea454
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
    std::int32_t index;
    // Load the row key before IDIV reads the live count; preserve both divide
    // faults.
    __asm {
            mov eax, row
            mov eax, dword ptr [eax + 9ch]
            cdq
            idiv dword ptr [CREW_STATE + crew_count_offset]
            mov index, edx
    }
    // The signed remainder is a scaled byte address, including for negative
    // values.
    const auto entry = reinterpret_cast<std::uintptr_t>(crew_textures) +
                       static_cast<std::uintptr_t>(index) * sizeof(void *);
    if (auto *const image = *reinterpret_cast<void *const volatile *>(entry)) {
      void *view = nullptr;
      retain_source(image);

      std::uint32_t original_timestamp;
      std::uint32_t binding_timestamp;
      __asm {
                mov eax, image
                fld dword ptr [eax + 35h]
                fstp dword ptr [original_timestamp]
                mov ecx, dword ptr [CREW_RENDERER]
                mov eax, dword ptr [ecx]
                call dword ptr [eax + 0f0h]
                fsub dword ptr [CREW_BIAS]
                fst dword ptr [binding_timestamp]
                fcomp dword ptr [CREW_ZERO]
                fnstsw ax
                test ax, 4100h
                jnz timestamp_ready
                mov binding_timestamp, 0
            timestamp_ready:
                mov eax, image
                fld dword ptr [binding_timestamp]
                fstp dword ptr [eax + 35h]
      }
      const auto bound = bind_texture(image, &view, 1);
      __asm {
                mov eax, image
                fld dword ptr [original_timestamp]
                fstp dword ptr [eax + 35h]
      }
      if (bound != 0) return view;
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

#undef CREW_ZERO
#undef CREW_BIAS
#undef CREW_RENDERER
#undef CREW_STATE
}
