#include "rts_ptr32_compat.h"
#include "rts_native_heap_resize.h"
#include <intrin.h>

namespace nr::physics {

#pragma runtime_checks("", off)
#pragma optimize("", off)
// rts.dll 1001E3E9, 169 bytes. Public size words remain live across metadata writes.
std::int32_t __cdecl rts_resize_old_small_block_1001e3e9(void*, void*, void*, std::uint32_t) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U block=home[2];
    const U page=home[1];
    const U old_size=*reinterpret_cast<volatile std::uint8_t*>(block);
    const U region=home[0];
    const U memory=*reinterpret_cast<volatile U*>(region+0x10u);
    const U page_index=static_cast<U>(static_cast<std::int32_t>(page-memory)>>12);
    const U compared_size=home[3];
    auto* const metadata=reinterpret_cast<volatile U*>(region+page_index*8u+0x18u);
    if(old_size>compared_size) {
        const U size=home[3];
        const U delta=old_size-size;
        *reinterpret_cast<volatile std::uint8_t*>(block)=static_cast<std::uint8_t>(size);
        metadata[0]+=delta;
        metadata[1]=0xf1u;
        return 1;
    }
    if(old_size==compared_size)return 0;
    const U end=block+home[3];
    if(page+0xf8u<end)return 0;
    U cursor=block+old_size;
    while(cursor<end) {
        if(*reinterpret_cast<volatile std::uint8_t*>(cursor)!=0)break;
        ++cursor;
    }
    if(cursor!=end)return 0;
    const auto marker=*reinterpret_cast<volatile std::uint8_t*>(nr::physics::rts_ptr_to_u32(home+3));
    *reinterpret_cast<volatile std::uint8_t*>(block)=marker;
    const U cached=*reinterpret_cast<volatile U*>(page);
    if(block<=cached&&end>cached) {
        if(end<page+0xf8u) {
            U free_count=0;
            *reinterpret_cast<volatile U*>(page)=end;
            while(*reinterpret_cast<volatile std::uint8_t*>(end+free_count)==0)++free_count;
            *reinterpret_cast<volatile U*>(page+4u)=free_count;
        } else {
            *reinterpret_cast<volatile U*>(page+4u)&=0u;
            *reinterpret_cast<volatile U*>(page)=page+8u;
        }
    }
    const U delta=old_size-home[3];
    metadata[0]+=delta;
    return 1;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
