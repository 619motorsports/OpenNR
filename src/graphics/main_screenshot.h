#pragma once
#include <cstdint>

namespace nr2003::menus {
extern std::uint8_t screenshot_index_00f727bc[];
extern char screenshot_format_00755e50[];
std::uint32_t __fastcall handle_screenshot_event_005fb300(void*, void*, const void*);
std::uint32_t __cdecl request_screenshot_005fb320();
std::uint32_t __cdecl save_renderer_screenshot_005d44d0(const char*);
}
