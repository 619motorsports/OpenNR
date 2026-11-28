#include "rts_archive_transfer_data.h"
#include "rts_archive_hash_insert.h"
#include "rts_persistent_archive_lifecycle.h"
#include "rts_persistent_transfer.h"

namespace nr::physics {

// The labels keep the original COFF import names for archive callers.
extern "C" {
decltype(&rts_archive_transfer_bytes_10001e20) archive_transfer_bytes
    __asm__("__imp_?transferBytes@Archive@@QAE?AW4success@@PAXI@Z") = rts_archive_transfer_bytes_10001e20;
decltype(&rts_archive_transfer_string_10001e60) archive_transfer_string
    __asm__("__imp_?transferString@Archive@@QAE?AW4success@@PAPAD@Z") = rts_archive_transfer_string_10001e60;
decltype(&rts_archive_transfer_pointer_10001ea0) archive_transfer_pointer
    __asm__("__imp_?transferPointer@Archive@@QAE?AW4success@@PAPAXI@Z") = rts_archive_transfer_pointer_10001ea0;
decltype(&rts_archive_transfer_pointer_only_10001f50) archive_transfer_pointer_only
    __asm__("__imp_?transferPointerButNotData@Archive@@QAE?AW4success@@PAPAXI@Z") =
        rts_archive_transfer_pointer_only_10001f50;
decltype(&rts_archive_transfer_persistent_10002000) archive_transfer_persistent
    __asm__("__imp_?transferPersistentObject@Archive@@QAE?AW4success@@PAPAVPersistentObject@@@Z") =
        rts_archive_transfer_persistent_10002000;
decltype(&RtsArchiveLifecycle::open_file_10001bc0) archive_open_file
    __asm__("__imp_?OpenArchive@Archive@@QAE?AW4success@@PAVPapyFile@@W4DiskDirection@1@@Z") =
        &RtsArchiveLifecycle::open_file_10001bc0;
decltype(&RtsArchiveLifecycle::open_name_10001b60) archive_open_name
    __asm__("__imp_?OpenArchive@Archive@@QAE?AW4success@@PBDW4DiskDirection@1@@Z") =
        &RtsArchiveLifecycle::open_name_10001b60;
decltype(&RtsArchiveLifecycle::close_10001cb0) archive_close
    __asm__("__imp_?CloseArchive@Archive@@QAE?AW4success@@XZ") = &RtsArchiveLifecycle::close_10001cb0;
decltype(&RtsArchiveHashView::free_table_100022f0) archive_free_table
    __asm__("__imp_?freeTable@ArchiveHashTable@@QAEXXZ") = &RtsArchiveHashView::free_table_100022f0;
decltype(&release_persistent_10001ad0) persistent_release
    __asm__("__imp_?release@PersistentObject@@SA_NPAV1@@Z") = release_persistent_10001ad0;
}

static_assert(sizeof(archive_open_file) == 4 && sizeof(archive_close) == 4 && sizeof(archive_free_table) == 4);
} // namespace nr::physics
