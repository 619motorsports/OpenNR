.386
.model flat
EXTERN @rts_archive_transfer_bytes_10001e20@16:PROC
EXTERN @rts_archive_transfer_string_10001e60@12:PROC
EXTERN @rts_archive_transfer_pointer_10001ea0@16:PROC
EXTERN @rts_archive_transfer_persistent_10002000@12:PROC
.data
PUBLIC __imp_?transferBytes@Archive@@QAE?AW4success@@PAXI@Z
__imp_?transferBytes@Archive@@QAE?AW4success@@PAXI@Z DD OFFSET @rts_archive_transfer_bytes_10001e20@16
PUBLIC __imp_?transferString@Archive@@QAE?AW4success@@PAPAD@Z
__imp_?transferString@Archive@@QAE?AW4success@@PAPAD@Z DD OFFSET @rts_archive_transfer_string_10001e60@12
PUBLIC __imp_?transferPointer@Archive@@QAE?AW4success@@PAPAXI@Z
__imp_?transferPointer@Archive@@QAE?AW4success@@PAPAXI@Z DD OFFSET @rts_archive_transfer_pointer_10001ea0@16
PUBLIC __imp_?transferPersistentObject@Archive@@QAE?AW4success@@PAPAVPersistentObject@@@Z
__imp_?transferPersistentObject@Archive@@QAE?AW4success@@PAPAVPersistentObject@@@Z DD OFFSET @rts_archive_transfer_persistent_10002000@12
END
