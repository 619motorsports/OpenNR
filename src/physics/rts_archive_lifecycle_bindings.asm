.386
.model flat
EXTERN ?open_file_10001bc0@RtsArchiveLifecycle@physics@nr@@QAEIPAXI@Z:PROC
EXTERN ?close_10001cb0@RtsArchiveLifecycle@physics@nr@@QAEIXZ:PROC
EXTERN ?free_table_100022f0@RtsArchiveHashView@physics@nr@@QAEXXZ:PROC
EXTERN ?release_persistent_10001ad0@physics@nr@@YA_NPAX@Z:PROC
.data
PUBLIC __imp_?OpenArchive@Archive@@QAE?AW4success@@PAVPapyFile@@W4DiskDirection@1@@Z
__imp_?OpenArchive@Archive@@QAE?AW4success@@PAVPapyFile@@W4DiskDirection@1@@Z DD OFFSET ?open_file_10001bc0@RtsArchiveLifecycle@physics@nr@@QAEIPAXI@Z
PUBLIC __imp_?CloseArchive@Archive@@QAE?AW4success@@XZ
__imp_?CloseArchive@Archive@@QAE?AW4success@@XZ DD OFFSET ?close_10001cb0@RtsArchiveLifecycle@physics@nr@@QAEIXZ
PUBLIC __imp_?freeTable@ArchiveHashTable@@QAEXXZ
__imp_?freeTable@ArchiveHashTable@@QAEXXZ DD OFFSET ?free_table_100022f0@RtsArchiveHashView@physics@nr@@QAEXXZ
PUBLIC __imp_?release@PersistentObject@@SA_NPAV1@@Z
__imp_?release@PersistentObject@@SA_NPAV1@@Z DD OFFSET ?release_persistent_10001ad0@physics@nr@@YA_NPAX@Z
END
