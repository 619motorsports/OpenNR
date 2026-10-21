.686
.model flat
option casemap:none

; Exact readonly file tables. Native padding is excluded.
EXTERN ?close_10006d60@RtsRawFileOpaque@physics@nr@@QAEIXZ:PROC
EXTERN ?position_10006fc0@RtsRawFileOpaque@physics@nr@@QAEIXZ:PROC
EXTERN ?read_10007110@RtsRawFileOpaque@physics@nr@@QAEIPAIPAXI@Z:PROC
EXTERN ?read_exact_10007180@RtsRawFileOpaque@physics@nr@@QAEIPAXI@Z:PROC
EXTERN ?seek_current_100071d0@RtsRawFileOpaque@physics@nr@@QAEII@Z:PROC
EXTERN ?seek_end_10007210@RtsRawFileOpaque@physics@nr@@QAEII@Z:PROC
EXTERN ?seek_start_10007250@RtsRawFileOpaque@physics@nr@@QAEII@Z:PROC
EXTERN ?size_10007290@RtsRawFileOpaque@physics@nr@@QAEIXZ:PROC
EXTERN ?write_exact_10007300@RtsRawFileOpaque@physics@nr@@QAEIPBXI@Z:PROC
EXTERN ?buffered_position_10007390@RtsRawFileOpaque@physics@nr@@QAEIXZ:PROC
EXTERN ?read_buffered_10007530@RtsRawFileOpaque@physics@nr@@QAEIPAIPAXI@Z:PROC
EXTERN ?read_buffered_exact_10007660@RtsRawFileOpaque@physics@nr@@QAEIPAXI@Z:PROC
EXTERN ?seek_buffered_current_100077b0@RtsRawFileOpaque@physics@nr@@QAEII@Z:PROC
EXTERN ?seek_buffered_end_10007810@RtsRawFileOpaque@physics@nr@@QAEII@Z:PROC
EXTERN ?seek_buffered_start_10007850@RtsRawFileOpaque@physics@nr@@QAEII@Z:PROC
EXTERN ?reject_buffered_write_10007890@RtsRawFileOpaque@physics@nr@@QAEIPBXI@Z:PROC
EXTERN ?name_10007aa0@RtsRawFileOpaque@physics@nr@@QAEPBDXZ:PROC
EXTERN ?set_name_10007ab0@RtsRawFileOpaque@physics@nr@@QAEXPBDI@Z:PROC
EXTERN ?suffix_10007ae0@RtsRawFileOpaque@physics@nr@@QAEPBDXZ:PROC
EXTERN ?delete_buffered_10007af0@RtsRawFileOpaque@physics@nr@@QAEPAU123@I@Z:PROC
EXTERN ?delete_base_10007b20@RtsRawFileOpaque@physics@nr@@QAEPAU123@I@Z:PROC
EXTERN ?delete_stream_10007b40@RtsRawFileOpaque@physics@nr@@QAEPAU123@I@Z:PROC
EXTERN ?close_10008690@RtsArchiveFileOpaque@physics@nr@@QAEIXZ:PROC
EXTERN ?position_10008700@RtsArchiveFileOpaque@physics@nr@@QAEIXZ:PROC
EXTERN ?read_at_most_10008ad0@RtsArchiveFileOpaque@physics@nr@@QAEIPAIPAXI@Z:PROC
EXTERN ?read_exact_10008bc0@RtsArchiveFileOpaque@physics@nr@@QAEIPAXI@Z:PROC
EXTERN ?seek_current_10008d20@RtsArchiveFileOpaque@physics@nr@@QAEII@Z:PROC
EXTERN ?seek_end_10008d60@RtsArchiveFileOpaque@physics@nr@@QAEII@Z:PROC
EXTERN ?seek_start_10008d90@RtsArchiveFileOpaque@physics@nr@@QAEII@Z:PROC
EXTERN ?reject_write_10008dc0@RtsArchiveFileOpaque@physics@nr@@QAEIPBXI@Z:PROC
EXTERN ?size_10008dd0@RtsArchiveFileOpaque@physics@nr@@QAEIXZ:PROC
EXTERN ?delete_1000a4e0@RtsArchiveFileOpaque@physics@nr@@QAEPAXI@Z:PROC
EXTERN _rts_profile_purecall_10016732:PROC

.const
ALIGN 4
; RTS 10025250..10025283.
PUBLIC ?rts_file_raw_table_10025250@physics@nr@@3QBIB
?rts_file_raw_table_10025250@physics@nr@@3QBIB LABEL DWORD
    DD OFFSET ?delete_buffered_10007af0@RtsRawFileOpaque@physics@nr@@QAEPAU123@I@Z
    DD OFFSET ?close_10006d60@RtsRawFileOpaque@physics@nr@@QAEIXZ
    DD OFFSET ?read_buffered_exact_10007660@RtsRawFileOpaque@physics@nr@@QAEIPAXI@Z
    DD OFFSET ?read_buffered_10007530@RtsRawFileOpaque@physics@nr@@QAEIPAIPAXI@Z
    DD OFFSET ?reject_buffered_write_10007890@RtsRawFileOpaque@physics@nr@@QAEIPBXI@Z
    DD OFFSET ?seek_buffered_start_10007850@RtsRawFileOpaque@physics@nr@@QAEII@Z
    DD OFFSET ?seek_buffered_end_10007810@RtsRawFileOpaque@physics@nr@@QAEII@Z
    DD OFFSET ?seek_buffered_current_100077b0@RtsRawFileOpaque@physics@nr@@QAEII@Z
    DD OFFSET ?buffered_position_10007390@RtsRawFileOpaque@physics@nr@@QAEIXZ
    DD OFFSET ?size_10007290@RtsRawFileOpaque@physics@nr@@QAEIXZ
    DD OFFSET ?name_10007aa0@RtsRawFileOpaque@physics@nr@@QAEPBDXZ
    DD OFFSET ?set_name_10007ab0@RtsRawFileOpaque@physics@nr@@QAEXPBDI@Z
    DD OFFSET ?suffix_10007ae0@RtsRawFileOpaque@physics@nr@@QAEPBDXZ
; RTS 10025284..100252B7.
PUBLIC ?rts_file_stream_table_10025284@physics@nr@@3QBIB
?rts_file_stream_table_10025284@physics@nr@@3QBIB LABEL DWORD
    DD OFFSET ?delete_stream_10007b40@RtsRawFileOpaque@physics@nr@@QAEPAU123@I@Z
    DD OFFSET ?close_10006d60@RtsRawFileOpaque@physics@nr@@QAEIXZ
    DD OFFSET ?read_exact_10007180@RtsRawFileOpaque@physics@nr@@QAEIPAXI@Z
    DD OFFSET ?read_10007110@RtsRawFileOpaque@physics@nr@@QAEIPAIPAXI@Z
    DD OFFSET ?write_exact_10007300@RtsRawFileOpaque@physics@nr@@QAEIPBXI@Z
    DD OFFSET ?seek_start_10007250@RtsRawFileOpaque@physics@nr@@QAEII@Z
    DD OFFSET ?seek_end_10007210@RtsRawFileOpaque@physics@nr@@QAEII@Z
    DD OFFSET ?seek_current_100071d0@RtsRawFileOpaque@physics@nr@@QAEII@Z
    DD OFFSET ?position_10006fc0@RtsRawFileOpaque@physics@nr@@QAEIXZ
    DD OFFSET ?size_10007290@RtsRawFileOpaque@physics@nr@@QAEIXZ
    DD OFFSET ?name_10007aa0@RtsRawFileOpaque@physics@nr@@QAEPBDXZ
    DD OFFSET ?set_name_10007ab0@RtsRawFileOpaque@physics@nr@@QAEXPBDI@Z
    DD OFFSET ?suffix_10007ae0@RtsRawFileOpaque@physics@nr@@QAEPBDXZ
; RTS 100252B8..100252EB.
PUBLIC ?rts_file_base_table_100252b8@physics@nr@@3QBIB
?rts_file_base_table_100252b8@physics@nr@@3QBIB LABEL DWORD
    DD OFFSET ?delete_base_10007b20@RtsRawFileOpaque@physics@nr@@QAEPAU123@I@Z
    DD OFFSET _rts_profile_purecall_10016732
    DD OFFSET _rts_profile_purecall_10016732
    DD OFFSET _rts_profile_purecall_10016732
    DD OFFSET _rts_profile_purecall_10016732
    DD OFFSET _rts_profile_purecall_10016732
    DD OFFSET _rts_profile_purecall_10016732
    DD OFFSET _rts_profile_purecall_10016732
    DD OFFSET _rts_profile_purecall_10016732
    DD OFFSET _rts_profile_purecall_10016732
    DD OFFSET ?name_10007aa0@RtsRawFileOpaque@physics@nr@@QAEPBDXZ
    DD OFFSET ?set_name_10007ab0@RtsRawFileOpaque@physics@nr@@QAEXPBDI@Z
    DD OFFSET ?suffix_10007ae0@RtsRawFileOpaque@physics@nr@@QAEPBDXZ
; RTS 100252EC..1002531F.
PUBLIC ?rts_file_archive_table_100252ec@physics@nr@@3QBIB
?rts_file_archive_table_100252ec@physics@nr@@3QBIB LABEL DWORD
    DD OFFSET ?delete_1000a4e0@RtsArchiveFileOpaque@physics@nr@@QAEPAXI@Z
    DD OFFSET ?close_10008690@RtsArchiveFileOpaque@physics@nr@@QAEIXZ
    DD OFFSET ?read_exact_10008bc0@RtsArchiveFileOpaque@physics@nr@@QAEIPAXI@Z
    DD OFFSET ?read_at_most_10008ad0@RtsArchiveFileOpaque@physics@nr@@QAEIPAIPAXI@Z
    DD OFFSET ?reject_write_10008dc0@RtsArchiveFileOpaque@physics@nr@@QAEIPBXI@Z
    DD OFFSET ?seek_start_10008d90@RtsArchiveFileOpaque@physics@nr@@QAEII@Z
    DD OFFSET ?seek_end_10008d60@RtsArchiveFileOpaque@physics@nr@@QAEII@Z
    DD OFFSET ?seek_current_10008d20@RtsArchiveFileOpaque@physics@nr@@QAEII@Z
    DD OFFSET ?position_10008700@RtsArchiveFileOpaque@physics@nr@@QAEIXZ
    DD OFFSET ?size_10008dd0@RtsArchiveFileOpaque@physics@nr@@QAEIXZ
    DD OFFSET ?name_10007aa0@RtsRawFileOpaque@physics@nr@@QAEPBDXZ
    DD OFFSET ?set_name_10007ab0@RtsRawFileOpaque@physics@nr@@QAEXPBDI@Z
    DD OFFSET ?suffix_10007ae0@RtsRawFileOpaque@physics@nr@@QAEPBDXZ
END
