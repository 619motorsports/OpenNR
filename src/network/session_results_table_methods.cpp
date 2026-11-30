#include "core/game_server_phases.h"
#include "core/game_server_receive.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_status_packets.h"
#include "core/session_result_clock_view.h"
#include "core/session_result_ranks.h"
#include "menus/default_session_results.h"
#include "menus/session_result_empty_slot.h"
#include "physics/model_wear.h"
#include "recording_session_results.h"
#include "session_results_table.h"
namespace nr2003::network {

template <class Results, class Ranks> struct SessionResultMethods {
  void (__thiscall Results::*reset)();
  decltype(&SessionResultTransport::release_00539b70) release;
  void (__thiscall Results::*initialize)();
  decltype(&SessionResults::enter_finalize_00539d60) enter_finalize;
  decltype(&SessionResultTransport::clear_context_flags_00539dd0) clear_context;
  decltype(&SessionResultTransport::forward_clear_00539e00) forward_clear;
  decltype(&SessionResultTransport::forward_clear_00539e20) forward_clear_next;
  decltype(&SessionResultTransport::empty_00539e10) empty;
  decltype(&SessionResults::update_finalize_00539e30) update_finalize;
  decltype(&SessionResultTransport::update_0053b040) update;
  decltype(&menus::DefaultResultSink::accept_0041b3d0) accept;
  decltype(&SessionResultTransport::grid_00539d90) grid;
  decltype(&SessionResultTransport::current_grid_00539db0) current_grid;
  decltype(&SessionResultTransport::session_index_00539610) session_index;
  decltype(&SessionResultTransport::session_mode_00539620) session_mode;
  decltype(&SessionResultTransport::race_mode_00539630) race_mode;
  decltype(&SessionResultTransport::model_mode_00539640) model_mode;
  decltype(&SessionResultTransport::session_laps_00539650) session_laps;
  decltype(&SessionResultTransport::session_seconds_00539660) session_seconds;
  decltype(&SessionResultTransport::time_00539670) time;
  decltype(&SessionResultTransport::session_count_00539680) session_count;
  decltype(&SessionResultTransport::configuration_00539690) configuration;
  std::uint32_t (__thiscall Ranks::*allocate)(std::uint32_t, std::uint32_t);
};

template <class Results, class Ranks>
constexpr SessionResultMethods<Results, Ranks> result_methods(
    void (__thiscall Results::*reset)(),
    void (__thiscall Results::*initialize)(),
    std::uint32_t (__thiscall Ranks::*allocate)(std::uint32_t, std::uint32_t)) {
  static_assert(sizeof(SessionResultMethods<Results, Ranks>) == 92);
  return {
      reset,
      &SessionResultTransport::release_00539b70,
      initialize,
      &SessionResults::enter_finalize_00539d60,
      &SessionResultTransport::clear_context_flags_00539dd0,
      &SessionResultTransport::forward_clear_00539e00,
      &SessionResultTransport::forward_clear_00539e20,
      &SessionResultTransport::empty_00539e10,
      &SessionResults::update_finalize_00539e30,
      &SessionResultTransport::update_0053b040,
      &menus::DefaultResultSink::accept_0041b3d0,
      &SessionResultTransport::grid_00539d90,
      &SessionResultTransport::current_grid_00539db0,
      &SessionResultTransport::session_index_00539610,
      &SessionResultTransport::session_mode_00539620,
      &SessionResultTransport::race_mode_00539630,
      &SessionResultTransport::model_mode_00539640,
      &SessionResultTransport::session_laps_00539650,
      &SessionResultTransport::session_seconds_00539660,
      &SessionResultTransport::time_00539670,
      &SessionResultTransport::session_count_00539680,
      &SessionResultTransport::configuration_00539690,
      allocate,
  };
}

// Main 006ECBC0 and 006F77B8 share all but three entries.
#pragma section(".rdata$R", read)
__declspec(allocate(
    ".rdata$R")) constexpr SessionResultMethods<menus::DefaultSessionResults,
                                                menus::DefaultSessionResults>
    session_result_default_table_006ecbc0 =
        result_methods(&menus::DefaultSessionResults::reset_0041ab20,
                       &menus::DefaultSessionResults::initialize_0041ab30,
                       &menus::DefaultSessionResults::allocate_0041ab90);
__declspec(allocate(
    ".rdata$R")) constexpr SessionResultMethods<SessionResults,
                                                core::SessionResultRanks>
    session_result_concrete_table_006f77b8 =
        result_methods(&SessionResults::reset_00539af0,
                       &SessionResults::initialize_00539bc0,
                       &core::SessionResultRanks::allocate_0053a490);

// Scalar queries keep the genuine providers. Extended ST0 queries retain native
// tails. Main 00539B70..00539B74 forwards the captured receiver to the
// byte-clear provider.
__declspec(noinline) void __thiscall SessionResultTransport::
    release_00539b70() {
  clear_mode_flags_005397d0();
}

// Main 005397D0..005397DE clears the two bytes in native order.
__declspec(noinline) void __thiscall SessionResultTransport::
    clear_mode_flags_005397d0() {
  const auto object = reinterpret_cast<std::uint32_t>(this);
  *reinterpret_cast<volatile std::uint8_t *>(object + 0x1286u) = 0;
  *reinterpret_cast<volatile std::uint8_t *>(object + 0x10327u) = 0;
}

// Main 00539DD0..00539DFD, 46 bytes. Capture the index before any overlapping
// byte store.
__declspec(noinline) void
    *__thiscall SessionResultTransport::clear_context_flags_00539dd0(
        std::uint32_t volatile index_home) {
  using Word = std::uint32_t;
  const Word index = index_home;
  const Word base = reinterpret_cast<Word>(this) + index;
  Word field = base + 0x29276u;
  Word remaining = 9;
  do {
    *reinterpret_cast<volatile std::uint8_t *>(field) = 0;
    field += 0x30u;
  } while (--remaining != 0);
  *reinterpret_cast<volatile std::uint8_t *>(base + 0x29426u) = 0;
  *reinterpret_cast<volatile std::uint8_t *>(base + 0x290C6u) = 0;
  return reinterpret_cast<void *>(field);
}

namespace {
using ClearContext = void *(__thiscall *)(SessionResultTransport *,
                                          std::uint32_t);

ClearContext context_clear_slot(SessionResultTransport *results) {
  const auto *table =
      *reinterpret_cast<const ClearContext *const volatile *>(results);
  return table[4];
}
} // namespace

// Main 00539E00 and 00539E20 forward the same slot and keep its EAX result.
__declspec(noinline) void
    *__thiscall SessionResultTransport::forward_clear_00539e00(
        std::uint32_t index) {
  return context_clear_slot(this)(this, index);
}

__declspec(noinline) void
    *__thiscall SessionResultTransport::forward_clear_00539e20(
        std::uint32_t index) {
  return context_clear_slot(this)(this, index);
}

// Main 00539E10.
void __thiscall SessionResultTransport::empty_00539e10(std::uint32_t) {}

// Main 00539D90..00539DAD, 30 bytes. Read the original index home after the
// query.
__declspec(noinline) void *__thiscall SessionResultTransport::grid_00539d90(
    std::uint32_t volatile session) {
  using Query = std::uint32_t(__thiscall *)(SessionResultTransport *);
  const auto table = *reinterpret_cast<const volatile std::uint32_t *>(this);
  const auto query =
      *reinterpret_cast<const volatile std::uint32_t *>(table + 0x34u);
  const auto current = reinterpret_cast<Query>(query)(this);
  if (session != current)
    return nullptr;
  return reinterpret_cast<void *>(reinterpret_cast<std::uint32_t>(this) +
                                  0x10332u);
}

// Main 00539DB0..00539DC1, 18 bytes. Reuse the captured table after the query.
__declspec(noinline) void
    *__thiscall SessionResultTransport::current_grid_00539db0() {
  using Query = std::uint32_t(__thiscall *)(SessionResultTransport *);
  using Grid = void *(__thiscall *)(SessionResultTransport *, std::uint32_t);
  const auto table = *reinterpret_cast<const volatile std::uint32_t *>(this);
  const auto query =
      *reinterpret_cast<const volatile std::uint32_t *>(table + 0x34u);
  const auto current = reinterpret_cast<Query>(query)(this);
  const auto grid =
      *reinterpret_cast<const volatile std::uint32_t *>(table + 0x2Cu);
  return reinterpret_cast<Grid>(grid)(this, current);
}

// Main 00539610..00539614. Return the provider's complete EAX word.
__declspec(noinline)
std::uint32_t __thiscall SessionResultTransport::session_index_00539610() {
  return core::game_server_session_index_00509990();
}

// Main 00539620..00539624.
__declspec(noinline)
std::uint32_t __thiscall SessionResultTransport::session_mode_00539620() {
  return core::game_server_session_mode_005099a0();
}

// Main 00539630..00539634. The provider retains its signed WORD extension.
__declspec(noinline)
std::int32_t __thiscall SessionResultTransport::race_mode_00539630() {
  return nr::physics::race_mode_005099b0();
}

// Main 00539640..0053964A. The model selector remains the signed value minus
// one.
__declspec(noinline)
std::int32_t __thiscall SessionResultTransport::model_mode_00539640() {
  return core::game_server_model_mode_00509b60(-1);
}

// Main 00539650..00539654.
__declspec(noinline)
std::int32_t __thiscall SessionResultTransport::session_laps_00539650() {
  return core::server_session_laps_00509a00();
}

// Main 00539660.
__declspec(naked) void __thiscall SessionResultTransport::
    session_seconds_00539660() {
  __asm {
        jmp core::session_seconds_005099e0
  }
}

// Main 00539670.
__declspec(naked) void __thiscall SessionResultTransport::time_00539670() {
  __asm {
        jmp nr::physics::model_time_00509a20
  }
}

// Main 00539680..00539684.
__declspec(noinline)
std::uint32_t __thiscall SessionResultTransport::session_count_00539680() {
  return core::game_server_session_count_005099d0();
}

// Main 00539690..00539695. Return the existing address view without reading it.
__declspec(noinline)
std::uint8_t *__thiscall SessionResultTransport::configuration_00539690() {
  return core::game_server_session_00bebd38;
}

} // namespace nr2003::network
