#include "track_model_self_lighting.h"
#include "track_model_pointer_archive.h"
#include "rts_persistent_fields.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
__declspec(noinline) std::uint32_t __fastcall archive_model_self_lighting_005e0a70(void* object, void*, Archive*) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* archive = reinterpret_cast<Archive*>(incoming[0]);
    if (archive_model_transform_005e03c0(original, nullptr, archive) != 1) return 0;
    incoming[0] = 1;
    auto raw = static_cast<std::uint32_t>(archive->transferBytes(const_cast<std::uint32_t*>(incoming), 4));
    if (!raw) return raw;
    if (!word(archive, 5) && incoming[0] != 1) return 0;
    for (std::uint32_t offset = 0x3c; offset != 0x3f; ++offset) {
        raw = static_cast<std::uint32_t>(archive->transferBytes(add(original, offset), 1));
        if (!raw) return raw;
    }
    for (std::uint32_t offset = 0x3f; offset != 0x87; offset += 8) {
        raw = static_cast<std::uint32_t>(archive->transferBytes(add(original, offset), 8));
        if (!raw) return raw;
    }
    return static_cast<int>(archive->transferPersistentObject(reinterpret_cast<PersistentObject**>(add(original, 0x87)))) != 0 ? 1u : 0u;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
