#include "recording_grid_internal.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using namespace grid_detail;
using nr::physics::track_constant_006ea4b0;

// NR2003.exe 00543AC0, 132 bytes. Compare the extended sample before the binary64 reload.
double __thiscall RecordedGridView::earliest_time_00543ac0(std::int32_t*, std::uint32_t) {
    const std::uint32_t missing[2]{0, 0xbff00000u};
    auto* incoming = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* original = this;
    word(pointer(incoming[0])) = 0xffffffffu;
    const auto last = original->last_row_00543d50();
    const std::uint32_t maximum[2]{maximum_low, maximum_high};
    Extended best;
    __asm { fld qword ptr maximum
        fstp tbyte ptr best }
    for (std::int32_t row = 0; row <= last; ++row) {
        const auto column = incoming[1];
        double stored;
        std::uint32_t selected = 0;
        __asm {
            fld tbyte ptr best
            push column
            push row
            mov ecx, original
            call RecordedGridView::cell_time_00543880
            fcom qword ptr [track_constant_006ea4b0]
            fst qword ptr stored
            fnstsw ax
            test ax, 04100h
            jnz discard_sample
            fcomp st(1)
            fnstsw ax
            test ah, 5
            jp keep_minimum
            fstp st(0)
            fld qword ptr stored
            mov selected, 1
            jmp keep_minimum
        discard_sample:
            fstp st(0)
        keep_minimum:
            fstp tbyte ptr best
        }
        if (selected != 0) {
            word(pointer(incoming[0])) = static_cast<std::uint32_t>(row);
        }
    }
    const auto status = grid_detail::compare(best, maximum);
    if (last < 0 || (status & 0x0500u) != 0x0100u) {
        __asm { fld qword ptr missing }
    } else {
        __asm { fld tbyte ptr best }
    }
}
// NR2003.exe 00543BE0, 78 bytes. The second incoming word is the native scratch output home.
double __thiscall RecordedGridView::gap_to_earliest_00543be0(std::uint32_t row, std::uint32_t) {
    const std::uint32_t missing[2]{0, 0xbff00000u};
    auto* incoming = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* original = this;
    const auto column = incoming[1];
    double stored;
    std::uint16_t status;
    __asm {
        push column
        push row
        mov ecx, original
        call RecordedGridView::cell_time_00543880
        fst qword ptr stored
        fcomp qword ptr [track_constant_006ea4b0]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100u) == 0x0100u || (status & 0x4100u) == 0x4000u) {
        __asm { fld qword ptr missing }
    } else {
        auto* output = const_cast<std::uint32_t*>(incoming + 1);
        __asm { push column
            push output
            mov ecx, original
            call RecordedGridView::earliest_time_00543ac0
            fsubr qword ptr stored }
    }
}
// NR2003.exe 005443A0/005443B0/00544410/00544430/00544450, 4/4/24/19/4 bytes.
std::int32_t __thiscall RecordedGridView::cached_last_row_005443a0() { return word(this, 0x1c); }
std::int32_t __thiscall RecordedGridView::cached_row_count_005443b0() { return word(this, 0x18); }
// Main 00544410..00544427. Keep both late output-home reads before the double load.
__declspec(noinline) double __thiscall RecordedGridView::cached_best_overall_00544410(std::int32_t*, std::int32_t*) {
    using Word = std::uint32_t;
    auto* incoming = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word object = reinterpret_cast<Word>(this);
    const Word row = incoming[0];
    const Word row_value = *reinterpret_cast<const volatile Word*>(object + 0x2Cu);
    *reinterpret_cast<volatile Word*>(row) = row_value;
    const Word column = incoming[1];
    const Word column_value = *reinterpret_cast<const volatile Word*>(object + 0x28u);
    *reinterpret_cast<volatile Word*>(column) = column_value;
    return *reinterpret_cast<const volatile double*>(object + 0x30u);
}
void __thiscall RecordedGridView::cached_column_leader_00544430(std::int32_t* output, std::uint32_t column) {
    const auto base = word(this, 0x14);
    const auto value = word(pointer(base + column * 4u));
    word(output) = value;
}
std::uint32_t __thiscall RecordedGridView::cached_field38_00544450() { return word(this, 0x38); }
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
