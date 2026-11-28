#include "ogl_texture_budget.h"
#include "ogl_first_context.h"

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {
namespace {
using Word = std::uint32_t;
using Bits = std::uint64_t;

template<class T> volatile T& config(unsigned offset) {
    return ogl_frame_field<T>(ogl_configuration_10079ed0, offset);
}

std::uint16_t compare_budget(long double value, const Bits& limit) {
    std::uint16_t status;
    __asm__ volatile("fcompl %2; fnstsw %%ax" : "=a"(status) : "t"(value), "m"(limit) : "st");
    return status;
}

Bits read_scale() {
    const auto low = ogl_budget_scale_10071008[0];
    const auto high = ogl_budget_scale_10071008[1];
    return low | (static_cast<Bits>(high) << 32);
}

Word truncate_budget(long double scaled) {
    Word low, high;
    __asm__ volatile("call *%2" : "=&a"(low), "=&d"(high)
                     : "r"(&truncate_ogl_x87_10059614), "t"(scaled) : "ecx", "cc", "memory", "st");
    return low;
}
}

// rend_ogl.dll 1001A420
void __fastcall set_ogl_texture_budget_1001a420(void*, void*, double ratio) {
    const auto status = compare_budget(ratio, ogl_budget_default_10066160) & 0x4400;
    const auto bits = __builtin_bit_cast(Bits, ratio);
    ogl_budget_scale_10071008[0] = static_cast<Word>(bits);
    config<volatile Word*>(0x40) = &config<Word>(0x44);
    ogl_budget_scale_10071008[1] = static_cast<Word>(bits >> 32);
    if (status != 0 && status != 0x4400) return;
    if ((compare_budget(ratio, ogl_budget_zero_10065720) & 0x0100) != 0) return;
    const auto upper = compare_budget(ratio, ogl_budget_one_10065728) & 0x4100;
    if (upper == 0 || upper == 0x4100) return;
    constexpr Word minimum = 0x800000;
    const auto total = config<Word>(0x44);
    if (total <= minimum) return;
    const auto scaled = truncate_budget(static_cast<long double>(total) * ratio);
    config<Word>(0x48) = scaled < minimum ? minimum : scaled;
    config<volatile Word*>(0x40) = &config<Word>(0x48);
}

// rend_ogl.dll 1001A4C0: unordered input survives both clamps.
double __fastcall get_ogl_texture_budget_1001a4c0(void*) {
    const auto upper = compare_budget(1.0L, read_scale()) & 0x0500;
    if (upper == 0x0100 || upper == 0x0400) return 1.0;
    const auto bits = read_scale();
    if ((compare_budget(0.0L, bits) & 0x4100) == 0) return 0.0;
    return __builtin_bit_cast(double, bits);
}

// rend_ogl.dll 1001A500
double __fastcall query_ogl_texture_budget_1001a500(void* renderer) {
    using Getter = double (__fastcall*)(void*);
    const auto target = ogl_frame_field<Getter>(ogl_frame_field<void*>(renderer, 0), 0xb4);
    [[clang::musttail]] return target(renderer);
}

// rend_ogl.dll 1001A510..1001A51A. Read the currently selected word.
std::uint32_t __fastcall get_ogl_texture_budget_kib_1001a510(void*) {
    return *config<volatile Word*>(0x40) >> 10;
}
}
