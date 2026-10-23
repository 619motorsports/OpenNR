.686
.model flat
option casemap:none
EXTERN __imp_?release@PersistentObject@@SA_NPAV1@@Z:DWORD
EXTERN __imp_?transferBytes@Archive@@QAE?AW4success@@PAXI@Z:DWORD
.code
PUBLIC ?snapshot_release_jump_005cff12@network@nr2003@@YA_NPAVPersistentObject@@@Z
?snapshot_release_jump_005cff12@network@nr2003@@YA_NPAVPersistentObject@@@Z LABEL NEAR
    jmp DWORD PTR __imp_?release@PersistentObject@@SA_NPAV1@@Z
PUBLIC ?transfer_bytes_005cff5a@SnapshotArchiveView@network@nr2003@@QAEIPAXI@Z
?transfer_bytes_005cff5a@SnapshotArchiveView@network@nr2003@@QAEIPAXI@Z LABEL NEAR
    jmp DWORD PTR __imp_?transferBytes@Archive@@QAE?AW4success@@PAXI@Z
END
