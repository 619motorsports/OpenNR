#include "rts_profile_locale.h"

namespace nr::physics {

// rts.dll 0x100180e0, complete original body.
__declspec(naked) std::int32_t __cdecl rts_compare_profile_names_100180e0(const char*, const char*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH EDI
        PUSH ESI
        PUSH EBX
        MOV ESI,dword ptr [EBP + 0xc]
        MOV EDI,dword ptr [EBP + 0x8]
        LEA EAX,[rts_profile_locale_ids_10058c1c]
        CMP dword ptr [EAX + 0x8],0x0
        JNZ L10018133
        MOV AL,0xff
        MOV EDI,EDI
    L100180fc:
        OR AL,AL
        JZ L1001812e
        MOV AL,byte ptr [ESI]
        INC ESI
        MOV AH,byte ptr [EDI]
        INC EDI
        _emit 0x38 // CMP AH,AL, original byte form.
        _emit 0xc4
        JZ L100180fc
        SUB AL,0x41
        CMP AL,0x1a
        SBB CL,CL
        AND CL,0x20
        ADD AL,CL
        ADD AL,0x41
        _emit 0x86 // XCHG AL,AH, original byte form.
        _emit 0xe0
        SUB AL,0x41
        CMP AL,0x1a
        SBB CL,CL
        AND CL,0x20
        ADD AL,CL
        ADD AL,0x41
        _emit 0x38 // CMP AL,AH, original byte form.
        _emit 0xe0
        JZ L100180fc
        SBB AL,AL
        SBB AL,0xff
    L1001812e:
        MOVSX EAX,AL
        JMP L100181ab
    L10018133:
        LOCK INC dword ptr [rts_profile_locale_readers_10059254]
        CMP dword ptr [rts_profile_locale_writers_10059250],0x0
        JG L10018147
        PUSH 0x0
        JMP L1001815c
    L10018147:
        LOCK DEC dword ptr [rts_profile_locale_readers_10059254]
        PUSH 0x13
        CALL rts_profile_lock_1001a7ec
        MOV dword ptr [ESP],0x1
    L1001815c:
        MOV EAX,0xff
        XOR EBX,EBX
        NOP
    L10018164:
        OR AL,AL
        JZ L1001818f
        MOV AL,byte ptr [ESI]
        INC ESI
        MOV BL,byte ptr [EDI]
        INC EDI
        _emit 0x38 // CMP AL,BL, original byte form.
        _emit 0xd8
        JZ L10018164
        PUSH EAX
        PUSH EBX
        CALL rts_profile_tolower_100179d7
        MOV EBX,EAX
        ADD ESP,0x4
        CALL rts_profile_tolower_100179d7
        ADD ESP,0x4
        _emit 0x38 // CMP BL,AL, original byte form.
        _emit 0xc3
        JZ L10018164
        SBB EAX,EAX
        SBB EAX,-0x1
    L1001818f:
        MOV EBX,EAX
        POP EAX
        OR EAX,EAX
        JNZ L1001819f
        LOCK DEC dword ptr [rts_profile_locale_readers_10059254]
        JMP L100181a9
    L1001819f:
        PUSH 0x13
        CALL rts_profile_unlock_1001a84d
        ADD ESP,0x4
    L100181a9:
        MOV EAX,EBX
    L100181ab:
        POP EBX
        POP ESI
        POP EDI
        LEAVE
        RET
    }
}

}

