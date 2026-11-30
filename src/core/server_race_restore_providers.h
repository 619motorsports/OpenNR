#pragma once

#include <cstdint>

namespace nr2003::core {
struct ProfileCar;
} // namespace nr2003::core

namespace nr2003::server {

struct ServerResults {
  void __thiscall reset_base_00539240();
  void __thiscall clear_mode_flags_005392e0();
  void __thiscall reset_clocks_005392f0();
  void __thiscall reset_0041ab20();
  void __thiscall reset_00539600();
  void __thiscall release_00539680();
  void __thiscall initialize_0041ab30();
  void __thiscall initialize_stage_005396d0();
  void __thiscall enter_finalize_00539870();
  void *__thiscall grid_005398a0(std::uint32_t);
  void *__thiscall current_grid_005398c0();
  void *__thiscall clear_context_005398e0(std::uint32_t);
  void *__thiscall forward_clear_00539910(std::uint32_t);
  void __thiscall empty_00539920(std::uint32_t);
  void *__thiscall forward_clear_00539930(std::uint32_t);
  void __thiscall update_finalize_00539940();
  void __thiscall finalize_005399e0();
  std::uint32_t __thiscall allocate_rank_00539fa0(std::uint32_t, std::uint32_t);
  std::uint8_t __thiscall valid_model_range_0053a170(std::uint32_t);
  void __thiscall import_stage_result_0053a1d0(std::uint32_t, const void *);
  void __thiscall import_overall_result_0053a210(const void *);
  void __thiscall update_0053ab50();
  void __thiscall receive_time_0053ad80(std::uint32_t index,
                                        std::uint64_t time_bits);
  std::uint32_t __thiscall session_index_00539120();
  std::uint32_t __thiscall session_mode_00539130();
  std::int32_t __thiscall race_mode_00539140();
  std::int32_t __thiscall model_mode_00539150();
  std::int32_t __thiscall session_laps_00539160();
  void __thiscall session_seconds_00539170(); // Extended result in ST0.
  void __thiscall race_clock_00539180();      // Extended result in ST0.
  std::uint32_t __thiscall session_count_00539190();
  std::uint8_t *__thiscall configuration_005391a0();
  std::uint32_t __thiscall allocate_0041ab90(std::uint32_t, std::uint32_t);
};

// Receiver view only; the weights storage is owned by the caller.
struct AuxiliarySetupWeights {
  void __thiscall initialize_004f71c0(void *model, std::uint32_t value,
                                      const char *source_04,
                                      const char *source_18);
  void __thiscall apply_profile_004f7330(const core::ProfileCar *profile);
  void __thiscall set_weight_004f7530(std::uint32_t index, std::uint32_t base,
                                      std::uint32_t alternate);
};

void __cdecl reset_race_start_0050eca0();
void __cdecl reset_race_interfaces_00538710();
void __cdecl set_race_subphase_005449b0(std::int32_t subphase);
core::ProfileCar *__cdecl series_car_by_name_0056c530(const char *name);

} // namespace nr2003::server
