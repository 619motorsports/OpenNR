#include "rts_archive_manager.h"

namespace nr::physics {
namespace {
struct FileScratch {
    std::uint32_t result;
    std::uint32_t arguments[5];
};
static_assert(sizeof(FileScratch) == 24);
static_assert(offsetof(FileScratch, arguments) == 4);
}

__declspec(noinline) std::uint32_t __cdecl archive_position_slow(void*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    FileScratch scratch;
    scratch.arguments[0] = reinterpret_cast<std::uintptr_t>(words);
    scratch.arguments[4] = 14;
    scratch.arguments[1] = 0;
    scratch.arguments[2] = 0;
    scratch.arguments[3] = 0;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, reinterpret_cast<void**>(&scratch.result), scratch.arguments);
    return *reinterpret_cast<volatile std::uint32_t*>(&scratch.result);
}

__declspec(noinline) std::uint32_t __cdecl archive_write_slow(void*, const void*, std::uint32_t) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    FileScratch scratch;
    scratch.arguments[0] = reinterpret_cast<std::uintptr_t>(words);
    scratch.arguments[1] = reinterpret_cast<std::uintptr_t>(words + 1);
    scratch.arguments[4] = 29;
    scratch.arguments[2] = reinterpret_cast<std::uintptr_t>(words + 2);
    scratch.arguments[3] = 0;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, reinterpret_cast<void**>(&scratch.result), scratch.arguments);
    return *reinterpret_cast<volatile std::uint32_t*>(&scratch.result);
}

// rts.dll 100060D0, 101 bytes. The direct tail retains the caller's actual argument frame.
__declspec(naked) std::uint32_t __cdecl rts_archive_file_position_100060d0(void*) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne slow
        jmp rts_directory_raw_10005870
    slow:
        jmp archive_position_slow
    }
}

// rts.dll 10006A80, 111 bytes. Both tails retain all three incoming words.
__declspec(naked) std::uint32_t __cdecl rts_archive_file_write_10006a80(void*, const void*, std::uint32_t) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne slow
        jmp rts_directory_raw_10005b30
    slow:
        jmp archive_write_slow
    }
}
}
