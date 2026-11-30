#include <cstdint>

namespace nr2003::network {
struct RecordedGridView;
}

namespace nr2003::server {
struct StartupSession;
struct StartupLapRecords;
struct StartupTrackRules;
struct StartupTransferSimulation;
struct StartupModel;

extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t rule_model_records_00acbaa0[];
extern StartupTrackRules *volatile track_rules_interface_00bdfea4;

extern "C" std::int32_t __fastcall
server_result_lap_count(const StartupLapRecords *, void *, std::int32_t);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_result_lap_count@12=?lap_count_00543ed0@server@nr2003@@YEHPBUStartupLapRecords@12@H@Z")
std::int32_t __cdecl race_mode_005094c0();
long double __cdecl race_clock_00509530();
std::int32_t __cdecl race_phase_00544970();
StartupSession *__cdecl server_session_interface_005385d0();
StartupTrackRules *__cdecl race_interface_005385f0();
StartupModel *__cdecl model_interface_005385c0();
extern "C" std::uint8_t *__fastcall
server_read_lane_race_flags(const StartupTrackRules *, void *, std::uint8_t *,
                            std::uint32_t);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_read_lane_race_flags@16=?read_lane_race_flags_0053d100@server@nr2003@@YEPAEPBUStartupTrackRules@12@PAEI@Z")

// Two DWORDs occupy the grid provider's binary64 stack home.
extern "C" void __fastcall
server_apply_summary_grid_words(network::RecordedGridView *, void *,
                                std::int32_t, std::int32_t, std::uint32_t,
                                std::uint32_t, std::uint32_t, std::uint32_t,
                                std::uint32_t, std::uint32_t);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_apply_summary_grid_words@40=?apply_summary_grid_entry_00543240@server@nr2003@@YIXPAURecordedGridView@network@2@PAXHHNIIII@Z")
bool __cdecl excludes_pit_pose_00535000(const void *);
void __stdcall reset_published_lane_rules_0053ce60(std::uint32_t);
void *__fastcall reset_model_aux_0059f5a0(void *);

// server.exe 0053B060, 15 bytes. The store leaves the lane in EAX.
std::uint32_t __fastcall mark_session_lane_0053b060(StartupSession *session,
                                                    void *,
                                                    std::uint32_t lane) {
  const auto address =
      reinterpret_cast<std::uintptr_t>(session) + lane + 0x278u;
  *reinterpret_cast<volatile std::uint8_t *>(address) = 1;
  return lane;
}

// server.exe 0053B070, 18 bytes. ECX holds the session and the byte remains in
// AL.
std::uint8_t __fastcall
write_session_lane_flag_0053b070(StartupSession *session, void *,
                                 std::uint32_t lane, std::uint8_t flag) {
  const auto address =
      reinterpret_cast<std::uintptr_t>(session) + lane + 0x398u;
  *reinterpret_cast<volatile std::uint8_t *>(address) = flag;
  return flag;
}

// Server 0053AFA0, also reached by the 0053B020 session-table thunk.
__declspec(noinline) std::uint32_t __fastcall
reset_session_lane_0053afa0(StartupSession *session, void *,
                            std::int32_t lane) {
  const auto base = reinterpret_cast<std::uintptr_t>(session);
  const auto index = static_cast<std::uint32_t>(lane);
  *reinterpret_cast<volatile std::uint32_t *>(base + index * 4u + 0x1b8u) =
      0xca989680u;
  *reinterpret_cast<volatile std::uint8_t *>(base + index + 0x368u) = 0;

  const auto *records =
      *reinterpret_cast<const StartupLapRecords *volatile *>(base + 0x24u);
  auto &flag =
      *reinterpret_cast<volatile std::uint8_t *>(base + index + 0x398u);
  std::uint32_t result;
  if (server_result_lap_count(records, nullptr, lane) <= -1) {
    // Both observed session tables dispatch +0x2c to 0053B150, which
    // takes no stack arguments and returns a full EAX value.
    using LaneAdjustment = std::uint32_t(__thiscall *)(StartupSession *);
    const auto table = *reinterpret_cast<const std::uint8_t *const *>(base);
    const auto adjust = *reinterpret_cast<const LaneAdjustment *>(table + 0x2c);
    result = adjust(session);
    flag = static_cast<std::uint8_t>(result);
  } else {
    flag = 0;
    mark_session_lane_0053b060(session, nullptr, index);
    result = static_cast<std::uint32_t>(race_mode_005094c0());
    if (result == 7u)
      result = write_session_lane_flag_0053b070(session, nullptr, index, 1);
  }

  *reinterpret_cast<volatile std::uint32_t *>(base + index * 4u + 0x3c8u) = 0;
  return result;
}

// server.exe 0053B1B0, 14 bytes. The lane occupies EAX before AL is replaced.
std::uint32_t __fastcall query_session_lane_0053b1b0(StartupSession *session,
                                                     void *,
                                                     std::uint32_t lane) {
  const auto address =
      reinterpret_cast<std::uintptr_t>(session) + lane + 0x308u;
  const auto byte = *reinterpret_cast<volatile std::uint8_t *>(address);
  return (lane & 0xFFFFFF00u) | byte;
}

namespace {

// Each failed test leaves the value from its own live read in EAX.
__forceinline bool transfer_lane_active(std::int32_t &last_read) {
  last_read = race_phase_00544970();
  if (last_read < 2)
    return false;

  last_read = race_phase_00544970();
  if (last_read > 3)
    return false;

  last_read = race_phase_00544970();
  if (last_read != 2)
    return true;

  // Server 005449A0 reads the current subphase independently of 00544970.
  last_read = *reinterpret_cast<const volatile std::int32_t *>(
      server_zero_state_00760000 + (0x00beada4u - 0x00760000u));
  return last_read >= 1;
}

__forceinline void clear_transfer_lane_timer(std::uintptr_t base,
                                             std::uint32_t lane) {
  const auto timer = base + lane * 12u;
  *reinterpret_cast<volatile std::uint32_t *>(timer + 0x434u) = 0;
  *reinterpret_cast<volatile std::uint32_t *>(timer + 0x438u) = 0xbff00000u;
  *reinterpret_cast<volatile std::uint8_t *>(base + lane + 0x8e0u) = 0;
}

} // namespace

// Server 0053E520 (CC) resets the auxiliary row before the shared lane stores.
__declspec(noinline) std::uint32_t __fastcall
reset_transfer_lane_auxiliary_0053e520(StartupTransferSimulation *self, void *,
                                       std::int32_t lane_home) {
  std::int32_t last_read;
  if (!transfer_lane_active(last_read))
    return static_cast<std::uint32_t>(last_read);

  const auto lane = static_cast<const volatile std::int32_t &>(lane_home);
  const auto index = static_cast<std::uint32_t>(lane);
  auto *const auxiliary =
      server_zero_state_00760000 + (0x00b31e90u - 0x00760000u + index * 0x32cu);
  reset_model_aux_0059f5a0(auxiliary);
  *reinterpret_cast<volatile std::uint32_t *>(auxiliary + 0x270u) = index;
  clear_transfer_lane_timer(reinterpret_cast<std::uintptr_t>(self), index);
  race_interface_005385f0();
  reset_published_lane_rules_0053ce60(index);
  return reset_session_lane_0053afa0(server_session_interface_005385d0(),
                                     nullptr, lane);
}

// Server 0053E5B0 (CD) leaves the session lane reset result in EAX.
__declspec(noinline) std::uint32_t __fastcall
reset_transfer_lane_state_two_0053e5b0(StartupTransferSimulation *self, void *,
                                       std::int32_t lane_home) {
  std::int32_t last_read;
  if (!transfer_lane_active(last_read))
    return static_cast<std::uint32_t>(last_read);

  const auto lane = static_cast<const volatile std::int32_t &>(lane_home);
  const auto index = static_cast<std::uint32_t>(lane);
  const auto base = reinterpret_cast<std::uintptr_t>(self);
  clear_transfer_lane_timer(base, index);
  *reinterpret_cast<volatile std::uint32_t *>(base + index * 4u + 0x910u) = 2;
  race_interface_005385f0();
  reset_published_lane_rules_0053ce60(index);
  return reset_session_lane_0053afa0(server_session_interface_005385d0(),
                                     nullptr, lane);
}

// Server 0053E630 (CE) looks up the rules object again after the session reset.
__declspec(noinline) std::uint32_t __fastcall
reset_transfer_lane_state_three_0053e630(StartupTransferSimulation *self,
                                         void *, std::int32_t lane_home) {
  std::int32_t last_read;
  if (!transfer_lane_active(last_read))
    return static_cast<std::uint32_t>(last_read);

  const auto lane = static_cast<const volatile std::int32_t &>(lane_home);
  const auto index = static_cast<std::uint32_t>(lane);
  const auto base = reinterpret_cast<std::uintptr_t>(self);
  clear_transfer_lane_timer(base, index);
  *reinterpret_cast<volatile std::uint32_t *>(base + index * 4u + 0x910u) = 3;
  race_interface_005385f0();
  reset_published_lane_rules_0053ce60(index);

  auto *const rules = race_interface_005385f0();
  const auto table = *reinterpret_cast<const std::uint8_t *const *>(rules);
  using LaneRuleCallback =
      void(__thiscall *)(StartupTrackRules *, std::int32_t);
  (*reinterpret_cast<const LaneRuleCallback *>(table + 0x3cu))(rules, lane);
  reset_session_lane_0053afa0(server_session_interface_005385d0(), nullptr,
                              lane);

  const auto final_rules =
      reinterpret_cast<std::uintptr_t>(race_interface_005385f0());
  *reinterpret_cast<volatile std::uint8_t *>(final_rules + index + 0x3ef0u) = 1;
  *reinterpret_cast<volatile std::uint8_t *>(final_rules + index + 0x3f20u) = 1;
  return static_cast<std::uint32_t>(final_rules);
}

namespace {
#pragma pack(push, 1)
template <class T> struct LaneCell {
  T value;
};
#pragma pack(pop)

template <class T> __forceinline T read_lane_field(std::uintptr_t address) {
  return reinterpret_cast<const volatile LaneCell<T> *>(address)->value;
}

template <class T>
__forceinline void write_lane_field(std::uintptr_t address, T value) {
  reinterpret_cast<volatile LaneCell<T> *>(address)->value = value;
}

__forceinline std::int32_t read_model_lane_lap(std::int32_t lane) {
  auto *const model = model_interface_005385c0();
  std::int32_t count;
  // The slot takes no stack arguments and leaves this lane for 00543ED0.
  __asm {
    mov ecx, model
    mov edx, dword ptr [ecx]
    push lane
    call dword ptr [edx + 030h]
    mov ecx, eax
    call server_result_lap_count
    mov count, eax
  }
  return count;
}
} // namespace

// Server 00543EF0: write +0x24 before reading +0x20, including on alias.
__declspec(noinline) std::int32_t __fastcall
read_lap_values_00543ef0(const StartupLapRecords *records, void *,
                         std::int32_t *output) {
  const auto base = reinterpret_cast<std::uintptr_t>(records);
  write_lane_field(reinterpret_cast<std::uintptr_t>(output),
                   read_lane_field<std::int32_t>(base + 0x24u));
  return read_lane_field<std::int32_t>(base + 0x20u);
}

namespace {
__declspec(noinline) void __cdecl
record_session_lane_lap_body(StartupSession *session, std::uintptr_t lane_home,
                             std::uintptr_t flag_residue) {
  const auto base = reinterpret_cast<std::uintptr_t>(session);
  const auto lane = read_lane_field<std::int32_t>(lane_home);
  const auto index = static_cast<std::uint32_t>(lane);
  const auto lane_base = base + index;
  if (read_lane_field<std::uint8_t>(lane_base + 0x308u) == 0)
    return;

  const auto read_records = [base] {
    return read_lane_field<StartupLapRecords *>(base + 0x24u);
  };
  std::int32_t other_lap_value;
  const auto initial =
      read_lap_values_00543ef0(read_records(), nullptr, &other_lap_value);
  auto first_minimum = initial;
  auto second_minimum = initial;
  auto third_minimum = -1;
  if (const auto saved = read_lane_field<std::int32_t>(base + 0x28u);
      saved >= 0)
    first_minimum = read_model_lane_lap(saved);
  if (const auto saved = read_lane_field<std::int32_t>(base + 0x2cu);
      saved >= 0)
    second_minimum = read_model_lane_lap(saved);
  if (const auto saved = read_lane_field<std::int32_t>(base + 0x30u);
      saved >= 0)
    third_minimum = read_model_lane_lap(saved);

  const auto lap = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(
          server_result_lap_count(read_records(), nullptr, lane)) +
      1u);
  // 0053D100 reuses the low byte of the incoming lane home as its output.
  auto *const flags = reinterpret_cast<std::uint8_t *>(lane_home);
  server_read_lane_race_flags(track_rules_interface_00bdfea4, nullptr, flags,
                              index);
  const auto rule_flags = read_lane_field<std::uint8_t>(lane_home);
  write_lane_field<std::uint8_t>(flag_residue, 0);
  const std::uint32_t fourth = (rule_flags & 3u) != 0;
  if (fourth)
    write_lane_field<std::uint8_t>(flag_residue, 1);
  // Only bit 31 from the untouched upper bytes can survive the summary
  // provider's gap-fill mask and forced bit 28.
  std::uint32_t first_high;
  __asm {
    mov eax, flag_residue
    mov eax, dword ptr [eax]
    mov first_high, eax
  }
  const std::uint32_t third = read_lane_field<std::uint8_t>(lane_base + 0x2d8u);
  const std::uint32_t second =
      read_lane_field<std::uint8_t>(lane_base + 0x2a8u);
  const std::uint32_t first = (first_high & 0x80000000u) |
                              read_lane_field<std::uint8_t>(lane_base + 0x278u);
  // 0053B610 and 0053B615 forward the high then low DWORD, with no FP math.
  const auto high = read_lane_field<std::uint32_t>(lane_home + 8u);
  const auto low = read_lane_field<std::uint32_t>(lane_home + 4u);
  auto *const grid =
      reinterpret_cast<network::RecordedGridView *>(read_records());
  server_apply_summary_grid_words(grid, nullptr, lane, lap, low, high, first,
                                  second, third, fourth);

  // 004F5480: ((lane * 17 * 32 + lane) * 4 + lane) * 4.
  const auto model_row =
      reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
      index * 0x2214u;
  if (lap > first_minimum &&
      !excludes_pit_pose_00535000(
          read_lane_field<const void *>(model_row + 0x5aeu)))
    write_lane_field(base + 0x28u, lane);
  if (lap > second_minimum)
    write_lane_field(base + 0x2cu, lane);
  if (read_lane_field<std::uint8_t>(model_row + 0x59bu) != 0 &&
      lap > third_minimum)
    write_lane_field(base + 0x30u, lane);

  write_lane_field<std::uint8_t>(lane_base + 0x278u, 0);
  write_lane_field<std::uint8_t>(lane_base + 0x2a8u, 0);
  write_lane_field<std::uint8_t>(lane_base + 0x2d8u, 0);
  if (read_lane_field<std::int32_t>(base + 0x34u) == 1 && lap > initial)
    write_lane_field<std::int32_t>(base + 0x34u, 2);
  if (read_lane_field<std::int32_t>(base + 0x34u) == 2) {
    write_lane_field<std::uint8_t>(lane_base + 0x308u, 0); // 0053B040
    write_lane_field<std::uint8_t>(lane_base + 0x338u, 1);
  }
}
} // namespace

// Server 0053B530. The direct callers discard EAX. Keep the native argument
// homes and the untouched local at entry ESP - 0x14 outside the C++ frame.
__declspec(naked) void __fastcall
record_session_lane_lap_0053b530(StartupSession *, void *, std::int32_t,
                                 double) {
  __asm {
    sub esp, 014h
    mov eax, esp
    lea edx, [esp + 018h]
    push eax
    push edx
    push ecx
    call record_session_lane_lap_body
    add esp, 020h
    ret 0ch
  }
}

namespace {
// Round ST0 into the recorder's outgoing binary64 stack slot.
__declspec(naked) void __fastcall record_transfer_lane_lap(std::int32_t) {
  __asm {
    push esi
    mov esi, ecx
    call race_clock_00509530
    sub esp, 8
    fstp qword ptr [esp]
    push esi
    call server_session_interface_005385d0
    mov ecx, eax
    call record_session_lane_lap_0053b530
    pop esi
    ret
  }
}
} // namespace

// Server 0053E6D0 (CF) keeps the full EAX residue on each early return.
std::uint32_t __fastcall
complete_transfer_lane_0053e6d0(StartupTransferSimulation *self, void *,
                                std::int32_t lane_home,
                                const std::uint8_t *payload_home) {
  std::int32_t last_read;
  if (!transfer_lane_active(last_read))
    return static_cast<std::uint32_t>(last_read);

  const auto lane = static_cast<const volatile std::int32_t &>(lane_home);
  const auto index = static_cast<std::uint32_t>(lane);
  const auto flag = reinterpret_cast<std::uintptr_t>(self) + index + 0xac0u;
  if (read_lane_field<std::uint8_t>(flag) == 0)
    return static_cast<std::uint32_t>(last_read) & 0xffffff00u;

  write_lane_field<std::uint8_t>(flag, 0);
  write_session_lane_flag_0053b070(server_session_interface_005385d0(), nullptr,
                                   index, 0);

  auto *const rules = race_interface_005385f0();
  const auto rules_table =
      read_lane_field<std::uintptr_t>(reinterpret_cast<std::uintptr_t>(rules));
  using LaneRuleCallback =
      void(__thiscall *)(StartupTrackRules *, std::int32_t);
  read_lane_field<LaneRuleCallback>(rules_table + 0x3cu)(rules, lane);

  const auto final_rules =
      reinterpret_cast<std::uintptr_t>(race_interface_005385f0());
  write_lane_field<std::uint8_t>(final_rules + index + 0x3ef0u, 1);
  write_lane_field<std::uint8_t>(final_rules + index + 0x3f20u, 1);

  const auto payload = reinterpret_cast<std::uintptr_t>(
      static_cast<const std::uint8_t *const volatile &>(payload_home));
  if (read_lane_field<std::uint8_t>(payload) == 0)
    return static_cast<std::uint32_t>(payload);

  record_transfer_lane_lap(lane);

  auto *const session = server_session_interface_005385d0();
  const auto session_table = read_lane_field<std::uintptr_t>(
      reinterpret_cast<std::uintptr_t>(session));
  using LaneSessionCallback =
      void(__thiscall *)(StartupSession *, std::int32_t);
  read_lane_field<LaneSessionCallback>(session_table + 0x30u)(session, lane);
  return mark_session_lane_0053b060(server_session_interface_005385d0(),
                                    nullptr, index);
}

std::uint32_t __fastcall simulation_reset_transfer_lane_auxiliary_0041ae00(
    StartupTransferSimulation *self, void *, std::int32_t lane) {
  const auto result =
      reset_transfer_lane_auxiliary_0053e520(self, nullptr, lane);
  write_lane_field<std::uint32_t>(reinterpret_cast<std::uintptr_t>(self) +
                                      static_cast<std::uint32_t>(lane) * 4u +
                                      0x910u,
                                  1);
  return result;
}

std::uint32_t __fastcall simulation_reset_transfer_lane_state_two_0041ae20(
    StartupTransferSimulation *self, void *, std::int32_t lane) {
  const auto result =
      reset_transfer_lane_state_two_0053e5b0(self, nullptr, lane);
  write_lane_field<std::uint32_t>(reinterpret_cast<std::uintptr_t>(self) +
                                      static_cast<std::uint32_t>(lane) * 4u +
                                      0x910u,
                                  2);
  return result;
}

std::uint32_t __fastcall simulation_reset_transfer_lane_state_three_0041ae40(
    StartupTransferSimulation *self, void *, std::int32_t lane) {
  const auto result =
      reset_transfer_lane_state_three_0053e630(self, nullptr, lane);
  write_lane_field<std::uint32_t>(reinterpret_cast<std::uintptr_t>(self) +
                                      static_cast<std::uint32_t>(lane) * 4u +
                                      0x910u,
                                  3);
  return result;
}

__declspec(naked) std::uint32_t __fastcall
simulation_complete_transfer_lane_0041ae60(StartupTransferSimulation *, void *,
                                           std::int32_t, const std::uint8_t *) {
  __asm jmp complete_transfer_lane_0053e6d0
}

} // namespace nr2003::server
