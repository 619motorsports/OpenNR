.386
.model flat
EXTERN ?rts_profile_seh_handler_1001e730@physics@nr@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@1@Z:PROC
EXTERN ?rts_profile_seh_guard_1001e658@physics@nr@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@PAPAX@Z:PROC
.safeseh ?rts_profile_seh_handler_1001e730@physics@nr@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@1@Z
.safeseh ?rts_profile_seh_guard_1001e658@physics@nr@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@PAPAX@Z
.code
PUBLIC _rts_profile_seh_safe_handlers
_rts_profile_seh_safe_handlers LABEL BYTE
END
