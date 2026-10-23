.686
.model flat
option casemap:none
EXTERN ?transfer_005bfca0@SessionResultSnapshot@network@nr2003@@QAEIPAVArchive@@@Z:PROC
EXTERN ?class_name_005c1490@SessionResultSnapshot@network@nr2003@@QAEPBDXZ:PROC
EXTERN ?delete_005c14a0@SessionResultSnapshot@network@nr2003@@QAEPAXI@Z:PROC
.const
ALIGN 4
PUBLIC ?snapshot_table_006f7690@network@nr2003@@3QBIB
?snapshot_table_006f7690@network@nr2003@@3QBIB LABEL DWORD
    DD ?transfer_005bfca0@SessionResultSnapshot@network@nr2003@@QAEIPAVArchive@@@Z
    DD ?class_name_005c1490@SessionResultSnapshot@network@nr2003@@QAEPBDXZ
    DD ?delete_005c14a0@SessionResultSnapshot@network@nr2003@@QAEPAXI@Z
.data
PUBLIC ?snapshot_class_name_00752ff4@network@nr2003@@3PADA
?snapshot_class_name_00752ff4@network@nr2003@@3PADA LABEL BYTE
    DB "SVRaceControlDescriptor",0
END
