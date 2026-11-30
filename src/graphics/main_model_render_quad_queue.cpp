#include "main_model_render_quad_queue.h"
#include "network/record_controller_finish.h"
#include "network/recording_lifecycle.h"

#include <cstring>

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}

#pragma runtime_checks("", off)
#pragma optimize("", off)
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
constexpr auto *quad_stage =
    server_zero_state_00760000 + (0x00e83d10 - 0x00760000);
constexpr auto *quad_tick =
    server_zero_state_00760000 + (0x00eaa23c - 0x00760000);
constexpr auto *quad_ring =
    server_zero_state_00760000 + (0x00e845f0 - 0x00760000);
#define STAGE_INITIALIZE initialize_model_render_quad_stage_005b48d0
#define STAGE_APPEND append_005b48f0
#define RING_APPEND append_005b4da0
#define ENCODE_QUAD encode_model_render_quad_005b4970
#else
namespace nr2003::network {
constexpr auto *quad_stage = model_render_quad_stage_00e84ca0;
constexpr auto *quad_tick = model_render_quad_tick_00eab1cc;
#define STAGE_INITIALIZE initialize_model_render_quad_stage_005b4dc0
#define STAGE_APPEND append_005b4de0
#define RING_APPEND append_005b5290
#define ENCODE_QUAD encode_model_render_quad_005b4e60
#endif
namespace quad_queue_detail {
static std::uintptr_t address(const void *p) {
  return reinterpret_cast<std::uintptr_t>(p);
}
static volatile std::uint32_t &word(std::uintptr_t p) {
  return *reinterpret_cast<volatile std::uint32_t *>(p);
}
static volatile std::uint16_t &half(std::uintptr_t p) {
  return *reinterpret_cast<volatile std::uint16_t *>(p);
}
static volatile std::uint8_t &byte(std::uintptr_t p) {
  return *reinterpret_cast<volatile std::uint8_t *>(p);
}

static void reset_ring(std::uintptr_t ring) {
  word(ring + 9) = 0;
  word(ring + 1) = 0;
  word(ring + 5) = 0;
  byte(ring) = 1;
}

#pragma optimize("", on)
#pragma pack(push, 1)
struct HistoryTimestamp {
  std::uint32_t tick;
};
#pragma pack(pop)
static_assert(sizeof(HistoryTimestamp) == 4 && alignof(HistoryTimestamp) == 1);

static void invalidate_history(std::uintptr_t history) {
  auto timestamp = history + 0x27;
  for (unsigned i = 0; i != 0x400; ++i, timestamp += 0x23)
    reinterpret_cast<volatile HistoryTimestamp *>(timestamp)->tick =
        0x80000000u;
}

static void reset_history(std::uintptr_t history) {
  auto *const header = reinterpret_cast<volatile std::uint32_t *>(history);
  header[0] = 0;
  header[1] = 0;
  invalidate_history(history);
}
// Main 005B58D0 / Server 005B53E0 rebuild the free list before resetting the
// queues.
template <std::uint32_t state_origin>
static void reset_track_rendering(std::uint8_t *state) {
  auto at = [state](std::uint32_t address) {
    return state + (address - state_origin);
  };
  auto *const rows = at(0x00e94e18);
  auto *const active = at(0x00ea8e28);
  std::memset(active, 0, 0x1400);
  auto &free_head = word(address(at(0x00eaa22c)));
  word(address(at(0x00eaa230))) = 0;
  free_head = 0;
  for (auto *row = rows; row != rows + 0x10000; row += 0x40) {
    word(address(row) + 0x3c) = free_head;
    free_head = address(row);
  }
  reset_ring(address(at(0x00e845f0)));

  reset_history(address(at(0x00e8c200)));

  auto *const scene = reinterpret_cast<void *>(word(address(at(0x00c711d0))));
  if (scene) {
    using Reset = void(__thiscall *)(void *);
    auto *const vtable = *reinterpret_cast<Reset **>(scene);
    vtable[0x70 / 4](scene);
  }
}
#pragma optimize("", off)
} // namespace quad_queue_detail
using namespace quad_queue_detail;

// Main 005B4DC0 / Server 005B48D0 initialize only the timestamps and count.
void __cdecl STAGE_INITIALIZE() {
  auto cursor = address(quad_stage) + 33u;
  for (unsigned remaining = 64; remaining != 0; --remaining, cursor += 35u)
    word(cursor) = 0x80000000u;
  half(address(quad_stage)) = 0;
}

#if defined(NR2003_SERVER_FOREGROUND)
// 005B48C0 and 005B4D40 are CRT initialization entries.
void __cdecl start_model_render_quad_stage_005b48c0() { STAGE_INITIALIZE(); }
void __cdecl start_model_render_quad_queue_005b4d40() {
  reset_ring(address(quad_ring));
}

// Server 005B5410 resets the ring (005B4D70) and history (005B4BD0), not the
// scene.
void __cdecl stage_provider_005b5410() {
  reset_ring(address(quad_ring));
  reset_history(
      address(server_zero_state_00760000 + (0x00e8c200 - 0x00760000)));
}
#else
void __cdecl start_model_render_quad_stage_005b4db0() {
  initialize_model_render_quad_stage_005b4dc0();
}
#endif

// Main 005B4DE0 / Server 005B48F0 reload the count after encoding.
void *__thiscall ModelRenderQuadStage::STAGE_APPEND(void *input) {
  const std::uintptr_t volatile self = address(this);
  const auto index = half(self);
  if (index >= 64)
    return nullptr;
  const auto result =
      ENCODE_QUAD(reinterpret_cast<void *>(self + 2u + index * 35u), input);
  if (static_cast<std::uint8_t>(result) == 0)
    return nullptr;
  const auto late_index = half(self);
  word(self + 33u + late_index * 35u) = word(address(quad_tick));
  half(self) = static_cast<std::uint16_t>(half(self) + 1u);
  return reinterpret_cast<void *>(self - 33u + half(self) * 35u);
}

#if !defined(NR2003_SERVER_FOREGROUND)
// NR2003.exe005B5010..005B5067. Begin's word remains pending through reserve
// and the size capture.
void __thiscall ModelRenderQuadStage::flush_005b5010() {
  const std::uintptr_t volatile self = address(this);
  std::uint32_t payload;
  std::uintptr_t allocation;
  __asm {
        push 0Eh
        call begin_controller_event_00501870
        mov edx, self
        movzx eax, word ptr [edx]
        imul eax, eax, 23h
        mov payload, eax
        add eax, 4
        push eax
        call reserve_controller_event_00501a20
        add esp, 8
        mov allocation, eax
  }
  if (allocation != 0) {
    word(allocation) = word(address(model_render_quad_tick_00eab1cc));
    auto source = self + 2u;
    auto destination = allocation + 4u;
    for (auto remaining = payload >> 2; remaining != 0;
         --remaining, source += 4u, destination += 4u)
      word(destination) = word(source);
    for (auto remaining = payload & 3u; remaining != 0;
         --remaining, ++source, ++destination)
      byte(destination) = byte(source);
  }
  half(self) = 0;
  commit_controller_event_00501a40();
}

// NR2003.exe005B5230..005B5234, the real CRT entry for the ring initializer.
void __cdecl start_model_render_quad_queue_005b5230() {
  initialize_model_render_quad_queue_005b5240();
}

// NR2003.exe005B5240..005B5249.
void __cdecl initialize_model_render_quad_queue_005b5240() {
  reinterpret_cast<ModelRenderQuadQueue *>(preparation_state_00e85580)
      ->initialize_005b5260();
}

// NR2003.exe005B5250..005B525D. Only AL is the native boolean result.
bool __thiscall ModelRenderQuadQueue::take_reset_005b5250() {
  if (byte(address(this)) != 1)
    return false;
  byte(address(this)) = 0;
  return true;
}

// NR2003.exe005B5260..005B526E. Keep the native store order.
void __thiscall ModelRenderQuadQueue::initialize_005b5260() {
  reset_ring(address(this));
}

// NR2003.exe005B5270..005B5289.
void __thiscall ModelRenderQuadQueue::clear_005b5270() {
  const auto self = address(this);
  word(self + 5u) = 0;
  word(self + 1u) = word(self + 9u);
  word(self + 1u) = word(self + 1u) & 0x3FFu;
}
#endif

// Main 005B5290 / Server 005B4DA0 copy words in order, including when buffers
// overlap.
void __thiscall ModelRenderQuadQueue::RING_APPEND(void *input) {
  const std::uintptr_t volatile self = address(this);
  auto source = address(reinterpret_cast<ModelRenderQuadStage *>(quad_stage)
                            ->STAGE_APPEND(input));
  if (source == 0)
    return;
  const auto destination = self + 13u + (word(self + 9u) & 0x3FFu) * 31u;
  auto output = destination;
  for (unsigned remaining = 7; remaining != 0;
       --remaining, source += 4u, output += 4u)
    word(output) = word(source);
  half(output) = half(source);
  byte(output + 2u) = byte(source + 2u);
  word(destination + 27u) = word(address(quad_tick));
  word(self + 5u) = word(self + 5u) + 1u;
  word(self + 9u) = word(self + 9u) + 1u;
  if (static_cast<std::int32_t>(word(self + 5u)) > 1024) {
    word(self + 5u) = 1024;
    word(self + 1u) = word(self + 9u);
    word(self + 1u) = word(self + 1u) & 0x3FFu;
  }
}

#if !defined(NR2003_SERVER_FOREGROUND)
// NR2003.exe005B5310..005B5342. The returned slot is captured before updating
// either counter.
void *__thiscall ModelRenderQuadQueue::pop_005b5310() {
  const auto self = address(this);
  if (static_cast<std::int32_t>(word(self + 5u)) <= 0)
    return nullptr;
  const auto result = self + 13u + word(self + 1u) * 31u;
  word(self + 1u) = word(self + 1u) + 1u;
  word(self + 1u) = word(self + 1u) & 0x3FFu;
  word(self + 5u) = word(self + 5u) - 1u;
  return reinterpret_cast<void *>(result);
}

// NR2003.exe005B5350..005B538E. The actual output can alias a ring word.
void *__thiscall ModelRenderQuadQueue::first_005b5350(std::uint32_t *output) {
  const auto self = address(this);
  const auto was_wrapped = static_cast<std::int32_t>(word(self + 9u)) > 1024;
  const auto current = word(self + 9u);
  if (was_wrapped) {
    const auto index = current & 0x3FFu;
    *static_cast<volatile std::uint32_t *>(output) = index;
    return reinterpret_cast<void *>(self + 13u + index * 31u);
  }
  if (static_cast<std::int32_t>(current) <= 0)
    return nullptr;
  *static_cast<volatile std::uint32_t *>(output) = 0;
  return reinterpret_cast<void *>(self + 13u);
}

// NR2003.exe005B5390..005B53DF. Read the current insertion word after
// incrementing the public index.
void *__thiscall ModelRenderQuadQueue::next_005b5390(std::uint32_t *output) {
  const auto self = address(this);
  const auto next = *static_cast<volatile std::uint32_t *>(output) + 1u;
  *static_cast<volatile std::uint32_t *>(output) = next;
  if (static_cast<std::int32_t>(word(self + 9u)) < 1024) {
    if (static_cast<std::int32_t>(next) >=
        static_cast<std::int32_t>(word(self + 9u)))
      return nullptr;
    return reinterpret_cast<void *>(self + 13u + next * 31u);
  }
  const auto wrapped = next & 0x3FFu;
  *static_cast<volatile std::uint32_t *>(output) = wrapped;
  if (wrapped == (word(self + 9u) & 0x3FFu))
    return nullptr;
  return reinterpret_cast<void *>(self + 13u + wrapped * 31u);
}

// NR2003.exe005B5920..005B5930. Increment even when recording allocation fails.
void __cdecl flush_model_render_quad_stage_005b5920() {
  reinterpret_cast<ModelRenderQuadStage *>(model_render_quad_stage_00e84ca0)
      ->flush_005b5010();
  word(address(model_render_quad_tick_00eab1cc)) =
      word(address(model_render_quad_tick_00eab1cc)) + 1u;
}
#endif
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
void __cdecl finish_track_render_state_005b53e0() {
  quad_queue_detail::reset_track_rendering<0x00760000>(
      server_zero_state_00760000);
}
} // namespace nr2003::server
#else
namespace nr2003::core {
#pragma optimize("", on)
// Main CRT row 3276: 005B5070 tail-calls the constructor at 005B5090.
void __cdecl cpp_initializer_005b5070() {
  const auto history = reinterpret_cast<std::uintptr_t>(
      network::recording_history_bank_00e8d190);
  network::quad_queue_detail::invalidate_history(history);
  network::quad_queue_detail::reset_history(history);
}
#pragma optimize("", off)

// NR2003.exe 005B5900..005B5913 resets the ring, then jumps to the history
// reset.
void __cdecl stage_provider_005b5900() {
  auto *const ring = reinterpret_cast<network::ModelRenderQuadQueue *>(
      network::preparation_state_00e85580);
  ring->initialize_005b5260();
  network::quad_queue_detail::reset_history(network::quad_queue_detail::address(
      network::recording_history_bank_00e8d190));
}

void __cdecl reset_track_scene_client_005b58d0() {
  // The Main pool and scene share the Server layout at addresses +0xF90.
  network::quad_queue_detail::reset_track_rendering<0x00761000 - 0xf90>(
      main_zero_state_00761000);
}
} // namespace nr2003::core
#endif
#pragma optimize("", on)
#pragma runtime_checks("", restore)
