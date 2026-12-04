#pragma once
#include <cstdint>

namespace nr2003::core {
struct SessionResultRanks;
}
namespace nr2003::menus {
struct DefaultSessionResults;
}

namespace nr2003::network {
struct SessionResultTransport {
  void __thiscall update_0053b040();
  void __thiscall release_00539b70();
  void __thiscall clear_mode_flags_005397d0();
  void *__thiscall clear_context_flags_00539dd0(std::uint32_t index);
  void *__thiscall forward_clear_00539e00(std::uint32_t index);
  void *__thiscall forward_clear_00539e20(std::uint32_t index);
  void __thiscall empty_00539e10(std::uint32_t);
  void *__thiscall grid_00539d90(std::uint32_t session);
  void *__thiscall current_grid_00539db0();
  std::uint32_t __thiscall session_index_00539610();
  std::uint32_t __thiscall session_mode_00539620();
  std::int32_t __thiscall race_mode_00539630();
  std::int32_t __thiscall model_mode_00539640();
  std::int32_t __thiscall session_laps_00539650();
  // These two queries retain the native extended ST0 result.
  void __thiscall session_seconds_00539660();
  void __thiscall time_00539670();
  std::uint32_t __thiscall session_count_00539680();
  std::uint8_t *__thiscall configuration_00539690();
};
std::uint8_t *__cdecl session_completion_packet_00535840();
extern std::uint8_t session_completion_packet_00bdb270[];
struct SessionResults;
template <class Results, class Ranks> struct SessionResultMethods;
extern const SessionResultMethods<menus::DefaultSessionResults,
                                  menus::DefaultSessionResults>
    session_result_default_table_006ecbc0;
extern const SessionResultMethods<SessionResults, core::SessionResultRanks>
    session_result_concrete_table_006f77b8;
} // namespace nr2003::network
