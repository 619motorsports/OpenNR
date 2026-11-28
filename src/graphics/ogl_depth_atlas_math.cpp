#include "ogl_depth_atlas.h"

namespace nr::graphics {
namespace {
struct MathFunction {
    std::uint32_t code;
    const char* name;
};
static_assert(sizeof(MathFunction) == 8);

MathFunction ogl_depth_atlas_view_10072bb8[] = {
    {20, "exp"},
    {29, "pow"},
    {26, "log"},
    {27, "log10"},
    {31, "sinh"},
    {19, "cosh"},
    {33, "tanh"},
    {14, "asin"},
    {13, "acos"},
    {15, "atan"},
    {16, "atan2"},
    {5, "sqrt"},
    {30, "sin"},
    {18, "cos"},
    {32, "tan"},
    {12, "ceil"},
    {11, "floor"},
    {21, "fabs"},
    {28, "modf"},
    {25, "ldexp"},
    {17, "_cabs"},
    {24, "_hypot"},
    {22, "fmod"},
    {23, "frexp"},
    {34, "_y0"},
    {35, "_y1"},
    {36, "_yn"},
};
static_assert(sizeof(ogl_depth_atlas_view_10072bb8) == 27 * 8);

std::uint32_t ogl_depth_atlas_view_10072788 = 0x173f;
} // namespace

// rend_ogl.dll 1005DA26. Return the first matching name.
const char* __cdecl lookup_ogl_math_function_1005da26(std::uint32_t code) {
    for (const volatile MathFunction& function : ogl_depth_atlas_view_10072bb8)
        if (function.code == code) return function.name;
    return nullptr;
}
// rend_ogl.dll 1005DA4B, 45 bytes.
std::uint32_t __cdecl map_ogl_math_error_1005da4b(std::uint32_t flags) {
    if (flags & 0x20) return 5;
    if (flags & 8) return 1;
    if (flags & 4) return 2;
    if (flags & 1) return 3;
    return (flags & 2) << 1;
}
// BEGIN SELECTED NATIVE FRAMES
// rend_ogl.dll 1005A15A, 207 bytes. Saved control-word and native exceptional x87 exits retain their exact frame.
// rend_ogl.dll 1005D3C0, 84 bytes. The error path publishes native public double homes to the actual handler chain.

// rend_ogl.dll 1005D414, 152 bytes. Native error record aliases, pending x87 result and control-word restoration are observable.

// rend_ogl.dll 1005D976, 136 bytes. The native error record address and its double/public-word layout cross the actual dispatcher.

// END SELECTED NATIVE FRAMES
}

#include "ogl_depth_atlas.h"

namespace nr::graphics {
namespace {
using FloorWord=std::uint32_t;

// Keep the original overlapping home+6 read between the initial load and store.
__declspec(noinline) FloorWord floor_prepare_input(const FloorWord* homes,FloorWord* prepared) {
    FloorWord masked;
    __asm {
        mov ecx,homes
        mov edx,prepared
        fld qword ptr [ecx]
        mov eax,dword ptr [ecx+6]
        and ax,7FF0h
        fstp qword ptr [edx]
        mov masked,eax
    }
    return masked;
}

// Pass the prepared double without another floating-point load or store.
__declspec(noinline) std::int32_t floor_classify(const FloorWord* prepared) {
    std::int32_t kind;
    __asm {
        mov eax,prepared
        push dword ptr [eax+4]
        push dword ptr [eax]
        call ogl_pow_special_type_1005dab3
        add esp,8
        mov kind,eax
    }
    return kind;
}

__declspec(noinline) FloorWord floor_round_compare(const FloorWord* homes,const FloorWord* prepared,
    FloorWord* rounded,FloorWord masked) {
    FloorWord status;
    __asm {
        mov eax,prepared
        push dword ptr [eax+4]
        push dword ptr [eax]
        mov eax,masked
        call ogl_pow_round_1005da78
        mov ecx,rounded
        fstp qword ptr [ecx]
        fld qword ptr [ecx]
        mov edx,homes
        fcomp qword ptr [edx]
        add esp,8
        fnstsw ax
        mov status,eax
    }
    return status;
}

// Finishers return native EAX as an integer and deliberately leave ST0 live.
__declspec(noinline) FloorWord floor_restore_load(FloorWord saved,const FloorWord* value) {
    FloorWord result_words[2];
    const auto native_eax=static_cast<FloorWord>(ogl_pow_control_1005dbeb(saved,0xFFFF));
    __asm {
        mov ecx,value
        mov eax,dword ptr [ecx]
        mov result_words,eax
        mov eax,dword ptr [ecx+4]
        mov result_words[4],eax
        fld qword ptr [result_words]
    }
    return native_eax;
}

__declspec(noinline) FloorWord floor_report(const FloorWord* homes,FloorWord saved) {
    FloorWord native_eax;
    __asm {
        mov eax,homes
        fld qword ptr [eax]
        push saved
        sub esp,8
        fstp qword ptr [esp]
        push 11
        call report_ogl_atlas_math_error_1005d3c0
        add esp,16
        mov native_eax,eax
    }
    return native_eax;
}

__declspec(noinline) FloorWord floor_dispatch_rounded(const FloorWord* homes,const FloorWord* rounded,FloorWord saved) {
    FloorWord native_eax;
    __asm {
        mov eax,rounded
        fld qword ptr [eax]
        push saved
        sub esp,8
        fstp qword ptr [esp]
        mov eax,homes
        fld qword ptr [eax]
        sub esp,8
        fstp qword ptr [esp]
        push 11
        push 16
        call dispatch_ogl_atlas_math_error_1005d414
        add esp,28
        mov native_eax,eax
    }
    return native_eax;
}

__declspec(noinline) FloorWord floor_dispatch_special(const FloorWord* homes,FloorWord saved) {
    FloorWord native_eax;
    __asm {
        mov eax,homes
        fld qword ptr [eax]
        fadd qword ptr [ogl_divide_threshold_10067400]
        push saved
        sub esp,8
        fstp qword ptr [esp]
        mov eax,homes
        fld qword ptr [eax]
        sub esp,8
        fstp qword ptr [esp]
        push 11
        push 8
        call dispatch_ogl_atlas_math_error_1005d414
        add esp,28
        mov native_eax,eax
    }
    return native_eax;
}

__declspec(noinline) FloorWord __fastcall floor_worker(const FloorWord* homes) {
    const auto requested = static_cast<const volatile FloorWord&>(ogl_depth_atlas_view_10072788);
    const auto saved=static_cast<FloorWord>(ogl_pow_control_1005dbeb(requested,0xFFFF));
    FloorWord prepared[2],rounded[2];
    const FloorWord masked=floor_prepare_input(homes,prepared);
    if((masked&0xFFFF)==0x7FF0) {
        const auto kind=floor_classify(prepared);
        if(kind==1||kind==2)return floor_restore_load(saved,homes);
        if(kind==3)return floor_report(homes,saved);
        return floor_dispatch_special(homes,saved);
    }
    const FloorWord comparison=floor_round_compare(homes,prepared,rounded,masked);
    // SAHF takes ZF from C3, including an unordered comparison.
    if((comparison&0x4000)||(saved&0x20))return floor_restore_load(saved,rounded);
    return floor_dispatch_rounded(homes,rounded,saved);
}
}

// 1005A15A..1005A229, 207 native bytes. Expose live ST0 and full EAX without a C++ double spill.
__declspec(naked) double __cdecl floor_ogl_atlas_value_1005a15a(double) {
    __asm {
        lea ecx,[esp+4]
        call floor_worker
        ret
    }
}
}

#include "ogl_depth_atlas.h"

namespace nr::graphics {
namespace {
using ErrorWord=std::uint32_t;

// Preserve result, zero second operand, then first operand conversion order.
__declspec(noinline) void error_convert_arguments(const ErrorWord* input,const ErrorWord* result,ErrorWord* packet) {
    __asm {
        mov ecx,result
        mov edx,packet
        fld qword ptr [ecx]
        fstp qword ptr [edx+24]
        fldz
        fstp qword ptr [edx+16]
        mov ecx,input
        fld qword ptr [ecx]
        fstp qword ptr [edx+8]
    }
}

// Raw by-value forwarding must not add another double conversion.
__declspec(noinline) ErrorWord error_call_build(const ErrorWord* packet) {
    ErrorWord native_eax;
    __asm {
        mov eax,packet
        push dword ptr [eax+32]
        push dword ptr [eax+28]
        push dword ptr [eax+24]
        push dword ptr [eax+20]
        push dword ptr [eax+16]
        push dword ptr [eax+12]
        push dword ptr [eax+8]
        push dword ptr [eax+4]
        push dword ptr [eax]
        call build_ogl_atlas_math_error_1005d976
        add esp,36
        mov native_eax,eax
    }
    return native_eax;
}

// The existing void declaration does not describe this provider's physical EAX.
__declspec(noinline) ErrorWord error_set_errno(ErrorWord kind) {
    ErrorWord native_eax;
    __asm {
        push kind
        call ogl_pow_set_errno_1005d9fe
        add esp,4
        mov native_eax,eax
    }
    return native_eax;
}

__declspec(noinline) ErrorWord error_load_result(const ErrorWord* value,ErrorWord native_eax) {
    __asm {
        mov ecx,value
        fld qword ptr [ecx]
    }
    return native_eax;
}

__declspec(noinline) ErrorWord __fastcall error_report_worker(volatile ErrorWord* homes) {
    if(ogl_pow_matherr_selector_100750a8==0) {
        ErrorWord packet[9];
        packet[8]=homes[3];
        error_convert_arguments(const_cast<const ErrorWord*>(homes+1),const_cast<const ErrorWord*>(homes+1),packet);
        packet[1]=homes[0];packet[0]=1;
        return error_call_build(packet);
    }
    *ogl_error_pointer_100626b5()=33;
    return floor_restore_load(homes[3],const_cast<const ErrorWord*>(homes+1));
}

__declspec(noinline) ErrorWord __fastcall error_dispatch_worker(volatile ErrorWord* homes) {
    const ErrorWord saved=homes[6];
    const ErrorWord flags=homes[0];
    auto* result=reinterpret_cast<double*>(const_cast<ErrorWord*>(homes+4));
    if(!ogl_pow_handle_masked_1005d75f(flags,result,saved)) {
        ErrorWord record[22];
        // Only Operand2Valid is consumed for the invalid operand. Reserved bits have no contract.
        record[14]=0;
        ogl_pow_raise_record_1005d4ac(record,const_cast<ErrorWord*>(homes+6),homes[0],homes[1],
            reinterpret_cast<const double*>(const_cast<const ErrorWord*>(homes+2)),result);
    }
    const ErrorWord kind=map_ogl_math_error_1005da4b(homes[0]);
    if(ogl_pow_matherr_selector_100750a8==0&&kind!=0) {
        ErrorWord packet[9];packet[8]=homes[6];
        error_convert_arguments(const_cast<const ErrorWord*>(homes+2),const_cast<const ErrorWord*>(homes+4),packet);
        packet[1]=homes[1];packet[0]=kind;
        return error_call_build(packet);
    }
    error_set_errno(kind);
    return floor_restore_load(homes[6],const_cast<const ErrorWord*>(homes+4));
}

__declspec(noinline) ErrorWord __fastcall error_build_worker(volatile ErrorWord* homes) {
    const char* name = lookup_ogl_math_function_1005da26(homes[1]);
    if (name) {
        ErrorWord record[8];record[1]=reinterpret_cast<ErrorWord>(name);
        record[2]=homes[2];record[3]=homes[3];record[4]=homes[4];
        const ErrorWord kind=homes[0];
        const ErrorWord second_high=homes[5];
        const ErrorWord saved=homes[8];
        record[5]=second_high;record[0]=kind;record[6]=homes[6];record[7]=homes[7];
        ogl_pow_control_1005dbeb(saved,0xFFFF);
        ErrorWord native_eax=static_cast<ErrorWord>(ogl_pow_default_matherr_100626c7(record));
        if(!native_eax)native_eax=error_set_errno(kind);
        return error_load_result(record+6,native_eax);
    }
    ogl_pow_control_1005dbeb(homes[8],0xFFFF);
    const ErrorWord native_eax=error_set_errno(homes[0]);
    return error_load_result(const_cast<const ErrorWord*>(homes+6),native_eax);
}
}

// 1005D3C0/84B: capture genuine homes; preserve live ST0 and full EAX, RET0.
__declspec(naked) double __cdecl report_ogl_atlas_math_error_1005d3c0(std::uint32_t,double,std::uint32_t) {
    __asm {
        lea ecx,[esp+4]
        call error_report_worker
        ret
    }
}
// 1005D414/152B: actual masked/exception providers can change result and CW homes.
__declspec(naked) double __cdecl dispatch_ogl_atlas_math_error_1005d414(std::uint32_t,std::uint32_t,double,double,std::uint32_t) {
    __asm {
        lea ecx,[esp+4]
        call error_dispatch_worker
        ret
    }
}
// 1005D976/136B: the complete initialized 32-byte record crosses the actual handler.
__declspec(naked) double __cdecl build_ogl_atlas_math_error_1005d976(std::uint32_t,std::uint32_t,double,double,double,std::uint32_t) {
    __asm {
        lea ecx,[esp+4]
        call error_build_worker
        ret
    }
}
}
