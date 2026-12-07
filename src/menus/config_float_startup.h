#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::menus::config {

using CrtFloatRawTarget = void (__cdecl*)();
void __cdecl trap_config_float_0042998b();

// A native cell can hold either its typed provider or the common zero-argument trap.
// Calling the latter through a converted formatter pointer would be undefined in C++.
template<class Signature>
struct CrtFloatSlot;

template<class Result, class... Args>
struct CrtFloatSlot<Result (__cdecl*)(Args...)> {
    using Provider = Result (__cdecl*)(Args...);
    CrtFloatRawTarget target;

    void publish(Provider provider) volatile {
        target = reinterpret_cast<CrtFloatRawTarget>(provider);
    }

    // A null view denotes the trap, not an absent native cell.
    Provider provider() const volatile {
        const auto current = target;
        return current == trap_config_float_0042998b ? nullptr : reinterpret_cast<Provider>(current);
    }
};

template<class... Args>
struct CrtFloatSlot<void (__cdecl*)(Args...)> {
    using Provider = void (__cdecl*)(Args...);
    CrtFloatRawTarget target;

    void publish(Provider provider) volatile {
        target = reinterpret_cast<CrtFloatRawTarget>(provider);
    }

    void operator()(Args... args) const volatile {
        const auto current = target;
        if (current == trap_config_float_0042998b) current();
        else reinterpret_cast<Provider>(current)(args...);
    }
};

using CrtFloatFormatter = void (__cdecl*)(const void*, char*, std::int32_t, std::int32_t, std::int32_t);
using CrtFloatText = void (__cdecl*)(char*);
using CrtFloatAssign = void (__cdecl*)(std::int32_t, void*, const char*);
using CrtFloatSign = std::int32_t (__cdecl*)(const void*);

struct CrtFloatDispatch {
    CrtFloatSlot<CrtFloatFormatter> convert;
    CrtFloatSlot<CrtFloatText> trim;
    CrtFloatSlot<CrtFloatAssign> assign;
    CrtFloatSlot<CrtFloatText> decimal;
    CrtFloatSlot<CrtFloatSign> nonnegative;
    CrtFloatSlot<CrtFloatFormatter> convert_again;
};
NR_ASSERT_LAYOUT_32((sizeof(CrtFloatDispatch) == 24 && offsetof(CrtFloatDispatch, trim) == 4 &&
              offsetof(CrtFloatDispatch, assign) == 8 && offsetof(CrtFloatDispatch, decimal) == 12 &&
              offsetof(CrtFloatDispatch, nonnegative) == 16 && offsetof(CrtFloatDispatch, convert_again) == 20), "");

extern volatile CrtFloatDispatch crt_float_dispatch_004335f0;
extern std::uint32_t volatile crt_decimal_point_00433a4c;
extern std::int32_t volatile crt_fdiv_bug_00446cf0;
extern CrtFloatRawTarget volatile crt_optional_initializer_00433334;
extern CrtFloatRawTarget volatile crt_float_noop_00433338;
extern CrtFloatRawTarget volatile crt_float_noop_0043333c;

}
