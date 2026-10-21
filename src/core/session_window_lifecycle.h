#pragma once
#include <cstdint>

namespace nr2003::core {
extern const char session_layout_directory_007564dc[];
extern const char session_loading_image_007564e4[];
extern const char session_cursor_image_007564fc[];
extern const char session_busy_image_0075650c[];

void* __cdecl select_session_window_mode_0060e620(std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl load_session_window_images_0060e6b0();
void __cdecl release_session_window_images_0060e800();
}
