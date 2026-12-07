#pragma once
#include "../platform/msvc_alias.h"
#include "../physics/model_wear.h"
#include "crt_curve_math.h"
#include "game_server.h"
#include "game_server_model_prepare.h"
#include "game_server_track_frame.h"

namespace nr2003::core {
// ABI-only receivers for genuine native callees.
struct TrackInitialModel {
  std::uint32_t __thiscall reset_0052d910(std::uint32_t);
  void __thiscall smooth_0052dbb0();
};
struct TrackResetChannels {
  std::uint32_t __thiscall read_0051bde0(void *, void *);
};
struct TrackInitialController {
  void __thiscall initialize_0051a020(std::uint32_t);
};
struct TrackInitialHistory {
  void *__thiscall reset_00541600();
  void *__thiscall write_00541640(std::uint32_t, std::uint64_t, std::uint64_t,
                                  std::uint64_t);
};
struct TrackStageHistoryBuilder {
  std::int32_t __thiscall build_00541820(TrackInitialHistory *, std::int32_t,
                                        double, std::uint8_t);
};
struct TrackInitialGeometry {
  std::uint32_t __thiscall bank_0056ed60(std::uint32_t);
};
void *__cdecl build_track_reset_axes_005f5ce0(void *, void *, const void *);
void *__cdecl write_track_reset_angle_005f74a0(void *, const void *);
void *__cdecl write_track_reset_coordinates_0051e1c0(void *, std::uint32_t,
                                                     void *, void *, void *,
                                                     void *, void *, void *,
                                                     void *, void *, void *,
                                                     void *);
void __cdecl prepare_track_pose_0052c540(void *);
void __cdecl write_track_position_005f58d0(void *, const void *);
// ABI-only coordinate converter. The final two outputs reuse the caller's
// argument words.
std::uint32_t __cdecl convert_track_position_0051370a(
    void *, void *, void *, void *, void *, void *, void *, void *, void *,
    void *, void *, volatile std::uint32_t *, volatile std::uint32_t *,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl set_track_pose_005f5a40(std::uint32_t, std::uint32_t,
                                     std::uint32_t, std::uint32_t);
void *__cdecl write_track_velocity_005f59f0(void *, const void *);
std::uint32_t __cdecl set_track_velocity_005f5ac0(std::uint32_t, const void *,
                                                  const void *);
// The condition occupies a full cdecl word; only its low byte is tested.
std::uint32_t __cdecl update_pit_motion_tail_0051dd90(std::uint8_t *car,
                                                     std::uint32_t condition);
void __cdecl configure_track_controller_00401b90(void *);
void *__stdcall read_protected_words_0040e980(void *, const void *,
                                              const void *, std::uint32_t);

extern std::uint8_t track_initial_first_0074bc0c[];
extern std::uint8_t track_initial_second_0074bc10[];
extern std::uint8_t track_initial_rows_0074bb5c[];
struct TrackInitialBankDirectory {
  std::uint8_t **volatile records;
  std::uint32_t count;
  std::uint32_t selection;
};
NR_ASSERT_LAYOUT_32((sizeof(TrackInitialBankDirectory) == 12), "");
extern TrackInitialBankDirectory track_initial_banks_00734368;

namespace track_initial_detail {
template <std::uint8_t *Image, unsigned Base, unsigned... Order>
struct TrackBankPointers {
  static constexpr auto count = sizeof...(Order);
  static inline std::uint8_t *records[] = {(Image + Base + 0x90 * Order)...};
};

template <std::uint8_t *Image, unsigned Base>
using TrackBankOrder =
    TrackBankPointers<Image, Base, 7, 8, 0, 1, 2, 3, 4, 5, 6, 9, 10, 11, 12, 13,
                      14, 15, 24, 25, 16, 17, 18, 19, 20, 21, 22, 23>;
} // namespace track_initial_detail

extern const std::uint8_t track_initial_power_006ef688[];
extern const std::uint8_t track_initial_power_scale_006ea68c[];
extern const std::uint8_t track_initial_bank_scale_006f51d0[];
extern const std::uint8_t track_finish_floor_006ed020[];
} // namespace nr2003::core

namespace nr2003::server {
struct TrackInitialController {
  void __thiscall initialize_00519b30(std::uint32_t);
};
extern core::TrackInitialBankDirectory track_initial_banks_00733368;
struct TrackInitialGeometry {
  std::uint32_t __thiscall bank_0056e870(std::uint32_t);
};
struct TrackInitialHistory {
  void *__thiscall reset_00541110();
  void *__thiscall write_00541150(std::uint32_t, std::uint64_t, std::uint64_t,
                                  std::uint64_t);
};
struct TrackStageHistoryBuilder {
  std::int32_t __thiscall build_00541330(TrackInitialHistory *, std::int32_t,
                                        double, std::uint8_t);
};
std::uint32_t __cdecl update_pit_motion_tail_0051d8a0(std::uint8_t *car,
                                                     std::uint32_t condition);
} // namespace nr2003::server
