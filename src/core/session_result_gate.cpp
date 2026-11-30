#include "session_result_gate.h"
#include "game_server_model_prepare.h"
#include "game_server_status_packets.h"
#include "physics/model_damage_totals.h"
#include "physics/pit_lane_query.h"
namespace nr2003::core {
// Main 0053A660 reads the pose before the second rank lookup.
std::uint32_t __thiscall SessionResultGate::pit_ready_0053a660(
    std::int32_t index) {
  auto *model = nr::physics::get_model_record_004f5970(index);
  if (!server_packet_field<void *>(model, 4))
    return 0;
  auto *preparation = reinterpret_cast<ModelPrepareInterface *>(this);
  if (preparation->rank_0053a580(index) < 0)
    return 0;

  model = nr::physics::get_model_record_004f5970(index);
  auto *pose = server_packet_field<void *>(model, 0x5ae);
  const auto rank = preparation->rank_0053a580(index);
  return static_cast<std::uint8_t>(
             nr::physics::pit_lane_map_00bdbd98.slow_entry_00536960(pose,
                                                                    rank)) != 0;
}

} // namespace nr2003::core
