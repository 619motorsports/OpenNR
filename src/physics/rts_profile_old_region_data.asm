.386
.model flat
option casemap:none

.data
ALIGN 4
PUBLIC _rts_profile_old_region_1002cf20
_rts_profile_old_region_1002cf20 LABEL DWORD
    DD OFFSET _rts_profile_old_region_1002cf20
    DD OFFSET _rts_profile_old_region_1002cf20
    DD OFFSET _rts_profile_old_region_1002cf20 + 18h
    DD OFFSET _rts_profile_old_region_1002cf20 + 18h
    DD -1, -1, 0F0h, 0F1h
    DD 2048 DUP(0)
PUBLIC _rts_profile_old_current_1002ef40
_rts_profile_old_current_1002ef40 LABEL DWORD
    DD OFFSET _rts_profile_old_region_1002cf20
END
