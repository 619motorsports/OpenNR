#include "../platform/msvc_alias.h"
#ifndef _WIN32
#include "../platform/ptr32.h"
#endif
#include "crt_startup.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "menus/sound_dispatch_voice.h"
#else
#include "network/session_transition.h"
#endif

#include <cstddef>
#include <cstdint>
#include <windows.h>

#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG __stdcall
InterlockedDecrement(volatile LONG *);

#pragma runtime_checks("", off)

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(core::ExitFunction);
std::uint32_t __fastcall clear_replay_audio_holder_006c4490(void **);
void __fastcall release_replay_audio_holder_006c4510(void **);
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
#endif

namespace {
// CRT3548 home: Main 00F9CF58 in 00761000; Server 00F9BFC8 in 00760000.
// CRT3552 home: Main 00F9D190 in 00761000; Server 00F9C200 in 00760000.
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto zero_state_size = sizeof(server_zero_state_00760000);
constexpr auto holder_3548_offset = 0x00f9bfc8u - 0x00760000u;
constexpr auto holder_3552_offset = 0x00f9c200u - 0x00760000u;
#else
constexpr auto zero_state_size = sizeof(main_zero_state_00761000);
constexpr auto holder_3548_offset = 0x00f9cf58u - 0x00761000u;
constexpr auto holder_3552_offset = 0x00f9d190u - 0x00761000u;
#endif

struct SessionObject {
  using Delete = void *(__thiscall *)(SessionObject *, std::uint32_t);
  const Delete *volatile methods;
  volatile LONG references;
};
NR_ASSERT_LAYOUT_32((offsetof(SessionObject, references) == 4), "");

struct SessionObjectHolder {
#ifndef _WIN32
  volatile std::uint32_t object_token;
#else
  SessionObject *volatile object;
#endif
};
NR_ASSERT_LAYOUT_32((sizeof(SessionObjectHolder) == 4), "");

template <std::size_t Offset> SessionObjectHolder *session_object_holder() {
  NR_ASSERT_LAYOUT_32((Offset % alignof(SessionObjectHolder) == 0 &&
                Offset + sizeof(SessionObjectHolder) <= zero_state_size), "");
#if defined(NR2003_SERVER_FOREGROUND)
  return reinterpret_cast<SessionObjectHolder *>(server_zero_state_00760000 +
                                                 Offset);
#else
  return reinterpret_cast<SessionObjectHolder *>(main_zero_state_00761000 +
                                                 Offset);
#endif
}

// Clear leaves (ECX receiver): CRT3548 Main 00670220 / Server 0066FD30;
// CRT3552 Main 00692A40 / Server 00692550.
SessionObjectHolder *__fastcall
clear_session_object_holder(SessionObjectHolder *holder) {
#ifndef _WIN32
  holder->object_token = 0u;
#else
  holder->object = nullptr;
#endif
  return holder;
}

// Exit bodies: CRT3548 Main 0066D420 / Server 0066CF30;
// CRT3552 Main 00687110 / Server 00686C20.
void __fastcall release_session_object_holder(SessionObjectHolder *holder) {
#ifndef _WIN32
  auto *const object = nr::platform::u32_to_ptr<SessionObject>(holder->object_token);
#else
  auto *const object = holder->object;
#endif
  if (object == nullptr)
    return;

  // InterlockedDecrement IAT: Main 006E91F4 / Server 006E81F4.
  // The native second null check tests the same saved, already nonnull pointer.
  if (InterlockedDecrement(&object->references) <= 0)
    object->methods[0](object, 1u);
}

// CRT3548 registered cdecl exit: Main 0066D410 / Server 0066CF20.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl finish_session_object_holder_0066cf20() {
#else
void __cdecl finish_session_object_holder_0066d410() {
#endif
  release_session_object_holder(session_object_holder<holder_3548_offset>());
}

// CRT3552 registered cdecl exit: Main 00687100 / Server 00686C10.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl finish_session_object_holder_00686c10() {
#else
void __cdecl finish_session_object_holder_00687100() {
#endif
  release_session_object_holder(session_object_holder<holder_3552_offset>());
}

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto replay_image_base = 0x00760000u;
constexpr auto clear_replay_audio = &clear_replay_audio_holder_006c4490;
constexpr auto clear_replay_object = &clear_replay_voice_holder_004ecbd0;
constexpr auto release_replay_audio = &release_replay_audio_holder_006c4510;
constexpr auto release_replay_object = &release_replay_voice_holder_004ecc70;
#else
constexpr auto replay_image_base = 0x00761000u;
constexpr auto clear_replay_audio =
    &network::clear_session_audio_holder_006c4980;
constexpr auto clear_replay_object =
    &network::clear_session_object_holder_004ed0c0;

inline void release_replay_audio(void **holder) {
  network::release_session_audio_holder_006c4a00(holder);
}

inline void release_replay_object(void **holder) {
  network::release_session_object_holder_004ed160(holder);
}
#endif

template <std::size_t MainAddress, std::size_t ServerAddress,
          std::size_t LastDelta = 0>
constexpr std::size_t replay_holder_offset() {
#if defined(NR2003_SERVER_FOREGROUND)
  constexpr auto address = ServerAddress;
#else
  constexpr auto address = MainAddress;
#endif
  static_assert(address >= replay_image_base);
  constexpr auto offset = address - replay_image_base;
  NR_ASSERT_LAYOUT_32((offset + LastDelta + sizeof(void *) <= zero_state_size), "");
  return offset;
}

constexpr std::size_t replay_row_count = 32;
constexpr std::size_t replay_row_stride = 0x10;
constexpr auto replay_rows_offset =
    replay_holder_offset<0x00b8510e, 0x00b8417e,
                         (replay_row_count - 1) * replay_row_stride>();
constexpr auto replay_audio_first_offset =
    replay_holder_offset<0x00b8e5c5, 0x00b8d635>();
constexpr auto replay_object_first_offset =
    replay_holder_offset<0x00b8e74f, 0x00b8d7bf>();
constexpr auto replay_audio_second_offset =
    replay_holder_offset<0x00b8e757, 0x00b8d7c7>();
constexpr auto replay_object_second_offset =
    replay_holder_offset<0x00b8e8e1, 0x00b8d951>();

void **replay_holder(std::size_t offset) {
  // The providers receive the original unaligned holder addresses.
#if defined(NR2003_SERVER_FOREGROUND)
  return reinterpret_cast<void **>(server_zero_state_00760000 + offset);
#else
  return reinterpret_cast<void **>(main_zero_state_00761000 + offset);
#endif
}

#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl finish_replay_holders_004ffe30() {
#else
void __cdecl finish_replay_holders_00500320() {
#endif
  release_replay_object(replay_holder(replay_object_second_offset));
  release_replay_audio(replay_holder(replay_audio_second_offset));
  release_replay_object(replay_holder(replay_object_first_offset));
  release_replay_audio(replay_holder(replay_audio_first_offset));
  auto offset = replay_rows_offset + replay_row_count * replay_row_stride;
  while (offset != replay_rows_offset) {
    offset -= replay_row_stride;
    release_replay_object(replay_holder(offset));
  }
}
} // namespace

// CRT2056: Main row 0071D020 / Server row 0071C020.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl cpp_initializer_004ffdc0() {
#else
void __cdecl cpp_initializer_005002b0() {
#endif
  const auto end = replay_rows_offset + replay_row_count * replay_row_stride;
  for (auto offset = replay_rows_offset; offset != end;
       offset += replay_row_stride)
    clear_replay_object(replay_holder(offset));
  clear_replay_audio(replay_holder(replay_audio_first_offset));
  clear_replay_object(replay_holder(replay_object_first_offset));
  clear_replay_audio(replay_holder(replay_audio_second_offset));
  clear_replay_object(replay_holder(replay_object_second_offset));
#if defined(NR2003_SERVER_FOREGROUND)
  register_exit_006c4a50(finish_replay_holders_004ffe30);
#else
  register_exit_006c4f40(finish_replay_holders_00500320);
#endif
}

// CRT3548: Main 0066D3E0 registers through 006C4F40;
// Server 0066CEF0 registers through 006C4A50.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl cpp_initializer_0066cef0() {
  clear_session_object_holder(session_object_holder<holder_3548_offset>());
  register_exit_006c4a50(finish_session_object_holder_0066cf20);
}
#else
void __cdecl cpp_initializer_0066d3e0() {
  clear_session_object_holder(session_object_holder<holder_3548_offset>());
  register_exit_006c4f40(finish_session_object_holder_0066d410);
}
#endif

// CRT3552: Main 006870D0 registers through 006C4F40;
// Server 00686BE0 registers through 006C4A50.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl cpp_initializer_00686be0() {
  clear_session_object_holder(session_object_holder<holder_3552_offset>());
  register_exit_006c4a50(finish_session_object_holder_00686c10);
}
#else
void __cdecl cpp_initializer_006870d0() {
  clear_session_object_holder(session_object_holder<holder_3552_offset>());
  register_exit_006c4f40(finish_session_object_holder_00687100);
}
#endif
} // namespace nr2003::core or nr2003::server
