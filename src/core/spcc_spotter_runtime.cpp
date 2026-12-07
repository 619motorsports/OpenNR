#include "../platform/ptr32.h"
// Recovered stock NR2003.exe SPCC (Spotter / Crew Chief) system.
//
// Stock binary evidence (NR2003.exe):
//   - Vtable 006ECEC8 / object 0x0086BE08:
//       [2]  0041AE70 -> 004502A0 (init), registers 00450370 car-reset callback
//       [3]  0041AEA0 -> 00450330 (shutdown)
//       [8]  0041AEB0 -> 004504D0 (logic tick) + 00453170/004546D0 (audio/text tick)
//                        + 0044C6C0 (cue dispatcher)
//       [11] 0041AEE0 -> 0044E6E0 (flag diff callouts on 0x0089BCC8)
//   - 15 SPCC sub-modules (table 0x007325A8) & 15 cue channels (0x00732170, stride 0x39):
//       HI LO (00447E20..00449170), FLAG (0044E6E0, 0044DFB0), PITS (0044CAE0),
//       SF CROSSING (00451B00), FUEL (00452A00), CAR DAMAGE (00447170),
//       SERVICING (00447800), INCIDENT (004494F0), LEADER/POSITION (0044A640),
//       START/PACE CAR/PACEORDER (0044EB60).
//   - Radio playback & text formatting (00453A10, 00453FD0, 004546D0, 00453230, 00453E20):
//       Uses stock clip table session_voice_definitions_0072e394 (403 primary + 10 extra
//       RADON/NOISE/RADOFF + 132 secondary car-number clips), layout_text_catalog_00f72794,
//       set_session_voice_text_004548f0, and DirectSound mixer bus 3 (Spotter/Crew Chief)
//       with audio_channel_handle_00c01504.

#include "spcc_spotter_runtime.h"

#include "game_background.h"
#include "session_voice_lifecycle.h"
#include "session_voice_load.h"
#include "../menus/audio_startup.h"
#include "../menus/menu_voice_lifecycle.h"
#include "../menus/resource_manager.h"
#include "../network/recording_result_state.h"
#include "../network/session_protected_double.h"
#include "../network/session_transition.h"
#include "../physics/pit_lane_query.h"
#include "../physics/track_frame.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwchar>

namespace nr2003::menus {
extern std::uint8_t layout_text_catalog_00f72794[];
std::uint32_t __fastcall translate_layout_text_005f9730(void *, void *,
                                                       std::uint32_t,
                                                       std::uint16_t *,
                                                       std::uint32_t);
} // namespace nr2003::menus

namespace nr2003::network {
std::int32_t __cdecl task_rate_005f7c50();
std::int32_t __cdecl background_count_005f7cb0();
std::int32_t __cdecl selected_session_kind_00567280();
} // namespace nr2003::network

namespace nr2003::core {
extern unsigned char main_zero_state_00761000[0x84f000];
extern std::uint8_t track_notify_rows_00749378[];
extern std::uint8_t track_frame_row_00b8faa0[];
std::int32_t __cdecl selected_server_model_0055ab00();
std::uint8_t *__cdecl server_model_interface_00562f70(std::uint32_t);
std::int32_t __cdecl game_background_request_0055a5c0();
} // namespace nr2003::core

namespace nr2003::core {
namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Index = std::int32_t;

template <class T> inline T rd(const void *base, std::size_t off) {
  T v{};
  std::memcpy(&v, static_cast<const Byte *>(base) + off, sizeof(T));
  return v;
}

template <class T> inline void wr(void *base, std::size_t off, T v) {
  std::memcpy(static_cast<Byte *>(base) + off, &v, sizeof(T));
}

inline Byte *main_zero(Word va) {
  return main_zero_state_00761000 + (va - 0x00761000u);
}

inline float wrap_track_delta(float delta, float track_len) {
  if (track_len <= 1.0f)
    return delta;
  const float half = track_len * 0.5f;
  while (delta > half)
    delta -= track_len;
  while (delta < -half)
    delta += track_len;
  return delta;
}

inline float forward_track_dist(float from_s, float to_s, float track_len) {
  if (track_len <= 1.0f)
    return 0.0f;
  float d = to_s - from_s;
  while (d < 0.0f)
    d += track_len;
  while (d >= track_len)
    d -= track_len;
  return d;
}

// Stock clip IDs from session_voice_definitions_0072e394 (0..402) and
// session_voice_extra_names_00732ab8 (403..412).
namespace clip {
enum : Index {
  kCantClr = 0x000,
  kClrYello = 0x001,
  kPitClose = 0x002,
  kPitOpen = 0x003,
  kPitWait = 0x004,
  kEndLine = 0x008,
  k1ToGreen = 0x00c,
  kGoGreen = 0x00d,
  kBlackFlg = 0x00e,
  kCutCrs = 0x00f,
  kDqIgnBlk = 0x013,
  kDqReckDr = 0x014,
  kDqCutCrs = 0x015,
  kDqPitSpd = 0x016,
  kEnterPit = 0x017,
  kPitExit = 0x018,
  kGreen = 0x01a,
  kGreen3 = 0x01b,
  kNoGreen = 0x01c,
  kPassInsd = 0x01d,
  kPassLedr = 0x01e,
  kPassPace = 0x01f,
  kRaceLine = 0x020,
  kReckless = 0x021,
  kStopNGo = 0x023,
  k15Sec = 0x024,
  k30Sec = 0x025,
  kUSped = 0x029,
  kUSped2 = 0x02a,
  kDrvThru = 0x02b,
  kDebris = 0x02c,
  kYelOut = 0x02d,
  kSingFile = 0x040,
  kBlewEng = 0x041,
  kBlowTire = 0x042,
  kBreak1 = 0x043,
  kBreak2 = 0x044,
  kDamRR = 0x045,
  kDamFnt = 0x046,
  kDamLF = 0x047,
  kDamLR = 0x048,
  kDamRear = 0x049,
  kDamRF = 0x04a,
  kExplTire = 0x04b,
  kFluid2 = 0x04c,
  kLostMotr = 0x04d,
  kSmoking = 0x04f,
  kTireDown = 0x051,
  kWheelDam = 0x053,
  kFuelOut = 0x054,
  kFuelLo = 0x055,
  kFuelLowRace1 = 0x056,
  kFuelLowRace2 = 0x057,
  kFuelLowRace3 = 0x058,
  k3WideMid = 0x05c,
  k3WideLow = 0x05d,
  k3WideHi = 0x05e,
  k3WideLeft = 0x05f,
  k3WideRight = 0x060,
  kOutside = 0x061,
  kOutside2 = 0x062,
  kInside = 0x063,
  kInside2 = 0x064,
  kClear = 0x065,
  kClrArnd = 0x066,
  kClearOut = 0x067,
  kClearIn = 0x068,
  kLeft = 0x069,
  kLeft2 = 0x06a,
  kRight = 0x06b,
  kRight2 = 0x06c,
  kClearLt = 0x06d,
  kClearRt = 0x06e,
  kHoldLine = 0x06f,
  kKeepHigh = 0x070,
  kKeepLow = 0x071,
  kKeepLeft = 0x072,
  kKeepRt = 0x073,
  kStayHigh = 0x074,
  kStayLow = 0x075,
  kStayLeft = 0x076,
  kStayRt = 0x077,
  kStillThr = 0x078,
  kSpin = 0x07e,
  kSpinFnt = 0x07f,
  kTrouble = 0x080,
  kUAllRght = 0x081,
  kWreck = 0x082,
  kCarStop = 0x097,
  kGoHi = 0x09c,
  kGoLo = 0x09d,
  kGoLt = 0x09e,
  kGoRt = 0x09f,
  kSlowCar = 0x0a7,
  kPaceIn = 0x0ac,
  kBkIn1st = 0x0ae,
  kGoodJob = 0x0b3,
  kIn1st = 0x0b4,
  kTop10 = 0x0b9,
  kTop20 = 0x0ba,
  kUrLead = 0x0bb,
  k2FarLeft = 0x0bc,
  k2FarRt = 0x0bd,
  k2FarUp = 0x0c0,
  k2FarBack = 0x0c1,
  kTkAWhile = 0x0c3,
  kClearPit = 0x0c4,
  kGo6 = 0x0c7,
  kGo3 = 0x0c8,
  kKeepOn = 0x0c9,
  kWatchNow = 0x0d4,
  kMerge = 0x0d6,
  kDontMerge = 0x0d7,
  kCantFix = 0x0d8,
  k10ToGo = 0x0d9,
  k1ToGo = 0x0da,
  k1ToWin = 0x0db,
  k20ToGo = 0x0dc,
  k2ToGo = 0x0dd,
  k5ToGo = 0x0de,
  kCheckFlg = 0x0e0,
  kEndPract = 0x0e1,
  kEndWarm = 0x0e2,
  kEndRace = 0x0e3,
  kGreatJob = 0x0e6,
  kHalfway = 0x0e7,
  kItsOver = 0x0e8,
  kNewRecrd = 0x0ea,
  kNextTime = 0x0eb,
  kQualStrt = 0x0ee,
  kUWon = 0x0f1,
  kUnderCaut = 0x102,
  kCatchUpPace = 0x104,
  kMinute = 0x150,
  kPoint = 0x151,
  kEven = 0x152,
  kN0 = 0x153,
  kN20 = 0x167,
  kN2000 = 0x16f,
  kLimit35 = 0x17c,
  kKeepUndr = 0x18c,
  kLapTimePseudo = 0x191,
  kSpeedPseudo = 0x192,
  kRadOn1 = 0x193,
  kRadOff1 = 0x199,
  kSecondaryBase = 0x5f5,
};
} // namespace clip

// Stock cue channels (0x00732170, 15 channels 0..14).
constexpr int kNumChannels = 15;
constexpr Word kChannelMasks[kNumChannels] = {
    0x00000000u, 0x00000001u, 0x00000002u, 0x00000004u, 0x00000100u,
    0x00000008u, 0x00000010u, 0x00000020u, 0x00000040u, 0x00000080u,
    0x00000200u, 0x00000400u, 0x00000800u, 0x00001000u, 0x00002000u,
};

constexpr int kChannelQueueCap = 8;

struct CueEntry {
  Index priority = -1;
  Index clips[6] = {-1, -1, -1, -1, -1, -1};
  double enqueue_time = 0.0;
  std::uint64_t seq = 0;
};

struct CueChannel {
  CueEntry queue[kChannelQueueCap]{};
  Index head = 0;
  Index count = 0;
  bool busy_hold = false;

  bool empty() const { return count <= 0; }
  void clear() {
    head = 0;
    count = 0;
    busy_hold = false;
  }
  const CueEntry &front() const { return queue[head]; }
  CueEntry &front() { return queue[head]; }
  const CueEntry &back() const {
    return queue[(head + count - 1) % kChannelQueueCap];
  }
  void pop_front() {
    if (count <= 0)
      return;
    head = (head + 1) % kChannelQueueCap;
    --count;
  }
  void push_back(const CueEntry &entry) {
    if (count >= kChannelQueueCap) {
      pop_front();
    }
    queue[(head + count) % kChannelQueueCap] = entry;
    ++count;
  }
  void replace_all(const CueEntry &entry) {
    head = 0;
    count = 1;
    queue[0] = entry;
  }
};

// Audio/text playback runtime state (mirrors 0x0089E458..0x008A3970).
struct RadioPlayer {
  std::atomic<bool> playing{false};
  std::atomic<bool> clip_in_flight{false};
  std::atomic<bool> sequence_done_pending{false};
  std::atomic<Index> current_clip_idx{-1};
  Index playlist[32]{};
  Index playlist_count = 0;
  Index text_timer_ticks = 0;
  bool text_active = false;
  bool voice_active_for_cue = false;
  bool radio_open = false;
  bool speech_played_since_open = false;
  bool current_is_click = false;
  Index next_dispatch_tick = 0;
  std::uint32_t play_gen = 0;
  std::atomic<std::uint32_t> active_gen{0};
};

// HI LO spotter state (mirrors 0x0089BF18 / 00447E20..00449170).
enum HiLoState : Index {
  kHiLoNone = 0,
  kHiLoClear = 1,
  kHiLoInside = 2,
  kHiLoOutside = 3,
  kHiLo3WideMid = 4,
  kHiLo3WideTop = 5,
  kHiLo3WideBot = 6,
};

struct HiLoModule {
  HiLoState state = kHiLoClear;
  Index speed_tier = 0; // 0, 1, or 2 (used to select longitudinal window)
  double last_callout_time = -10.0;
  double state_enter_time = 0.0;
  bool initialized = false;
};

// FLAG module state (mirrors 0x0089BCC8 / 0044E6E0, 0044DFB0).
struct FlagModule {
  bool first_green = true;
  bool under_yellow = false;
  bool one_to_green_called = false;
  bool white_called = false;
  bool checkered_called = false;
  std::uint16_t last_flags = 0;
  bool flags_valid = false;
  Word last_bf_reason = 0;
  Word last_bf_penalty = 0;
  double last_green_time = -10.0;
};

// PITS & SERVICING module state (mirrors 0x00898F08 / 0044CAE0 & 0x0089D068).
struct PitsModule {
  bool prev_pit_open = false;
  bool pit_open_valid = false;
  bool prev_in_pit = false;
  bool was_in_pit_for_exit = false;  // stock [esi+0x1b]
  bool prev_not_approaching = true;  // stock [esi+0x74]
  bool prev_in_pit_stall = false;    // stock [esi+0x75]
  bool limit_called_this_visit = false;
  bool speeding_warned_this_visit = false; // stock [esi+0x54]
  bool exit_called_this_visit = false;
  Index merge_state = 0;             // stock [esi+0x68] (0..9)
  double merge_timer = -1.0;         // stock [esi+0x6c]
  double pit_enter_grace_time = 0.0; // stock [esi+0x1d]
  double last_pit_callout_time = -10.0;
};

// SF CROSSING & FUEL module state (mirrors 0x0089BE90 & 0x008989A0).
struct SfFuelModule {
  Index last_lap_count = -1;
  float prev_s = -1.0f;
  double last_lap_time_sec = 0.0;
  double best_lap_time_sec = 0.0;
  bool halfway_called = false;
  bool togo20_called = false;
  bool togo10_called = false;
  bool togo5_called = false;
  bool togo2_called = false;
  bool togo1_called = false;
  bool fuel_low_called = false;
  bool fuel_out_called = false;
  float last_fuel = -1.0f;
};

// CAR DAMAGE module state (mirrors 0x0089BF70 / 00447170..004478AB).
struct DamagePendingSlot {
  Index clip_a = -1;
  Index clip_b = -1;
  double ready_time = 0.0;
};

struct DamageModule {
  Byte prev_pkt[0x68]{};           // +0x19: snapshot of player_car + 0x1493 (0x1a dwords)
  bool initialized = false;
  bool engine_blown = false;       // +0x81: latched when (pkt[0x0c] & 0x3f) == 0x3f
  DamagePendingSlot slots[6]{};    // +0x82..+0xe1: 0=engine, 1=body, 2=wheel, 3=tire, 4=fluid, 5=smoke
  double next_callout_time = -5.0; // +0xe2: next allowed callout sim_time
  bool can_ask_uallrght = true;    // +0xea: eligible to ask "You all right?"
  bool pending_uallrght = false;   // +0xeb: waiting to play kUAllRght (0x81)
  double last_not_facing_fwd_time = -3.0; // +0xec: last time car was not facing forward
};

// POSITION & LEADER module state (mirrors 0x008989D4 / 0x0089BEE8).
struct PositionModule {
  Index last_rank = -1;
  double last_pos_callout_time = -10.0;
};

// INCIDENT module state (mirrors 0x0089D270 / 004494F0).
struct IncidentModule {
  double last_incident_callout_time = -10.0;
};

// Overall SPCC manager runtime state.
struct SpccRuntime {
  bool initialized = false;
  Index session_kind = 0;
  bool is_road_course = false;
  bool car_facing_forward = true;
  bool spin_timer_started = false;
  double spin_start_time = 0.0;
  double sim_time = 0.0;
  double session_start_time = 0.0;
  Word topic_mask = 0;

  CueChannel channels[kNumChannels]{};
  std::uint64_t next_cue_seq = 1;
  bool clip_played_once[403]{};
  RadioPlayer radio{};

  HiLoModule hilo{};
  FlagModule flag{};
  PitsModule pits{};
  SfFuelModule sf_fuel{};
  DamageModule damage{};
  PositionModule pos{};
  IncidentModule incident{};
};

SpccRuntime g_spcc{};

// ---------------------------------------------------------------------------
// Stock priority comparison (00450160 / 00450180)
// Lower numeric priority wins; -1 means empty/none.
// ---------------------------------------------------------------------------
bool priority_better_00450160(Index lhs, Index rhs) {
  if (lhs == -1)
    return false;
  if (rhs == -1)
    return true;
  return lhs < rhs;
}

SessionVoiceRecord *primary_voice_records() {
  return reinterpret_cast<SessionVoiceRecord *>(session_voice_storage_0089e474 +
                                                12);
}

SessionVoiceRecord *resolve_voice_record(Index clip_id) {
  if (clip_id >= 0 && clip_id <= 0x19c)
    return primary_voice_records() + clip_id;
  if (clip_id >= clip::kSecondaryBase &&
      clip_id < clip::kSecondaryBase + 132) {
    return session_voice_secondary_008a1e58 + (clip_id - clip::kSecondaryBase);
  }
  return nullptr;
}

const char *resolve_voice_filename(Index clip_id) {
  if (clip_id >= 0 && clip_id < 413)
    return session_voice_name_004534b0(clip_id);
  if (clip_id >= clip::kSecondaryBase &&
      clip_id < clip::kSecondaryBase + 132) {
    return session_voice_secondary_names_00733148[clip_id -
                                                  clip::kSecondaryBase];
  }
  return session_voice_default_name_007335a4;
}

void clear_voice_resource_flag(void *resource) {
  if (!resource)
    return;
  auto *data = *reinterpret_cast<void *volatile *>(
      static_cast<Byte *>(resource) + 12);
  if (data != nullptr) {
    *reinterpret_cast<volatile Byte *>(static_cast<Byte *>(data) + 45) = 0;
  }
}

bool is_radio_click_clip(Index clip_id) {
  return (clip_id >= clip::kRadOn1 && clip_id <= clip::kRadOn1 + 3) ||
         (clip_id >= clip::kRadOff1 && clip_id <= clip::kRadOff1 + 3);
}

bool is_valid_speech_clip_id(Index clip_id) {
  if (clip_id >= 0 && clip_id < 403 &&
      clip_id != clip::kLapTimePseudo && clip_id != clip::kSpeedPseudo) {
    return true;
  }
  if (clip_id >= clip::kSecondaryBase &&
      clip_id < clip::kSecondaryBase + 132) {
    return true;
  }
  return false;
}

bool resource_has_valid_source(const void *res) {
  if (!res)
    return false;
  const auto source = *reinterpret_cast<const std::uint32_t *>(
      static_cast<const Byte *>(res) + 0x0cu);
  return source != 0u;
}

void *ensure_voice_resource(Index clip_id) {
  auto *rec = resolve_voice_record(clip_id);
  if (!rec)
    return nullptr;

  const bool is_primary_speech = (clip_id >= 0 && clip_id < 403);
  if (rec->resource != nullptr) {
    // In load_session_voice_primary_004533f0(), missing WAVs fall back to
    // NOISE1.WAV and set rec->state = 0 (all valid primary speech clips have
    // a non-zero message_id in rec->state). Never treat NOISE1.WAV fallback as
    // a valid speech clip.
    if (is_primary_speech && rec->state == 0u)
      return nullptr;
    return resource_has_valid_source(rec->resource) ? rec->resource : nullptr;
  }

  auto *rm = menus::resource_manager_00611db0();
  if (!rm)
    return nullptr;

  const char *name = resolve_voice_filename(clip_id);
  if (!name || !name[0])
    return nullptr;

  // Never substitute NOISE1.WAV for a missing speech or click clip; returning
  // nullptr allows the caller to skip unplayable clips rather than playing
  // stray radio clicks or static bursts.
  void *res = rm->load_00612160("sound/spcc", name);
  if (!res || !resource_has_valid_source(res))
    return nullptr;

  clear_voice_resource_flag(res);
  rec->resource = res;
  if (is_primary_speech) {
    rec->state = session_voice_state_004534f0(clip_id);
  }
  return res;
}

// ---------------------------------------------------------------------------
// Stock 00453230: expand milliseconds into spoken lap-time clip IDs.
// ---------------------------------------------------------------------------
void expand_lap_time_clips_00453230(Index millis, Index *out, Index &count,
                                    Index max_count) {
  if (millis < 0)
    millis = 0;
  Index minutes = millis / 60000;
  Index rem = millis % 60000;
  Index seconds = rem / 1000;
  Index hundredths = (rem % 1000) / 10;

  auto push_clip = [&](Index c) {
    if (count < max_count)
      out[count++] = c;
  };

  if (minutes > 9)
    minutes = 9;
  if (minutes > 0) {
    push_clip(clip::kN0 + minutes);
    if (seconds < 10)
      push_clip(clip::kN0);
  }

  if (seconds == 0) {
    push_clip(clip::kN0);
  } else if (seconds < 20) {
    push_clip(clip::kN0 + seconds);
  } else {
    Index tens = seconds / 10;
    Index ones = seconds % 10;
    push_clip(clip::kN20 + (tens - 2));
    if (ones > 0)
      push_clip(clip::kN0 + ones);
  }

  if (hundredths == 0) {
    push_clip(clip::kEven);
  } else {
    push_clip(clip::kPoint);
    Index t = hundredths / 10;
    Index h = hundredths % 10;
    push_clip(clip::kN0 + t);
    if (h > 0)
      push_clip(clip::kN0 + h);
  }
}

// ---------------------------------------------------------------------------
// Stock 00453FD0: format wide radio text from clip IDs via layout text catalog.
// ---------------------------------------------------------------------------
void format_radio_text_00453fd0(wchar_t *out, std::size_t out_cap,
                                const Index *clips, Index num_clips) {
  if (!out || out_cap == 0)
    return;
  out[0] = L'\0';
  std::size_t len = 0;

  auto append_w = [&](const wchar_t *s) {
    if (!s || !s[0])
      return;
    while (*s && len + 1 < out_cap) {
      out[len++] = *s++;
    }
    out[len] = L'\0';
  };

  wchar_t tmp[128]{};
  for (Index i = 0; i < num_clips; ++i) {
    const Index id = clips[i];
    if (id < 0)
      continue;

    if (id == clip::kLapTimePseudo && i + 1 < num_clips) {
      const Index ms = clips[++i];
      tmp[0] = L'\0';
      if (menus::translate_layout_text_005f9730(
              menus::layout_text_catalog_00f72794, nullptr, 0x2930u,
              reinterpret_cast<std::uint16_t *>(tmp), 128u)) {
        append_w(tmp);
      } else {
        append_w(L"Last lap: ");
      }
      const Index mins = ms / 60000;
      const Index secs = (ms % 60000) / 1000;
      const Index frac = ms % 1000;
      wchar_t num[32]{};
      if (mins > 0)
        std::swprintf(num, 32, L"%d:%02d.%03d ", mins, secs, frac);
      else
        std::swprintf(num, 32, L"%d.%03d ", secs, frac);
      append_w(num);
      continue;
    }

    if (id == clip::kSpeedPseudo && i + 1 < num_clips) {
      const Index ms = clips[++i];
      tmp[0] = L'\0';
      if (menus::translate_layout_text_005f9730(
              menus::layout_text_catalog_00f72794, nullptr, 0x2931u,
              reinterpret_cast<std::uint16_t *>(tmp), 128u)) {
        append_w(tmp);
      }
      wchar_t num[32]{};
      std::swprintf(num, 32, L"%.2f ", static_cast<double>(ms) * 0.001);
      append_w(num);
      continue;
    }

    if (id >= 0 && id < 403) {
      const Word msg_id = session_voice_state_004534f0(id);
      if (msg_id != 0) {
        tmp[0] = L'\0';
        if (menus::translate_layout_text_005f9730(
                menus::layout_text_catalog_00f72794, nullptr, msg_id,
                reinterpret_cast<std::uint16_t *>(tmp), 128u) &&
            tmp[0] != L'\0') {
          append_w(tmp);
          append_w(L" ");
        }
      }
    }
  }

  // Trim trailing space.
  while (len > 0 && out[len - 1] == L' ') {
    out[--len] = L'\0';
  }
}

// ---------------------------------------------------------------------------
// Stock 0044C640: cue finished callback -> set inter-cue random cooldown.
// ---------------------------------------------------------------------------
void on_cue_sequence_finished_0044c640() {
  auto &r = g_spcc.radio;
  const Index now_tick = network::background_count_005f7cb0();
  if (r.current_is_click) {
    r.current_is_click = false;
    r.next_dispatch_tick = now_tick;
  } else {
    const Index rate = std::max<Index>(1, network::task_rate_005f7c50());
    // Stock 0044C66E..0044C6A6: (rand() % 3) * rate + (2 * rate) / 3
    const Index delay = (std::rand() % 3) * rate + (2 * rate) / 3;
    r.next_dispatch_tick = now_tick + delay;
  }
}

// DirectSound voice completion callback (runs on audio mixer thread!).
// Encodes (gen << 1) | is_last_clip in user pointer.
void __cdecl on_spcc_voice_done(void *user) {
  const auto packed = reinterpret_cast<std::uintptr_t>(user);
  const auto gen = static_cast<std::uint32_t>(packed >> 1);
  const bool is_last = (packed & 1u) != 0u;

  if (gen != g_spcc.radio.active_gen.load(std::memory_order_acquire))
    return;

  g_spcc.radio.clip_in_flight.store(false, std::memory_order_release);
  if (is_last) {
    g_spcc.radio.playing.store(false, std::memory_order_release);
    g_spcc.radio.current_clip_idx.store(-1, std::memory_order_release);
    g_spcc.radio.sequence_done_pending.store(true, std::memory_order_release);
  } else {
    g_spcc.radio.current_clip_idx.fetch_add(1, std::memory_order_acq_rel);
  }
}

// Launch one WAV clip on DirectSound bus 3 (Spotter / Crew Chief).
// Mirrors stock 00557480 -> 004ED0D0.
bool play_single_clip_voice(Index clip_id, bool is_last) {
  void *res = ensure_voice_resource(clip_id);
  if (!res)
    return false;

  const auto source = *reinterpret_cast<const std::uint32_t *>(
      static_cast<const Byte *>(res) + 0x0cu);
  if (source == 0u)
    return false;

  void *holder = nullptr;
  const std::uint32_t gen =
      g_spcc.radio.active_gen.load(std::memory_order_acquire);
  const std::uintptr_t packed =
      (static_cast<std::uintptr_t>(gen) << 1) | (is_last ? 1u : 0u);

  menus::create_menu_voice_holder_004ed0d0(
      &holder, nullptr, source, 0u /*pos*/, 1u /*group*/, 0u /*flags*/,
      0x3f800000u /*gain 1.0f*/, 3u /*bus=Spotter*/, 0u /*looping*/,
      nr::platform::ptr_to_u32(&on_spcc_voice_done),
      static_cast<std::uint32_t>(packed), 0u /*active*/);

  if (holder == nullptr)
    return false;

  // Bind to stock spotter voice channel handle (00C01504), matching 00557502.
  wr<std::int32_t>(holder, 0x34u, 0);
  wr<std::int32_t>(holder, 0x38u, menus::audio_channel_handle_00c01504);

  network::release_session_object_holder_004ed160(&holder);
  return true;
}

// Expand input clips and filter to only valid, loadable speech WAV clips.
// Returns the number of playable speech clips written to out_playlist.
Index build_validated_speech_playlist(const Index *in_clips, Index num_clips,
                                      Index *out_playlist, Index max_count) {
  Index raw[32]{};
  Index raw_count = 0;
  for (Index i = 0; i < num_clips && raw_count < 32; ++i) {
    const Index c = in_clips[i];
    if (c < 0)
      break;
    if (c == clip::kLapTimePseudo || c == clip::kSpeedPseudo) {
      if (i + 1 < num_clips && in_clips[i + 1] >= 0) {
        expand_lap_time_clips_00453230(in_clips[++i], raw, raw_count, 32);
      }
      continue;
    }
    raw[raw_count++] = c;
  }

  Index out_count = 0;
  for (Index i = 0; i < raw_count && out_count < max_count; ++i) {
    const Index c = raw[i];
    if (!is_valid_speech_clip_id(c))
      continue;
    if (ensure_voice_resource(c) == nullptr)
      continue;
    out_playlist[out_count++] = c;
  }
  return out_count;
}

// ---------------------------------------------------------------------------
// Stock 00453A10: start playing a cue (build playlist, format text, kick audio).
// ---------------------------------------------------------------------------
void start_radio_playback_00453a10(const Index *in_clips, Index num_clips,
                                   bool is_click) {
  if (session_voice_active_0089e46c == 0)
    return;
  auto &r = g_spcc.radio;
  if (r.playing.load(std::memory_order_acquire))
    return;

  const bool text_enabled = menus::audio_flag_0089e458 != 0;
  const bool voice_enabled = menus::audio_flag_008a1a44 != 0;

  // Radio clicks (RADON / RADOFF) have no text; skip if voice is off or WAV missing.
  if (is_click) {
    if (!voice_enabled || num_clips <= 0 || !is_radio_click_clip(in_clips[0]) ||
        ensure_voice_resource(in_clips[0]) == nullptr) {
      r.current_is_click = true;
      on_cue_sequence_finished_0044c640();
      return;
    }
    r.playlist[0] = in_clips[0];
    r.playlist_count = 1;
  } else {
    r.playlist_count =
        voice_enabled
            ? build_validated_speech_playlist(in_clips, num_clips, r.playlist, 32)
            : 0;
  }

  r.current_is_click = is_click;
  r.voice_active_for_cue = voice_enabled && (r.playlist_count > 0);
  r.text_active = false;
  r.text_timer_ticks = 0;
  r.sequence_done_pending.store(false, std::memory_order_release);

  // Format and publish radio text if enabled (00453BBB..00453C1E).
  if (text_enabled && !is_click) {
    wchar_t text_buf[512]{};
    format_radio_text_00453fd0(text_buf, 512, in_clips, num_clips);
    if (text_buf[0] != L'\0') {
      set_session_voice_text_004548f0(text_buf);
      const Index rate = std::max<Index>(1, network::task_rate_005f7c50());
      const auto wlen = static_cast<Index>(std::wcslen(text_buf));
      r.text_timer_ticks = (wlen + rate) * 2;
      r.text_active = true;
    } else {
      set_session_voice_text_004548f0(nullptr);
    }
  } else if (!is_click) {
    set_session_voice_text_004548f0(nullptr);
  }

  if (!r.voice_active_for_cue && !r.text_active) {
    on_cue_sequence_finished_0044c640();
    return;
  }

  // Advance generation so stale mixer callbacks from a previous cue are ignored.
  const std::uint32_t gen = ++r.play_gen;
  r.active_gen.store(gen, std::memory_order_release);
  r.playing.store(true, std::memory_order_release);

  if (r.voice_active_for_cue) {
    r.current_clip_idx.store(0, std::memory_order_release);
    r.clip_in_flight.store(false, std::memory_order_release);
  }
}

// ---------------------------------------------------------------------------
// Stock 00451020: weighted random enqueue among up to 3 clip variants.
// ---------------------------------------------------------------------------
void enqueue_weighted_00451020(Index channel, Index clip_a, Index w_a,
                               Index clip_b, Index w_b, Index clip_c = -1,
                               Index w_c = 0) {
  const Index total = w_a + w_b + w_c;
  if (total <= 0)
    return;
  const Index roll = std::rand() % total;
  Index chosen = clip_a;
  if (roll < w_a) {
    chosen = clip_a;
  } else if (roll < w_a + w_b) {
    chosen = clip_b;
  } else if (clip_c >= 0) {
    chosen = clip_c;
  }
  spcc_enqueue_cue_00450ec0(channel, chosen);
}

// ---------------------------------------------------------------------------
// Helper: query player car and check if moving forward (004503D0).
// ---------------------------------------------------------------------------
Byte *get_player_car() {
  const Index slot = selected_server_model_0055ab00();
  if (slot < 0 || slot >= 48)
    return nullptr;
  return server_model_interface_00562f70(static_cast<Word>(slot));
}

bool is_car_in_pit(const Byte *car) {
  if (!car)
    return false;
  const auto *phys = rd<const void *>(car, 0x5aeu);
  if (!phys)
    return false;
  return nr::physics::pit_lane_map_00bdbd98.find_directional_segment_005365c0(
             phys, nullptr) != 0;
}

float car_speed_sq(const Byte *phys) {
  const float vx = rd<float>(phys, 0x0cu);
  const float vy = rd<float>(phys, 0x10u);
  const float vz = rd<float>(phys, 0x14u);
  return vx * vx + vy * vy + vz * vz;
}

void update_facing_forward_004503d0(const Byte *player_car) {
  if (!player_car) {
    g_spcc.car_facing_forward = true;
    return;
  }
  const auto *phys = rd<const Byte *>(player_car, 0x5aeu);
  if (!phys) {
    g_spcc.car_facing_forward = true;
    return;
  }
  const float vx = rd<float>(phys, 0x0cu);
  const float vy = rd<float>(phys, 0x10u);
  const float vz = rd<float>(phys, 0x14u);
  const float spd_sq = vx * vx + vy * vy + vz * vz;
  if (spd_sq > 1.0f) {
    const float fx = rd<float>(phys, 0x58u);
    const float fy = rd<float>(phys, 0x64u);
    const float fz = rd<float>(phys, 0x70u);
    const float cos_val = (vx * fx + vy * fy + vz * fz) / std::sqrt(spd_sq);
    // Stock 00450452: cos threshold 0.5f (0x006ea44c).
    if (cos_val < 0.5f) {
      g_spcc.car_facing_forward = false;
      g_spcc.spin_timer_started = false;
      return;
    }
  }
  if (!g_spcc.car_facing_forward) {
    if (!g_spcc.spin_timer_started) {
      g_spcc.spin_start_time = g_spcc.sim_time;
      g_spcc.spin_timer_started = true;
    } else if (g_spcc.sim_time - g_spcc.spin_start_time >= 5.0) {
      g_spcc.car_facing_forward = true;
    }
  }
}

// ---------------------------------------------------------------------------
// Sub-module 1: HI LO (Car-alongside / 3-wide / inside / outside / clear)
// Stock NR2003.exe 00447E20..00449170
// ---------------------------------------------------------------------------
void tick_hilo_00448640(const Byte *player_car, float track_len) {
  auto &hl = g_spcc.hilo;
  if (!player_car)
    return;
  const auto *my_phys = rd<const Byte *>(player_car, 0x5aeu);
  if (!my_phys)
    return;

  // Suppress during pit road, spinning, or very low speed.
  if (is_car_in_pit(player_car) || !g_spcc.car_facing_forward) {
    hl.state = kHiLoClear;
    return;
  }
  const float my_spd_sq = car_speed_sq(my_phys);
  // Stock 006EF674: min_speed_sq = 19.953018f (~10 mph).
  if (my_spd_sq < 19.953018f) {
    hl.state = kHiLoClear;
    return;
  }

  const float my_s = rd<float>(my_phys, 0x3cu);
  const float my_d = rd<float>(my_phys, 0x40u);
  const float my_v = rd<float>(my_phys, 0x44u);
  const Index my_slot = rd<Index>(player_car, 0x5b2u);

  // Stock 0072E32C: longitudinal overlap distance by speed tier (half/full car).
  static constexpr float kLongDist[3] = {2.513f, 5.025f, 5.025f};
  // Stock 0072E344: max speed diff by chatter level (0=Low, 1=Med, 2=High).
  static constexpr float kSpeedDiffMax[3] = {5.36f, 8.934f, 12.507f};
  // Stock 006EF678: lateral margin = 1.9035m.
  constexpr float kLatMargin = 1.9035f;

  const Index chatter =
      std::clamp<Index>(menus::audio_selection_007325a4, 0, 2);
  const float max_long = kLongDist[std::clamp<Index>(hl.speed_tier, 0, 2)];
  const float max_vdiff = kSpeedDiffMax[chatter];

  float in_d[3]{};
  float out_d[3]{};
  Index in_count = 0;
  Index out_count = 0;

  for (Word slot = 0; slot < 48u; ++slot) {
    if (static_cast<Index>(slot) == my_slot)
      continue;
    const Byte *other = server_model_interface_00562f70(slot);
    if (!other)
      continue;
    if (rd<Word>(other, 4u) == 0u)
      continue;
    // Skip pace car (car+0x596 == 0).
    if (rd<Word>(other, 0x596u) == 0u)
      continue;
    const auto *op = rd<const Byte *>(other, 0x5aeu);
    if (!op)
      continue;
    if (car_speed_sq(op) < 19.953018f)
      continue;
    if (is_car_in_pit(other))
      continue;

    const float ds =
        std::fabs(wrap_track_delta(rd<float>(op, 0x3cu) - my_s, track_len));
    if (ds > max_long)
      continue;

    const float dv = std::fabs(my_v - rd<float>(op, 0x44u));
    if (dv > max_vdiff)
      continue;

    const float od = rd<float>(op, 0x40u);
    // Lateral convention in NR2003: positive d is left/inside on ovals.
    if (od >= my_d + kLatMargin && in_count < 3) {
      in_d[in_count++] = od;
    } else if (od <= my_d - kLatMargin && out_count < 3) {
      out_d[out_count++] = od;
    }
  }

  // Determine new HI LO state (00448777..00448A1F).
  HiLoState next = kHiLoClear;
  if (in_count == 0 && out_count == 0) {
    next = kHiLoClear;
  } else if (in_count > 0 && out_count > 0) {
    next = kHiLo3WideMid;
  } else if (out_count > 0) {
    bool two_wide_out = false;
    for (Index i = 0; i < out_count && !two_wide_out; ++i) {
      for (Index j = i + 1; j < out_count; ++j) {
        if (std::fabs(out_d[i] - out_d[j]) >= kLatMargin) {
          two_wide_out = true;
          break;
        }
      }
    }
    next = two_wide_out ? kHiLo3WideBot : kHiLoOutside;
  } else {
    bool two_wide_in = false;
    for (Index i = 0; i < in_count && !two_wide_in; ++i) {
      for (Index j = i + 1; j < in_count; ++j) {
        if (std::fabs(in_d[i] - in_d[j]) >= kLatMargin) {
          two_wide_in = true;
          break;
        }
      }
    }
    next = two_wide_in ? kHiLo3WideTop : kHiLoInside;
  }

  hl.speed_tier = (next == kHiLoClear) ? 0 : 1;

  if (!hl.initialized) {
    hl.state = next;
    hl.state_enter_time = g_spcc.sim_time;
    hl.initialized = true;
    return;
  }

  const bool road = g_spcc.is_road_course;
  const double now = g_spcc.sim_time;

  if (next != hl.state) {
    const HiLoState prev = hl.state;
    hl.state = next;
    hl.state_enter_time = now;
    hl.last_callout_time = now;

    switch (next) {
    case kHiLoClear:
      if (prev == kHiLoInside || prev == kHiLo3WideTop) {
        enqueue_weighted_00451020(1, road ? clip::kClearLt : clip::kClearIn, 50,
                                  clip::kClear, 50);
      } else if (prev == kHiLoOutside || prev == kHiLo3WideBot) {
        enqueue_weighted_00451020(1, road ? clip::kClearRt : clip::kClearOut,
                                  50, clip::kClear, 50);
      } else if (prev == kHiLo3WideMid) {
        enqueue_weighted_00451020(1, clip::kClrArnd, 50, clip::kClear, 50);
      }
      break;
    case kHiLoInside:
      enqueue_weighted_00451020(1, road ? clip::kLeft : clip::kInside, 50,
                                road ? clip::kLeft2 : clip::kInside2, 50);
      break;
    case kHiLoOutside:
      enqueue_weighted_00451020(1, road ? clip::kRight : clip::kOutside, 50,
                                road ? clip::kRight2 : clip::kOutside2, 50);
      break;
    case kHiLo3WideMid:
      spcc_enqueue_cue_00450ec0(1, clip::k3WideMid);
      break;
    case kHiLo3WideTop:
      spcc_enqueue_cue_00450ec0(1, road ? clip::k3WideRight : clip::k3WideHi);
      break;
    case kHiLo3WideBot:
      spcc_enqueue_cue_00450ec0(1, road ? clip::k3WideLeft : clip::k3WideLow);
      break;
    default:
      break;
    }
  } else if (next != kHiLoClear && (now - hl.last_callout_time) >= 3.5) {
    // Periodic "still there / hold your line" reminder while side-by-side.
    hl.last_callout_time = now;
    if (next == kHiLoInside) {
      enqueue_weighted_00451020(1, clip::kStillThr, 50,
                                road ? clip::kStayRt : clip::kStayHigh, 50,
                                road ? clip::kKeepRt : clip::kKeepHigh, 50);
    } else if (next == kHiLoOutside) {
      enqueue_weighted_00451020(1, clip::kStillThr, 50,
                                road ? clip::kStayLeft : clip::kStayLow, 50,
                                road ? clip::kKeepLeft : clip::kKeepLow, 50);
    } else {
      enqueue_weighted_00451020(1, clip::kStillThr, 50, clip::kHoldLine, 50);
    }
  }
}

// ---------------------------------------------------------------------------
// Sub-module 2: FLAG evaluation (poll race flags + black flag penalties)
// Stock NR2003.exe 0044DFB0 & 0044E6E0
// ---------------------------------------------------------------------------
void tick_flag_eval_0044dfb0() {
  auto *race = reinterpret_cast<const Byte *>(
      network::client_race_interface_00538b30());
  if (!race)
    return;

  auto &fl = g_spcc.flag;
  const std::uint16_t cur_flags = rd<std::uint16_t>(race, 0x2cu);
  if (!fl.flags_valid) {
    fl.last_flags = cur_flags;
    fl.flags_valid = true;
    return;
  }

  if (cur_flags != fl.last_flags) {
    const std::uint16_t old_f = fl.last_flags;
    fl.last_flags = cur_flags;
    spcc_flag_diff_0044e6e0(&old_f, &cur_flags);
  }

  // Check per-car black flag byte (client_race + 0x137 + player_slot, bits 0..1).
  const Index player_slot = selected_server_model_0055ab00();
  if (player_slot >= 0 && player_slot < 48) {
    const Byte bf_byte = rd<Byte>(race, 0x137u + static_cast<Word>(player_slot));
    const Word bf_active = (bf_byte & 0x03u) != 0u ? 1u : 0u;
    if (bf_active != 0u && fl.last_bf_penalty == 0u) {
      spcc_enqueue_cue_00450ec0(4, clip::kBlackFlg);
    }
    fl.last_bf_penalty = bf_active;
  }

  // Check white flag (bit 1 = 0x02) and checkered flag (bit 0 = 0x01).
  if ((cur_flags & 0x0002u) != 0u && !fl.white_called &&
      g_spcc.session_kind == 7) {
    fl.white_called = true;
    spcc_enqueue_cue_00450ec0(4, clip::k1ToGo);
  }
  if ((cur_flags & 0x0001u) != 0u && !fl.checkered_called) {
    fl.checkered_called = true;
    if (g_spcc.session_kind == 7) {
      spcc_enqueue_cue_00450ec0(4, clip::kCheckFlg);
    } else if (g_spcc.session_kind == 3 || g_spcc.session_kind == 2) {
      spcc_enqueue_cue_00450ec0(5, clip::kEndPract);
    } else if (g_spcc.session_kind == 5) {
      spcc_enqueue_cue_00450ec0(5, clip::kEndWarm);
    }
  }
}

// ---------------------------------------------------------------------------
// Stock 00536360: read pit road speed limit (in MPH) for pit lane segment.
// ---------------------------------------------------------------------------
float pit_lane_speed_limit_mph_00536360(Index seg_idx) {
  const Index count = nr::physics::pit_lane_map_00bdbd98.count_00536160();
  if (seg_idx < 0 || seg_idx >= count)
    return 45.0f;
  const auto *map_bytes =
      reinterpret_cast<const Byte *>(&nr::physics::pit_lane_map_00bdbd98);
  const float mph =
      rd<float>(map_bytes, static_cast<std::size_t>(seg_idx) * 0x394u + 0x37u);
  if (mph > 15.0f && mph < 120.0f)
    return mph;
  return 45.0f;
}

// ---------------------------------------------------------------------------
// Stock 00536400: check if car_s is within max_dist meters of pit lane entry.
// ---------------------------------------------------------------------------
bool pit_lane_approaching_00536400(float car_s, Index seg_idx, float max_dist,
                                   float track_len) {
  const Index count = nr::physics::pit_lane_map_00bdbd98.count_00536160();
  if (seg_idx < 0 || seg_idx >= count || track_len <= 1.0f)
    return false;
  const auto *map_bytes =
      reinterpret_cast<const Byte *>(&nr::physics::pit_lane_map_00bdbd98);
  const std::size_t seg_off = static_cast<std::size_t>(seg_idx) * 0x394u;
  float entry_s = rd<float>(map_bytes, seg_off + 0x1fu);
  if (entry_s < 0.0f) {
    entry_s = rd<float>(map_bytes, seg_off + 0x17u);
    while (entry_s < 0.0f)
      entry_s += track_len;
    while (entry_s >= track_len)
      entry_s -= track_len;
  }
  return forward_track_dist(car_s, entry_s, track_len) <= max_dist;
}

// ---------------------------------------------------------------------------
// Stock 00536470: check if car_s is within pit-exit merge prohibition zone
// (between pit exit dlong +0x1B and lane_merge_dlong +0x23, default +100m).
// ---------------------------------------------------------------------------
bool pit_lane_in_merge_zone_00536470(float car_s, Index seg_idx,
                                     float track_len) {
  const Index count = nr::physics::pit_lane_map_00bdbd98.count_00536160();
  if (seg_idx < 0 || seg_idx >= count || track_len <= 1.0f)
    return false;
  const auto *map_bytes =
      reinterpret_cast<const Byte *>(&nr::physics::pit_lane_map_00bdbd98);
  const std::size_t seg_off = static_cast<std::size_t>(seg_idx) * 0x394u;
  const float exit_s = rd<float>(map_bytes, seg_off + 0x1bu);
  float merge_s = rd<float>(map_bytes, seg_off + 0x23u);
  if (merge_s < 0.0f) {
    merge_s = exit_s + 100.0f; // stock 0x006ed00c = 100.0f
    while (merge_s < 0.0f)
      merge_s += track_len;
    while (merge_s >= track_len)
      merge_s -= track_len;
  }
  const float dist_car = forward_track_dist(exit_s, car_s, track_len);
  const float dist_merge = forward_track_dist(exit_s, merge_s, track_len);
  return dist_car < dist_merge && car_s != exit_s;
}

// Stock NR2003.exe surface helpers (005354B0, 005354D0, 005354F0, 00535510).
bool is_surface_apron_or_access_005354b0(const Byte *phys) {
  if (!phys)
    return false;
  const Index kind = rd<Index>(phys, 0x50u);
  return kind == 3 || kind == 5;
}

bool is_surface_pit_road_005354d0(const Byte *phys) {
  if (!phys)
    return false;
  return rd<Index>(phys, 0x50u) == 4;
}

bool is_surface_pit_area_005354f0(const Byte *phys) {
  if (!phys)
    return false;
  const Index kind = rd<Index>(phys, 0x50u);
  return kind == 2 || kind == 4;
}

// Stock NR2003.exe 00535530 (client mirror of 00535040):
// Racing surface section kind is 1 (2=pit stall, 3=apron, 4=pit road,
// 5=pit entry/exit apron, 0/other=grass/off-track).
bool is_surface_racing_00535530(const Byte *phys) {
  if (!phys)
    return false;
  return rd<Index>(phys, 0x50u) == 1;
}

// Stock NR2003.exe 0044ABF3..0044AC86 (car-ahead filter in 0044AB90):
// Checks that the car's lateral offset (phys+0x40) lies within the track's
// racing-surface LP edges [minrace.lp - 2.0m, maxrace.lp + 2.0m] at
// row = lrint(dlong / 3.0f) (0x00898898 = 1/3.0f, 0x006EA4A0 = 2.0f).
bool is_within_racing_surface_lp_bounds_0044abf3(const Byte *phys) {
  if (!phys)
    return false;
  const auto *const *lp_tables =
      rd<const Byte *const *>(track_notify_rows_00749378, 0u);
  if (!lp_tables)
    return true;
  const Byte *minrace = lp_tables[1];
  const Byte *maxrace = lp_tables[2];
  const Index row_count = rd<Index>(track_frame_row_00b8faa0, 0u);
  if (!minrace || !maxrace || row_count <= 0)
    return true;

  const float s = rd<float>(phys, 0x3cu);
  const float d = rd<float>(phys, 0x40u);
  Index row = static_cast<Index>(std::lrint(s * (1.0f / 3.0f)));
  if (row < 0)
    row = 0;
  else if (row >= row_count)
    row = row_count - 1;

  const std::size_t off = static_cast<std::size_t>(row) * 28u + 0x14u;
  const float d_min = rd<float>(minrace, off);
  const float d_max = rd<float>(maxrace, off);
  const float lo = (d_min < d_max ? d_min : d_max) - 2.0f;
  const float hi = (d_min > d_max ? d_min : d_max) + 2.0f;
  return d >= lo && d <= hi;
}

// ---------------------------------------------------------------------------
// Stock NR2003.exe 0044CB60..0044CF6F:
// Pit-exit merge / don't-merge state machine ([esi+0x68], states 0..9).
// Calls kDontMerge (0xD7) if driver merges onto racing surface before
// lane_merge_dlong, and kMerge (0xD6) once past lane_merge_dlong on apron.
// ---------------------------------------------------------------------------
void tick_pit_merge_0044cb60(const Byte *player_car, const Byte *phys,
                             bool in_pit, float track_len) {
  if (!player_car || !phys || track_len <= 1.0f)
    return;
  if (game_background_phase_0055a5a0() != 4)
    return;

  auto &pt = g_spcc.pits;
  const Index seg_count = nr::physics::pit_lane_map_00bdbd98.count_00536160();
  if (seg_count <= 0)
    return;

  const Index player_slot = rd<Index>(player_car, 0x5b2u);
  Index rem = 0;
  Index seg_idx = nr::physics::pit_lane_map_00bdbd98.select_00536180(
      player_slot, &rem);
  if (seg_idx < 0 || seg_idx >= seg_count)
    seg_idx = 0;

  const float car_s = rd<float>(phys, 0x3cu);
  const double now = g_spcc.sim_time;
  const bool in_merge = pit_lane_in_merge_zone_00536470(car_s, seg_idx, track_len);
  const bool on_apron = is_surface_apron_or_access_005354b0(phys);
  const bool on_pit_or_apron = on_apron || is_surface_pit_road_005354d0(phys) ||
                               is_surface_pit_area_005354f0(phys);

  switch (pt.merge_state) {
  case 0: // Idle: wait for car to enter pit road.
    if (in_pit)
      pt.merge_state = 1;
    break;
  case 1: // In pit road: wait for pit exit.
    if (!in_pit) {
      if (in_merge) {
        pt.merge_state = 2;
      } else {
        pt.merge_state = 3;
        pt.merge_timer = now + 0.75; // stock 0x6ecfe8
      }
    }
    break;
  case 3: // Brief grace if left pit road outside merge zone.
    if (now >= pt.merge_timer) {
      pt.merge_state = 0;
    } else if (in_pit) {
      pt.merge_state = 1;
    }
    break;
  case 2: // Active post-pit-exit monitoring.
    if (in_merge) {
      if (!on_pit_or_apron) {
        pt.merge_state = 4;
        pt.merge_timer = now + 0.5; // stock 0x6ea668
      }
    } else {
      if (in_pit) {
        pt.merge_state = 1;
      } else if (on_apron) {
        pt.merge_state = 7;
        pt.merge_timer = now + 0.5; // stock 0x6ea668
      } else {
        pt.merge_state = 0;
      }
    }
    break;
  case 4: // Pulled onto racing surface inside merge zone: debounce 0.5s.
    if (now >= pt.merge_timer) {
      const float spd_v = rd<float>(phys, 0x44u);
      float lookahead_s = car_s + 2.0f * spd_v;
      while (lookahead_s >= track_len)
        lookahead_s -= track_len;
      if (spd_v > 0.0f &&
          pit_lane_in_merge_zone_00536470(lookahead_s, seg_idx, track_len)) {
        pt.merge_state = 5;
      } else {
        pt.merge_state = 2;
      }
    } else if (on_apron) {
      pt.merge_state = 2;
    }
    break;
  case 5: // Emit DONTMERGE callout (0xD7).
    if (g_spcc.session_kind != 2) {
      spcc_enqueue_cue_00450ec0(10, clip::kDontMerge);
    }
    pt.merge_state = 6;
    pt.merge_timer = -1.0;
    break;
  case 6: // Wait until leaving merge zone or returning to apron for 1.0s.
    if (!in_merge) {
      pt.merge_state = 2;
    } else if (!on_pit_or_apron) {
      pt.merge_timer = -1.0;
    } else if (pt.merge_timer < 0.0) {
      pt.merge_timer = now + 1.0; // stock 0x6e9808
    } else if (now >= pt.merge_timer) {
      pt.merge_state = 2;
    }
    break;
  case 7: // Past merge zone while still on apron: debounce 0.5s.
    if (now >= pt.merge_timer) {
      pt.merge_state = 8;
      pt.merge_timer = now + 0.5; // stock 0x6ea668
    } else if (in_merge) {
      pt.merge_state = 2;
    }
    break;
  case 8: // Confirm still on apron for another 0.5s.
    if (now >= pt.merge_timer) {
      pt.merge_state = on_apron ? 9 : 0;
    }
    break;
  case 9: // Emit MERGE callout (0xD6).
    if (g_spcc.session_kind != 2) {
      spcc_enqueue_cue_00450ec0(10, clip::kMerge);
    }
    pt.merge_state = 0;
    break;
  default:
    pt.merge_state = 0;
    break;
  }
}

// ---------------------------------------------------------------------------
// Stock NR2003.exe 0044DC00..0044DC7E:
// Compute target pit-road RPM clip ID (0x16F = N2000.WAV .. 0x17B = N8000.WAV)
// in 2nd gear from pit_speed_mph, setup param 0x6E (final drive), setup param
// 0x69 (2nd gear ratio), and RR tire radius at *(float**)(0x00BF593B).
// ---------------------------------------------------------------------------
Index compute_pit_rpm_clip_0044dc00(float pit_speed_mph) {
  auto *cfg = reinterpret_cast<network::ProtectedDoubleConfiguration *>(
      network::protected_double_configuration_00c055c0);
  float final_drive = 0.0f;
  float gear2_ratio = 0.0f;
  if (cfg) {
    const auto *fd_ptr =
        reinterpret_cast<const float *>(cfg->field_00557d60(0x6eu));
    const auto *g2_ptr =
        reinterpret_cast<const float *>(cfg->field_00557d60(0x69u));
    if (fd_ptr)
      final_drive = *fd_ptr;
    if (g2_ptr)
      gear2_ratio = *g2_ptr;
  }

  float tire_radius = 0.0f;
  const auto *tire_spec = rd<const float *>(main_zero(0x00bf593bu), 0u);
  if (tire_spec)
    tire_radius = *tire_spec;

  // Fallback defaults if setup/tire bank is not yet populated.
  if (tire_radius <= 0.05f || tire_radius > 1.5f)
    tire_radius = 0.355f;
  if (final_drive <= 0.1f || final_drive > 20.0f)
    final_drive = 3.70f;
  if (gear2_ratio <= 0.1f || gear2_ratio > 10.0f)
    gear2_ratio = 1.85f;

  // Exact stock formula (0044DC27..0044DC78):
  //   pit_mps    = pit_speed_mph * 0.447           (0x006EF7B0)
  //   wheel_circ = tire_radius * 6.2831855f        (0x006EE484)
  //   rpm        = (pit_mps / wheel_circ) * (final_drive * gear2_ratio) * 60.0 (0x006EA440)
  //   idx        = clamp(int((rpm - 2000.0f) * 0.002f + 0.5), 0, 12)
  const double pit_mps = static_cast<double>(pit_speed_mph) * 0.447;
  const double wheel_circ =
      static_cast<double>(tire_radius) * 6.2831854820251465;
  const double rpm =
      (pit_mps / wheel_circ) *
      (static_cast<double>(final_drive) * static_cast<double>(gear2_ratio)) *
      60.0;
  Index idx = static_cast<Index>((rpm - 2000.0) * 0.002 + 0.5);
  idx = std::clamp<Index>(idx, 0, 12);
  return clip::kN2000 + idx;
}

// ---------------------------------------------------------------------------
// Sub-module 3: PITS (pit road open/closed, speed limit + RPM, pit exit)
// Stock NR2003.exe 0044CAE0..0044DC7E
// ---------------------------------------------------------------------------
void tick_pits_0044cae0(const Byte *player_car, float track_len) {
  auto &pt = g_spcc.pits;
  auto *race = reinterpret_cast<const Byte *>(
      network::client_race_interface_00538b30());

  // Pit road open/closed bit (bit 4 = 0x0010 in race flags while under yellow).
  if (race && g_spcc.session_kind == 7) {
    const std::uint16_t flags = rd<std::uint16_t>(race, 0x2cu);
    const bool yellow_active = (flags & 0x0008u) != 0u;
    const bool pit_closed = (flags & 0x0010u) != 0u;
    const bool pit_open = !pit_closed;
    if (!pt.pit_open_valid) {
      pt.prev_pit_open = pit_open;
      pt.pit_open_valid = true;
    } else if (pit_open != pt.prev_pit_open && yellow_active) {
      pt.prev_pit_open = pit_open;
      spcc_enqueue_cue_00450ec0(10, pit_open ? clip::kPitOpen : clip::kPitClose);
    } else {
      pt.prev_pit_open = pit_open;
    }
  }

  if (!player_car)
    return;
  const auto *phys = rd<const Byte *>(player_car, 0x5aeu);
  if (!phys)
    return;

  Index pit_seg = -1;
  const bool in_pit =
      nr::physics::pit_lane_map_00bdbd98.find_directional_segment_005365c0(
          phys, &pit_seg) != 0;

  bool should_call_limit = false;
  float pit_mph = 45.0f;

  if (in_pit) {
    pit_mph = pit_lane_speed_limit_mph_00536360(pit_seg);

    // Stock 0044D530..0044D5A4: leaving pit stall (slow_entry 1 -> 0) triggers
    // the speed limit + RPM reminder.
    const Index player_slot = rd<Index>(player_car, 0x5b2u);
    const bool in_stall =
        nr::physics::pit_lane_map_00bdbd98.slow_entry_00536960(
            const_cast<Byte *>(phys), player_slot) != 0u;
    if (pt.prev_in_pit_stall && !in_stall &&
        game_background_phase_0055a5a0() == 4) {
      should_call_limit = true;
    }
    pt.prev_in_pit_stall = in_stall;

    if (!pt.prev_in_pit) {
      // Stock 0044D5E6..0044D5F8: 3.0s grace period before speeding callout.
      pt.pit_enter_grace_time = g_spcc.sim_time + 3.0;
      pt.speeding_warned_this_visit = false;
      pt.exit_called_this_visit = false;
      pt.was_in_pit_for_exit = true;
    }

    // Fallback: if player entered pit road without crossing apron within 500m,
    // still announce pit speed limit + RPM once on entry.
    if (!pt.limit_called_this_visit && car_speed_sq(phys) > 16.0f) {
      should_call_limit = true;
    }
  } else {
    pt.prev_in_pit_stall = false;
    // Stock 0044D6B7..0044D71D + 0044D5A4..0044D5D7:
    // Approaching pit entry within 500m while on apron/pit-entry lane
    // (phys+0x50 == 5, stock 00535510) announces pit speed limit + RPM!
    const float car_s = rd<float>(phys, 0x3cu);
    const Index seg_count = nr::physics::pit_lane_map_00bdbd98.count_00536160();
    bool approaching = false;
    for (Index i = 0; i < seg_count; ++i) {
      if (pit_lane_approaching_00536400(car_s, i, 500.0f, track_len)) {
        approaching = true;
        pit_seg = i;
        pit_mph = pit_lane_speed_limit_mph_00536360(i);
        break;
      }
    }
    if (approaching) {
      if (pt.prev_not_approaching && rd<Index>(phys, 0x50u) == 5) {
        should_call_limit = true;
        pt.prev_not_approaching = false;
      }
    } else {
      pt.prev_not_approaching = true;
      pt.limit_called_this_visit = false;
    }
  }

  // Stock 0044D978..0044D9F1:
  // "Pit road speed limit is X. Keep it under Y RPM in 2nd."
  if (should_call_limit && g_spcc.session_kind != 2) {
    pt.limit_called_this_visit = true;
    Index idx = static_cast<Index>((pit_mph - 35.0f) * 0.2f);
    idx = std::clamp<Index>(idx, 0, 7);
    const Index limit_clip = clip::kLimit35 + idx * 2 + (std::rand() % 2);
    const Index rpm_clip = compute_pit_rpm_clip_0044dc00(pit_mph);
    spcc_enqueue_cue_00450ec0(10, limit_clip, clip::kKeepUndr, rpm_clip);
  }

  // Stock 0044DB87..0044DBEA:
  // Speeding on pit road after 3.0s grace period -> WATCHNOW + KEEPON + RPM.
  if (in_pit && g_spcc.session_kind != 2 && !pt.speeding_warned_this_visit &&
      g_spcc.sim_time >= pt.pit_enter_grace_time) {
    const float pit_mps = static_cast<float>(static_cast<double>(pit_mph) * 0.447);
    if (car_speed_sq(phys) > pit_mps * pit_mps) {
      pt.speeding_warned_this_visit = true;
      const Index rpm_clip = compute_pit_rpm_clip_0044dc00(pit_mph);
      spcc_enqueue_cue_00450ec0(10, clip::kWatchNow, clip::kKeepOn, rpm_clip);
    }
  }

  // Stock 0044D602..0044D73B + 0044D9F1..0044DAB4:
  // Exiting pit road -> clear pit callout (always queued, no 5s suppression).
  if (pt.was_in_pit_for_exit && !in_pit) {
    const float car_s = rd<float>(phys, 0x3cu);
    const float car_d = rd<float>(phys, 0x40u);
    const Index seg_count = nr::physics::pit_lane_map_00bdbd98.count_00536160();
    const auto *map_bytes =
        reinterpret_cast<const Byte *>(&nr::physics::pit_lane_map_00bdbd98);
    bool still_in_pit_range = false;
    for (Index i = 0; i < seg_count; ++i) {
      if (nr::physics::pit_lane_map_00bdbd98.contains_range_00536510(car_s, i) !=
          0u) {
        const Byte lane_on_right =
            rd<Byte>(map_bytes, 0x14u + static_cast<std::size_t>(i) * 0x394u);
        if ((car_d < 0.0f && lane_on_right != 0u) ||
            (car_d > 0.0f && lane_on_right == 0u)) {
          still_in_pit_range = true;
          break;
        }
      }
    }
    if (!still_in_pit_range) {
      pt.was_in_pit_for_exit = false;
      pt.exit_called_this_visit = true;
      if (game_background_phase_0055a5a0() == 4 && g_spcc.session_kind != 2) {
        pt.last_pit_callout_time = g_spcc.sim_time;
        spcc_enqueue_cue_00450ec0(10, clip::kClearPit);
      }
    }
  }

  // Stock 0044CB60: pit-exit merge / don't-merge callouts.
  if (g_spcc.session_kind != 2) {
    tick_pit_merge_0044cb60(player_car, phys, in_pit, track_len);
  }

  pt.prev_in_pit = in_pit;
}

// ---------------------------------------------------------------------------
// Sub-module 4: CAR DAMAGE (reads live 0x68-byte CarDamage at player_car + 0x1493)
// Stock NR2003.exe 00447170..004478AB (module 0x0089BF70)
// ---------------------------------------------------------------------------
// Stock 004471E0: compare body zone damage tier (pkt + 0x10 + zone*4).
// Tiers: == 2.0f -> 3, >= 0.6f -> 2, >= 0.3f -> 1, else 0.
// Returns true only when cur_tier >= 2 && cur_tier > prev_tier.
bool damage_zone_upgraded_004471e0(const Byte *prev_pkt, const Byte *cur_pkt,
                                   Word zone_idx) {
  auto zone_tier = [](float v) -> Index {
    if (v == 2.0f)
      return 3;
    if (v >= 0.6f)
      return 2;
    if (v >= 0.3f)
      return 1;
    return 0;
  };
  const Index prev_tier =
      zone_tier(rd<float>(prev_pkt, 0x10u + zone_idx * 4u));
  const float cur_val = rd<float>(cur_pkt, 0x10u + zone_idx * 4u);
  Index cur_tier = 0;
  if (cur_val == 2.0f)
    cur_tier = 3;
  else if (cur_val >= 0.6f)
    cur_tier = 2;
  else
    return false;
  return cur_tier > prev_tier;
}

// Stock 00447280: check fluid leak fields at pkt + {0x54, 0x4c, 0x50}.
bool damage_fluid_leak_00447280(const Byte *prev_pkt, const Byte *cur_pkt) {
  constexpr Word kOffsets[3] = {0x54u, 0x4cu, 0x50u};
  for (Word off : kOffsets) {
    const float cur = rd<float>(cur_pkt, off);
    if (cur > 0.05f && cur > 2.0f * rd<float>(prev_pkt, off))
      return true;
  }
  return false;
}

// Stock 00447310: compare 2-bit wheel/tire damage state at pkt + 0x02 (wheels 0..3).
// Returns new state (1..3) if increased, else 0.
Index damage_wheel_diff_00447310(const Byte *prev_pkt, const Byte *cur_pkt,
                                 Word wheel_idx) {
  const Word shift = wheel_idx * 2u;
  const Word cur_bits =
      (static_cast<Word>(rd<std::uint16_t>(cur_pkt, 0x02u)) & 0x0fffu) >>
      shift & 3u;
  const Word prev_bits =
      (static_cast<Word>(rd<std::uint16_t>(prev_pkt, 0x02u)) & 0x0fffu) >>
      shift & 3u;
  return (prev_bits < cur_bits) ? static_cast<Index>(cur_bits) : 0;
}

// Stock 00563530 (model_render_strength_00563530): engine smoke emission strength.
double damage_smoke_strength_00563530(const Byte *player_car, const Byte *pkt) {
  double strength = static_cast<double>(rd<float>(pkt, 0x58u)) +
                    static_cast<double>(rd<float>(pkt, 0x4cu));
  bool enabled = true;
  if (strength > 1.0) {
    strength = 1.0;
  } else {
    enabled = (strength > 0.4000000059604645); // 0x3ecccccd (0.4f)
  }
  const double throttle = static_cast<double>(rd<float>(player_car, 0x1510u));
  if (enabled && throttle > 0.0) {
    return strength *
           (throttle < 0.20000000298023224 ? 0.20000000298023224 : throttle);
  }
  return 0.0;
}

// Stock 004475B0: diff live CarDamage packet against prev_pkt and arm pending slots.
void evaluate_damage_diff_004475b0(const Byte *player_car,
                                   const Byte *cur_pkt) {
  auto &dm = g_spcc.damage;
  if (std::memcmp(dm.prev_pkt, cur_pkt, sizeof(dm.prev_pkt)) == 0)
    return;

  // Stock 004475D7: suppress damage alerts while in pit (PITS + 0x19); just sync snapshot.
  if (is_car_in_pit(player_car)) {
    std::memcpy(dm.prev_pkt, cur_pkt, sizeof(dm.prev_pkt));
    return;
  }

  const double ready_at = g_spcc.sim_time + 4.0; // 0x006ECFE0 = 4.0s settle delay
  const float prev_eng = rd<float>(dm.prev_pkt, 0x58u);
  const float cur_eng = rd<float>(cur_pkt, 0x58u);

  // Slot 0: Engine / mechanical damage (004475EC..004476C2).
  const Word eng_flags = rd<Word>(cur_pkt, 0x0cu) & 0x3fu;
  if (dm.engine_blown && eng_flags != 0x3fu)
    dm.engine_blown = false;

  if (!dm.engine_blown && eng_flags == 0x3fu) {
    dm.engine_blown = true;
    dm.slots[0] = {clip::kBlewEng, clip::kLostMotr, ready_at};
  } else if (prev_eng <= 0.2f && cur_eng > 0.2f) {
    dm.slots[0] = {clip::kBreak2, -1, ready_at};
  } else if (prev_eng <= 0.05f && cur_eng > 0.05f) {
    dm.slots[0] = {clip::kBreak1, -1, ready_at};
  }

  // Slot 1: Body zone damage in exact stock priority order (004476C2..0044779A).
  Index body_clip = -1;
  if (damage_zone_upgraded_004471e0(dm.prev_pkt, cur_pkt, 6u) ||
      damage_zone_upgraded_004471e0(dm.prev_pkt, cur_pkt, 1u)) {
    body_clip = clip::kDamFnt;
  } else if (damage_zone_upgraded_004471e0(dm.prev_pkt, cur_pkt, 7u) ||
             damage_zone_upgraded_004471e0(dm.prev_pkt, cur_pkt, 0u)) {
    body_clip = clip::kDamRear;
  } else if (damage_zone_upgraded_004471e0(dm.prev_pkt, cur_pkt, 5u)) {
    body_clip = clip::kDamRR;
  } else if (damage_zone_upgraded_004471e0(dm.prev_pkt, cur_pkt, 3u)) {
    body_clip = clip::kDamRF;
  } else if (damage_zone_upgraded_004471e0(dm.prev_pkt, cur_pkt, 2u)) {
    body_clip = clip::kDamLF;
  } else if (damage_zone_upgraded_004471e0(dm.prev_pkt, cur_pkt, 4u)) {
    body_clip = clip::kDamLR;
  }
  if (body_clip >= 0)
    dm.slots[1] = {body_clip, -1, ready_at};

  // Slots 2 & 3: Wheel damage / blown tire across wheels 0..3 (0044779A..00447800).
  for (Word w = 0; w < 4u; ++w) {
    const Index diff = damage_wheel_diff_00447310(dm.prev_pkt, cur_pkt, w);
    if (diff == 1) {
      dm.slots[2] = {clip::kWheelDam, -1, ready_at};
    } else if (diff == 2 || diff == 3) {
      dm.slots[3] = {clip::kBlowTire, clip::kExplTire, ready_at};
    }
  }

  // Slot 4: Fluid leak (00447801..00447830).
  if (damage_fluid_leak_00447280(dm.prev_pkt, cur_pkt))
    dm.slots[4] = {clip::kFluid2, -1, ready_at};

  // Slot 5: Engine smoking onset (00447831..00447896).
  if (damage_smoke_strength_00563530(player_car, dm.prev_pkt) == 0.0 &&
      damage_smoke_strength_00563530(player_car, cur_pkt) > 0.0) {
    dm.slots[5] = {clip::kSmoking, -1, ready_at};
  }

  std::memcpy(dm.prev_pkt, cur_pkt, sizeof(dm.prev_pkt));
}

// Stock 00447170 (init) & 00447360 (tick): evaluate CarDamage and enqueue on channel 7.
void tick_damage_00447170(const Byte *player_car) {
  if (!player_car)
    return;

  auto &dm = g_spcc.damage;
  const Byte *cur_pkt = player_car + 0x1493u; // 00592DB0: live 0x68-byte CarDamage
  if (!dm.initialized) {
    std::memcpy(dm.prev_pkt, cur_pkt, sizeof(dm.prev_pkt));
    for (auto &slot : dm.slots)
      slot = DamagePendingSlot{};
    dm.engine_blown = ((rd<Word>(cur_pkt, 0x0cu) & 0x3fu) == 0x3fu);
    dm.next_callout_time = g_spcc.sim_time - 5.0;
    dm.last_not_facing_fwd_time = g_spcc.sim_time - 3.0;
    dm.can_ask_uallrght = true;
    dm.pending_uallrght = false;
    dm.initialized = true;
    return;
  }

  evaluate_damage_diff_004475b0(player_car, cur_pkt);

  const double now = g_spcc.sim_time;
  if (!g_spcc.car_facing_forward)
    dm.last_not_facing_fwd_time = now;

  // Stock 004473A5: 5.0s cooldown between damage callouts.
  if (now <= dm.next_callout_time)
    return;

  const bool ch7_empty = g_spcc.channels[7].empty();

  // Stock 004473BC..0044741B: arm "You all right?" after spin+damage or heavy engine+body damage.
  if (dm.can_ask_uallrght && ch7_empty) {
    const bool spun_recently = (now - dm.last_not_facing_fwd_time) < 3.0;
    const bool has_eng = dm.slots[0].clip_a != -1;
    const bool has_body = dm.slots[1].clip_a != -1;
    if ((spun_recently && (has_eng || has_body)) || (has_eng && has_body)) {
      dm.pending_uallrght = true;
      dm.can_ask_uallrght = false;
    }
  }

  // Stock 0044741B..004474B7: play "You all right?" once spin settles and damage timers expire.
  if (dm.pending_uallrght) {
    if ((now - dm.last_not_facing_fwd_time) <= 3.0)
      return;
    if (dm.slots[0].clip_a != -1 && now <= dm.slots[0].ready_time)
      return;
    if (dm.slots[1].clip_a != -1 && now <= dm.slots[1].ready_time)
      return;
    spcc_enqueue_cue_00450ec0(7, clip::kUAllRght);
    dm.pending_uallrght = false;
    dm.next_callout_time = now + 5.0;
    return;
  }

  // Stock 004474B8..00447579: dispatch first ready pending damage slot on channel 7.
  bool all_empty = true;
  for (auto &slot : dm.slots) {
    if (slot.clip_a == -1)
      continue;
    all_empty = false;
    if (now > slot.ready_time && ch7_empty) {
      if (slot.clip_b != -1) {
        enqueue_weighted_00451020(7, slot.clip_a, 50, slot.clip_b, 50);
      } else {
        spcc_enqueue_cue_00450ec0(7, slot.clip_a);
      }
      slot.clip_a = -1;
      slot.clip_b = -1;
      dm.next_callout_time = now + 5.0;
      return;
    }
  }
  if (all_empty)
    dm.can_ask_uallrght = true;
}

// ---------------------------------------------------------------------------
// Sub-module 5: INCIDENT (wreck / slow car ahead)
// Stock NR2003.exe 004494F0 + car-ahead stopped/slow pass 0044AB90 / 0044B040
// ---------------------------------------------------------------------------
void tick_incident_004494f0(const Byte *player_car, float track_len) {
  auto &inc = g_spcc.incident;
  if (!player_car || track_len <= 10.0f)
    return;
  // Stock 0044B129..0044B13A: suppress in qualifying / lone-car sessions (5, 6).
  if (g_spcc.session_kind == 5 || g_spcc.session_kind == 6)
    return;
  if (g_spcc.sim_time - inc.last_incident_callout_time < 8.0)
    return;
  if (is_car_in_pit(player_car) || !g_spcc.car_facing_forward)
    return;

  const auto *my_phys = rd<const Byte *>(player_car, 0x5aeu);
  if (!my_phys || car_speed_sq(my_phys) < 100.0f)
    return;
  // Suppress if player is on pit road, pit stall, apron, pit access, or off-track.
  if (!is_surface_racing_00535530(my_phys))
    return;

  const float my_s = rd<float>(my_phys, 0x3cu);
  const float my_d = rd<float>(my_phys, 0x40u);
  const float my_v = rd<float>(my_phys, 0x44u);
  const Index my_slot = rd<Index>(player_car, 0x5b2u);

  for (Word slot = 0; slot < 48u; ++slot) {
    if (static_cast<Index>(slot) == my_slot)
      continue;
    const Byte *other = server_model_interface_00562f70(slot);
    // Stock 0044966B / 004498C3 / 00449AB4: require active car (car+0x59a != 0),
    // linked on track (car+0x04 != 0), and not the pace car (car+0x596 != 0).
    if (!other || rd<Word>(other, 4u) == 0u || rd<Word>(other, 0x596u) == 0u ||
        rd<Byte>(other, 0x59au) == 0u) {
      continue;
    }
    if (is_car_in_pit(other))
      continue;
    const auto *op = rd<const Byte *>(other, 0x5aeu);
    if (!op)
      continue;
    // Exclude cars on pit road (4), pit stall (2), apron (3), pit entry/exit
    // access (5), or grass/off-track (0) -- only cars on racing surface (1)
    // and within stock minrace.lp / maxrace.lp lateral bounds (0044ABF3..0044AC86).
    if (!is_surface_racing_00535530(op) ||
        !is_within_racing_surface_lp_bounds_0044abf3(op)) {
      continue;
    }

    const float fwd = forward_track_dist(my_s, rd<float>(op, 0x3cu), track_len);
    if (fwd < 40.0f || fwd > 250.0f)
      continue;

    const float ov = rd<float>(op, 0x44u);
    const float ospd = std::sqrt(car_speed_sq(op));
    if (ospd < 4.0f) {
      inc.last_incident_callout_time = g_spcc.sim_time;
      const float od = rd<float>(op, 0x40u);
      const Index avoid =
          g_spcc.is_road_course
              ? (od > my_d ? clip::kGoRt : clip::kGoLt)
              : (od > my_d ? clip::kGoHi : clip::kGoLo);
      spcc_enqueue_cue_00450ec0(13, clip::kCarStop, avoid);
      return;
    }
    if (my_v - ov > 22.0f && ov < my_v * 0.45f) {
      inc.last_incident_callout_time = g_spcc.sim_time;
      spcc_enqueue_cue_00450ec0(13, clip::kSlowCar);
      return;
    }
  }
}

// ---------------------------------------------------------------------------
// Cue channel queueing policy:
//   - Channel 1 (HI LO traffic): ephemeral live state; newest call replaces
//     stale pending call and expires quickly so old "car inside" calls never
//     pile up.
//   - Channel 13 (INCIDENT): short TTL (5s) so stale slow-car calls expire.
//   - Persistent event channels (FLAG, PITS, SERVICING, DAMAGE, SF): FIFO
//     queueing with generous TTL (15s) so sequential callouts (e.g. speeding
//     warning -> clear of pit road -> don't merge yet) always play in order.
// ---------------------------------------------------------------------------
bool is_ephemeral_channel(Index channel) { return channel == 1; }

double channel_cue_ttl_sec(Index channel) {
  if (channel == 1)
    return 2.5;
  if (channel == 13)
    return 5.0;
  return 15.0;
}

void purge_expired_channel_cues() {
  const double now = g_spcc.sim_time;
  for (Index i = 0; i < kNumChannels; ++i) {
    auto &ch = g_spcc.channels[i];
    const double ttl = channel_cue_ttl_sec(i);
    while (!ch.empty() && (now - ch.front().enqueue_time) > ttl) {
      ch.pop_front();
    }
  }
}

// ---------------------------------------------------------------------------
// Stock 0044C5D0: select highest-priority queued cue channel (FIFO tie-break).
// ---------------------------------------------------------------------------
Index select_highest_priority_channel_0044c5d0() {
  purge_expired_channel_cues();
  Index best_prio = 0x7fff;
  std::uint64_t best_seq = UINT64_MAX;
  Index best_ch = -1;
  for (Index i = 0; i < kNumChannels; ++i) {
    const auto &ch = g_spcc.channels[i];
    if (ch.empty())
      continue;
    const auto &front = ch.front();
    const Index p = front.priority;
    if (priority_better_00450160(p, best_prio) ||
        (p == best_prio && front.seq < best_seq)) {
      best_prio = p;
      best_seq = front.seq;
      best_ch = i;
    }
  }
  return best_ch;
}

bool any_channel_busy_hold_0044c620() {
  for (Index i = 0; i < kNumChannels; ++i) {
    if (g_spcc.channels[i].busy_hold)
      return true;
  }
  return false;
}

// Stock 0044C740: weighted RADON1..4 radio key-on click.
Index pick_radio_click(Index base_clip) {
  const Index r = std::rand() % 1000;
  if (r < 600)
    return base_clip;
  if (r < 920)
    return base_clip + 1;
  if (r < 980)
    return base_clip + 2;
  return base_clip + 3;
}

} // namespace

// ===========================================================================
// Public SPCC API (matching stock NR2003.exe addresses)
// ===========================================================================

// Stock NR2003.exe 004502A0: initialize SPCC manager, sub-modules, and queue.
void __cdecl spcc_manager_init_004502a0() {
  g_spcc.initialized = true;
  g_spcc.session_kind = network::selected_session_kind_00567280();
  g_spcc.is_road_course = (rd<Word>(main_zero(0x00bdbd00u), 0u) == 5u);
  g_spcc.car_facing_forward = true;
  g_spcc.spin_timer_started = false;
  g_spcc.sim_time = 0.0;
  g_spcc.session_start_time = 0.0;
  g_spcc.topic_mask = rd<Word>(main_zero(0x00898914u), 0u);

  for (auto &ch : g_spcc.channels) {
    ch.clear();
  }
  g_spcc.next_cue_seq = 1;
  std::memset(g_spcc.clip_played_once, 0, sizeof(g_spcc.clip_played_once));

  auto &r = g_spcc.radio;
  r.active_gen.store(++r.play_gen, std::memory_order_release);
  r.playing.store(false, std::memory_order_release);
  r.clip_in_flight.store(false, std::memory_order_release);
  r.sequence_done_pending.store(false, std::memory_order_release);
  r.current_clip_idx.store(-1, std::memory_order_release);
  r.playlist_count = 0;
  r.text_timer_ticks = 0;
  r.text_active = false;
  r.voice_active_for_cue = false;
  r.radio_open = false;
  r.speech_played_since_open = false;
  r.current_is_click = false;
  r.next_dispatch_tick = network::background_count_005f7cb0();

  g_spcc.hilo = HiLoModule{};
  g_spcc.flag = FlagModule{};
  g_spcc.pits = PitsModule{};
  g_spcc.sf_fuel = SfFuelModule{};
  g_spcc.damage = DamageModule{};
  g_spcc.pos = PositionModule{};
  g_spcc.incident = IncidentModule{};

  set_session_voice_text_004548f0(nullptr);
}

// Stock NR2003.exe 00450330: shutdown SPCC manager.
void __cdecl spcc_manager_shutdown_00450330() {
  auto &r = g_spcc.radio;
  r.active_gen.store(++r.play_gen, std::memory_order_release);
  r.playing.store(false, std::memory_order_release);
  r.clip_in_flight.store(false, std::memory_order_release);
  r.sequence_done_pending.store(false, std::memory_order_release);
  r.current_clip_idx.store(-1, std::memory_order_release);
  r.text_active = false;
  r.text_timer_ticks = 0;
  r.radio_open = false;
  r.speech_played_since_open = false;
  g_spcc.initialized = false;
  set_session_voice_text_004548f0(nullptr);
}

// Stock NR2003.exe 00450370: reset sub-modules on car reset.
void __cdecl spcc_reset_on_car_reset_00450370() {
  g_spcc.hilo = HiLoModule{};
  g_spcc.pits.was_in_pit_for_exit = false;
  g_spcc.pits.limit_called_this_visit = false;
  g_spcc.pits.speeding_warned_this_visit = false;
  g_spcc.pits.exit_called_this_visit = false;
  g_spcc.pits.prev_not_approaching = true;
  g_spcc.pits.prev_in_pit_stall = false;
  g_spcc.pits.merge_state = 0;
  g_spcc.pits.merge_timer = -1.0;
  g_spcc.sf_fuel.prev_s = -1.0f;
  g_spcc.damage = DamageModule{};
  g_spcc.car_facing_forward = true;
  g_spcc.spin_timer_started = false;
  // Clear transient traffic/damage/pit/incident queues from before reset.
  g_spcc.channels[1].clear();
  g_spcc.channels[7].clear();
  g_spcc.channels[10].clear();
  g_spcc.channels[13].clear();
}

// Stock NR2003.exe 004503A0 -> 00447AB0: pit servicing event callouts.
void __cdecl spcc_notify_pit_service_004503a0(std::int32_t event_code) {
  switch (event_code) {
  case 1:
    spcc_enqueue_cue_00450ec0(11, clip::k2FarLeft);
    break;
  case 2:
    spcc_enqueue_cue_00450ec0(11, clip::k2FarRt);
    break;
  case 3:
    spcc_enqueue_cue_00450ec0(11, clip::k2FarUp);
    break;
  case 4:
    spcc_enqueue_cue_00450ec0(11, clip::k2FarBack);
    break;
  case 5:
    spcc_enqueue_cue_00450ec0(11, clip::kTkAWhile);
    break;
  case 6:
    enqueue_weighted_00451020(11, clip::kGo6, 50, clip::kGo3, 50);
    break;
  case 7:
    spcc_enqueue_cue_00450ec0(11, clip::kCantFix);
    break;
  default:
    break;
  }
}

// Stock NR2003.exe 00450EC0: enqueue up to 6 clips on a cue channel (1..14).
void __cdecl spcc_enqueue_cue_00450ec0(std::int32_t channel,
                                       std::int32_t clip0, std::int32_t clip1,
                                       std::int32_t clip2, std::int32_t clip3,
                                       std::int32_t clip4, std::int32_t clip5) {
  if (channel <= 0 || channel >= kNumChannels)
    return;

  // Stock 00450EC3..00450ED9: only enqueue while live driving (phase 4, req 3).
  if (game_background_phase_0055a5a0() != 4 ||
      game_background_request_0055a5c0() != 3) {
    return;
  }

  // Respect topic mask (00450F4F..00450F61).
  if ((kChannelMasks[channel] & g_spcc.topic_mask) != 0u)
    return;

  if (clip0 < 0 || clip0 >= 403)
    return;

  const auto &def = session_voice_definitions_0072e394.rows[clip0];

  // Unless priority/group == 3 (critical bypass), check voice/text enabled and chatter level.
  if (def.group_10 != 3u) {
    if (menus::audio_flag_0089e458 == 0 && menus::audio_flag_008a1a44 == 0)
      return;
    if (static_cast<Index>(def.group_10) > menus::audio_selection_007325a4)
      return;
  }

  // Stock 00450F98: one-shot flag (bit 1 in flags, bit 0 = already played).
  if ((def.flags & 2u) != 0u && g_spcc.clip_played_once[clip0])
    return;

  auto &ch = g_spcc.channels[channel];
  const Index new_prio = static_cast<Index>(def.value_0c);

  CueEntry entry{};
  entry.priority = new_prio;
  entry.clips[0] = clip0;
  entry.clips[1] = clip1;
  entry.clips[2] = clip2;
  entry.clips[3] = clip3;
  entry.clips[4] = clip4;
  entry.clips[5] = clip5;
  entry.enqueue_time = g_spcc.sim_time;
  entry.seq = g_spcc.next_cue_seq++;

  if (is_ephemeral_channel(channel)) {
    // Live traffic state (HI LO): latest state supersedes any unplayed call.
    ch.replace_all(entry);
    return;
  }

  // Persistent/sequential event channels: avoid exact consecutive duplicates,
  // otherwise append to FIFO queue so back-to-back callouts play in order.
  if (!ch.empty()) {
    const auto &prev = ch.back();
    if (std::memcmp(prev.clips, entry.clips, sizeof(entry.clips)) == 0)
      return;
  }
  ch.push_back(entry);
}

// Stock NR2003.exe 0044E6E0: flag state diff callouts.
void __cdecl spcc_flag_diff_0044e6e0(const void *old_flags_ptr,
                                     const void *new_flags_ptr) {
  if (!old_flags_ptr || !new_flags_ptr)
    return;
  const std::uint16_t old_f = *static_cast<const std::uint16_t *>(old_flags_ptr);
  const std::uint16_t new_f = *static_cast<const std::uint16_t *>(new_flags_ptr);
  const std::uint16_t diff = static_cast<std::uint16_t>(old_f ^ new_f);
  if (diff == 0u)
    return;

  auto &fl = g_spcc.flag;

  // Yellow / Caution (bit 8 = 0x0100 or bit 3 = 0x0008).
  if (((diff & 0x0100u) != 0u && (new_f & 0x0100u) != 0u) ||
      ((diff & 0x0008u) != 0u && (new_f & 0x0008u) != 0u)) {
    fl.under_yellow = true;
    fl.one_to_green_called = false;
    const Index debris_clip = ((new_f & 0x0040u) != 0u) ? clip::kDebris : -1;
    if (g_spcc.session_kind == 7) {
      spcc_enqueue_cue_00450ec0(4, clip::kYelOut, clip::kRaceLine, debris_clip);
    } else {
      spcc_enqueue_cue_00450ec0(4, clip::kYelOut, debris_clip);
    }
  } else if ((diff & 0x0008u) != 0u && (new_f & 0x0008u) == 0u) {
    fl.under_yellow = false;
  }

  // 1 to green / restart aborted (bit 9 = 0x0200).
  if (g_spcc.session_kind == 7 && (diff & 0x0200u) != 0u) {
    if ((old_f & 0x0200u) != 0u && (new_f & 0x0008u) != 0u) {
      spcc_enqueue_cue_00450ec0(4, clip::kNoGreen);
    } else if ((new_f & 0x0200u) != 0u && (old_f & 0x0008u) != 0u &&
               !fl.one_to_green_called) {
      fl.one_to_green_called = true;
      spcc_enqueue_cue_00450ec0(4, clip::k1ToGreen);
    }
  }

  // Green flag (bit 2 = 0x0004).
  if ((diff & 0x0004u) != 0u && (new_f & 0x0004u) != 0u) {
    fl.under_yellow = false;
    fl.last_green_time = g_spcc.sim_time;
    if (fl.first_green) {
      fl.first_green = false;
      if (g_spcc.session_kind != 5 && g_spcc.session_kind != 6) {
        spcc_enqueue_cue_00450ec0(4, clip::kGreen, clip::kGreen3);
      }
    } else {
      spcc_enqueue_cue_00450ec0(4, clip::kGreen3);
    }
  }

  // Black flag (bit 7 = 0x0080).
  if ((diff & 0x0080u) != 0u && (new_f & 0x0080u) != 0u) {
    spcc_enqueue_cue_00450ec0(4, clip::kBlackFlg);
  }
}

// ---------------------------------------------------------------------------
// Sub-module 6: SF CROSSING & FUEL (lap time, personal best, low/out of fuel)
// Stock NR2003.exe 00451B00..00452C00
// ---------------------------------------------------------------------------
void tick_sf_fuel_00451b00(const Byte *player_car) {
  auto &sf = g_spcc.sf_fuel;
  if (!player_car)
    return;

  // Monitor start/finish crossing via track_dist wraparound (s: >75% -> <25%).
  const auto *phys = rd<const Byte *>(player_car, 0x5aeu);
  const float track_len = nr::physics::track_length_00516e1a();
  if (phys && track_len > 100.0f && !is_car_in_pit(player_car)) {
    const float cur_s = rd<float>(phys, 0x3cu);
    if (sf.last_lap_count < 0) {
      sf.last_lap_count = 0;
      sf.last_lap_time_sec = g_spcc.sim_time;
      sf.prev_s = cur_s;
    }
    if (sf.prev_s >= 0.0f && sf.prev_s > track_len * 0.75f &&
        cur_s < track_len * 0.25f) {
      const double lap_sec = g_spcc.sim_time - sf.last_lap_time_sec;
      sf.last_lap_time_sec = g_spcc.sim_time;
      ++sf.last_lap_count;
      if (lap_sec > 8.0 && lap_sec < 300.0) {
        const Index lap_ms = static_cast<Index>(lap_sec * 1000.0 + 0.5);
        if (sf.best_lap_time_sec <= 0.0 || lap_sec < sf.best_lap_time_sec) {
          const bool had_best = sf.best_lap_time_sec > 0.0;
          sf.best_lap_time_sec = lap_sec;
          if (had_best) {
            spcc_enqueue_cue_00450ec0(5, clip::kNewRecrd, clip::kLapTimePseudo,
                                      lap_ms);
          } else {
            spcc_enqueue_cue_00450ec0(5, clip::kLapTimePseudo, lap_ms);
          }
        } else {
          spcc_enqueue_cue_00450ec0(5, clip::kLapTimePseudo, lap_ms);
        }
      }
    }
    sf.prev_s = cur_s;
  }

  // Fuel level check from live telemetry (0x00BF6482 + 0x50 or setup fuel).
  // Reset fuel warnings when refueled in pits.
  if (is_car_in_pit(player_car)) {
    sf.fuel_low_called = false;
    sf.fuel_out_called = false;
  }
}

// Stock NR2003.exe 004504D0: SPCC logic tick (runs at 36 Hz).
void __cdecl spcc_logic_tick_004504d0() {
  if (!g_spcc.initialized)
    spcc_manager_init_004502a0();

  const Index rate = std::max<Index>(1, network::task_rate_005f7c50());
  g_spcc.sim_time += 1.0 / static_cast<double>(rate);
  g_spcc.is_road_course = (rd<Word>(main_zero(0x00bdbd00u), 0u) == 5u);

  if (game_background_phase_0055a5a0() != 4)
    return;

  const Byte *player_car = get_player_car();
  update_facing_forward_004503d0(player_car);

  const float track_len = nr::physics::track_length_00516e1a();

  // Evaluate core SPCC sub-modules.
  tick_hilo_00448640(player_car, track_len);
  tick_flag_eval_0044dfb0();
  tick_pits_0044cae0(player_car, track_len);
  tick_damage_00447170(player_car);
  tick_incident_004494f0(player_car, track_len);
  tick_sf_fuel_00451b00(player_car);
}

// Stock NR2003.exe 00453170 -> 004546D0: WAV playback & text timer tick.
void __cdecl spcc_audio_tick_00453170() {
  if (session_voice_active_0089e46c == 0) {
    set_session_voice_text_004548f0(nullptr);
    return;
  }

  auto &r = g_spcc.radio;

  // Handle completed WAV sequence signaled by mixer callback.
  if (r.sequence_done_pending.exchange(false, std::memory_order_acq_rel)) {
    on_cue_sequence_finished_0044c640();
  }

  // Update radio text display timer (004546DD..004547CB).
  if (r.text_active) {
    if (r.text_timer_ticks > 0) {
      --r.text_timer_ticks;
    }
    if (r.text_timer_ticks <= 0) {
      r.text_active = false;
      set_session_voice_text_004548f0(nullptr);
      if (!r.voice_active_for_cue && r.playing.load(std::memory_order_acquire)) {
        r.playing.store(false, std::memory_order_release);
        on_cue_sequence_finished_0044c640();
      }
    }
  }

  // Launch next WAV clip in playlist when previous clip finishes (00454720..00454860).
  if (r.voice_active_for_cue && r.playing.load(std::memory_order_acquire) &&
      !r.clip_in_flight.load(std::memory_order_acquire)) {
    const Index idx = r.current_clip_idx.load(std::memory_order_acquire);
    if (idx >= 0 && idx < r.playlist_count) {
      const bool is_last = (idx == r.playlist_count - 1);
      r.clip_in_flight.store(true, std::memory_order_release);
      if (play_single_clip_voice(r.playlist[idx], is_last)) {
        if (!r.current_is_click) {
          r.speech_played_since_open = true;
        }
      } else {
        // Fallback if WAV failed to start: advance immediately.
        r.clip_in_flight.store(false, std::memory_order_release);
        if (is_last) {
          r.playing.store(false, std::memory_order_release);
          r.current_clip_idx.store(-1, std::memory_order_release);
          on_cue_sequence_finished_0044c640();
        } else {
          r.current_clip_idx.store(idx + 1, std::memory_order_release);
        }
      }
    }
  }
}

// Stock NR2003.exe 0044C6C0: cue dispatcher + radio click/static.
void __cdecl spcc_cue_dispatch_0044c6c0() {
  auto &r = g_spcc.radio;
  if (session_voice_active_0089e46c == 0) {
    r.radio_open = false;
    r.speech_played_since_open = false;
    return;
  }
  if (r.sequence_done_pending.exchange(false, std::memory_order_acq_rel)) {
    on_cue_sequence_finished_0044c640();
  }
  if (r.playing.load(std::memory_order_acquire))
    return;

  const bool voice_enabled = menus::audio_flag_008a1a44 != 0;
  const bool text_enabled = menus::audio_flag_0089e458 != 0;

  // Find highest-priority queued cue (FIFO tie-break) that has playable content.
  // Stock 0044C6C0 dispatches queued cues immediately once the previous cue
  // finishes, without closing the radio or adding an artificial delay.
  Index ch_idx = -1;
  Index valid_speech_count = 0;
  for (;;) {
    ch_idx = select_highest_priority_channel_0044c5d0();
    if (ch_idx < 0)
      break;

    auto &ch = g_spcc.channels[ch_idx];
    const auto &front = ch.front();
    Index count = 0;
    for (Index i = 0; i < 6; ++i) {
      if (front.clips[i] < 0)
        break;
      count = i + 1;
    }

    Index validated[32]{};
    valid_speech_count =
        voice_enabled
            ? build_validated_speech_playlist(front.clips, count, validated, 32)
            : 0;

    bool has_text = false;
    if (text_enabled && count > 0) {
      wchar_t text_probe[512]{};
      format_radio_text_00453fd0(text_probe, 512, front.clips, count);
      has_text = (text_probe[0] != L'\0');
    }

    if (valid_speech_count > 0 || has_text)
      break;

    // Discard empty / unplayable cue so RADON/RADOFF never plays without speech.
    ch.pop_front();
  }

  if (ch_idx < 0) {
    // Queue empty: if radio is open and no channel holds it, close with RADOFF
    // ONLY if speech actually played while the radio was open.
    if (r.radio_open && !any_channel_busy_hold_0044c620()) {
      const bool should_play_radoff =
          voice_enabled && r.speech_played_since_open;
      r.radio_open = false;
      r.speech_played_since_open = false;
      if (should_play_radoff) {
        const Index click_clip = pick_radio_click(clip::kRadOff1);
        if (ensure_voice_resource(click_clip) != nullptr) {
          start_radio_playback_00453a10(&click_clip, 1, true);
        }
      }
    }
    return;
  }

  // Radio closed -> open with RADON1..4 click ONLY when voice is enabled and
  // at least one valid, successfully-loaded speech clip is ready to follow.
  if (!r.radio_open && voice_enabled && valid_speech_count > 0) {
    const Index click_clip = pick_radio_click(clip::kRadOn1);
    if (ensure_voice_resource(click_clip) != nullptr) {
      r.radio_open = true;
      r.speech_played_since_open = false;
      start_radio_playback_00453a10(&click_clip, 1, true);
      return;
    }
  }

  // Pop front cue from highest-priority channel and play (0044C6EB..0044C718).
  auto &ch = g_spcc.channels[ch_idx];
  const CueEntry cue = ch.front();
  ch.pop_front();

  Index clips[6]{};
  Index count = 0;
  for (Index i = 0; i < 6; ++i) {
    clips[i] = cue.clips[i];
    if (clips[i] >= 0 && count == i)
      count = i + 1;
  }

  if (count > 0 && clips[0] >= 0 && clips[0] < 403) {
    g_spcc.clip_played_once[clips[0]] = true;
  }

  start_radio_playback_00453a10(clips, count, false);
}

// ===========================================================================
// gameplay_vtable_006ecec8 entry points (0x0086BE08)
// ===========================================================================

// Stock 0041AE70: vtable[2] (+0x08)
void __fastcall spcc_vtable_init_0041ae70(void *self, void *) {
  if (self) {
    wr<Byte>(self, 0x24u, 1u);
    for (Word off = 0x04u; off <= 0x20u; off += 4u)
      wr<Word>(self, off, 0u);
  }
  spcc_manager_init_004502a0();
}

// Stock 0041AEA0: vtable[3] (+0x0C)
void __fastcall spcc_vtable_shutdown_0041aea0(void *, void *) {
  spcc_manager_shutdown_00450330();
}

// Stock 0041AEB0: vtable[8] (+0x20)
void __fastcall spcc_vtable_tick_0041aeb0(void *self, void *) {
  if (self) {
    Byte cnt = static_cast<Byte>(rd<Byte>(self, 0x24u) + 1u);
    if (cnt > 5u)
      cnt = 1u;
    wr<Byte>(self, 0x24u, cnt);
  }
  spcc_logic_tick_004504d0();
  spcc_audio_tick_00453170();
  spcc_cue_dispatch_0044c6c0();
}

// Stock 0041AEE0: vtable[11] (+0x2C)
void __fastcall spcc_vtable_flag_diff_0041aee0(void *, void *,
                                               const void *old_flags,
                                               const void *new_flags) {
  spcc_flag_diff_0044e6e0(old_flags, new_flags);
}

} // namespace nr2003::core
