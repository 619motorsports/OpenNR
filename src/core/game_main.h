#pragma once
#include "../platform/msvc_alias.h"
#ifndef _WIN32
#include "../platform/ptr32.h"
#endif

#include "../graphics/main_renderer.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::core {

#ifndef _WIN32
struct MainArgsPtr32 {
    std::uint32_t token;
    char** get() const volatile { return nr::platform::u32_to_ptr<char*>(token); }
    MainArgsPtr32& operator=(char** ptr) { token = nr::platform::ptr_to_u32(ptr); return *this; }
    void operator=(char** ptr) volatile { token = nr::platform::ptr_to_u32(ptr); }
    operator char**() const { return get(); }
    operator char**() const volatile { return get(); }
    char*& operator[](std::size_t i) const volatile { return get()[i]; }
};
#endif

struct GameMainState {
#ifndef _WIN32
    MainArgsPtr32 arguments;
#else
    char** arguments;
#endif
    std::int32_t argument_count;
    std::uint8_t unknown_00894cec[0x34];
    std::int32_t value_00894d20;
    std::int32_t value_00894d24;
    std::int32_t value_00894d28;
    char initial_byte_00894d2c;
};

struct GameConfiguration {
    std::int32_t value_0072c310;
    std::int32_t desktop_depth_0072c314;
    std::int32_t option_0072c318;
    std::int32_t width_0072c31c;
    std::int32_t height_0072c320;
    std::int32_t value_0072c324;
};

NR_ASSERT_LAYOUT_32((offsetof(GameMainState, argument_count) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(GameMainState, value_00894d20) == 0x3C), "");
NR_ASSERT_LAYOUT_32((offsetof(GameMainState, initial_byte_00894d2c) == 0x48), "");
NR_ASSERT_LAYOUT_32((sizeof(GameMainState) == 0x4C), "");
NR_ASSERT_LAYOUT_32((sizeof(GameConfiguration) == 0x18), "");

extern GameMainState game_main_state_00894ce4;
extern GameConfiguration game_configuration_0072c310;
extern std::uint8_t task_flag_00f728fc;

std::uint32_t __cdecl game_main_0043e5a0(std::int32_t count, char** arguments);
double __cdecl seconds_past_expiration_005cfdaa();
void __cdecl test_stack_usage_begin_005cfda4(const char* name, std::uint32_t size);
void __cdecl test_stack_usage_end_005cfd80(const char* name, std::uint32_t size);
std::int32_t __cdecl libfile_begin_005cfd9e();
void __cdecl libfile_end_005cfd86();
std::uint64_t __cdecl rdtsc_005cfcfc();
const char* __cdecl product_name_005cfd98();
const char* __cdecl product_version_005cfd92();
const char* __cdecl confidentiality_message_005cfd8c();
std::int32_t __cdecl save_profile_005cfd44(std::int32_t file_id, const char* filename);

void __cdecl task_begin_005f8000();
void __cdecl task_end_005f84f0();
void __cdecl seed_random_005f5650(std::int32_t seed, std::uint32_t index);
using TaskFunction = void (__cdecl*)();
void __cdecl task_start_005f8560(TaskFunction first, TaskFunction second, TaskFunction third,
                               std::int32_t argument_4, bool argument_5);
void __cdecl task_callback_0057e070();
void __cdecl task_callback_0055cef0();
void __cdecl task_callback_00546f80();

std::uint32_t __cdecl mode_0056e2b0();
std::int32_t __cdecl value_005007f0();
void __cdecl set_value_005007d0(std::int32_t value);
using nr2003::menus::desktop_depth_005d3390;
std::uint8_t __cdecl value_00443070();
std::uint8_t __cdecl value_00443090();
void __cdecl begin_window_004e8450(const char* confidentiality, const char* version,
                                  const char* name, const char* intro, std::uint8_t option,
                                  std::int32_t value_6, std::int32_t value_7,
                                  std::int32_t width, std::int32_t height);
void __cdecl begin_005d03f0(std::int32_t value);
void __cdecl end_005d0410();
std::int32_t __cdecl begin_00556d40();
void __cdecl end_00556d90();
std::int32_t __cdecl begin_0057dd30();
void __cdecl end_0057dd40();
std::uint32_t __cdecl value_0055d540();
void __cdecl begin_005c8730(const char* name);
void __cdecl end_005c8770();
void __cdecl begin_0061cd40(const char* name, const char* directory);
void __cdecl begin_0041c0e0();
void __cdecl end_0041c100();
void __cdecl begin_00415220();
void __cdecl end_004152e0();
void __cdecl begin_00581710();
void __cdecl begin_004697f0();
void __cdecl end_004699b0();
void __cdecl begin_0060e2b0(std::uint8_t value, std::uint32_t second,
                           std::uint32_t third, std::uint32_t fourth);
void __cdecl end_0060e3f0();
void __cdecl renderer_filename_004415e0(char* name, std::uint32_t capacity);
using nr2003::menus::bind_renderer_005d3180;
using nr2003::menus::unbind_renderer_005d3440;

}

namespace nr2003::server {

struct GameConfiguration {
    std::int32_t adapter, desktop_depth, window_option, width, height, depth;
};
NR_ASSERT_LAYOUT_32((sizeof(GameConfiguration) == 0x18), "");

extern GameConfiguration game_configuration_0072b310;
extern std::int32_t window_input_option_00893d90, window_x_00893d94, window_y_00893d98;
std::uint64_t __cdecl rdtsc_005cf80c();

}
