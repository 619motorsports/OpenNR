.386
.model flat
EXTERN ?crt_seh_handler_006ca5d0@core@nr2003@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@1@Z:PROC
EXTERN ?crt_seh_guard_006c8058@core@nr2003@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@PAPAX@Z:PROC
.safeseh ?crt_seh_handler_006ca5d0@core@nr2003@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@1@Z
.safeseh ?crt_seh_guard_006c8058@core@nr2003@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@PAPAX@Z
.code
PUBLIC _crt_seh_safe_handlers
_crt_seh_safe_handlers LABEL BYTE
END
