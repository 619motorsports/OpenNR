#include "menus/rts_streaming_source.h"
#include "physics/rts_startup_providers.h"

namespace nr2003::menus {
namespace {
struct SeekScratch {
    std::uint32_t result;
    std::uint32_t arguments[5];
};
static_assert(sizeof(SeekScratch) == 24);
static_assert(offsetof(SeekScratch, arguments) == 4);
}

__declspec(noinline) std::uint32_t __cdecl seek_stream_file_slow(void*, std::uint32_t) {
    using namespace nr::physics;
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    if (rts_memory_dispatch_enabled_1002bb98() != 1) {
        rts_memory_unavailable_1002bb94();
        return 0;
    }
    SeekScratch scratch;
    scratch.arguments[0] = reinterpret_cast<std::uintptr_t>(words);
    scratch.arguments[2] = 0;
    scratch.arguments[3] = 0;
    scratch.arguments[4] = 26;
    scratch.arguments[1] = reinterpret_cast<std::uintptr_t>(words + 1);
    rts_memory_dispatch_1002bba0(rts_directory_operation_10005290,
        reinterpret_cast<void**>(&scratch.result), scratch.arguments);
    return *reinterpret_cast<volatile std::uint32_t*>(&scratch.result);
}

// rts.dll 10005AF0, 15 bytes. Keep the original public callback packet.
__declspec(naked) std::uint32_t __cdecl seek_stream_file_direct_10005af0(void*, std::uint32_t) {
    __asm {
        mov ecx, [esp + 4]
        mov edx, [esp + 8]
        push edx
        mov eax, [ecx]
        call dword ptr [eax + 20]
        ret
    }
}

// rts.dll 10006900, 105 bytes. Both tails retain the actual argument words.
__declspec(naked) std::uint32_t __cdecl seek_stream_file_10006900(void*, std::uint32_t) {
    using namespace nr::physics;
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne slow
        jmp seek_stream_file_direct_10005af0
    slow:
        jmp seek_stream_file_slow
    }
}

}
