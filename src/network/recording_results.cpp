#include "recording_results.h"
#include "recording_grid_internal.h"
#include "physics/model_wear.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
namespace result_detail {
struct Pair { std::uint32_t low, high; };
static_assert(sizeof(Pair) == 8);
std::uint16_t compare(const void* left, const void* right) {
    std::uint16_t status;
    __asm {
        mov eax, left
        mov ecx, right
        fld qword ptr [eax]
        fcomp qword ptr [ecx]
        fnstsw ax
        mov status, ax
    }
    return status;
}
bool less(std::uint16_t status) { return (status & 0x0500u) == 0x0100u; }
bool equal(std::uint16_t status) { return (status & 0x4400u) == 0x4000u; }
}
// NR2003.exe 00594060, 97 bytes. Read later fields after the native public-word alias stores.
void __cdecl write_recorded_result_00594060(void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    using namespace grid_detail;
    volatile std::uint32_t* incoming;
    __asm { lea eax, [ebp + 8]
        mov incoming, eax }
    auto* output = pointer(incoming[0]);
    const auto identity = static_cast<std::uint8_t>(incoming[1]);
    const auto state = static_cast<std::uint8_t>(incoming[2]);
    const auto first = incoming[5];
    recording_byte(address(output) + 9u) = identity;
    const auto packed = word(output, 4);
    recording_byte(address(output) + 8u) = state;
    const auto changed_first = ((packed ^ first) & 0x3ffu) ^ packed;
    const auto third = incoming[7] & 0x3fu;
    const auto second = incoming[6] << 10u;
    const auto changed_second = ((second ^ changed_first) & 0xffc00u) ^ changed_first;
    std::uint32_t fourth;
    __asm {
        mov eax, incoming
        mov edx, output
        fld qword ptr [eax + 0ch]
        mov ecx, [eax + 020h]
        mov fourth, ecx
        fstp dword ptr [edx]
    }
    word(output, 4) = (changed_second & 0xfffffu) ^ (third << 20u) ^ ((fourth << 26u) & 0xfc000000u);
}
// NR2003.exe 00594100, 76 bytes.
void __cdecl mirror_recorded_result_00594100(void* results) {
    using namespace grid_detail;
    auto* original = results;
    const auto packed = word(original, 4);
    const auto fourth = packed >> 26u;
    const auto third = (packed >> 20u) & 0x3fu;
    const auto second = (packed >> 10u) & 0x3ffu;
    const auto first = packed & 0x3ffu;
    result_detail::Pair time;
    std::uint32_t state, identity;
    __asm {
        mov ecx, original
        lea edx, time
        fld dword ptr [ecx]
        movzx eax, byte ptr [ecx + 8]
        mov state, eax
        fstp qword ptr [edx]
        movzx eax, byte ptr [ecx + 9]
        mov identity, eax
    }
    write_recorded_result_00594060(add(original, 0x1e0), identity, state,
        time.low, time.high, first, second, third, fourth);
}
// NR2003.exe 00594150, 487 bytes. Modes outside zero and one retain unspecified native private-array contents.
void __cdecl rank_recorded_best_00594150(void* volatile results, RecordedGridView*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t) {
    using namespace grid_detail;
    using namespace result_detail;
    auto* incoming = reinterpret_cast<volatile std::uint32_t*>(&results);
    const Pair maximum{maximum_low, maximum_high};
    const auto cached = equal(result_detail::compare(const_cast<const std::uint32_t*>(incoming + 2), &maximum));
    reset_recorded_results_00593fc0(pointer(incoming[0]));
    auto* grid = reinterpret_cast<RecordedGridView*>(incoming[1]);
    alignas(8) Pair times[48];
    std::int32_t columns[48];
    for (std::uint32_t row = 0; row < 48; ++row) {
        auto* output = &times[row];
        auto* column = &columns[row];
        const auto mode = incoming[4];
        if (mode == 1) {
            *column = 0;
            const auto last = cached ? reinterpret_cast<nr::physics::ModelLapRecords*>(grid)->lap_count_005443c0(row)
                : grid_detail::last_column(grid, incoming[2], incoming[3], row);
            const auto minimum = incoming[5];
            if (last < static_cast<std::int32_t>(minimum)) *output = maximum;
            else {
                Pair final_time;
                __asm {
                    push minimum
                    push row
                    mov ecx, grid
                    call RecordedGridView::cell_time_00543880
                    fstp qword ptr final_time
                    push 0
                    push row
                    mov ecx, grid
                    call RecordedGridView::cell_time_00543880
                    fsubr qword ptr final_time
                    mov eax, incoming
                    fidiv dword ptr [eax + 014h]
                    mov eax, output
                    fstp qword ptr [eax]
                }
            }
        } else if (mode == 0) {
            if (cached) {
                __asm {
                    push column
                    push row
                    mov ecx, grid
                    call RecordedGridView::cached_best_interval_005443f0
                    mov eax, output
                    fstp qword ptr [eax]
                }
            } else {
                __asm {
                    mov eax, incoming
                    push 1
                    push column
                    push row
                    push dword ptr [eax + 0ch]
                    push dword ptr [eax + 8]
                    mov ecx, grid
                    call RecordedGridView::best_interval_before_00544030
                    mov eax, output
                    fstp qword ptr [eax]
                }
            }
            if (output->low == 0 && output->high == 0xbff00000u) *output = maximum;
        }
    }
    std::int32_t last_row = -1;
    std::int32_t valid = 0;
    for (std::int32_t row = 0; row < 48; ++row) {
        if (less(result_detail::compare(&times[row], &maximum))) {
            last_row = row;
            ++valid;
        }
    }
    if (valid < 1) return;
    auto output_address = incoming[0];
    for (std::int32_t rank = 0; rank < valid && rank < 48; ++rank) {
        std::int32_t selected = -1;
        Pair best = maximum;
        for (std::int32_t row = 0; row <= last_row; ++row) {
            if (less(result_detail::compare(&times[row], &best))) {
                best.low = times[row].low;
                best.high = times[row].high;
                selected = row;
            }
        }
        const auto column = columns[selected];
        write_recorded_result_00594060(pointer(output_address), selected, 0,
            best.low, best.high, column, 0, 0, 0);
        output_address += 10u;
        times[selected] = maximum;
    }
    mirror_recorded_result_00594100(pointer(incoming[0]));
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
