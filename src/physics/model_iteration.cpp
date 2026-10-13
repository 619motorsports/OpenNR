#include "model_wear.h"
#include "model_damage_totals.h"

#include <cstring>

namespace nr::physics {

// NR2003.exe 0x004F5F40. The original also returns address residue above AL.
__declspec(naked) bool __cdecl next_model_record_004f5f40(void**) {
    __asm {
        mov ecx, [esp + 4]
        mov eax, [ecx]
        test eax, eax
        jnz advance
        mov dword ptr [ecx], offset model_records_00acca30
    valid:
        mov al, 1
        ret
    advance:
        add eax, 02214h
        cmp eax, offset model_records_00acca30 + 0663c0h
        mov [ecx], eax
        jb valid
        mov dword ptr [ecx], 0
        xor al, al
        ret
    }
}

// NR2003.exe 0x004F5F70. EDX retains the cursor address after the dependency call.
__declspec(naked) bool __cdecl next_enabled_model_004f5f70(void**) {
    __asm {
        mov edx, [esp + 4]
    next:
        push edx
        call next_model_record_004f5f40
        mov eax, [edx]
        add esp, 4
        test eax, eax
        jz finished
        mov cl, [eax + 059ah]
        test cl, cl
        jz next
    finished:
        mov ecx, [edx]
        xor eax, eax
        test ecx, ecx
        setnz al
        ret
    }
}

std::int32_t __thiscall ModelLapRecords::lap_count_005443c0(std::int32_t index) {
    if (index < 0) {
        return -1;
    }
    const auto* object = reinterpret_cast<const std::uint8_t*>(this);
    const std::uint8_t* entries;
    std::memcpy(&entries, object + 0x10, sizeof(entries));
    std::int32_t result;
    std::memcpy(&result, entries + (static_cast<std::uint32_t>(index) << 4), sizeof(result));
    return result;
}

std::uint32_t __thiscall ModelLapFlags::lap_flag_005438c0(std::int32_t model, std::int32_t lap) {
    const auto* object = reinterpret_cast<const std::uint8_t*>(this);
    std::uint32_t shift;
    const std::uint8_t* entries;
    std::memcpy(&shift, object + 8, sizeof(shift));
    std::memcpy(&entries, object + 0x0C, sizeof(entries));
    const std::uint32_t index = (static_cast<std::uint32_t>(model) << (shift & 31)) +
                                static_cast<std::uint32_t>(lap);
    std::uint32_t value;
    std::memcpy(&value, entries + index * 4, sizeof(value));
    return (value >> 28) & 1;
}

}
