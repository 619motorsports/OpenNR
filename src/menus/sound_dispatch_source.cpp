#include "sound_dispatch_source.h"

extern "C" void* (__thiscall *main_stream_construct_006e962c)(void*, std::uint32_t, bool, bool);
extern "C" void (__thiscall *main_stream_destroy_006e9628)(void*);
#pragma comment(linker, "/alternatename:_main_stream_construct_006e962c=__imp_??0cBufferedMultiStreamingReadFromFile@@QAE@I_N0@Z")
#pragma comment(linker, "/alternatename:_main_stream_destroy_006e9628=__imp_??1cBufferedMultiStreamingReadFromFile@@UAE@XZ")

namespace nr2003::menus {
namespace {

struct BufferedStreamSource {
    void* __thiscall construct_buffered_stream_source_005cfdf8(std::uint32_t, bool, bool);
    void __thiscall destroy_buffered_stream_source_005cfdfe();
};

// Main jumps through the RTS imports without changing registers or the stack.
__declspec(naked) void* __thiscall BufferedStreamSource::construct_buffered_stream_source_005cfdf8(
    std::uint32_t, bool, bool) {
    __asm jmp dword ptr [main_stream_construct_006e962c]
}

__declspec(naked) void __thiscall BufferedStreamSource::destroy_buffered_stream_source_005cfdfe() {
    __asm jmp dword ptr [main_stream_destroy_006e9628]
}

}

std::uint8_t* sound_dispatch_source_00732a3c = sound_dispatch_state_008a2f60;

void __cdecl initialize_streaming_source_00452f80() {
    reinterpret_cast<BufferedStreamSource*>(sound_dispatch_state_008a2f60)
        ->construct_buffered_stream_source_005cfdf8(0x281c, false, false);
}

void __cdecl dispose_streaming_source_00452fb0() {
    reinterpret_cast<BufferedStreamSource*>(sound_dispatch_state_008a2f60)
        ->destroy_buffered_stream_source_005cfdfe();
}

std::int32_t __cdecl register_streaming_source_exit_00452fa0() {
    return nr2003::core::register_exit_006c4f40(dispose_streaming_source_00452fb0);
}

std::int32_t __cdecl start_streaming_source_00452f70() {
    initialize_streaming_source_00452f80();
    return register_streaming_source_exit_00452fa0();
}

}
