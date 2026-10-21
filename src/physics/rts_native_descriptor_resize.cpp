#include "rts_native_descriptor_open.h"
#include <intrin.h>

namespace nr::physics {
namespace {
struct ResizeScratch {
    std::uint8_t bytes[4096];
    volatile std::uint32_t position;
};
static_assert(sizeof(ResizeScratch)==4100 && offsetof(ResizeScratch,position)==4096);
}

// RTS 10023D61..10023DC1, 97 bytes. The invalid-mode path changes only errno.
std::int32_t __cdecl rts_setmode_10023d61(std::uint32_t descriptor,std::int32_t mode) {
    auto* record=rts_lowio_entry(descriptor);
    auto* flags=&record->flags;
    const auto before=*flags;
    if (mode==0x8000) *flags=before&0x7f;
    else if (mode==0x4000) *flags=before|0x80;
    else {*rts_errno()=22;return -1;}
    return (before&0x80)?0x4000:0x8000;
}

// RTS 10022A3C..10022B60, 293 bytes. The public size word becomes the saved mode.
__declspec(noinline) std::int32_t __cdecl rts_chsize_lk_10022a3c(std::uint32_t,std::uint32_t) {
    auto* arguments=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto& descriptor=arguments[0];
    auto& length=arguments[1];
    ResizeScratch scratch;
    scratch.position=static_cast<std::uint32_t>(rts_lseek_lk_1001b057(descriptor,0,1));
    if (scratch.position==UINT32_MAX) return -1;
    const auto end=static_cast<std::uint32_t>(rts_lseek_lk_1001b057(descriptor,0,2));
    if (end==UINT32_MAX) return -1;
    auto remaining=length-end;
    std::int32_t result=0;
    if (static_cast<std::int32_t>(remaining)>0) {
        rts_profile_fill_bytes_1001e930(scratch.bytes,0,4096);
        length=static_cast<std::uint32_t>(rts_setmode_10023d61(descriptor,0x8000));
        do {
            const auto count=static_cast<std::int32_t>(remaining)<4096?remaining:4096u;
            const auto written=rts_write_lk_1001a5cc(descriptor,scratch.bytes,count);
            if (written==-1) {
                if (*rts_doserrno()==5) *rts_errno()=13;
                result=-1;
                break;
            }
            remaining-=static_cast<std::uint32_t>(written);
        } while (static_cast<std::int32_t>(remaining)>0);
        rts_setmode_10023d61(descriptor,static_cast<std::int32_t>(length));
    } else if (static_cast<std::int32_t>(remaining)<0) {
        rts_lseek_lk_1001b057(descriptor,static_cast<std::int32_t>(length),0);
        const auto handle=rts_get_osfhandle_1001faba(descriptor);
        result=SetEndOfFile(handle)?0:-1;
        if (result==-1) {
            *rts_errno()=13;
            const auto error=GetLastError();
            *rts_doserrno()=error;
        }
    }
    rts_lseek_lk_1001b057(descriptor,static_cast<std::int32_t>(scratch.position),0);
    return result;
}
}
