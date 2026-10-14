.386
.model flat
EXTERN ?crt_error_text_00700280@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_00700254@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_00700228@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_00700204@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_007001d8@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_007001a8@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_00700184@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_00700158@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_00700120@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_007000f8@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_007000c0@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_00700088@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_00700060@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_00700050@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_00700040@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_00700030@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_00758d60@core@nr2003@@3QBDB:BYTE
EXTERN ?crt_error_text_00700020@core@nr2003@@3QBDB:BYTE
.data
PUBLIC _crt_error_table_0075da88
PUBLIC ?crt_old_small_header_0075db18@core@nr2003@@3UCrtOldSmallHeader@12@A
_crt_error_table_0075da88 LABEL BYTE
    DD 2, OFFSET ?crt_error_text_00700280@core@nr2003@@3QBDB
    DD 8, OFFSET ?crt_error_text_00700254@core@nr2003@@3QBDB
    DD 9, OFFSET ?crt_error_text_00700228@core@nr2003@@3QBDB
    DD 10, OFFSET ?crt_error_text_00700204@core@nr2003@@3QBDB
    DD 16, OFFSET ?crt_error_text_007001d8@core@nr2003@@3QBDB
    DD 17, OFFSET ?crt_error_text_007001a8@core@nr2003@@3QBDB
    DD 18, OFFSET ?crt_error_text_00700184@core@nr2003@@3QBDB
    DD 19, OFFSET ?crt_error_text_00700158@core@nr2003@@3QBDB
    DD 24, OFFSET ?crt_error_text_00700120@core@nr2003@@3QBDB
    DD 25, OFFSET ?crt_error_text_007000f8@core@nr2003@@3QBDB
    DD 26, OFFSET ?crt_error_text_007000c0@core@nr2003@@3QBDB
    DD 27, OFFSET ?crt_error_text_00700088@core@nr2003@@3QBDB
    DD 28, OFFSET ?crt_error_text_00700060@core@nr2003@@3QBDB
    DD 120, OFFSET ?crt_error_text_00700050@core@nr2003@@3QBDB
    DD 121, OFFSET ?crt_error_text_00700040@core@nr2003@@3QBDB
    DD 122, OFFSET ?crt_error_text_00700030@core@nr2003@@3QBDB
    DD 252, OFFSET ?crt_error_text_00758d60@core@nr2003@@3QBDB
    DD 255, OFFSET ?crt_error_text_00700020@core@nr2003@@3QBDB
?crt_old_small_header_0075db18@core@nr2003@@3UCrtOldSmallHeader@12@A LABEL BYTE
    DD OFFSET ?crt_old_small_header_0075db18@core@nr2003@@3UCrtOldSmallHeader@12@A, OFFSET ?crt_old_small_header_0075db18@core@nr2003@@3UCrtOldSmallHeader@12@A
    DD OFFSET ?crt_old_small_header_0075db18@core@nr2003@@3UCrtOldSmallHeader@12@A + 018h, OFFSET ?crt_old_small_header_0075db18@core@nr2003@@3UCrtOldSmallHeader@12@A + 018h
    DD 0FFFFFFFFh, 0FFFFFFFFh
    DD 0F0h, 0F1h
    DD 2046 DUP (0)
    DD 2 DUP (0)
END
