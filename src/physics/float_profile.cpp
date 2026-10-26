#include "coefficient_loader.h"
#include "float_profile_format.h"
#include "core/car_resources.h"

#include <cstring>
#include <intrin.h>

namespace nr::physics {

using nr2003::core::SeriesProfileValue;
using nr2003::core::scan_006c4ac9;
using nr2003::core::format_006c4f81;

PhysicsFloatProfile::PhysicsFloatProfile() { construct_004ffac0(); }

void __thiscall PhysicsFloatProfile::construct_004ffac0() {
    auto* bytes = reinterpret_cast<std::uint8_t*>(this);
    std::memset(bytes + 8, 0, 12);
    bytes[0x1C] = 0;
    bytes[0x1D] = 0;
    std::memset(bytes + 0x1E, 0, 4);
    base.table = float_profile_table_006ed6e8;
}

PhysicsFloatProfile* __thiscall PhysicsFloatProfile::delete_00422ff0(std::uint8_t flags) {
    PhysicsFloatProfile* self = this;
    base.destroy_005cfcd2();
    if ((flags & 1) != 0 && self != nullptr) {
        nr2003::core::memory_free_005cfccc(self);
    }
    return self;
}

// Main 00402980, 59 bytes. Capture output only after the genuine base initializer.
#pragma runtime_checks("", off)
#pragma float_control(except,on,push)
#pragma optimize("gt",on)
__declspec(noinline) std::uint32_t __thiscall PhysicsFloatProfile::initialize_00402980(
    std::int32_t,const char*,const char*,const char*,float*,std::int32_t,std::int32_t) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<const volatile U*>(_AddressOfReturnAddress())+1;
    const U second=home[6];
    const U description=home[3];
    const U first=home[5];
    const U key=home[2];
    const U section=home[1];
    const U file=home[0];
    base.initialize_005cfcc6(static_cast<std::int32_t>(file),reinterpret_cast<const char*>(section),
        reinterpret_cast<const char*>(key),reinterpret_cast<const char*>(description),
        static_cast<std::int32_t>(first),static_cast<std::int32_t>(second));
    const U output=home[4];
    const U address=reinterpret_cast<U>(this);
    *reinterpret_cast<volatile U*>(address+0x22u)=output;
    // Exact promotion forces the native x87 load and signaling-NaN quieting.
    const volatile double value=*reinterpret_cast<const volatile float*>(output);
    *reinterpret_cast<volatile float*>(address+0x26u)=static_cast<float>(value);
    *reinterpret_cast<volatile float*>(address+0x2au)=static_cast<float>(value);
    return output;
}
#pragma optimize("",on)
#pragma float_control(pop)
#pragma runtime_checks("",restore)

void __thiscall PhysicsFloatProfile::reset_default_004029c0() {
    std::memcpy(&default_value, destination, sizeof(default_value));
}

// Main 004029D0, 54 bytes. Read the raw parsed byte after scan and fallback writes.
#pragma runtime_checks("", off)
__declspec(noinline) std::uint32_t __thiscall PhysicsFloatProfile::set_value_004029d0(char*,bool) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<const volatile U*>(_AddressOfReturnAddress())+1;
    const U input=home[0];
    const U self=reinterpret_cast<U>(this);
    const U output=*reinterpret_cast<const volatile U*>(self+0x22u);
    const U scanned=static_cast<U>(scan_006c4ac9(reinterpret_cast<const char*>(input),
        float_profile_format_0071e864,reinterpret_cast<float*>(output)));
    if(scanned!=1u) {
        const U fallback=*reinterpret_cast<const volatile U*>(self+0x26u);
        *reinterpret_cast<volatile U*>(output)=fallback;
    }
    const auto parsed=*reinterpret_cast<const volatile std::uint8_t*>(home+1);
    if(parsed) {
        const U value=*reinterpret_cast<const volatile U*>(output);
        *reinterpret_cast<volatile U*>(self+0x2au)=value;
    }
    return(scanned&0xffffff00u)|parsed;
}
#pragma runtime_checks("", restore)

void __thiscall PhysicsFloatProfile::restore_default_00402a10() {
    std::memcpy(destination, &default_value, sizeof(default_value));
}

bool __thiscall PhysicsFloatProfile::equals_default_00402a20() {
    bool result;
    __asm {
        mov ecx, this
        mov eax, [ecx + 022h]
        fld dword ptr [eax]
        fcomp dword ptr [ecx + 026h]
        fnstsw ax
        test ah, 044h
        setnp result
    }
    return result;
}

// Main 00402A40/70/A0, complete formatting bodies. Keep public argument read order.
#pragma runtime_checks("", off)
#pragma float_control(except,on,push)
#pragma optimize("gt",on)
__declspec(noinline) const char* __thiscall PhysicsFloatProfile::value_string_00402a40(char*,std::uint32_t) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<const volatile U*>(_AddressOfReturnAddress())+1;
    if(home[1]<20u) return nullptr;
    const U self=reinterpret_cast<U>(this);
    const U input=*reinterpret_cast<const volatile U*>(self+0x22u);
    const U output=home[0];
    const volatile double value=*reinterpret_cast<const volatile float*>(input);
    format_006c4f81(reinterpret_cast<char*>(output),float_profile_format_0071e864,value);
    return reinterpret_cast<const char*>(output);
}

__declspec(noinline) const char* __thiscall PhysicsFloatProfile::default_string_00402a70(char*,std::uint32_t) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<const volatile U*>(_AddressOfReturnAddress())+1;
    if(home[1]<20u) return nullptr;
    const U self=reinterpret_cast<U>(this);
    const volatile double value=*reinterpret_cast<const volatile float*>(self+0x26u);
    const U output=home[0];
    format_006c4f81(reinterpret_cast<char*>(output),float_profile_format_0071e864,value);
    return reinterpret_cast<const char*>(output);
}

__declspec(noinline) const char* __thiscall PhysicsFloatProfile::parsed_string_00402aa0(char*,std::uint32_t) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<const volatile U*>(_AddressOfReturnAddress())+1;
    if(home[1]<20u) return nullptr;
    const U self=reinterpret_cast<U>(this);
    const volatile double value=*reinterpret_cast<const volatile float*>(self+0x2au);
    const U output=home[0];
    format_006c4f81(reinterpret_cast<char*>(output),float_profile_format_0071e864,value);
    return reinterpret_cast<const char*>(output);
}

#pragma optimize("",on)
#pragma float_control(pop)
#pragma runtime_checks("",restore)

}
