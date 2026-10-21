#include "crt_stream_open.h"
#include "crt_heap.h"
#include "crt_heap_startup.h"
#include <intrin.h>

namespace nr2003::core {

// NR2003.exe 006D9BED, 97 bytes. This locked entry reads the descriptor before mode validation.
std::int32_t __cdecl crt_set_descriptor_mode_locked_006d9bed(std::int32_t descriptor, std::int32_t mode) {
    auto* const page = crt_descriptor_blocks_00faeb80[descriptor >> 5];
    auto* const flags = reinterpret_cast<volatile std::uint8_t*>(&page[descriptor & 31].flags);
    const auto old = *flags;
    std::uint8_t updated;
    if (mode == 0x8000) updated = old & 0x7f;
    else if (mode == 0x4000) updated = old | 0x80;
    else { *thread_errno_006d0586() = 22; return -1; }
    *flags = updated;
    return old & 0x80 ? 0x4000 : 0x8000;
}

namespace {
struct ResizeScratch {
    std::uint8_t bytes[4096];
    volatile std::uint32_t position;
};
static_assert(sizeof(ResizeScratch)==4100 && offsetof(ResizeScratch,position)==4096);
}

// Main 006D90B4..006D91D8, 293 bytes. The public size word becomes the saved mode.
__declspec(noinline) std::int32_t __cdecl crt_change_descriptor_length_locked_006d90b4(std::int32_t,std::int32_t) {
    auto* arguments=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto& descriptor=arguments[0];
    auto& length=arguments[1];
    ResizeScratch scratch;
    scratch.position=static_cast<std::uint32_t>(crt_seek_descriptor_locked_006d475f(descriptor,0,1));
    if (scratch.position==UINT32_MAX) return -1;
    const auto end=static_cast<std::uint32_t>(crt_seek_descriptor_locked_006d475f(descriptor,0,2));
    if (end==UINT32_MAX) return -1;
    auto remaining=length-end;
    std::int32_t result=0;
    if (static_cast<std::int32_t>(remaining)>0) {
        crt_fill_006d5d40(scratch.bytes,0,4096);
        length=static_cast<std::uint32_t>(crt_set_descriptor_mode_locked_006d9bed(descriptor,0x8000));
        do {
            const auto count=static_cast<std::int32_t>(remaining)<4096?remaining:4096u;
            const auto written=crt_write_descriptor_locked_006d3e11(descriptor,scratch.bytes,count);
            if (written==-1) {
                if (*thread_dos_errno_006d058f()==5) *thread_errno_006d0586()=13;
                result=-1;
                break;
            }
            remaining-=static_cast<std::uint32_t>(written);
        } while (static_cast<std::int32_t>(remaining)>0);
        crt_set_descriptor_mode_locked_006d9bed(descriptor,static_cast<std::int32_t>(length));
    } else if (static_cast<std::int32_t>(remaining)<0) {
        crt_seek_descriptor_locked_006d475f(descriptor,static_cast<std::int32_t>(length),0);
        const auto handle=crt_descriptor_handle_006d7c3f(descriptor);
        result=SetEndOfFile(handle)?0:-1;
        if (result==-1) {
            *thread_errno_006d0586()=13;
            const auto error=GetLastError();
            *thread_dos_errno_006d058f()=error;
        }
    }
    crt_seek_descriptor_locked_006d475f(descriptor,static_cast<std::int32_t>(scratch.position),0);
    return result;
}
}
