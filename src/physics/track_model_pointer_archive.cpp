#include "track_model_pointer_archive.h"
#include "rts_persistent_fields.h"
#include "graphics/renderer_shape.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
std::uint32_t __fastcall archive_model_transform_005e03c0(void* object, void*, Archive* volatile packet) {
    auto* archive = packet;
    if (nr2003::menus::archive_child_node_005e0360(object, nullptr, archive) != 1) return 0;
    packet = reinterpret_cast<Archive*>(1);
    if (static_cast<int>(archive->transferBytes(const_cast<Archive**>(&packet), 4)) == 0) return 0;
    if (word(archive, 5) == 0 && address(packet) != 1) return 0;
    return static_cast<int>(archive->transferBytes(add(object, 12), 48)) != 0 ? 1u : 0u;
}
std::uint32_t __fastcall archive_model_children_005e0430(void* object, void*, Archive* volatile packet) {
    auto* archive = packet;
    if (archive_model_transform_005e03c0(object, nullptr, archive) != 1) return 0;
    packet = reinterpret_cast<Archive*>(1);
    if (static_cast<int>(archive->transferBytes(const_cast<Archive**>(&packet), 4)) == 0) return 0;
    if (word(archive, 5) == 0 && address(packet) != 1) return 0;
    auto* count = add(object, 0x3c);
    if (static_cast<int>(archive->transferBytes(count, 4)) == 0) return 0;
    auto* children = add(object, 0x40);
    if (static_cast<int>(archive->transferPointerButNotData(reinterpret_cast<void**>(children), word(count) << 2u)) == 0) return 0;
    if (word(children) != 0 && static_cast<std::int32_t>(word(count)) > 0) {
        std::uint32_t index = 0;
        do {
            auto* output = reinterpret_cast<PersistentObject**>(pointer(word(children) + index * 4u));
            if (static_cast<int>(archive->transferPersistentObject(output)) == 0) return 0;
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(count)));
    }
    return 1;
}
std::uint32_t __fastcall archive_model_samples_005e04f0(void* object, void*, Archive* volatile packet) {
    auto* archive = packet;
    if (archive_model_transform_005e03c0(object, nullptr, archive) != 1) return 0;
    packet = reinterpret_cast<Archive*>(2);
    if (static_cast<int>(archive->transferBytes(const_cast<Archive**>(&packet), 4)) == 0) return 0;
    if (word(archive, 5) == 0 && static_cast<std::int32_t>(address(packet)) > 2) return 0;
    auto* count = add(object, 0x3c);
    if (static_cast<int>(archive->transferBytes(count, 4)) == 0) return 0;
    if (static_cast<int>(archive->transferBytes(add(object, 0x48), 8)) == 0) return 0;
    if (static_cast<int>(archive->transferBytes(add(object, 0x50), 8)) == 0) return 0;
    if (static_cast<int>(archive->transferBytes(add(object, 0x58), 8)) == 0) return 0;
    if (static_cast<std::int32_t>(address(packet)) > 1 &&
        static_cast<int>(archive->transferBytes(add(object, 0x60), 1)) == 0) return 0;
    if (static_cast<int>(archive->transferPointer(reinterpret_cast<void**>(add(object, 0x40)), word(count) << 3u)) == 0) return 0;
    auto* children = add(object, 0x44);
    if (static_cast<int>(archive->transferPointerButNotData(reinterpret_cast<void**>(children), word(count) << 2u)) == 0) return 0;
    if (word(children) != 0 && static_cast<std::int32_t>(word(count)) > 0) {
        std::uint32_t index = 0;
        do {
            auto* output = reinterpret_cast<PersistentObject**>(pointer(word(children) + index * 4u));
            if (static_cast<int>(archive->transferPersistentObject(output)) == 0) return 0;
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(count)));
    }
    return 1;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
