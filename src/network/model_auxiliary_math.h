#pragma once
#include <cstdint>

namespace nr2003::network {
void __cdecl rebuild_auxiliary_motion_005f5f10(void*);
void __cdecl copy_auxiliary_frame_005f6070(void*, const void*);
void __cdecl auxiliary_quaternion_delta_005f7150(void*, const void*, const void*);
void __cdecl normalize_auxiliary_quaternion_005f6ff0(void*);

// Snapshots hold position at +0, orientation at +0x7c and velocity at
// +0x0c/+0x8c. The transform reuses its fourth cdecl home for scratch.
std::uint32_t __cdecl transform_auxiliary_snapshot_005f5c10(void*, float, const void*, const void*);
std::uint32_t __cdecl transform_auxiliary_snapshot_005f5720(void*, float, const void*, const void*);
void* __cdecl interpolate_auxiliary_orientation_005f72f0(void*, float, const void*, const void*);
void* __cdecl interpolate_auxiliary_orientation_005f6e00(void*, float, const void*, const void*);

#if defined(NR2003_EXTENDED_X87)
namespace auxiliary_fp {
template<class T>
struct [[gnu::packed, gnu::may_alias]] Field { T value; };

template<class T>
volatile Field<T>* field(const volatile void* base, unsigned offset = 0) {
    return reinterpret_cast<volatile Field<T>*>(reinterpret_cast<std::uintptr_t>(base) + offset);
}

inline long double read_float(const volatile void* base, unsigned offset = 0) {
    return field<float>(base, offset)->value;
}

inline void store_float(volatile void* base, unsigned offset, long double value) {
    field<float>(base, offset)->value = static_cast<float>(value);
}

// A separate FLD would raise denormal even when the memory operation sees a NaN.
inline long double multiply_float(long double value, const volatile void* base, unsigned offset = 0) {
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(field<float>(base, offset)->value));
    return value;
}

inline long double add_float(long double value, const volatile void* base, unsigned offset = 0) {
    __asm__ volatile("fadds %1" : "+t"(value) : "m"(field<float>(base, offset)->value));
    return value;
}

inline long double subtract_float(long double value, const volatile void* base, unsigned offset = 0) {
    __asm__ volatile("fsubs %1" : "+t"(value) : "m"(field<float>(base, offset)->value));
    return value;
}

inline long double subtract_from_float(long double value, const volatile void* base, unsigned offset = 0) {
    __asm__ volatile("fsubrs %1" : "+t"(value) : "m"(field<float>(base, offset)->value));
    return value;
}
}
#endif
}
