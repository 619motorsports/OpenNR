#include "view_registry_finalizers.h"
#include "core/task_scheduler.h"
#include "physics/track_coordinates.h"

namespace nr2003::menus {

// NR2003.exe 0060FCB0..0060FD99. Keep the live extended ratio until both stores.
void __fastcall advance_registry_timing_0060fcb0(void* receiver, void*) {
    void* volatile captured = receiver;
    const auto counter = nr2003::core::rdtsc_005cfcfc();
    std::uint32_t counter_low, counter_high;
    __asm {
        mov eax, dword ptr counter
        mov counter_low, eax
        mov eax, dword ptr counter[4]
        mov counter_high, eax
    }
    auto* state = static_cast<volatile std::uint8_t*>(captured);
    auto first = *reinterpret_cast<volatile std::int32_t*>(state + 0x3C) == -1;
    std::uint64_t rate = 0;
    float elapsed;
    if (!first) {
        auto previous_low = *reinterpret_cast<volatile std::uint32_t*>(state + 0x40);
        auto previous_high = *reinterpret_cast<volatile std::uint32_t*>(state + 0x44);
        std::uint64_t difference;
        __asm {
            mov eax, counter_low
            sub eax, previous_low
            mov edx, counter_high
            sbb edx, previous_high
            mov dword ptr difference, eax
            mov dword ptr difference[4], edx
            fild difference
            fstp elapsed
        }
        rate = nr2003::core::task_cpu_rate_005f7fb0();
    }
    auto* zero = &nr::physics::track_zero_006ea454;
    auto* one = &nr::physics::track_one_006e97d8;
    auto* minimum = registry_timing_minimum_006f0688;
    auto* threshold = registry_timing_threshold_006ef604;
    auto* samples = registry_timing_samples_006ea630;
    // These x87 operations must not spill the ratio to float or double.
    __asm {
        mov esi, state
        cmp first, 0
        je measured
        mov eax, zero
        fld dword ptr [eax]
        mov dword ptr [esi + 3ch], 0
        jmp ratio_ready
    measured:
        fild rate
        fdivr elapsed
    ratio_ready:
        mov eax, minimum
        fcom qword ptr [eax]
        mov eax, counter_low
        mov [esi + 40h], eax
        mov eax, counter_high
        mov [esi + 44h], eax
        fnstsw ax
        and eax, 4100h
        jnz fallback
        mov eax, one
        fld dword ptr [eax]
        fdiv st(0), st(1)
        fstp dword ptr [esi + 4]
        jmp update_ring
    fallback:
        mov dword ptr [esi + 4], 447a0000h
    update_ring:
        mov edx, [esi + 3ch]
        fld dword ptr [esi + 38h]
        fsub dword ptr [esi + edx*4 + 8]
        lea eax, [esi + edx*4 + 8]
        fadd st(0), st(1)
        fstp dword ptr [esi + 38h]
        fstp dword ptr [eax]
        mov ecx, [esi + 3ch]
        inc ecx
        mov [esi + 3ch], ecx
        cmp ecx, 0ch
        jl ring_ready
        mov byte ptr [esi + 48h], 1
        mov dword ptr [esi + 3ch], 0
    ring_ready:
        cmp byte ptr [esi + 48h], 0
        je empty_average
        fld dword ptr [esi + 38h]
        mov eax, threshold
        fcomp dword ptr [eax]
        fnstsw ax
        and eax, 4100h
        jnz empty_average
        mov eax, samples
        fld dword ptr [eax]
        fdiv dword ptr [esi + 38h]
        fstp dword ptr [esi]
        jmp finished
    empty_average:
        mov dword ptr [esi], 0
    finished:
    }
}

}
