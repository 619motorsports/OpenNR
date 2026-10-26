#include "audio_tick.h"
#include <intrin.h>

#pragma runtime_checks("",off)
#pragma optimize("",off)
namespace nr2003::menus {
namespace {
#pragma float_control(except,off,push)
#pragma float_control(precise,off)
#pragma optimize("gt",on)
__declspec(noinline) void voice_in_place(float* output,const float* matrix,const float* input) {
    const auto* v=static_cast<const volatile float*>(input);
    const auto* m=static_cast<const volatile float*>(matrix);
    const float y0=m[4];
    const float yp0=y0*v[1];
    const float y1=m[3];
    const float yp1=y1*v[0];
    const float ys=yp0+yp1;
    const float y2=m[5];
    const float y=ys+y2*v[2];
    const float z0=m[7];
    const float zp0=z0*v[1];
    const float z1=m[6];
    const float zp1=z1*v[0];
    const float zs=zp0+zp1;
    const float z2=m[8];
    const float z=zs+z2*v[2];
    const float x0=m[1];
    const float xp0=x0*v[1];
    const float x1=m[2];
    const float xp1=x1*v[2];
    const float xs=xp0+xp1;
    const float x2=m[0];
    const float x=xs+x2*v[0];
    auto* target=static_cast<volatile float*>(output);
    target[0]=x;target[1]=y;target[2]=z;
}
#pragma float_control(pop)
#pragma optimize("",off)
}

// Main 005F6D20, 160 bytes. Exact aliasing keeps all results extended until the final stores.
__declspec(noinline) std::uint32_t __cdecl transform_audio_voice_vector_005f6d20(float*,const float*,const float*) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U output=home[0];
    const U input=home[2];
    const U matrix=home[1];
    auto* target=reinterpret_cast<float*>(output);
    auto* m=reinterpret_cast<const volatile float*>(matrix);
    auto* v=reinterpret_cast<const volatile float*>(input);
    if(output==input)voice_in_place(target,reinterpret_cast<const float*>(matrix),reinterpret_cast<const float*>(input));
    else {
        audio_transform_detail::dot(target,m+1,v+1,m+2,v+2,m,v);
        audio_transform_detail::dot(target+1,m+4,v+1,m+3,v,m+5,v+2);
        audio_transform_detail::dot(target+2,m+7,v+1,m+6,v,m+8,v+2);
    }
    return input;
}
}
#pragma optimize("",on)
#pragma runtime_checks("",restore)
