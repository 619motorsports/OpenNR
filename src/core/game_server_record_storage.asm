.686p
.model flat
option casemap:none
.data?
ALIGN 8
; Main00BE1018: 44 records of 1004 loader-zero bytes.
PUBLIC ?game_server_record_storage_00be1018@core@nr2003@@3PAEA
PUBLIC ?game_server_record_state_00be11a3@core@nr2003@@3PAEA
PUBLIC ?game_server_records_00be11a7@core@nr2003@@3PAEA
?game_server_record_storage_00be1018@core@nr2003@@3PAEA LABEL BYTE
 DB 18Bh DUP(?)
?game_server_record_state_00be11a3@core@nr2003@@3PAEA LABEL BYTE
 DB 4 DUP(?)
?game_server_records_00be11a7@core@nr2003@@3PAEA LABEL BYTE
 DB 0AB01h DUP(?)
END

