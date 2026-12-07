#include "../platform/msvc_alias.h"
#include "runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

namespace nr::graphics {

void __cdecl pure_call_10085c1c();
extern const void* const dxg_compiled_root_table_10097670[2];
extern const void* const dxg_abstract_archive_table_10097730[2];
extern const void* const inner_base_1009795c[1];

namespace dxg_clock {
using Table = const void* const*;
using Word = std::uint32_t;

struct Reference {
    Table volatile table;
    volatile Word count;
};

struct Rate {
    Table volatile table;
    volatile Word first;
    volatile Word second;
};

struct Clock {
    Reference root;
    Table volatile secondary;
    volatile Word type;
    volatile Word fields[6];
    volatile std::uint8_t flag;
    std::byte padding[3];
    Reference inner;
    Rate rate;
};

NR_ASSERT_LAYOUT_32((sizeof(Clock) == 0x40 && offsetof(Clock, secondary) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(Clock, flag) == 0x28 && offsetof(Clock, inner) == 0x2c), "");
NR_ASSERT_LAYOUT_32((offsetof(Clock, rate) == 0x34 && sizeof(float) == sizeof(Word)), "");
} // namespace dxg_clock

namespace {
using dxg_clock::Clock;
using dxg_clock::Rate;
using dxg_clock::Reference;
using dxg_clock::Word;

extern const void* const rate_10097d80[2];
extern const void* const inner_10097d88[1];
extern const void* const secondary_10097d8c[2];

// 1001D4E0. Restore the inner base table even without a free.
void* __fastcall delete_inner_1001d4e0(Reference* object, void*, Word flags) {
    object->table = inner_base_1009795c;
    if (flags & 1u) ::_memFree(object);
    return object;
}

// 10028140 and 100286A0. The inner receiver is 0x2C past the allocation.
void* __fastcall delete_clock_10028140(Clock* clock, void*, Word flags) {
    clock->secondary = secondary_10097d8c;
    clock->inner.table = inner_10097d88;
    clock->rate.table = rate_10097d80;
    clock->inner.table = inner_base_1009795c;
    clock->root.table = dxg_compiled_root_table_10097670;
    if (flags & 1u) ::_memFree(clock);
    return clock;
}
void* __fastcall delete_clock_inner_100286a0(Reference* inner, void*, Word flags) {
    auto* clock = reinterpret_cast<Clock*>(reinterpret_cast<std::uintptr_t>(inner) - offsetof(Clock, inner));
    return delete_clock_10028140(clock, nullptr, flags);
}

// 100073D0 and 10007400. Only AL carries the release result.
bool __cdecl release_100073d0(Reference* object) {
    if (!object) return true;
    const auto count = object->count - 1u;
    object->count = count;
    if (count != 0 && count < 0x80000000u) return false;
    using Delete = void* (__thiscall*)(Reference*, Word);
    reinterpret_cast<Delete>(const_cast<void*>(object->table[1]))(object, 1);
    return true;
}
void __fastcall retain_10007400(Reference* object) { object->count = object->count + 1u; }

Reference* root_from_secondary(void* receiver) {
    return reinterpret_cast<Reference*>(reinterpret_cast<std::uintptr_t>(receiver) - offsetof(Clock, secondary));
}
void __fastcall retain_secondary_1004a690(void* receiver) { retain_10007400(root_from_secondary(receiver)); }
bool __fastcall release_secondary_1004a6a0(void* receiver) { return release_100073d0(root_from_secondary(receiver)); }

void __fastcall set_rate_10028110(Rate* rate, void*, Word word) { rate->first = word; }
void __fastcall set_rate_10028120(Rate* rate, void*, Word word) { rate->second = word; }
const char* __fastcall clock_type_10028130(void*) { return "CompiledStateVariable"; }
void* __fastcall identity_10019f10(void* receiver) { return receiver; }

// The native default methods ignore arguments or return a fixed AL value.
void __fastcall ignore_10027a00(void*) {}
void __fastcall ignore_10027a10(void*, void*, Word) {}
void __fastcall ignore_10033440(void*, void*, Word, Word) {}
void __fastcall ignore_1001d570(void*, void*, Word, Word, Word) {}
bool __fastcall false_10005eb0(void*) { return false; }
bool __fastcall true_10005ef0(void*) { return true; }

const void* const rate_base_10097de0[2]{
    reinterpret_cast<const void*>(pure_call_10085c1c), reinterpret_cast<const void*>(pure_call_10085c1c),
};
const void* const rate_10097d80[2]{
    reinterpret_cast<const void*>(set_rate_10028110), reinterpret_cast<const void*>(set_rate_10028120),
};
const void* const inner_10097d88[1]{reinterpret_cast<const void*>(delete_clock_inner_100286a0)};
const void* const secondary_10097d8c[2]{
    reinterpret_cast<const void*>(retain_secondary_1004a690), reinterpret_cast<const void*>(release_secondary_1004a6a0),
};
const void* const clock_10097d98[18]{
    reinterpret_cast<const void*>(clock_type_10028130), reinterpret_cast<const void*>(delete_clock_10028140),
    reinterpret_cast<const void*>(identity_10019f10), reinterpret_cast<const void*>(ignore_10027a00),
    reinterpret_cast<const void*>(ignore_10027a00), reinterpret_cast<const void*>(false_10005eb0),
    reinterpret_cast<const void*>(ignore_10027a00), reinterpret_cast<const void*>(ignore_10027a00),
    reinterpret_cast<const void*>(ignore_10027a00), reinterpret_cast<const void*>(ignore_10027a10),
    reinterpret_cast<const void*>(true_10005ef0), reinterpret_cast<const void*>(ignore_1001d570),
    reinterpret_cast<const void*>(ignore_1001d570), reinterpret_cast<const void*>(ignore_10033440),
    reinterpret_cast<const void*>(ignore_10027a00), reinterpret_cast<const void*>(ignore_10027a00),
    reinterpret_cast<const void*>(true_10005ef0), reinterpret_cast<const void*>(ignore_10027a00),
};

// 10026D4B and 10027058 initialize the same state object.
template<bool ClockStartup>
Clock* allocate_state_variable(void** home) {
    if (::_memAlloc(home, sizeof(Clock)) == 0 || !*home) return nullptr;
    auto* clock = ::new (*home) Clock;
    clock->root.count = 1;
    if constexpr (ClockStartup) clock->root.table = dxg_compiled_root_table_10097670;
    clock->secondary = dxg_abstract_archive_table_10097730;
    clock->type = 0;
    for (auto& field : clock->fields) field = 0;
    clock->flag = 0;
    clock->inner.count = 1;
    clock->inner.table = inner_base_1009795c;
    clock->rate.table = rate_base_10097de0;
    clock->rate.first = 0;
    clock->rate.second = 0;
    clock->root.table = clock_10097d98;
    clock->secondary = secondary_10097d8c;
    clock->inner.table = inner_10097d88;
    clock->rate.table = rate_10097d80;
    return clock;
}

void set_scaled_rate(Clock* clock, Word word, float scale) {
    float input;
    std::memcpy(&input, &word, sizeof(input));
    const long double product = static_cast<long double>(input) * scale;
    auto* rate = &clock->rate;
    using Method = void (__thiscall*)(Rate*, float);
    const auto method = reinterpret_cast<Method>(const_cast<void*>(rate->table[0]));
    method(rate, static_cast<float>(product));
}
} // namespace
const void* const inner_base_1009795c[1]{reinterpret_cast<const void*>(delete_inner_1001d4e0)};

dxg_clock::Clock* __cdecl allocate_dxg_state_variable_10027058(void** home) {
    return allocate_state_variable<false>(home);
}

Clock* volatile dxg_hour_100b6aa4;
Clock* volatile dxg_minute_100b6aa8;
Clock* volatile dxg_second_100b6aac;

// 10026F40. Only the first two clock updates use floating-point operations.
void __cdecl set_dxg_clock_rate_10026f40(volatile Word word) {
    auto* const hour = dxg_hour_100b6aa4;
    set_scaled_rate(hour, word, 0x1.234568p-12f);
    auto* const minute = dxg_minute_100b6aa8;
    set_scaled_rate(minute, word, 0x1.111112p-6f);
    auto* rate = &dxg_second_100b6aac->rate;
    using Method = void (__thiscall*)(Rate*, Word);
    reinterpret_cast<Method>(const_cast<void*>(rate->table[0]))(rate, word);
}

// 10026D40. Reuse one output cell and leave successful partial allocations in place.
std::int32_t __cdecl begin_dxg_pools_10026d40() {
    void* home;
    dxg_hour_100b6aa4 = allocate_state_variable<true>(&home);
    dxg_minute_100b6aa8 = allocate_state_variable<true>(&home);
    auto* const second = allocate_state_variable<true>(&home);
    auto* const hour = dxg_hour_100b6aa4;
    dxg_second_100b6aac = second;
    if (!hour || !dxg_minute_100b6aa8 || !second) return 0;
    set_dxg_clock_rate_10026f40(0);
    return 1;
}

// 10026EE0. Clear the owners only after all three release calls.
void __cdecl end_dxg_pools_10026ee0() {
    if (auto* hour = dxg_hour_100b6aa4) release_100073d0(&hour->root);
    if (auto* minute = dxg_minute_100b6aa8) release_100073d0(&minute->root);
    if (auto* second = dxg_second_100b6aac) release_100073d0(&second->root);
    dxg_hour_100b6aa4 = nullptr;
    dxg_minute_100b6aa8 = nullptr;
    dxg_second_100b6aac = nullptr;
}

} // namespace nr::graphics
