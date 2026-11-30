#include "session_model_lifetime.h"
#include "protected_integer_lifecycle_internal.h"

namespace nr2003::core {
using U=std::uint32_t;
using integer_lifecycle_detail::word;

// Main and Server 00433AE0. Retain the native store order when outputs overlap.
void __cdecl initialize_session_model_bounds_00433ae0(
    U* lower_x,U* upper_x,U* lower_y,U* upper_y,U* lower_z,U* upper_z,const void* rows,std::int32_t count) {
    // Outputs can overwrite the incoming argument words.
    struct Capture {U* lower_x;U* upper_x;U* lower_y;U* upper_y;U* lower_z;U* upper_z;const void* rows;std::int32_t count;};
    volatile Capture saved={lower_x,upper_x,lower_y,upper_y,lower_z,upper_z,rows,count};
    word(saved.lower_y)=0x60ad78ec;
    word(saved.lower_x)=0x60ad78ec;
    word(saved.lower_z)=0x60ad78ec;
    word(saved.upper_x)=0xe0ad78ec;
    word(saved.upper_y)=0xe0ad78ec;
    word(saved.upper_z)=0xe0ad78ec;
    expand_session_model_bounds_004339c0(saved.lower_x,saved.upper_x,saved.lower_y,saved.upper_y,saved.lower_z,saved.upper_z,saved.rows,saved.count);
}

// Main and Server 004339C0. Preserve public scratch words and x87 rounding.
__declspec(noinline) void __cdecl expand_session_model_bounds_004339c0(
    U*,U*,U*,U*,U*,U*,const void*,std::int32_t) {
    volatile U* homes;
    __asm {lea eax,[ebp+8]
        mov homes,eax}
    const std::int32_t count=static_cast<std::int32_t>(homes[7]);
    if(count<=0)return;
    U* volatile lower_z=reinterpret_cast<U*>(homes[4]);
    U* volatile upper_x=reinterpret_cast<U*>(homes[1]);
    U* volatile lower_x=reinterpret_cast<U*>(homes[0]);
    U* volatile lower_y=reinterpret_cast<U*>(homes[2]);
    U low_x=word(lower_x),low_y=word(lower_y);
    homes[7]=low_x;
    U low_z=word(lower_z);homes[0]=low_y;
    U high_x=word(upper_x);homes[2]=low_z;
    U* high_y_pointer=reinterpret_cast<U*>(homes[3]);homes[4]=high_x;
    U high_y=word(high_y_pointer);
    U* high_z_pointer=reinterpret_cast<U*>(homes[5]);homes[1]=high_y;
    const void* rows=reinterpret_cast<void*>(homes[6]);

    // Compare extended results before their float stores; keep the native unordered tests.
    __asm {
        mov edi,homes
        mov ecx,rows
        add ecx,0ch
        mov edx,count
        mov eax,high_z_pointer
        fld dword ptr [eax]
    next_bound_row:
        fld dword ptr [ecx-0ch]
        fsub dword ptr [ecx]
        fcom dword ptr [edi+1ch]
        fnstsw ax
        test ah,5
        jp keep_lower_x
        fstp dword ptr [edi+1ch]
        jmp lower_x_done
    keep_lower_x:
        fstp st(0)
    lower_x_done:
        fld dword ptr [ecx-8]
        fsub dword ptr [ecx]
        fcom dword ptr [edi]
        fnstsw ax
        test ah,5
        jp keep_lower_y
        fstp dword ptr [edi]
        jmp lower_y_done
    keep_lower_y:
        fstp st(0)
    lower_y_done:
        fld dword ptr [ecx-4]
        fsub dword ptr [ecx]
        fcom dword ptr [edi+8]
        fnstsw ax
        test ah,5
        jp keep_lower_z
        fstp dword ptr [edi+8]
        jmp lower_z_done
    keep_lower_z:
        fstp st(0)
    lower_z_done:
        fld dword ptr [ecx-0ch]
        fadd dword ptr [ecx]
        fcom dword ptr [edi+10h]
        fnstsw ax
        and eax,4100h
        jne keep_upper_x
        fstp dword ptr [edi+10h]
        jmp upper_x_done
    keep_upper_x:
        fstp st(0)
    upper_x_done:
        fld dword ptr [ecx-8]
        fadd dword ptr [ecx]
        fcom dword ptr [edi+4]
        fnstsw ax
        and eax,4100h
        jne keep_upper_y
        fstp dword ptr [edi+4]
        jmp upper_y_done
    keep_upper_y:
        fstp st(0)
    upper_y_done:
        fld dword ptr [ecx-4]
        fadd dword ptr [ecx]
        fst dword ptr [edi+18h]
        fcomp st(1)
        fnstsw ax
        and eax,4100h
        jne keep_upper_z
        fstp st(0)
        fld dword ptr [edi+18h]
    keep_upper_z:
        add ecx,14h
        dec edx
        jne next_bound_row
    }
    low_x=homes[7];low_y=homes[0];low_z=homes[2];
    word(lower_x)=low_x;high_x=homes[4];
    word(lower_y)=low_y;high_y=homes[1];
    word(lower_z)=low_z;
    high_y_pointer=reinterpret_cast<U*>(homes[3]);
    word(upper_x)=high_x;
    high_z_pointer=reinterpret_cast<U*>(homes[5]);
    __asm {mov eax,high_z_pointer
        fstp dword ptr [eax]}
    word(high_y_pointer)=high_y;
}
}
