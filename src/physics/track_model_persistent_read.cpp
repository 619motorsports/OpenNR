#include "persistent_archive.h"
#include "runtime/rts.h"
#include "menus/resource_manager.h"
#include "graphics/ogl_archive_close.h"
#include "graphics/ogl_archive_free_table.h"

extern "C" __declspec(dllimport) success __fastcall persistent_archive_open_import(
    void*, void*, PapyFile*, std::uint32_t);
#pragma comment(linker, "/alternatename:__imp_@persistent_archive_open_import@16=__imp_?OpenArchive@Archive@@QAE?AW4success@@PAVPapyFile@@W4DiskDirection@1@@Z")

namespace nr::physics {
std::uint32_t __cdecl read_model_persistent_005d3720(
    PapyFile* file, PersistentObject* volatile* output) {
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
    if (static_cast<int>(::persistent_archive_open_import(&archive, nullptr, current_file, 0)) == 1) {
        PersistentObject* volatile object = nullptr;
        const auto transferred = reinterpret_cast<Archive*>(&archive)->transferPersistentObject(
            const_cast<PersistentObject**>(&object));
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
    if (close_required != 0) ::ogl_archive_close_import(&archive);
    ::ogl_archive_free_table_import(const_cast<std::uint32_t*>(archive.buckets));
    auto* second_root = archive.second_tree.left;
    if (second_root != nullptr) {
        free_persistent_second_tree_00402b60(&archive.second_tree, nullptr, second_root);
    }
    auto* first_root = archive.first_tree.left;
    archive.second_tree.left = nullptr;
    archive.field_4023 = 0;
    if (first_root != nullptr) {
        free_persistent_first_tree_00402ad0(&archive.first_tree, nullptr, first_root);
    }
    return result;
}
}
