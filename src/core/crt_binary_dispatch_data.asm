.686p
.model flat
option casemap:none
EXTERN _crt_binary_remainder_006c5234:PROC
EXTERN _crt_binary_zero_006cdb54:PROC
EXTERN _crt_binary_nan_swap_006cdb8d:PROC
EXTERN _crt_binary_nan_pair_006cdbb7:PROC
EXTERN _crt_binary_indefinite_006cdbf6:PROC

.data

; Main 0075CBC0, 80 bytes.
PUBLIC _crt_binary_fmod_descriptor_0075cbc0
_crt_binary_fmod_descriptor_0075cbc0 LABEL BYTE
    DB 004h,066h,06dh,06fh,064h,000h,000h,000h,000h,000h,000h,000h,000h,002h,016h,000h
    DD _crt_binary_remainder_006c5234
    DD _crt_binary_indefinite_006cdbf6
    DD _crt_binary_nan_swap_006cdb8d + 2
    DD _crt_binary_indefinite_006cdbf6
    DD _crt_binary_zero_006cdb54
    DD _crt_binary_indefinite_006cdbf6
    DD _crt_binary_nan_swap_006cdb8d + 2
    DD _crt_binary_indefinite_006cdbf6
    DD _crt_binary_nan_swap_006cdb8d
    DD _crt_binary_nan_swap_006cdb8d
    DD _crt_binary_nan_pair_006cdbb7
    DD _crt_binary_nan_swap_006cdb8d
    DD _crt_binary_indefinite_006cdbf6
    DD _crt_binary_indefinite_006cdbf6
    DD _crt_binary_nan_swap_006cdb8d + 2
    DD _crt_binary_indefinite_006cdbf6

; Main 0075D5BC, 16 bytes.
PUBLIC _crt_binary_type_map_0075d5bc
_crt_binary_type_map_0075d5bc LABEL BYTE
    DB 008h,004h,008h,008h,008h,004h,008h,008h,000h,004h,00ch,008h,000h,004h,00ch,008h

; Main 0075D5EC, 16 bytes.
PUBLIC _crt_binary_pentium_mask_0075d5ec
_crt_binary_pentium_mask_0075d5ec LABEL BYTE
    DB 000h,001h,000h,000h,004h,000h,000h,007h,000h,000h,00ah,000h,000h,00dh,000h,000h

; Main 0075D5B4, 8 bytes.
PUBLIC _crt_binary_one_0075d5b4
_crt_binary_one_0075d5b4 LABEL BYTE
    DB 000h,000h,000h,000h,000h,000h,0f0h,03fh

; Main 0075D604, 8 bytes.
PUBLIC _crt_binary_pentium_scale_0075d604
_crt_binary_pentium_scale_0075d604 LABEL BYTE
    DB 000h,000h,000h,000h,000h,000h,0f0h,043h

; Main 0075D60C, 8 bytes.
PUBLIC _crt_binary_pentium_scale_0075d60c
_crt_binary_pentium_scale_0075d60c LABEL BYTE
    DB 000h,000h,000h,000h,000h,000h,0f0h,03bh

; Main 0075D61C, 8 bytes.
PUBLIC _crt_binary_pentium_scale_0075d61c
_crt_binary_pentium_scale_0075d61c LABEL BYTE
    DB 000h,000h,000h,000h,000h,000h,0e0h,03fh

; Main 0075D624, 10 bytes.
PUBLIC _crt_binary_pentium_extended_0075d624
_crt_binary_pentium_extended_0075d624 LABEL BYTE
    DB 000h,000h,000h,000h,000h,000h,0ffh,0ffh,0feh,07fh

.const

; Main 006FFF40, 8 bytes.
PUBLIC _crt_binary_post_scale_006fff40
_crt_binary_post_scale_006fff40 LABEL BYTE
    DB 0ffh,0ffh,0ffh,0ffh,0ffh,0ffh,0efh,07fh

; Main 006FFF48, 8 bytes.
PUBLIC _crt_binary_post_scale_006fff48
_crt_binary_post_scale_006fff48 LABEL BYTE
    DB 000h,000h,000h,000h,000h,000h,010h,000h

; Main 006FFF50, 8 bytes.
PUBLIC _crt_binary_post_scale_006fff50
_crt_binary_post_scale_006fff50 LABEL BYTE
    DB 000h,000h,000h,000h,000h,000h,098h,0c0h

; Main 006FFF58, 8 bytes.
PUBLIC _crt_binary_post_scale_006fff58
_crt_binary_post_scale_006fff58 LABEL BYTE
    DB 000h,000h,000h,000h,000h,000h,098h,040h

; Main 006FFF60, 8 bytes.
PUBLIC _crt_binary_post_scale_006fff60
_crt_binary_post_scale_006fff60 LABEL BYTE
    DB 000h,000h,000h,000h,000h,000h,0f0h,07fh

; Main 006FFF68, 8 bytes.
PUBLIC _crt_binary_post_scale_006fff68
_crt_binary_post_scale_006fff68 LABEL BYTE
    DB 000h,000h,000h,000h,000h,000h,000h,000h
END
