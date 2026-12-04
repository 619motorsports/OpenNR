#include "persistent_archive.h"
#include "runtime/rts.h"
#include "menus/resource_manager.h"

// Main 005D3720 / Server 005D3230 share the packed archive frame.
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
using nr::physics::PersistentArchiveFrame;
namespace archive_tree = nr2003::server;
std::uint32_t __cdecl read_track_archive_005d3230(PapyFile* file, PersistentObject* volatile* output) {
#else
namespace nr::physics {
namespace archive_tree = nr::physics;
std::uint32_t __cdecl read_model_persistent_005d3720(PapyFile* file, PersistentObject* volatile* output) {
#endif
    PersistentArchiveFrame archive;
    archive.file = nullptr;
    archive.field_04 = 0;
    archive.field_05 = 0;
    archive.close_required = 0;
    archive.field_0a = 1;
    archive.field_0b = 1;
    for (auto& bucket : archive.buckets) bucket = 0;
    archive.field_400f = 0;
    archive.first_tree.field_00 = 0;
    archive.first_tree.left = nullptr;
    archive.first_tree.right = nullptr;
    archive.first_tree.field_04 = &archive.first_tree;
    archive.field_4023 = 0;
    nr2003::menus::initialize_node_base_0045b1f0(
        reinterpret_cast<nr2003::menus::ResourceNodeBase*>(&archive.second_tree));
    archive.second_tree.field_04 = &archive.second_tree;

    std::uint32_t result = 0;
    auto* current_file = *static_cast<PapyFile* const volatile*>(&file);
    auto* const reader = reinterpret_cast<Archive*>(&archive);
    if (reader->OpenArchive(current_file, Archive::read) == 1) {
        PersistentObject* volatile object = nullptr;
        const auto transferred = reader->transferPersistentObject(const_cast<PersistentObject**>(&object));
        if (static_cast<int>(transferred) == 1) {
            auto* loaded = object;
            if (loaded != nullptr) {
                auto* current_output = *static_cast<PersistentObject* volatile* const volatile*>(&output);
                *current_output = loaded;
                result = 1;
            }
        }
    }
    std::uint8_t close_required;
    if (result == 0) {
        auto* current_output = *static_cast<PersistentObject* volatile* const volatile*>(&output);
        close_required = archive.close_required;
        *current_output = nullptr;
    } else {
        close_required = archive.close_required;
    }
    if (close_required) reader->CloseArchive();
    reinterpret_cast<ArchiveHashTable*>(const_cast<std::uint32_t*>(archive.buckets))->freeTable();
    auto* second_root = archive.second_tree.left;
    if (second_root != nullptr) {
        archive_tree::free_persistent_second_tree_00402b60(&archive.second_tree, nullptr, second_root);
    }
    auto* first_root = archive.first_tree.left;
    archive.second_tree.left = nullptr;
    archive.field_4023 = 0;
    if (first_root != nullptr) {
        archive_tree::free_persistent_first_tree_00402ad0(&archive.first_tree, nullptr, first_root);
    }
    return result;
}
}
