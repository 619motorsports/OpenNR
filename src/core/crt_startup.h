#pragma once

#include "task_thread.h"

namespace nr2003::core {

using ExitFunction = void(__cdecl *)();
extern ExitFunction *exit_functions_00fafcb0;
extern ExitFunction *exit_next_00fafcac;
ExitFunction __cdecl append_exit_006c4ec2(ExitFunction);
std::int32_t __cdecl register_exit_006c4f40(ExitFunction);
void __cdecl initialize_exit_array_006c4f52();
void __cdecl lock_exit_array_006c7ba4();
void __cdecl unlock_exit_array_006c7bad();

// Original CRT dependencies. They are not calls to the host CRT.
std::uint32_t __cdecl crt_heap_size_006cc3be(void *);
void *__cdecl crt_reallocate_006cc08f(void *, std::uint32_t);
void *__cdecl crt_allocate_006c683a(std::uint32_t);
void __cdecl crt_message_exit_006c6708(std::int32_t);
void __cdecl crt_lock_006d0236(std::int32_t);
void __cdecl crt_unlock_006d0297(std::int32_t);
void check_bounded_copy();

} // namespace nr2003::core

namespace nr2003::server {

struct SoundOptions {
  std::uint32_t values[23];
  std::uint8_t in_car_chat;
};
extern SoundOptions sound_options_0072c82c;
extern float relative_volumes_0072c88c[7];

} // namespace nr2003::server
