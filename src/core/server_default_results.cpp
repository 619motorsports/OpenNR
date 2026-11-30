#include "menus/session_result_base_empty.h"
#include "menus/session_result_empty_slot.h"
#include "network/recording_grid_internal.h"
#include "network/recording_results.h"
#include "network/recording_session_results.h"
#include "network/rts_ring.h"
#include "network/server_context_lifecycle.h"
#include "runtime/rts.h"
#include "server_race_restore_providers.h"
#include "session_result_native_startup.h"
#include <Windows.h>
#include <cstring>
#include <intrin.h>

namespace nr2003::core {
double __cdecl server_random_uniform_005f51c0(std::uint32_t);
long double __cdecl server_random_normal_005f51f0(std::uint32_t);
} // namespace nr2003::core

namespace nr2003::server {

struct StartupModel;
struct StartupSession;
struct StartupSimulation;
struct StartupTrackRules;
struct StartupNamedRecord797ae8;
extern StartupModel startup_model_0076e690;
extern std::uint8_t track_range_directory_00bdae08[];
extern StartupSimulation *volatile simulation_interface_00bdfea0;
extern StartupNamedRecord797ae8 *volatile *volatile startup_slot_00bdfec8;
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t race_configuration_00beada8[];
extern std::uint8_t race_clock_modes_00beae13[];
extern std::uint8_t rule_model_records_00acbaa0[];
extern void *selected_model_0075fba8;
volatile std::int32_t result_stage_bound_0074b75c = -1;

StartupModel *__cdecl model_interface_005385c0();
StartupSession *__cdecl server_session_interface_005385d0();
StartupTrackRules *__cdecl race_interface_005385f0();
std::uint32_t __fastcall initialize_startup_model_00539f70(StartupModel *);
bool __cdecl next_enabled_model_004f5a80(void **);
bool __cdecl next_state_context_005c28c0(std::uint8_t **);
std::int32_t __cdecl context_mode_005c2830(void *);
std::int32_t __cdecl race_phase_00544970();
std::int32_t __cdecl race_mode_005094c0();
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
std::int32_t __cdecl server_session_laps_00509510();
long double __cdecl race_clock_00509530();
void __cdecl pure_call_006c45d0();
struct TrackRangeDirectory;
extern "C" std::uint32_t __fastcall
server_result_test_slow_range(TrackRangeDirectory *, void *, const void *,
                              std::int32_t);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_result_test_slow_range@16=?test_slow_range_00536470@server@nr2003@@YEIPAUTrackRangeDirectory@12@PBXH@Z")
extern volatile LCID crt_ctype_locale_00f9e418;
extern volatile std::int32_t crt_locale_writers_00fadcec;
extern volatile LONG crt_locale_readers_00fadcf0;
void __cdecl crt_lock_006cfd46(std::int32_t);
void __cdecl crt_unlock_006cfda7(std::int32_t);
int __cdecl crt_locale_lower_006c5dd3(int);
std::uint32_t __cdecl interrupt_count_005f77e0();
std::int32_t __cdecl context_state_005c2850(const void *);
void __cdecl format_socket_status_00619150(char *, std::int32_t, std::int32_t,
                                           const char *);
struct StartupInterface86aea0;
extern StartupInterface86aea0 *volatile startup_slot_00bdfeb4;
float __cdecl track_length_0051692a();
bool __cdecl in_server_005f83a0();
struct StartupLapRecords;
extern "C" std::int32_t __fastcall
server_result_lap_count(const StartupLapRecords *, void *, std::int32_t);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_result_lap_count@12=?lap_count_00543ed0@server@nr2003@@YEHPBUStartupLapRecords@12@H@Z")
std::int32_t __cdecl track_name_index_00594fe0(const char *name);

std::int32_t __cdecl compare_track_name_prefix_006d7ba0(const char *left,
                                                        const char *right,
                                                        std::uint32_t count) {
  if (count == 0)
    return 0;
  const bool localized = crt_ctype_locale_00f9e418 != 0;
  bool locked = false;
  if (localized) {
    InterlockedIncrement(&crt_locale_readers_00fadcf0);
    locked = crt_locale_writers_00fadcec > 0;
    if (locked) {
      InterlockedDecrement(&crt_locale_readers_00fadcf0);
      crt_lock_006cfd46(19);
    }
  }

  unsigned a, b;
  do {
    a = static_cast<unsigned char>(*left++);
    b = static_cast<unsigned char>(*right++);
    if (!a || !b)
      break;
    if (localized) {
      b = crt_locale_lower_006c5dd3(b);
      a = crt_locale_lower_006c5dd3(a);
    } else {
      if (a >= 'A' && a <= 'Z')
        a += 'a' - 'A';
      if (b >= 'A' && b <= 'Z')
        b += 'a' - 'A';
    }
  } while (a == b && --count != 0);
  const auto result = a == b ? 0 : a < b ? -1 : 1;
  if (locked)
    crt_unlock_006cfda7(19);
  else if (localized)
    InterlockedDecrement(&crt_locale_readers_00fadcf0);
  return result;
}

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using network::grid_detail::add;
using network::grid_detail::address;
using network::grid_detail::pointer;
using network::grid_detail::word;

volatile Byte &byte(const void *object, Word offset) {
  return network::recording_byte(address(object) + offset);
}

volatile Word &server_word(Word native_address) {
  return word(server_zero_state_00760000, native_address - 0x00760000u);
}

network::RecordedGridView *grid(ServerResults *results) {
  return static_cast<network::RecordedGridView *>(add(results, 0x10332));
}

using Release = void(__thiscall *)(void *);
using Query = Word(__thiscall *)(ServerResults *);
using SignedQuery = std::int32_t(__thiscall *)(ServerResults *);
using Grid = void *(__thiscall *)(ServerResults *, Word);
using CurrentGrid = void *(__thiscall *)(ServerResults *);
using AllocateRank = Word(__thiscall *)(ServerResults *, Word, Word);

template <class Method> Method method(Word table, Word offset) {
  return reinterpret_cast<Method>(word(pointer(table), offset));
}

void release_interface(void *receiver) {
  method<Release>(word(receiver), 4)(receiver);
}

// 005C3300 with no payload filter, as used by the two result transfers.
bool result_transfer_pending(Byte *context, Byte kind) {
  auto *const queue = context + 0xb6;
  for (int index = 0; auto *record = ::ringbufPeekNFromTail(queue, index);
       ++index) {
    if (byte(record, 0x21) == kind)
      return true;
  }
  return false;
}

// 005C3270 borrows the caller-owned payload rather than copying into the
// internal pool.
bool submit_result_transfer(Byte *context, Byte kind, Word size,
                            const void *payload) {
  auto *const queue = context + 0xb6;
  auto *const record = ::ringbufHead(queue);
  if (!record)
    return false;
  word(record) = size;
  for (Word offset = 4; offset != 0x14; offset += 4)
    word(record, offset) = 0;
  word(record, 0x14) = address(payload);
  word(record, 0x18) = 0;
  word(record, 0x1c) = interrupt_count_005f77e0();
  byte(record, 0x20) = 0;
  byte(record, 0x21) = kind;
  const auto tag = static_cast<Byte>(byte(context, 0x5de) + 1);
  byte(context, 0x5de) = tag;
  byte(record, 0x22) = tag;
  const auto pending = static_cast<std::int32_t>(word(context, 0x2a));
  byte(record, 0x23) = 0;
  if (pending <= 0)
    word(context, 0x2a) = 1;
  ::ringbufAdvanceHead(queue, 1);
  return true;
}

Byte *result_recipient(const void *model) {
  auto *const context = static_cast<Byte *>(pointer(word(model, 0x138f)));
  if (!context || !byte(model, 0x59a))
    return nullptr;
  return server_word(0x00be0213u + context_index_005c2920(context) * 0x3ecu) ==
                 3
             ? context
             : nullptr;
}

void copy_forward(void *destination, const void *source, Word size) {
  __movsd(static_cast<unsigned long *>(destination),
          static_cast<const unsigned long *>(source), size / 4);
  __movsb(static_cast<Byte *>(destination) + (size & ~3u),
          static_cast<const Byte *>(source) + (size & ~3u), size & 3u);
}

std::int16_t stage_kind(const void *config, Word index) {
  return *reinterpret_cast<const volatile std::int16_t *>(address(config) +
                                                          0x6bu + 8u * index);
}

std::int32_t first_race_stage() { // 00539690
  std::int32_t stage = 0;
  while (stage < static_cast<std::int32_t>(server_word(0x00beae0f))) {
    const auto kind = stage_kind(race_configuration_00beada8, stage);
    if (kind == 5 || kind == 6)
      break;
    ++stage;
  }
  return stage < static_cast<std::int32_t>(server_word(0x00beae0f)) ? stage
                                                                    : -1;
}

const float result_sample_zero = 0.0f;
const float result_sample_one = 1.0f;
const float result_sample_lower = -4.0f;
const float result_sample_upper = 4.0f;

// Server 004F6920 with the no-write argument used by 005946F0. Its gate has no
// native writers.
__declspec(naked) void __cdecl sample_result_weight(const void *, Word) {
  __asm {
        push esi
        mov esi, [esp + 8]
        mov eax, [esp + 0ch]
        lea eax, [eax + eax * 2 + 0ch]
        lea esi, [esi + eax * 4]
        push 0
        call core::server_random_normal_005f51f0
        add esp, 4
    accept_sample:
        fcom dword ptr [result_sample_lower]
        fnstsw ax
        test ah, 5
        jnp reject_sample
        fcom dword ptr [result_sample_upper]
        fnstsw ax
        and eax, 4100h
        jnz scale_sample
    reject_sample:
        fstp st(0)
        push 0
        call core::server_random_normal_005f51f0
        add esp, 4
        jmp accept_sample
    scale_sample:
        fmul dword ptr [esi + 4]
        fadd dword ptr [esi]
        fsub dword ptr [result_sample_one]
        pop esi
        ret
  }
}

// Server 006C4B28: consume ST0 using the x87 control word and return EDX:EAX.
__declspec(naked) void __cdecl truncate_result_weight() {
  __asm {
        sub esp, 12
        fstcw word ptr [esp + 10]
        mov ax, [esp + 10]
        or ah, 0ch
        mov [esp + 8], ax
        fldcw word ptr [esp + 8]
        fistp qword ptr [esp]
        fldcw word ptr [esp + 10]
        mov eax, [esp]
        mov edx, [esp + 4]
        add esp, 12
        ret
  }
}

std::int32_t sampled_result_weight(const void *weights) {
  float a, b, c, d;
  const float one_and_half = 1.5f, pair_scale = 1.2f, scale = -320.0f;
  __asm {
        push 8
        push weights
        call sample_result_weight
        add esp, 8
        fstp dword ptr a
        push 10
        push weights
        call sample_result_weight
        add esp, 8
        fstp dword ptr b
        push 9
        push weights
        call sample_result_weight
        add esp, 8
        fstp dword ptr c
        push 3
        push weights
        call sample_result_weight
        add esp, 8
        fstp dword ptr d
  }
  const auto mode = server_word(0x00bdad70);
  constexpr Word sample_by_mode[]{5, 6, 6, 6, 7, 4};
  if (mode < 6) {
    const auto index = sample_by_mode[mode];
    __asm {
            push index
            push weights
            call sample_result_weight
            add esp, 8
    }
  } else {
    __asm fld dword ptr[result_sample_zero]
  }
  Word converted;
  __asm {
        fadd dword ptr d
        fmul dword ptr one_and_half
        fld dword ptr c
        fadd dword ptr b
        fmul dword ptr pair_scale
        faddp st(1), st(0)
        fadd dword ptr a
        fmul dword ptr scale
        call truncate_result_weight
        mov converted, eax
  }
  const auto bonus = static_cast<std::int32_t>(50u - converted);
  return bonus < 0 ? 0 : bonus > 99 ? 99 : bonus;
}

std::int32_t uniform_result_weight(bool positive) {
  const double scale = positive ? 99.0 : -99.0;
  std::int32_t converted;
  __asm {
        push 0
        call core::server_random_uniform_005f51c0
        fmul qword ptr scale
        add esp, 4
        call truncate_result_weight
        mov converted, eax
  }
  return converted;
}

// Server 005946F0. Candidates tie in identity order and the first empty row
// ends the insert scan.
void __cdecl fill_stage_rows(void *output, Word limit, Word flag) {
  if (!in_server_005f83a0())
    return;
  struct Candidate {
    std::int32_t weight;
    Byte identity;
  };
  Candidate candidates[48]{};
  std::int32_t present = 0, count = 0;
  for (Word rank = 0; rank != 48; ++rank)
    present += byte(output, 9u + 10u * rank) != 0xff;
  for (Word identity = 0; identity != 48; ++identity) {
    const auto *model = add(rule_model_records_00acbaa0, identity * 0x2214u);
    if (!byte(model, 0x59a) && !byte(model, 0x1182))
      continue;
    const auto &priority = *reinterpret_cast<const volatile std::int16_t *>(
        address(model) + 0x1226u);
    const auto initial_priority = priority;
    if (initial_priority == 0 || model == selected_model_0075fba8)
      continue;
    auto &entry = candidates[identity];
    bool already_present = false;
    for (Word rank = 0; rank != 48; ++rank) {
      if (byte(output, 9u + rank * 10u) != identity)
        continue;
      already_present = byte(model, 0x122a) == byte(output, 8u + rank * 10u);
      break;
    }
    if (already_present)
      continue;
    const auto sampled = byte(model, 0x1232);
    entry.identity = static_cast<Byte>(identity);
    if (sampled)
      entry.weight =
          initial_priority + 250 + sampled_result_weight(add(model, 0x16be));
    else if (!byte(model, 0x59a) && byte(model, 0x1182))
      entry.weight = uniform_result_weight(true);
    else {
      const auto random = uniform_result_weight(false);
      entry.weight = static_cast<std::int32_t>(
          static_cast<Word>(static_cast<Byte>(flag) ? 350 : priority) -
          static_cast<Word>(random));
    }
    ++count;
  }
  const auto available =
      static_cast<std::int32_t>(limit - static_cast<Word>(present));
  if (available < count)
    count = available;
  for (std::int32_t inserted = 0; inserted < count; ++inserted) {
    Candidate *selected = nullptr;
    std::int32_t weight = 0;
    for (auto &entry : candidates)
      if (entry.weight > weight) {
        weight = entry.weight;
        selected = &entry;
      }
    if (!selected)
      return;
    const auto *const model =
        add(rule_model_records_00acbaa0, selected->identity * 0x2214u);
    const auto state = word(model, 0x122a);
    for (Word rank = 0; rank != 48; ++rank) {
      auto *row = add(output, rank * 10u);
      const auto identity = byte(row, 9);
      if (identity == 0xff) {
        network::write_recorded_result_00594060(row, selected->identity, state,
                                                0, 0xc0000000u, 0, 0, 0, 0);
        break;
      }
      if (identity == selected->identity &&
          byte(row, 8) == static_cast<Byte>(state))
        break;
    }
    *selected = {};
  }
}

// Server 00594FE0 scans the live track count and folds at most 32 bytes.
const Byte *result_track_rows() {
  return server_zero_state_00760000 + (0x00d8b4c0 - 0x00760000);
}

const Byte *find_result_track(const char *name) {
  const auto index = track_name_index_00594fe0(name);
  return index < 0 ? nullptr
                   : result_track_rows() + static_cast<Word>(index) * 0x120u;
}

std::int32_t session_rank_limit_00595150(const char *name) {
  const auto *const row = find_result_track(name);
  return row ? static_cast<std::int32_t>(word(row, 0x108)) : 0;
}

bool is_selected_model(Word identity) {
  return add(rule_model_records_00acbaa0, identity * 0x2214u) ==
         static_cast<void *volatile &>(selected_model_0075fba8);
}

void set_rank(ServerResults *results, Word identity, Word rank) {
  word(results, 0x28e76u + identity * 4u) = rank;
  word(results, 0x28f36u + rank * 4u) = identity;
}

void register_models(ServerResults *results, void **cursor,
                     bool use_model_mode) {
  *cursor = nullptr;
  while (next_enabled_model_004f5a80(cursor)) {
    const auto *model = *cursor;
    const auto table = word(results);
    // 0041AB30 replaces CL only; ECX from 004F5A80 held the model pointer.
    const auto mode = use_model_mode ? (address(model) & 0xffffff00u) |
                                           ((byte(model, 0x1234) >> 1) & 1u)
                                     : 0u;
    const auto identity = word(model, 0x5b2);
    method<AllocateRank>(table, 0x58)(results, identity, mode);
  }
}

void __cdecl reset_base(ServerResults *results, std::uint8_t **cursor) {
  for (Word i = 0; i != 9; ++i) {
    network::reset_recorded_results_00593fc0(
        add(results, 0x2cu + i * 0x208u)); // Server 00593AD0
    byte(results, 0x1274u + i) = 0;
  }
  byte(results, 0x10327) = 0;
  *cursor = nullptr;
  while (next_state_context_005c28c0(cursor)) {
    if (context_mode_005c2830(*cursor) != 1) {
      byte(results, 0x10327) = 1;
      break;
    }
  }
  byte(results, 0x1286) = 1;
}

void __cdecl reset_default(ServerResults *results, void **cursor) {
  results->reset_base_00539240();
  grid(results)->clear_00543410(); // Server 00542F20
  __stosd(static_cast<unsigned long *>(add(results, 0x29276)), 0, 108);
  __stosd(static_cast<unsigned long *>(add(results, 0x29426)), 0, 12);
  initialize_startup_model_00539f70(reinterpret_cast<StartupModel *>(results));
  register_models(results, cursor, false);
}

void __cdecl initialize_default(ServerResults *results, void **cursor) {
  results->initialize_stage_005396d0();
  initialize_startup_model_00539f70(reinterpret_cast<StartupModel *>(results));
  register_models(results, cursor, true);
}
} // namespace

// Server 005094F0. The load extends the single-precision field into ST0.
__declspec(noinline) float __cdecl session_seconds_005094f0() {
  race_phase_00544970();
  const auto index = server_word(0x00beae59);
  return *static_cast<volatile float *>(
      add(race_clock_modes_00beae13, index * 8u + 4u));
}

namespace {

// Server 00539340 is a bare RET; it has no stack arguments.
void __cdecl empty_result_phase_00539340() {}

struct ServerResultBaseMethods {
  decltype(&ServerResults::reset_base_00539240) reset;
  decltype(&ServerResults::clear_mode_flags_005392e0) release;
  decltype(&ServerResults::reset_clocks_005392f0) reset_clocks;
  decltype(&empty_result_phase_00539340) empty_phase;
  decltype(&menus::BaseResultSink::empty_0041b370) empty_index[4];
  decltype(&menus::BaseResultSink::empty_0041b3b0) empty[2];
  decltype(&menus::DefaultResultSink::accept_0041b3d0) accept;
  decltype(&pure_call_006c45d0) pure_call[11];
};

struct ServerDefaultResultMethods {
  decltype(&ServerResults::reset_0041ab20) reset;
  decltype(&ServerResults::release_00539680) release;
  decltype(&ServerResults::initialize_0041ab30) initialize;
  decltype(&ServerResults::enter_finalize_00539870) enter_finalize;
  decltype(&ServerResults::clear_context_005398e0) clear_context;
  decltype(&ServerResults::forward_clear_00539910) forward_clear;
  decltype(&ServerResults::forward_clear_00539930) forward_clear_next;
  decltype(&ServerResults::empty_00539920) empty;
  decltype(&ServerResults::update_finalize_00539940) update_finalize;
  decltype(&ServerResults::update_0053ab50) update;
  decltype(&menus::DefaultResultSink::accept_0041b3d0) accept;
  decltype(&ServerResults::grid_005398a0) grid;
  decltype(&ServerResults::current_grid_005398c0) current_grid;
  decltype(&ServerResults::session_index_00539120) session_index;
  decltype(&ServerResults::session_mode_00539130) session_mode;
  decltype(&ServerResults::race_mode_00539140) race_mode;
  decltype(&ServerResults::model_mode_00539150) model_mode;
  decltype(&ServerResults::session_laps_00539160) session_laps;
  decltype(&ServerResults::session_seconds_00539170) session_seconds;
  decltype(&ServerResults::race_clock_00539180) race_clock;
  decltype(&ServerResults::session_count_00539190) session_count;
  decltype(&ServerResults::configuration_005391a0) configuration;
  decltype(&ServerResults::allocate_0041ab90) allocate_rank;
};

static_assert(sizeof(ServerResultBaseMethods) == 0x58);
static_assert(sizeof(ServerDefaultResultMethods) == 0x5c);

constexpr ServerResultBaseMethods result_base_table_006ebc20{
    &ServerResults::reset_base_00539240,
    &ServerResults::clear_mode_flags_005392e0,
    &ServerResults::reset_clocks_005392f0,
    &empty_result_phase_00539340,
    {&menus::BaseResultSink::empty_0041b370,
     &menus::BaseResultSink::empty_0041b380,
     &menus::BaseResultSink::empty_0041b390,
     &menus::BaseResultSink::empty_0041b3a0},
    {&menus::BaseResultSink::empty_0041b3b0,
     &menus::BaseResultSink::empty_0041b3c0},
    &menus::DefaultResultSink::accept_0041b3d0,
    {&pure_call_006c45d0, &pure_call_006c45d0, &pure_call_006c45d0,
     &pure_call_006c45d0, &pure_call_006c45d0, &pure_call_006c45d0,
     &pure_call_006c45d0, &pure_call_006c45d0, &pure_call_006c45d0,
     &pure_call_006c45d0, &pure_call_006c45d0},
};

constexpr ServerDefaultResultMethods result_default_table_006ebbc0{
    &ServerResults::reset_0041ab20,
    &ServerResults::release_00539680,
    &ServerResults::initialize_0041ab30,
    &ServerResults::enter_finalize_00539870,
    &ServerResults::clear_context_005398e0,
    &ServerResults::forward_clear_00539910,
    &ServerResults::forward_clear_00539930,
    &ServerResults::empty_00539920,
    &ServerResults::update_finalize_00539940,
    &ServerResults::update_0053ab50,
    &menus::DefaultResultSink::accept_0041b3d0,
    &ServerResults::grid_005398a0,
    &ServerResults::current_grid_005398c0,
    &ServerResults::session_index_00539120,
    &ServerResults::session_mode_00539130,
    &ServerResults::race_mode_00539140,
    &ServerResults::model_mode_00539150,
    &ServerResults::session_laps_00539160,
    &ServerResults::session_seconds_00539170,
    &ServerResults::race_clock_00539180,
    &ServerResults::session_count_00539190,
    &ServerResults::configuration_005391a0,
    &ServerResults::allocate_0041ab90,
};

// Server 00414E40. This static object does not register a CRT exit callback.
__declspec(noinline) void __cdecl initialize_default_results_00414e40() {
  auto *const results =
      reinterpret_cast<ServerResults *>(&startup_model_0076e690);
  auto &table = *reinterpret_cast<const void *volatile *>(results);
  byte(results, 0x1286) = 0;
  table = &result_base_table_006ebc20;
  grid(results)->initialize_005433c0(
      add(results, 0x10376), add(results, 0x28376), add(results, 0x28676), 48,
      512); // Server 00542ED0
  table = &result_default_table_006ebbc0;
}
} // namespace

std::int32_t __cdecl track_name_index_00594fe0(const char *name) {
  const auto *row = result_track_rows();
  for (std::int32_t i = 0;
       i < static_cast<std::int32_t>(server_word(0x00d944d0));
       ++i, row += 0x120) {
    if (compare_track_name_prefix_006d7ba0(reinterpret_cast<const char *>(row),
                                           name, 32) == 0)
      return i;
  }
  return -1;
}

// Server 00414E30 is slot 210 in crt_initializer_rows.inc.
void __cdecl cpp_initializer_00414e30() {
  initialize_default_results_00414e40();
}

// Server 00538780: release the published race interfaces, with the results
// last.
void __cdecl release_race_interfaces_00538780() {
  for (Word i = 0; i != 26; ++i)
    release_interface(startup_slot_00bdfec8[i]);
  release_interface(simulation_interface_00bdfea0);
  release_interface(race_interface_005385f0());
  release_interface(server_session_interface_005385d0());
  release_interface(model_interface_005385c0());
}

// Server 00538710 and 005387D0 own the previous stage snapshot.
void __cdecl reset_race_interfaces_00538710() {
  auto invoke = [](void *receiver) {
    method<Release>(word(receiver), 0)(receiver);
  };
  invoke(model_interface_005385c0());
  invoke(server_session_interface_005385d0());
  invoke(race_interface_005385f0());
  invoke(simulation_interface_00bdfea0);
  for (Word i = 0; i != 26; ++i) {
    word(startup_slot_00bdfec8[i], 0x24) = i;
    word(startup_slot_00bdfec8[i], 0x28) = 0;
  }
  word(startup_slot_00bdfec8[0], 0x28) = 2;
  word(startup_slot_00bdfec8[0], 0x2e) = 0;
  const auto length = track_length_0051692a();
  *reinterpret_cast<volatile float *>(add(startup_slot_00bdfec8[0], 0x32)) =
      length;
  for (Word i = 0; i != 26; ++i) {
    word(startup_slot_00bdfec8[i], 0x24) = i;
    auto *const receiver = startup_slot_00bdfec8[i];
    method<Release>(word(receiver), 0)(receiver);
  }
  server_word(0x00bdfed4) = 0;
  result_stage_bound_0074b75c = -1;
}

void __cdecl initialize_race_interfaces_005387d0() {
  auto invoke = [](void *receiver) {
    method<Release>(word(receiver), 8)(receiver);
  };
  invoke(model_interface_005385c0());
  invoke(server_session_interface_005385d0());
  invoke(race_interface_005385f0());
  invoke(simulation_interface_00bdfea0);
  for (Word i = 0; i != 26; ++i)
    invoke(startup_slot_00bdfec8[i]);
  race_phase_00544970();
  server_word(0x00bdfed4) = server_word(0x00beae5d);
  race_phase_00544970();
  result_stage_bound_0074b75c =
      static_cast<std::int32_t>(server_word(0x00beae59));
}

// The two reset entries and the initializer expose their original S-4 cursor.
__declspec(naked) void __thiscall ServerResults::reset_base_00539240() {
  __asm {
        push ecx
        mov eax, esp
        push eax
        push ecx
        call reset_base
        add esp, 8
        pop ecx
        ret
  }
}

__declspec(naked) void __thiscall ServerResults::reset_0041ab20() {
  __asm jmp ServerResults::reset_00539600
}

__declspec(naked) void __thiscall ServerResults::reset_00539600() {
  __asm {
        push ecx
        mov eax, esp
        push eax
        push ecx
        call reset_default
        add esp, 8
        pop ecx
        ret
  }
}

__declspec(naked) void __thiscall ServerResults::initialize_0041ab30() {
  __asm {
        push ecx
        mov eax, esp
        push eax
        push ecx
        call initialize_default
        add esp, 8
        pop ecx
        ret
  }
}

__declspec(naked) void __thiscall ServerResults::clear_mode_flags_005392e0() {
  __asm {
        xor al, al
        mov byte ptr [ecx + 1286h], al
        mov byte ptr [ecx + 10327h], al
        ret
  }
}

__declspec(naked) void __thiscall ServerResults::release_00539680() {
  __asm jmp ServerResults::clear_mode_flags_005392e0
}

void __thiscall ServerResults::reset_clocks_005392f0() {
  word(this, 0x1c) = 0;
  word(this, 0x20) = 0;
  word(this, 0x0c) = 0;
  word(this, 0x10) = 0;
  word(this, 0x24) = 0;
  word(this, 0x28) = 0;
  word(this, 0x04) = 0;
  word(this, 0x08) = 0x40000000u;
  word(this, 0x14) = 0;
  word(this, 0x18) = 0x40000000u;
  byte(this, 0x127d) = 0;
  word(this, 0x127e) = server_word(0x00bdad70);
  word(this, 0x1282) = server_word(0x00bdce50);
}

namespace {
void __cdecl initialize_stage(ServerResults *results, volatile Word *cursor) {
  results->reset_clocks_005392f0();
  auto stage = results->session_index_00539120();
  if (static_cast<std::int32_t>(stage) <= result_stage_bound_0074b75c) {
    *cursor = address(results) + 0x29276u + stage * 0x30u;
    do {
      byte(results, 0x1274u + stage) = 0;
      network::reset_recorded_results_00593fc0(
          add(results, 0x2cu + stage * 0x208u));
      __stosd(static_cast<unsigned long *>(pointer(*cursor)), 0, 12);
      const auto next = *cursor + 0x30u;
      const auto limit = result_stage_bound_0074b75c;
      *cursor = next;
      ++stage;
      if (static_cast<std::int32_t>(stage) > limit)
        break;
    } while (true);
  }
  if (static_cast<std::int32_t>(results->session_index_00539120()) > 0) {
    auto sent = address(results) + 0x29276u;
    *cursor = sent;
    for (stage = 0;;) {
      if (!byte(results, 0x1274u + stage)) {
        byte(results, 0x1274u + stage) = 1;
        auto *const row = add(results, 0x2cu + stage * 0x208u);
        network::reset_recorded_results_00593fc0(row);
        word(row, 0x1ea) = stage;
        word(row, 0x1ee) = stage == results->session_index_00539120()
                               ? results->session_mode_00539130()
                               : 0;
        __stosd(static_cast<unsigned long *>(pointer(sent)), 0, 12);
      }
      sent = *cursor + 0x30u;
      ++stage;
      *cursor = sent;
      if (static_cast<std::int32_t>(stage) >=
          static_cast<std::int32_t>(results->session_index_00539120()))
        break;
    }
  }
  const auto current = method<SignedQuery>(word(results), 0x34)(results);
  if (current <= first_race_stage()) {
    byte(results, 0x127c) = 0;
    __stosd(static_cast<unsigned long *>(add(results, 0x293f6)), 0, 12);
  } else if (!byte(results, 0x127c)) {
    auto *const row = add(results, 0x106c);
    network::reset_recorded_results_00593fc0(row);
    word(row, 0x1ea) = 8;
    word(row, 0x1ee) = method<Query>(word(results), 0x38)(results);
    const auto config = method<Query>(word(results), 0x54)(results);
    const auto flag = (config & ~0xffu) | (byte(pointer(config), 0x4e) & 1u);
    const auto roster = method<Query>(word(results), 0x54)(results);
    fill_stage_rows(row, byte(pointer(roster), 0x65), flag);
    byte(results, 0x127c) = 1;
    __stosd(static_cast<unsigned long *>(add(results, 0x293f6)), 0, 12);
  }
  grid(results)->clear_00543410();
  __stosd(static_cast<unsigned long *>(add(results, 0x29426)), 0, 12);
}
} // namespace

__declspec(naked) void __thiscall ServerResults::initialize_stage_005396d0() {
  __asm {
        push ecx
        push ebx
        push ebp
        push esi
        push edi
        lea eax, [esp + 10h]
        push eax
        push ecx
        call initialize_stage
        add esp, 8
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret
  }
}

void __thiscall ServerResults::enter_finalize_00539870() {
  if (byte(this, 0x127d) != 0)
    return;
  if (method<SignedQuery>(word(this), 0x40)(this) < 6) {
    auto *const current = method<CurrentGrid>(word(this), 0x30)(this);
    static_cast<network::RecordedGridView *>(current)
        ->clear_00543410(); // Server 00542F20
  }
  finalize_005399e0();
}

namespace {
constexpr Word cutoff_low = 0xd1eb851fu, cutoff_high = 0x4110624du;
Byte *result_cell(Word location) {
  return server_zero_state_00760000 + (location - 0x00760000u);
}

Byte *session_completion_packet_00535350() { return result_cell(0x00bda2e0u); }

constexpr Word completion_header_size = 5;
constexpr Word completion_entry_size = 7;
constexpr Word completion_entry_limit = 125;

Byte *completion_entry(Byte *packet, Word index) {
  return packet + completion_header_size + index * completion_entry_size;
}

volatile std::uint16_t &completion_half(const void *location) {
  return *reinterpret_cast<volatile std::uint16_t *>(address(location));
}
Word query(ServerResults *results, Word slot) {
  return method<Query>(word(results), slot)(results);
}
network::RecordedGridView *current_result_grid(ServerResults *results) {
  return reinterpret_cast<network::RecordedGridView *>(query(results, 0x30));
}
void *result_row(ServerResults *results, Word stage) {
  return add(results, 0x2cu + stage * 0x208u);
}
void *result_model(Word identity) {
  return add(rule_model_records_00acbaa0, identity * 0x2214u);
}
bool is_race_stage(ServerResults *results, Word stage) {
  return stage_kind(pointer(query(results, 0x54)), stage) == 6 ||
         stage_kind(pointer(query(results, 0x54)), stage) == 5;
}
void refresh_result_states(void *output) { // 00594AE0
  for (Word offset = 9; offset != 499; offset += 10) {
    if (byte(output, offset) == 0xff)
      continue;
    const bool server = in_server_005f83a0();
    const auto identity = byte(output, offset);
    auto *const client = result_cell(0x00c717a0u + identity * 206u);
    const auto *model = server ? add(result_model(identity), 0x1186)
                        : byte(client, 0) || byte(client, 1) ? client + 7
                                                             : nullptr;
    byte(output, offset - 1) = model ? byte(model, 0xa4) : 0;
  }
}
} // namespace

void __thiscall ServerResults::import_stage_result_0053a1d0(
    std::uint32_t index, const void *source) {
  auto *const destination = result_row(this, index); // 00539370
  // Native REP MOVSD copies forward even when the records overlap.
  __movsd(static_cast<unsigned long *>(destination),
          static_cast<const unsigned long *>(source), 130);
  refresh_result_states(destination);
  byte(this, 0x1274u + index) = 1;
}

void __thiscall ServerResults::import_overall_result_0053a210(
    const void *source) {
  auto *const destination = add(this, 0x106c); // 00539390
  __movsd(static_cast<unsigned long *>(destination),
          static_cast<const unsigned long *>(source), 130);
  refresh_result_states(destination);
  byte(this, 0x127c) = 1;
}

std::uint32_t __cdecl recorded_result_class_00594a20(std::uint32_t identity) {
  const auto flags = in_server_005f83a0()
                         ? byte(race_interface_005385f0(), 0xcbu + identity)
                         : byte(startup_slot_00bdfeb4, 0x137u + identity);
  if (flags & 2)
    return 0x1c;
  auto *model = in_server_005f83a0()
                    ? result_model(identity)
                    : result_cell(0x00c110a0u + identity * 0x15b8u);
  if (!model)
    return 0x22;
  using Packet = void *(__thiscall *)(void *);
  auto *const packet = method<Packet>(word(model), 4)(model);
  return (word(packet, 0xc) >> 10) & 0x3f;
}

namespace {
void classify_result(void *output) { // 00594AA0
  for (Word index = 0; index != 48; ++index) {
    auto *entry = add(output, 4u + 10u * index);
    const auto identity = byte(entry, 5);
    if (identity == 0xff)
      continue;
    const auto state = recorded_result_class_00594a20(identity);
    word(entry) = (word(entry) & ~0x03f00000u) | (state << 20);
  }
}
void retire_result_models(void *output) { // 00539ED0
  for (Word index = 0; index != 48; ++index) {
    const auto identity = byte(output, 9u + 10u * index);
    if (identity == 0xff)
      continue;
    auto *model = result_model(identity);
    if (recorded_result_class_00594a20(identity) || byte(model, 0x1232) ||
        !byte(model, 0x1233))
      continue;
    auto *context = pointer(word(model, 0x138f));
    if (context && context_state_005c2850(context) == 2)
      continue;
    if (byte(server_session_interface_005385d0(), 0x338u + identity))
      continue;
    using Packet = void *(__thiscall *)(void *);
    auto *packet = method<Packet>(word(model), 8)(model);
    word(packet, 0xc) = (word(packet, 0xc) & ~0xfc00u) | (0x1fu << 10);
    method<Release>(word(model), 0xc)(model);
  }
}
void prepare_stage_result(ServerResults *results) { // 00539400
  if (!byte(results, 0x1274u + query(results, 0x34))) {
    const auto minimum = query(results, 0x44);
    const auto mode = (word(pointer(query(results, 0x54)), 0x4c) >> 9) & 1u;
    const auto kind = query(results, 0x3c);
    const auto sequence = query(results, 0x38);
    const auto session = query(results, 0x34);
    auto *const source = current_result_grid(results);
    auto *const output = result_row(results, query(results, 0x34));
    network::reset_recorded_results_00593fc0(output);
    switch (kind) {
    case 1:
    case 2:
    case 4:
      network::rank_recorded_best_00594150(output, source, cutoff_low,
                                           cutoff_high, 0, 0);
      break;
    case 3:
    case 5:
    case 6:
      network::rank_recorded_best_00594150(output, source, cutoff_low,
                                           cutoff_high, mode,
                                           static_cast<std::int32_t>(minimum));
      break;
    case 7:
      network::rank_recorded_race_00593e50(output, source, cutoff_low,
                                           cutoff_high, 0);
      break;
    }
    word(output, 0x1ea) = session;
    word(output, 0x1ee) = sequence;
    refresh_result_states(output);
    classify_result(output);
    auto &version =
        *reinterpret_cast<volatile std::uint16_t *>(add(output, 0x206));
    version = static_cast<std::uint16_t>(version + 1);
  }
  if (byte(results, 0x127c) ||
      (query(results, 0x3c) != 6 && query(results, 0x3c) != 5))
    return;
  auto *const output = result_row(results, 8);
  network::reset_recorded_results_00593fc0(output);
  void *stages[8]{};
  Word count = 0;
  for (Word index = 0; static_cast<std::int32_t>(index) <
                       static_cast<std::int32_t>(query(results, 0x50));
       ++index)
    if (is_race_stage(results, index))
      stages[count++] = result_row(results, index);
  if (word(pointer(query(results, 0x54)), 0x4c) & 0x400u) {
    const auto q3 = word(pointer(query(results, 0x54)), 0x4c) & 0x7fu;
    const auto q2 = (word(pointer(query(results, 0x54)), 0x48) >> 23) & 0x7fu;
    const auto q1 =
        static_cast<Word>(byte(pointer(query(results, 0x54)), 0x4a)) & 0x7fu;
    const auto q0 = (word(pointer(query(results, 0x54)), 0x48) >> 9) & 0x7fu;
    const auto total = byte(pointer(query(results, 0x54)), 0x65);
    network::merge_recorded_quotas_00594950(output, total, stages[0], q0,
                                            stages[1], q1, stages[2], q2,
                                            stages[3], q3, nullptr);
  } else {
    const auto total = byte(pointer(query(results, 0x54)), 0x65);
    network::merge_recorded_best_00594780(output, total, stages[0], stages[1],
                                          stages[2], stages[3], nullptr);
  }
  word(output, 0x1ea) = 8;
  word(output, 0x1ee) = query(results, 0x38);
  const auto flag = byte(pointer(query(results, 0x54)), 0x4e) & 1u;
  fill_stage_rows(output, byte(pointer(query(results, 0x54)), 0x65), flag);
}

Word result_track_class(const void *config) { // 005951B0
  const auto *row = find_result_track(static_cast<const char *>(config));
  if (!row)
    return 0;
  const auto kind = word(row, 0x104);
  return kind == 5 ? 0 : kind == 0 ? 1 : kind == 4 ? 3 : 2;
}

bool result_profile_allowed(const void *profile) {
  if (byte(profile, 0xe4) || !byte(profile, 0xe5) ||
      server_word(0x00f9bde4) != 2)
    return true;
  const auto minimum = byte(result_cell(0x00beaeb5), 0);
  if (minimum && minimum > *reinterpret_cast<const volatile std::uint16_t *>(
                               address(profile) + 0xc0))
    return false;
  const auto kind = result_track_class(race_configuration_00beada8);
  const auto lower = byte(result_cell(0x00beaeadu + kind), 0);
  if (lower != 0xff && lower > byte(profile, 0xbcu + kind))
    return false;
  const auto upper = byte(result_cell(0x00beaeb1u + kind), 0);
  return upper == 0xff || upper >= byte(profile, 0xbcu + kind);
}
void warn_result_contexts(void *frame, Word code) {
  word(frame, 0x28) = 1;
  byte(frame, 0x2c) = 0;
  auto *const message = static_cast<char *>(add(frame, 0x2c));
  format_socket_status_00619150(message, 0x50, 0x4b0 + code, nullptr);
  if (auto *queue =
          static_cast<messageQueue *>(pointer(server_word(0x00beaeb6))))
    queue->write(1, message);
  auto **const context = static_cast<Byte **>(add(frame, 0xc));
  word(frame, 0xc) = 0;
  while (next_state_context_005c28c0(context)) {
    if (context_state_005c2850(*context) == 2 &&
        context_mode_005c2830(*context) != 1)
      submit_context_transfer_005c33c0(
          *context, 0x41, static_cast<Word>(std::strlen(message)) + 5,
          add(frame, 0x28));
  }
}
void submit_result_statistics(const void *statistics) { // 00625790
  if (server_word(0x00f9bde4) != 2)
    return;
  if (server_word(0x00f942a8) == 0) {
    copy_forward(result_cell(0x00f942c4), statistics, 0x354);
    server_word(0x00f942a8) = 1;
    server_word(0x00f942b0) = 0;
    server_word(0x00f942b8) = 0;
    byte(result_cell(0x00f95f18), 0) = 0;
  } else if (server_word(0x00f942a8) != 7) {
    server_word(0x00f942a8) = 7;
    reinterpret_cast<messageQueue *>(result_cell(0x00f77604))
        ->write(1, "...Not done processing prior race results - tossing "
                   "results for this race on the floor. :-(");
  }
}
bool long_enough(Word laps) {
  const auto *const reference = result_cell(0x00b8eacc);
  const float minimum = 600.0f;
  std::uint16_t status;
  __asm {
        mov edx, reference
        fild dword ptr laps
        fmul dword ptr [edx]
        fcomp dword ptr minimum
        fnstsw ax
        mov status, ax
  }
  return (status & 0x500) != 0x100;
}
void race_statistics(void *frame, const void *output) {
  if (server_word(0x00f9bde4) != 2 ||
      !byte(model_interface_005385c0(), 0x10327))
    return;
  auto *const model_view =
      reinterpret_cast<ServerResults *>(model_interface_005385c0());
  const auto *const config = pointer(query(model_view, 0x54));
  const auto selected = word(config, 0x67);
  const auto scheduled = *reinterpret_cast<const volatile std::int16_t *>(
      address(config) + 0x65u + selected * 8u);
  const auto laps = word(output, 0x1f6);
  Word count = 0, retired = 0;
  for (Word index = 0; index != 48; ++index) {
    const auto offset = 4u + index * 10u;
    const auto identity = byte(output, offset + 5);
    if (identity == 0xff || count >= 64)
      break;
    const auto *const model = result_model(identity);
    if (!byte(model, 0x1233) || byte(model, 0x1232) || !word(model, 0x11ee) ||
        !result_profile_allowed(add(model, 0x1235)))
      continue;
    auto *const row = add(frame, 0xb0u + count * 13u);
    word(row) = word(model, 0x11ee);
    const auto packed = word(output, offset);
    word(row, 8) = packed >> 26;
    word(row, 4) = laps - (packed & 0x3ffu);
    byte(row, 12) = (packed & 0x03f00000u) == 0;
    ++count;
    retired += byte(model, 0x1183) != 0;
  }
  const auto kind = result_track_class(config);
  if (byte(result_cell(0x00beaeadu + kind), 0) == 0xff &&
      !byte(result_cell(0x00beaeb5), 0)) {
    warn_result_contexts(frame, 0x24);
    return;
  }
  if (count - retired < 4 || !long_enough(laps)) {
    warn_result_contexts(frame, 0x25);
    return;
  }
  auto **const context = static_cast<Byte **>(add(frame, 0x10));
  word(frame, 0xa0) = 0;
  word(frame, 0x10) = 0;
  while (next_state_context_005c28c0(context))
    if (context_mode_005c2830(*context) == 1)
      break;
  if (*context) {
    const auto model =
        server_word(0x00be0217u + context_index_005c2920(*context) * 0x3ecu);
    if (model)
      word(frame, 0xa0) = word(pointer(model), 0x11ee);
  }
  word(frame, 0x9c) = word(config, 0x40);
  word(frame, 0xa4) = scheduled;
  word(frame, 0xa8) = result_track_class(config);
  word(frame, 0xac) = count;
  submit_result_statistics(add(frame, 0x9c));
}
void __cdecl finalize_result(ServerResults *results, void *frame) {
  current_result_grid(results)->reset_00544240();
  current_result_grid(results)->recompute_005442c0();
  prepare_stage_result(results);
  if (query(results, 0x3c) == 7) {
    auto *const row = result_row(results, query(results, 0x34));
    network::rank_recorded_race_00593e50(row, current_result_grid(results),
                                         cutoff_low, cutoff_high, 1);
    word(row, 0x1ea) = query(results, 0x34);
    word(row, 0x1ee) = query(results, 0x38);
    refresh_result_states(row);
    retire_result_models(row);
    classify_result(row);
    for (Word index = 0; index != 48; ++index) {
      auto *entry = add(row, 4u + index * 10u);
      const auto identity = byte(entry, 5);
      if (identity == 0xff)
        continue;
      const auto flags =
          word(race_interface_005385f0(), 0x90cu + identity * 4u);
      word(entry) = (word(entry) & 0x03ffffffu) | (flags << 26);
    }
    const auto *const race = race_interface_005385f0();
    word(row, 0x1fa) = word(race, 0x9cc);
    word(row, 0x1fe) = word(race, 0x9d0);
    if (static_cast<std::int32_t>(query(results, 0x40)) >= 6)
      race_statistics(frame, row);
  }
  byte(results, 0x1274u + query(results, 0x34)) = 1;
  Word count = 0;
  for (Word stage = 0; static_cast<std::int32_t>(stage) <
                       static_cast<std::int32_t>(query(results, 0x50));
       ++stage)
    if (is_race_stage(results, stage))
      word(frame, 0x7cu + count++ * 4u) = stage;
  if (count) {
    const auto current = query(results, 0x34);
    const auto last = word(frame, 0x78u + count * 4u);
    byte(results, 0x127d) = 1;
    if (current == last)
      byte(results, 0x127c) = 1;
  } else {
    byte(results, 0x127d) = 1;
  }
}
} // namespace

// Server 00415500 resets this packet after selecting and resetting its session
// state.
void __cdecl reset_session_completion_00535080() {
  auto *const packet = session_completion_packet_00535350();
  race_phase_00544970();
  byte(packet, 0) = static_cast<Byte>(server_word(0x00beae59));
  race_phase_00544970();
  byte(packet, 1) = static_cast<Byte>(server_word(0x00beae5d));
  byte(packet, 2) = 0;
  completion_half(packet + 3) = completion_header_size;
  for (Word index = 0; index != completion_entry_limit; ++index) {
    auto *const entry = completion_entry(packet, index);
    const auto event = word(entry);
    byte(entry, 6) = 0xff;
    word(entry) = event & 0xfffc0000u;
    auto &identity_lap = completion_half(entry + 4);
    identity_lap = static_cast<std::uint16_t>((identity_lap & 0xc01fu) | 0x1fu);
  }
}

// Server 00415BF0 records the event only after its existing C3 submission
// succeeds.
Word __cdecl record_session_completion_00535100(Word event, Word identity,
                                                std::int32_t lane) {
  auto *const packet = session_completion_packet_00535350();
  if (!(event & 0xfu)) {
    if (!(event & 0x10000u))
      return 0;
    const auto count = byte(packet, 2);
    for (Word index = count; index-- != 0;) {
      auto *const entry = completion_entry(packet, index);
      if ((byte(entry, 4) & 0x1fu) != identity)
        continue;
      const auto following = count - index - 1;
      if (following)
        std::memmove(entry, entry + completion_entry_size,
                     following * completion_entry_size);

      // Removal leaves the declared packet size unchanged.
      byte(packet, 2) = static_cast<Byte>(byte(packet, 2) - 1);
      auto tail = [&] { return completion_entry(packet, byte(packet, 2)); };
      word(tail()) = word(tail()) & 0xfffffff0u;
      word(tail()) = word(tail()) & 0xffff000fu;
      word(tail()) = word(tail()) & 0xfffeffffu;
      word(tail()) = word(tail()) & 0xfffdffffu;
      auto &tail_identity = byte(tail(), 4);
      tail_identity = static_cast<Byte>(tail_identity | 0x1f);
      auto &tail_lap = completion_half(tail() + 4);
      tail_lap = static_cast<std::uint16_t>(tail_lap & 0xc01f);
      byte(tail(), 6) = 0xff;
      break;
    }
    return 0;
  }

  if (identity == 0x1fu || byte(packet, 2) >= completion_entry_limit)
    return 0;
  auto entry = [&] { return completion_entry(packet, byte(packet, 2)); };
  word(entry()) = event;
  auto &identity_field = completion_half(entry() + 4);
  identity_field = static_cast<std::uint16_t>((identity_field & 0xffe0u) |
                                              (identity & 0x1fu));
  byte(entry(), 6) = static_cast<Byte>(lane);
  auto *const results =
      reinterpret_cast<ServerResults *>(model_interface_005385c0());
  auto *const grid_records =
      reinterpret_cast<const StartupLapRecords *>(current_result_grid(results));
  const auto lap =
      static_cast<Word>(server_result_lap_count(grid_records, nullptr, lane)) +
      1u;
  auto &lap_field = completion_half(entry() + 4);
  lap_field = static_cast<std::uint16_t>((lap_field & 0xc01fu) |
                                         ((lap << 5) & 0x3fe0u));
  const auto count = byte(packet, 2);
  auto &size = completion_half(packet + 3);
  size = static_cast<std::uint16_t>(size + completion_entry_size);
  byte(packet, 2) = static_cast<Byte>(count + 1);
  return 1;
}

// Server 005399E0 preserves the original frame, including unfilled packet
// bytes.
__declspec(naked) void __thiscall ServerResults::finalize_005399e0() {
  __asm {
        sub esp, 3e4h
        push ebp
        push esi
        push edi
        mov eax, esp
        push eax
        push ecx
        call finalize_result
        add esp, 8
        pop edi
        pop esi
        pop ebp
        add esp, 3e4h
        ret
  }
}

void *__thiscall ServerResults::grid_005398a0(Word) {
  const auto *const args =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  const auto current = method<Query>(word(this), 0x34)(this);
  return args[0] == current ? grid(this) : nullptr;
}

void *__thiscall ServerResults::current_grid_005398c0() {
  const auto table = word(this);
  const auto current = method<Query>(table, 0x34)(this);
  return method<Grid>(table, 0x2c)(this, current);
}

void *__thiscall ServerResults::clear_context_005398e0(Word index) {
  Word offset = index + 0x29276u;
  for (unsigned stage = 0; stage != 9; ++stage, offset += 0x30)
    byte(this, offset) = 0;
  byte(this, index + 0x29426u) = 0;
  byte(this, index + 0x290c6u) = 0;
  return add(this, offset);
}

// Server 0053AD80: read the original stack argument after calling the clock.
__declspec(naked) void __thiscall
ServerResults::receive_time_0053ad80(std::uint32_t, std::uint64_t) {
  __asm {
        push esi
        push edi
        mov edi, [esp + 0ch]
        mov esi, ecx
        mov byte ptr [edi + esi + 290c6h], 1
        call race_clock_00509530
        fsub qword ptr [esp + 10h]
        fstp qword ptr [esi + edi * 8 + 290f6h]
        pop edi
        pop esi
        ret 0ch
  }
}

__declspec(naked) void *__thiscall ServerResults::forward_clear_00539910(Word) {
  __asm {
        mov eax, [ecx]
        jmp dword ptr [eax + 10h]
  }
}

void __thiscall ServerResults::empty_00539920(Word) {}

__declspec(naked) void *__thiscall ServerResults::forward_clear_00539930(Word) {
  __asm {
        mov eax, [ecx]
        jmp dword ptr [eax + 10h]
  }
}

void __thiscall ServerResults::update_finalize_00539940() {
  const auto *const results = this;
  __asm {
        call race_clock_00509530
        mov eax, results
        fadd qword ptr [eax + 4]
        fstp qword ptr [eax + 0ch]
  }
  for (Word model = 0; model != 48; ++model) {
    if (byte(this, 0x290c6u + model) && !valid_model_range_0053a170(model))
      byte(this, 0x290c6u + model) = 0;
  }
  if (method<SignedQuery>(word(this), 0x40)(this) == 6 && !byte(this, 0x127d))
    finalize_005399e0();
}

// Server 0053AB50: retry unqueued results and keep an independent completion
// copy per context.
namespace {
void __cdecl update_results(ServerResults *results, volatile Word *home) {
  home[0] = address(results);
  __asm {
        call race_clock_00509530
        mov eax, results
        fadd qword ptr [eax + 14h]
        fstp qword ptr [eax + 1ch]
  }
  home[2] = address(results) + 0x293f6u;
  for (Word index = 0; index != 48; ++index, home[2] = home[2] + 1) {
    const auto *const model = add(rule_model_records_00acbaa0, index * 0x2214u);
    if (!result_recipient(model))
      continue;
    auto *row = add(results, 0x106c);
    home[3] = 8;
    home[1] = home[2];
    do {
      if (byte(results, 0x1274u + home[3]) && !byte(pointer(home[1]), 0)) {
        auto *context = static_cast<Byte *>(pointer(word(model, 0x138f)));
        if (!result_transfer_pending(context, 0xc0)) {
          context = static_cast<Byte *>(pointer(word(model, 0x138f)));
          auto *const payload =
              add(results, 0x1287u + context_index_005c2920(context) * 0x208u);
          __movsd(static_cast<unsigned long *>(payload),
                  static_cast<const unsigned long *>(row), 0x82);
          context = static_cast<Byte *>(pointer(word(model, 0x138f)));
          const auto queued =
              submit_result_transfer(context, 0xc0, 0x208, payload);
          results = static_cast<ServerResults *>(pointer(home[0]));
          if (queued)
            byte(pointer(home[1]), 0) = 1;
        }
      }
      row = add(row, -0x208u);
      home[1] = home[1] - 0x30u;
      home[3] = home[3] - 1;
    } while (static_cast<std::int32_t>(home[3]) >= 0);
  }
  if (query(results, 0x3c) != 7 || !byte(results, 0x127d))
    return;
  home[1] = 0;
  for (Word index = 0; index != 48; ++index, home[1] = home[1] + 1) {
    const auto *const model = add(rule_model_records_00acbaa0, index * 0x2214u);
    if (!result_recipient(model) || byte(results, 0x29426u + home[1]))
      continue;
    auto *context = static_cast<Byte *>(pointer(word(model, 0x138f)));
    if (result_transfer_pending(context, 0xc1))
      continue;
    context = static_cast<Byte *>(pointer(word(model, 0x138f)));
    const auto context_index = context_index_005c2920(context);
    const auto *const completion = session_completion_packet_00535350();
    const auto &size = completion_half(completion + 3);
    auto *const payload = add(results, 0x6be7u + context_index * 0x370u);
    copy_forward(payload, completion, size);
    context = static_cast<Byte *>(pointer(word(model, 0x138f)));
    const auto queued = submit_result_transfer(context, 0xc1, size, payload);
    results = static_cast<ServerResults *>(pointer(home[0]));
    if (queued)
      byte(results, 0x29426u + home[1]) = 1;
  }
}
} // namespace

__declspec(naked) void __thiscall ServerResults::update_0053ab50() {
  __asm {
        sub esp, 10h
        push ebx
        push ebp
        push esi
        push edi
        lea eax, [esp + 10h]
        push eax
        push ecx
        call update_results
        add esp, 8
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 10h
        ret
  }
}

// Server 0053A170 checks for an active record before touching its point.
std::uint8_t __thiscall ServerResults::valid_model_range_0053a170(
    Word identity) {
  const auto *const model =
      add(rule_model_records_00acbaa0, identity * 0x2214u);
  if (!word(model, 4))
    return 0;
  auto &rank = word(this, 0x28e76u + identity * 4u);
  if (static_cast<std::int32_t>(rank) <= -1)
    return 0;
  const void *const point = pointer(word(model, 0x5ae));
  auto *const ranges =
      reinterpret_cast<TrackRangeDirectory *>(track_range_directory_00bdae08);
  return server_result_test_slow_range(ranges, nullptr, point,
                                       static_cast<std::int32_t>(rank)) != 0;
}

std::uint8_t __cdecl valid_model_range_0053a170(StartupModel *model,
                                                Word identity) {
  return reinterpret_cast<ServerResults *>(model)->valid_model_range_0053a170(
      identity);
}

Word __thiscall ServerResults::session_index_00539120() {
  race_phase_00544970(); // Server 005094A0
  return server_word(0x00beae59);
}

Word __thiscall ServerResults::session_mode_00539130() {
  race_phase_00544970(); // Server 005094B0
  return server_word(0x00beae5d);
}

std::int32_t __thiscall ServerResults::race_mode_00539140() {
  return race_mode_005094c0();
}

std::int32_t __thiscall ServerResults::model_mode_00539150() {
  return game_server_model_mode_00509670(-1);
}

std::int32_t __thiscall ServerResults::session_laps_00539160() {
  return server_session_laps_00509510();
}

__declspec(naked) void __thiscall ServerResults::session_seconds_00539170() {
  __asm jmp session_seconds_005094f0
}

__declspec(naked) void __thiscall ServerResults::race_clock_00539180(){
    __asm jmp race_clock_00509530}

Word __thiscall ServerResults::session_count_00539190() {
  return server_word(0x00beae0f); // Server 005094E0
}

Byte *__thiscall ServerResults::configuration_005391a0() {
  return race_configuration_00beada8;
}

Word __thiscall ServerResults::allocate_rank_00539fa0(Word identity, Word) {
  auto &slot = word(this, 0x28e76u + identity * 4u);
  if (slot == 0x7ffffffeu) {
    if (is_selected_model(identity)) {
      slot = 0x7fffffffu;
      return 0x7fffffffu;
    }
    for (Word rank = 0; rank != 100; ++rank) {
      if (word(this, 0x28f36u + rank * 4u) == 127) {
        set_rank(this, identity, rank);
        break;
      }
    }
  }
  if (race_phase_00544970() >= 2) {
    const auto rank = slot;
    if (rank != 0x7ffffffeu &&
        static_cast<std::int32_t>(rank) >=
            session_rank_limit_00595150(
                reinterpret_cast<const char *>(race_configuration_00beada8))) {
      word(this, 0x28f36u + rank * 4u) = 127;
      slot = 0x7ffffffeu;
    }
  }
  return slot;
}

Word __thiscall ServerResults::allocate_0041ab90(Word, Word) {
  const auto *const args =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  const auto identity = args[0];
  if (!byte(this, 0x1286) || !byte(this, 0x127c) || is_selected_model(identity))
    return allocate_rank_00539fa0(identity, args[1]);

  auto &slot = word(this, 0x28e76u + identity * 4u);
  if (slot == 0x7ffffffeu) {
    Word rank = 0;
    for (; rank != 48; ++rank) {
      const auto key = byte(this, 0x106cu + 9u + rank * 10u);
      if (key == 0xffu)
        break;
      if (key == identity) {
        set_rank(this, identity, rank);
        break;
      }
    }
    // Server 00535C80 returns the track-range directory's word at +4.
    if ((args[1] & 0xffu) != 0 && slot == 0x7ffffffeu &&
        static_cast<std::int32_t>(rank) <
            static_cast<std::int32_t>(server_word(0x00bdae0c)))
      set_rank(this, identity, rank);
  }
  return slot;
}

} // namespace nr2003::server
