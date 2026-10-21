#include "track_model_state_switch.h"
#include "track_model_pointer_archive.h"
#include "rts_persistent_fields.h"
#include "core/series_selection.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
__declspec(noinline) std::uint32_t __fastcall archive_model_state_switch_005e0640(void* object, void*, Archive*) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* archive = reinterpret_cast<Archive*>(incoming[0]);
    if (archive_model_transform_005e03c0(original, nullptr, archive) != 1) return 0;
    std::uint32_t version = 2;
    if (static_cast<int>(archive->transferBytes(&version, 4)) == 0) return 0;
    if (!word(archive, 5) && static_cast<std::int32_t>(version) < 1) return 0;
    auto* name = reinterpret_cast<char**>(add(original, 0x3d));
    if (static_cast<int>(archive->transferString(name)) == 0) return 0;
    if (word(archive, 5) || static_cast<std::int32_t>(version) >= 2) {
        if (static_cast<int>(archive->transferBytes(add(original, 0x3c), 1)) == 0) return 0;
    }
    if (!word(archive, 5)) {
        if (!nr2003::core::compare_strings_006c6530(static_cast<const char*>(pointer(word(name))), state_switch_weather_00754e7c) ||
            !nr2003::core::compare_strings_006c6530(static_cast<const char*>(pointer(word(name))), state_switch_weekend_00754e84) ||
            !nr2003::core::compare_strings_006c6530(static_cast<const char*>(pointer(word(name))), state_switch_day_night_00754e8c))
            *static_cast<volatile std::uint8_t*>(add(original, 0x3c)) = 1;
    }
    auto* count = add(original, 0x41);
    if (static_cast<int>(archive->transferBytes(count, 4)) == 0) return 0;
    if (static_cast<int>(archive->transferBytes(add(original, 0x45), 8)) == 0) return 0;
    if (static_cast<int>(archive->transferPointer(reinterpret_cast<void**>(add(original, 0x4d)), word(count) * 8u + 8u)) == 0) return 0;
    auto* children = add(original, 0x51);
    if (static_cast<int>(archive->transferPointerButNotData(reinterpret_cast<void**>(children), word(count) * 4u)) == 0) return 0;
    if (word(children)) {
        const auto flag = *static_cast<volatile std::uint8_t*>(add(original, 0x3c));
        // The saved scope BYTE occupies the actual archive argument, not a private copy.
        *reinterpret_cast<volatile std::uint8_t*>(incoming) = *static_cast<volatile std::uint8_t*>(add(archive, 0xa));
        if (flag) *static_cast<volatile std::uint8_t*>(add(archive, 0xa)) = 0;
        std::uint32_t index = 0;
        auto current_count = word(count);
        if (static_cast<std::int32_t>(current_count) > 0) {
            do {
                auto* output = reinterpret_cast<PersistentObject**>(pointer(word(original, 0x51) + index * 4u));
                if (static_cast<int>(archive->transferPersistentObject(output)) == 0) return 0;
                current_count = word(count);
                ++index;
            } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(current_count));
        }
        if (*static_cast<volatile std::uint8_t*>(add(original, 0x3c)))
            *static_cast<volatile std::uint8_t*>(add(archive, 0xa)) = *reinterpret_cast<volatile std::uint8_t*>(incoming);
    }
    return 1;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
