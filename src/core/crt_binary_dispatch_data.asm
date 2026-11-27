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

END
