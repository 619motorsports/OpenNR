#include "rts_profile_file_operations.h"

namespace nr::physics {
namespace {

struct FileArguments {
    void* volatile first;
    void* volatile second;
    void* volatile third;
    void* volatile fourth;
    volatile std::uint32_t operation;
};
static_assert(sizeof(FileArguments) == 20);
static_assert(offsetof(FileArguments, operation) == 16);

struct ReadScratch {
    std::uint32_t result;
    std::uint32_t arguments[5];
};
static_assert(sizeof(ReadScratch) == 24);
static_assert(offsetof(ReadScratch, arguments) == 4);

}

__declspec(noinline) std::uint32_t __cdecl profile_close_slow(void*) {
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
    scratch.arguments[4] = 6;
    scratch.arguments[1] = 0;
    scratch.arguments[2] = 0;
    scratch.arguments[3] = 0;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, reinterpret_cast<void**>(&scratch.result), scratch.arguments);
    return *reinterpret_cast<volatile std::uint32_t*>(&scratch.result);
}

// rts.dll 10005BF0, 101 bytes. Both tails keep the original incoming file word.
#pragma runtime_checks("", off)
__declspec(naked) std::uint32_t __cdecl rts_profile_close_file_10005bf0(void*) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne dispatch_check
        jmp rts_profile_close_direct_10005640
    dispatch_check:
        call dword ptr [rts_memory_dispatch_enabled_1002bb98]
        cmp al, 1
        jne unavailable
        jmp dispatch
    unavailable:
        call dword ptr [rts_memory_unavailable_1002bb94]
        xor eax, eax
        ret
    dispatch:
        sub esp, 0x18
        lea eax, [esp + 0x1c]
        lea ecx, [esp + 4]
        lea edx, [esp]
        mov [esp + 4], eax
        push ecx
        xor eax, eax
        push edx
        push offset rts_directory_operation_10005290
        mov dword ptr [esp + 0x20], 6
        mov [esp + 0x14], eax
        mov [esp + 0x18], eax
        mov [esp + 0x1c], eax
        call dword ptr [rts_memory_dispatch_1002bba0]
        mov eax, [esp + 0xC]
        add esp, 0x24
        ret
    }
}
#pragma runtime_checks("", restore)


#pragma runtime_checks("", off)
// rts.dll 10006680, 111 code bytes in two ranges. Dispatch receives the original homes and 24-byte scratch.
__declspec(naked) std::uint32_t __cdecl rts_profile_read_file_10006680(void*, void*, std::uint32_t) {
    __asm {
        call	dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp	al, 01h
        jne	read_1000668f
        jmp	rts_profile_read_direct_10005ab0
    read_1000668f:
        call	dword ptr [rts_memory_dispatch_enabled_1002bb98]
        cmp	al, 01h
        jne	read_1000669e
        jmp	read_100066b0
    read_1000669e:
        call	dword ptr [rts_memory_unavailable_1002bb94]
        xor	eax, eax
        ret
    read_100066b0:
        sub	esp, 018h
        lea	eax, [esp + 01ch]
        lea	ecx, [esp + 020h]
        mov	dword ptr [esp + 04h], eax
        mov	dword ptr [esp + 08h], ecx
        lea	eax, [esp + 04h]
        lea	ecx, [esp]
        push	eax
        lea	edx, [esp + 028h]
        push	ecx
        push	offset rts_directory_operation_10005290
        mov	dword ptr [esp + 020h], 017h
        mov	dword ptr [esp + 018h], edx
        mov	dword ptr [esp + 01ch], 00h
        call	dword ptr [rts_memory_dispatch_1002bba0]
        mov	eax, dword ptr [esp + 0ch]
        add	esp, 024h
        ret
    }
}
#pragma runtime_checks("", restore)

// rts.dll 100069F0, 101 bytes in two ranges. The native size result remains a complete DWORD.
std::uint32_t __cdecl rts_profile_file_size_100069f0(void* file) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1)
        return rts_profile_size_direct_10005b20(*reinterpret_cast<void* volatile*>(&file));
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    FileArguments arguments;
    arguments.first = &file;
    arguments.operation = 28;
    arguments.second = nullptr;
    arguments.third = nullptr;
    arguments.fourth = nullptr;
    void* result;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, &result, reinterpret_cast<std::uint32_t*>(&arguments));
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(result));
}

}
