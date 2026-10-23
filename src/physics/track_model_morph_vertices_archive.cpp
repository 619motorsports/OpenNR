#include "track_model_morph_vertices.h"
#include "rts_persistent_fields.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
namespace {
bool transfer_columns(void* object, Archive* archive, std::uint32_t first, std::uint32_t end) {
    for (auto offset = first; offset != end; offset += 4) {
        if (!static_cast<int>(archive->transferPointerButNotData(reinterpret_cast<void**>(add(object, offset)), word(object, 0x10) << 2u))) return false;
    }
    if (static_cast<std::int32_t>(word(object, 0x10)) > 0) {
        std::uint32_t index = 0;
        do {
            for (auto offset = first; offset != end; offset += 4) {
                auto* column = pointer(word(object, offset));
                if (column && !static_cast<int>(archive->transferPointer(reinterpret_cast<void**>(add(column, index * 4u)), word(object, 0xc) << 3u))) return false;
            }
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(object, 0x10)));
    }
    return true;
}
}
__declspec(noinline) std::uint32_t __fastcall archive_model_morph_vertices_005e1730(void* object, void*, Archive*) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* archive = reinterpret_cast<Archive*>(incoming[0]);
    if (nr2003::menus::archive_vertex_list_005e0be0(original, nullptr, archive) != 1) return 0;
    incoming[0] = 2;
    if (!static_cast<int>(archive->transferBytes(const_cast<std::uint32_t*>(incoming), 4))) return 0;
    if (!word(archive, 5) && incoming[0] != 2) return 0;
    if (!static_cast<int>(archive->transferBytes(add(original, 0xc), 4))) return 0;
    if (!static_cast<int>(archive->transferBytes(add(original, 0x10), 4))) return 0;
    if (static_cast<std::int32_t>(word(original, 0xc)) > 0x4098) return 0;
    if (!transfer_columns(original, archive, 0x14, 0x24)) return 0;
    if (!transfer_columns(original, archive, 0x24, 0x30)) return 0;
    if (!transfer_columns(original, archive, 0x30, 0x40)) return 0;
    if (static_cast<std::int32_t>(incoming[0]) > 1 || word(archive, 5)) {
        if (!transfer_columns(original, archive, 0x40, 0x50)) return 0;
    }
    for (std::uint32_t first = 0x50; first != 0x90; first += 0x10) {
        if (!transfer_columns(original, archive, first, first + 0x10)) return 0;
    }
    return 1;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
