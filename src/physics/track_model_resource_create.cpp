#include "track_model_resources.h"
#include "menus/bff_input.h"

namespace nr::physics {
std::uint32_t __cdecl create_model_resource_005d38c0(
    PersistentObject* persistent, void* volatile* output,
    std::uint32_t first, std::uint32_t second) {
    auto* renderer = static_cast<void* volatile&>(nr2003::menus::renderer_00f5e874);
    if (renderer == nullptr) return 0;
    auto* table = *static_cast<void***>(renderer);
    using Create = std::int32_t (__thiscall*)(void*, void* volatile*, PersistentObject*,
        std::uint32_t, std::uint32_t, std::uint32_t);
    const auto result = reinterpret_cast<Create>(table[0x118 / 4])(
        renderer, output, persistent, 1, first, second);
    return static_cast<std::uint32_t>(result != 0);
}
}
