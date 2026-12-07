#include "../platform/ptr32.h"
#include "audio_backend_dispatch.h"
#include <intrin.h>

#pragma runtime_checks("",off)
#pragma optimize("",off)
namespace nr2003::menus {
namespace audio_transform_detail {
#pragma float_control(except,off,push)
#pragma float_control(precise,off)
#pragma optimize("gt",on)
// Separate reads preserve the native x87 operand order.
__declspec(noinline) void __cdecl dot(float* output,const volatile float* a0,const volatile float* b0,
    const volatile float* a1,const volatile float* b1,const volatile float* a2,const volatile float* b2) {
    const float x0=*a0;
    const float p0=x0*(*b0);
    const float x1=*a1;
    const float p1=x1*(*b1);
    const float sum=p0+p1;
    const float x2=*a2;
    *static_cast<volatile float*>(output)=sum+x2*(*b2);
}
#pragma float_control(pop)
#pragma optimize("",off)
}

// Main 005F6DC0 and Server 005F68D0 have identical 121-byte bodies.
// The alias path returns the first copied raw word.
__declspec(noinline) std::uint32_t __cdecl transform_listener_vector_005f6dc0(float*,const float*,const float*) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U input=home[2];
    const U output=home[0];
    const U matrix=home[1];
    float scratch[3];
    const U destination=output==input?nr::platform::ptr_to_u32(scratch):output;
    auto* target=reinterpret_cast<float*>(destination);
    auto* m=reinterpret_cast<const volatile float*>(matrix);
    auto* v=reinterpret_cast<const volatile float*>(input);
    audio_transform_detail::dot(target,m+6,v+2,m+3,v+1,m,v);
    audio_transform_detail::dot(target+1,m+1,v,m+7,v+2,m+4,v+1);
    audio_transform_detail::dot(target+2,m+2,v,m+8,v+2,m+5,v+1);
    if(destination!=output) {
        const U first=*reinterpret_cast<volatile U*>(destination);
        *reinterpret_cast<volatile U*>(output)=first;
        *reinterpret_cast<volatile U*>(output+4u)=*reinterpret_cast<volatile U*>(destination+4u);
        *reinterpret_cast<volatile U*>(output+8u)=*reinterpret_cast<volatile U*>(destination+8u);
        return first;
    }
    return input;
}
}
#pragma optimize("",on)
#pragma runtime_checks("",restore)
