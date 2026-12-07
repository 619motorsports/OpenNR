#pragma once
#include <cstdint>

namespace nr2003::core {
struct CrashRestoreState {
  bool __thiscall can_restore_previous_state(); // 0052E0F0
};
struct CrashFrameAuxiliary {
  std::uint32_t __thiscall capture_005a02b0(std::uint32_t, const void *,
                                            std::uint32_t, std::uint32_t);
};

#if defined(__clang__) || !defined(_WIN32)
void __thiscall enter_crashing(void *, std::uint8_t *);
std::uint32_t __thiscall leave_crash_state(void *, std::uint8_t *);
void __thiscall finish_crashing(void *, std::uint8_t *);
std::uint32_t __thiscall update_crash_frame(void *, std::uint8_t *);
std::uint32_t __thiscall update_crash_angles(void *, std::uint8_t *);
void __thiscall enter_crashed(void *, std::uint8_t *);
void __thiscall finish_crashed(void *, std::uint8_t *);
std::uint8_t __cdecl
dispatch_crash_if_pit_motion_cannot_continue_0051f7f0(std::uint8_t *);
#endif
} // namespace nr2003::core

namespace nr2003::server {
void __cdecl activate_session_model_00434780(std::uint32_t, std::uint8_t);

struct CrashTrackModel {
  void __thiscall activate_bank_0052dbb0(std::uint32_t amount_bits);
};
struct CrashRestoreState {
  bool __thiscall can_restore_previous_state(); // 0052DC00
};
struct CrashFrameAuxiliary {
  std::uint32_t __thiscall capture_0059fdc0(std::uint32_t, const void *,
                                            std::uint32_t, std::uint32_t);
};
#if defined(__clang__) || !defined(_WIN32)
void __thiscall enter_crashing(void *, std::uint8_t *);
std::uint32_t __thiscall leave_crash_state(void *, std::uint8_t *);
void __thiscall finish_crashing(void *, std::uint8_t *);
std::uint32_t __thiscall update_crash_frame(void *, std::uint8_t *);
std::uint32_t __thiscall update_crash_angles(void *, std::uint8_t *);
void __thiscall enter_crashed(void *, std::uint8_t *);
void __thiscall finish_crashed(void *, std::uint8_t *);
std::uint8_t __cdecl
dispatch_crash_if_pit_motion_cannot_continue_0051f300(std::uint8_t *);
#endif
} // namespace nr2003::server
