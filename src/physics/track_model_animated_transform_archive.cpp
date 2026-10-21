#include "track_model_animated_transform.h"
#include "rts_persistent_fields.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
__declspec(noinline) std::uint32_t __fastcall archive_animated_transform_005e08e0(void* object, void*, Archive*) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* archive = reinterpret_cast<Archive*>(incoming[0]);
    if (archive_transform_descriptor_005e07f0(original, nullptr, archive) != 1) return 0;
    incoming[0] = 1;
    auto raw = static_cast<std::uint32_t>(archive->transferBytes(const_cast<std::uint32_t*>(incoming), 4));
    if (!raw) return raw;
    if (!word(archive, 5) && incoming[0] != 1) return 0;
    raw = static_cast<std::uint32_t>(archive->transferString(reinterpret_cast<char**>(add(original, 0x70))));
    if (!raw) return raw;
    auto* count = add(original, 0x74);
    raw = static_cast<std::uint32_t>(archive->transferBytes(count, 4));
    if (!raw) return raw;
    return static_cast<int>(archive->transferPointer(reinterpret_cast<void**>(add(original, 0x78)), word(count) * 32u)) != 0 ? 1u : 0u;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
