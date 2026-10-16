#include "rts_public_write.h"

namespace nr::physics {
using archive_detail::field;

struct WriteCompressedScratch {
    std::uint32_t dictionary, mode;
    void* file;
    const void* input;
    std::uint32_t cursor, remaining, produced;
};
static_assert(sizeof(WriteCompressedScratch) == 28);
static_assert(offsetof(WriteCompressedScratch, file) == 8);
static_assert(offsetof(WriteCompressedScratch, produced) == 24);

__declspec(noinline) void __cdecl initialize_write_context(volatile std::uint32_t* words, WriteCompressedScratch* scratch) {
    const auto file = words[0];
    const auto input = words[1];
    const auto remaining = words[2];
    field<std::uint32_t>(scratch, 8) = file;
    field<std::uint32_t>(scratch, 12) = input;
    field<std::uint32_t>(scratch, 20) = remaining;
}

__declspec(noinline) void __cdecl initialize_write_pending(WriteCompressedScratch* scratch) {
    field<std::uint32_t>(scratch, 4) = 0;
    field<std::uint32_t>(scratch, 0) = 0x1000;
    field<std::uint32_t>(scratch, 16) = 0;
    field<std::uint32_t>(scratch, 24) = 0;
}

__declspec(noinline) std::uint32_t __cdecl finish_compressed_write(
    volatile std::uint32_t* words, WriteCompressedScratch* scratch, std::uint32_t result) {
    auto* output = reinterpret_cast<void*>(words[3]);
    const auto produced = field<std::uint32_t>(scratch, 24);
    field<std::uint32_t>(output) = produced;
    return result == 0;
}

// rts.dll 100031A0, 117 bytes. Only the exposed scratch and pending-call frame need an assembly shell.
__declspec(naked) std::uint32_t __cdecl rts_file_write_compressed_100031a0(void*, const void*, std::uint32_t, std::uint32_t*) {
    __asm {
        sub esp, 28
        mov ecx, esp
        lea eax, [esp + 32]
        push ecx
        push eax
        call initialize_write_context
        add esp, 8
        mov eax, esp
        lea ecx, [esp + 4]
        lea edx, [esp + 8]
        push eax
        push ecx
        push edx
        push offset rts_public_implode_work_10032f40
        push offset rts_public_implode_write_10003220
        push offset rts_public_implode_input_10003130
        lea eax, [esp + 24]
        push eax
        call initialize_write_pending
        add esp, 4
        call rts_implode_10015540
        lea ecx, [esp + 24]
        lea edx, [esp + 56]
        push eax
        push ecx
        push edx
        call finish_compressed_write
        add esp, 12
        add esp, 52
        ret
    }
}

// rts.dll 10003220, 44 bytes. The uint32_t view retains the native residual EAX for every route.
__declspec(noinline) std::uint32_t __cdecl rts_public_implode_write_10003220(const void*, std::uint32_t*, void*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* count = reinterpret_cast<void*>(words[1]);
    const auto amount = field<std::uint32_t>(count);
    if (amount == 0) return reinterpret_cast<std::uintptr_t>(count);
    auto* data = reinterpret_cast<void*>(words[2]);
    const auto* buffer = reinterpret_cast<const void*>(words[0]);
    auto* file = field<void*>(data);
    const auto result = rts_archive_file_write_10006a80(file, buffer, amount);
    if (result == 1) field<std::uint32_t>(data, 16) = field<std::uint32_t>(data, 16) + amount;
    return result;
}

}
