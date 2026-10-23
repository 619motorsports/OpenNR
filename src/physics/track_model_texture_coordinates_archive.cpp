#include "track_model_texture_coordinates.h"
#include "rts_persistent_fields.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
__declspec(noinline) std::uint32_t __fastcall archive_model_texture_coordinates_005e0ed0(void* object, void*, Archive*) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* archive = reinterpret_cast<Archive*>(incoming[0]);
    if (nr2003::menus::archive_renderer_object_005e0300(original, nullptr, archive) != 1) return 0;
    incoming[0] = 1;
    auto raw = static_cast<std::uint32_t>(archive->transferBytes(const_cast<std::uint32_t*>(incoming), 4));
    if (!raw) return raw;
    if (!word(archive, 5) && incoming[0] != 1) return 0;
    raw = static_cast<std::uint32_t>(archive->transferBytes(add(original, 0x70), 4));
    if (!raw) return raw;
    const auto count = word(original, 0x70);
    if (count > 0x4098u) return 0;
    return nr2003::menus::archive_vertex_channels_005e0c40(add(original, 0xc), nullptr, archive, count) == 1 ? 1u : 0u;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
