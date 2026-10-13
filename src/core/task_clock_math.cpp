#include "task_clock_math.h"

namespace nr2003::core {

extern "C" __declspec(naked) std::int64_t __cdecl ftol_006c5018() {
    __asm {
        push ebp
        mov ebp, esp
        add esp, -0Ch
        wait
        fnstcw word ptr [ebp - 2]
        wait
        mov ax, word ptr [ebp - 2]
        or ah, 0Ch
        mov word ptr [ebp - 4], ax
        fldcw word ptr [ebp - 4]
        fistp qword ptr [ebp - 0Ch]
        fldcw word ptr [ebp - 2]
        mov eax, dword ptr [ebp - 0Ch]
        mov edx, dword ptr [ebp - 8]
        leave
        ret
    }
}

std::int64_t x87_task_interval(std::int64_t frequency, float adjustment, std::int32_t rate) {
    std::int64_t result;
    __asm {
        fild qword ptr frequency
        fld dword ptr adjustment
        fimul dword ptr rate
        fdivp st(1), st(0)
        call ftol_006c5018
        mov dword ptr result, eax
        mov dword ptr [result + 4], edx
    }
    return result;
}

std::int64_t x87_scale_cycles(std::int64_t cycles, double scale) {
    std::int64_t result;
    __asm {
        fild qword ptr cycles
        fmul qword ptr scale
        call ftol_006c5018
        mov dword ptr result, eax
        mov dword ptr [result + 4], edx
    }
    return result;
}

std::uint64_t select_cpu_sample(const std::uint64_t (&samples)[11]) {
    std::int32_t rank[11]{};
    for (std::int32_t current = 0; current < 11; ++current) {
        for (std::int32_t other = 0; other < 11; ++other) {
            if (current != other) {
                rank[current] += samples[current] < samples[other] ? -1 :
                                 samples[current] > samples[other] ? 1 : 0;
            }
        }
    }
    std::int32_t smallest = 11;
    std::int32_t selected = 0;
    for (std::int32_t current = 0; current < 11; ++current) {
        if (rank[current] == 0) {
            return samples[current];
        }
        const std::int32_t magnitude = rank[current] < 0 ? -rank[current] : rank[current];
        if (magnitude < smallest) {
            smallest = magnitude;
            selected = current;
        }
    }
    return samples[selected];
}

}
