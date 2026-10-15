#include "sound_dispatch_source.h"

extern "C" void* sound_dispatch_stream_constructor_iat;
extern "C" void* sound_dispatch_stream_destructor_iat;
#pragma comment(linker, "/alternatename:_sound_dispatch_stream_constructor_iat=__imp_??0cBufferedMultiStreamingReadFromFile@@QAE@I_N0@Z")
#pragma comment(linker, "/alternatename:_sound_dispatch_stream_destructor_iat=__imp_??1cBufferedMultiStreamingReadFromFile@@UAE@XZ")

namespace nr2003::menus {

// These are the actual RTS IAT jumps, not streaming implementations.
__declspec(naked) void* __fastcall construct_buffered_stream_source_005cfdf8(void*, void*, std::uint32_t, bool, bool) {
    __asm JMP dword ptr [sound_dispatch_stream_constructor_iat]
}

__declspec(naked) void __fastcall destroy_buffered_stream_source_005cfdfe(void*) {
    __asm JMP dword ptr [sound_dispatch_stream_destructor_iat]
}

}
