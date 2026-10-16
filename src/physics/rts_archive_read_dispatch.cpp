#include "rts_archive_file.h"

namespace nr::physics {
namespace {
struct ReadScratch { std::uint32_t result; std::uint32_t arguments[5]; };
static_assert(sizeof(ReadScratch) == 24);
static_assert(offsetof(ReadScratch, arguments) == 4);
}
__declspec(noinline) std::uint32_t __cdecl archive_create_slow(void**, const char*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    ReadScratch scratch;
    scratch.arguments[0] = reinterpret_cast<std::uintptr_t>(words);
    scratch.arguments[2] = 0;
    scratch.arguments[3] = 0;
    scratch.arguments[4] = 7;
    scratch.arguments[1] = reinterpret_cast<std::uintptr_t>(words + 1);
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, reinterpret_cast<void**>(&scratch.result), scratch.arguments);
    return *reinterpret_cast<volatile std::uint32_t*>(&scratch.result);
}

// rts.dll 10005C60, 105 bytes. The existing raw creator receives the original incoming frame.
__declspec(naked) std::uint32_t __cdecl rts_archive_create_report_10005c60(void**, const char*) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne slow
        jmp rts_directory_raw_10005660
    slow:
        jmp archive_create_slow
    }
}

__declspec(noinline) std::uint32_t __cdecl archive_read_slow(void*, std::uint32_t*, void*, std::uint32_t) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    ReadScratch scratch;
    scratch.arguments[1] = reinterpret_cast<std::uintptr_t>(words + 1);
    scratch.arguments[2] = reinterpret_cast<std::uintptr_t>(words + 2);
    scratch.arguments[0] = reinterpret_cast<std::uintptr_t>(words);
    scratch.arguments[4] = 22;
    scratch.arguments[3] = reinterpret_cast<std::uintptr_t>(words + 3);
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, reinterpret_cast<void**>(&scratch.result), scratch.arguments);
    return *reinterpret_cast<volatile std::uint32_t*>(&scratch.result);
}

// rts.dll 10006600, 111 bytes. The raw tail retains the caller's four input words.
__declspec(naked) std::uint32_t __cdecl rts_archive_read_at_most_10006600(void*, std::uint32_t*, void*, std::uint32_t) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne slow
        jmp rts_directory_raw_10005a90
    slow:
        jmp archive_read_slow
    }
}
}
