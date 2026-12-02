#include "renderer_texture_callers.h"

#include <cstdint>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
// server.exe 005D3960.
void __cdecl retain_graphics_object_005d3960(void *object) {
  ++*reinterpret_cast<std::uint32_t *>(static_cast<std::uint8_t *>(object) + 4);
}
} // namespace nr2003::server
#else
namespace nr2003::menus {

// NR2003.exe 0x005d3e50. See docs/graphics.md.
void __cdecl retain_graphics_object_005d3e50(void *object) {
  ++*reinterpret_cast<std::uint32_t *>(static_cast<std::uint8_t *>(object) + 4);
}

// NR2003.exe 0x005d3e80. See docs/graphics.md.
void __cdecl retain_graphics_object_005d3e80(void *object) {
  ++*reinterpret_cast<std::uint32_t *>(static_cast<std::uint8_t *>(object) + 4);
}

} // namespace nr2003::menus
#endif
