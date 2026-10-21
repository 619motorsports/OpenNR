#include "rts_native_descriptor_open.h"
#include "rts_native_scan.h"

namespace nr::physics {
namespace {
struct OpenScratch {
    SECURITY_ATTRIBUTES security;
    volatile DWORD share_or_position;
    volatile DWORD access;
    volatile DWORD creation;
    std::uint8_t padding[3];
    volatile std::uint8_t flags;
};
static_assert(sizeof(OpenScratch)==28 && offsetof(OpenScratch,share_or_position)==12);
static_assert(offsetof(OpenScratch,access)==16 && offsetof(OpenScratch,creation)==20 && offsetof(OpenScratch,flags)==27);
std::int32_t argument_error(std::int32_t code) {
    *rts_errno()=code;
    *reinterpret_cast<volatile std::uint32_t*>(rts_doserrno())&=0;
    return -1;
}
}

// RTS 1001FC3B..1001FF09, 719 bytes. Preserve both public BYTE homes and exposed scratch offsets.
std::int32_t __cdecl rts_sopen_1001fc3b(const char* volatile filename,
    std::uint32_t volatile flags,std::int32_t volatile sharing,std::uint32_t volatile permissions) {
    OpenScratch scratch;
    const auto initial=flags;
    scratch.security.nLength=12;
    scratch.security.lpSecurityDescriptor=nullptr;
    scratch.security.bInheritHandle=(initial&0x80)?FALSE:TRUE;
    scratch.flags=(initial&0x80)?0x10:0;
    if (!(initial&0x8000) && ((initial&0x4000) || rts_file_default_mode_10058de8!=0x8000)) scratch.flags|=0x80;
    switch (initial&3) {
    case 0:scratch.access=0x80000000;break;
    case 1:scratch.access=0x40000000;break;
    case 2:scratch.access=0xc0000000;break;
    default:return argument_error(22);
    }
    switch (sharing) {
    case 0x10:scratch.share_or_position=0;break;
    case 0x20:scratch.share_or_position=1;break;
    case 0x30:scratch.share_or_position=2;break;
    case 0x40:scratch.share_or_position=3;break;
    default:return argument_error(22);
    }
    switch (initial&0x700) {
    case 0:case 0x400:scratch.creation=3;break;
    case 0x100:scratch.creation=4;break;
    case 0x200:case 0x600:scratch.creation=5;break;
    case 0x300:scratch.creation=2;break;
    case 0x500:case 0x700:scratch.creation=1;break;
    default:return argument_error(22);
    }
    const auto current=flags;
    DWORD attributes=0x80;
    if ((current&0x100) && ((~rts_file_permission_mask_10058b5c&permissions&0x80)==0)) attributes=1;
    if (current&0x40) {attributes|=0x4000000;scratch.access|=0x10000;}
    if (current&0x1000) attributes|=0x100;
    if (current&0x20) attributes|=0x8000000;
    else if (current&0x10) attributes|=0x10000000;
    const auto descriptor=rts_alloc_osfhandle_1001f89c();
    if (descriptor==UINT32_MAX) return argument_error(24);
    const auto creation=scratch.creation;
    const auto share=scratch.share_or_position;
    const auto access=scratch.access;
    const auto* name=filename;
    const auto handle=CreateFileA(name,access,share,&scratch.security,creation,attributes,nullptr);
    if (handle==INVALID_HANDLE_VALUE) {
        rts_dosmaperr(GetLastError());
        rts_unlock_handle_1001fc02(descriptor);
        return -1;
    }
    const auto type=GetFileType(handle);
    if (type==0) {
        CloseHandle(handle);
        rts_dosmaperr(GetLastError());
        rts_unlock_handle_1001fc02(descriptor);
        return -1;
    }
    if (type==2) scratch.flags|=0x40;
    else if (type==3) scratch.flags|=8;
    rts_set_osfhandle_1001f9bf(descriptor,handle);
    auto* page_cell=&rts_lowio_pages_10059260[static_cast<std::int32_t>(descriptor)>>5];
    const auto low=static_cast<std::uint8_t>(scratch.flags|1);
    auto* marker=reinterpret_cast<volatile std::uint8_t*>(&filename)+3;
    *marker=low;
    const auto offset=(descriptor&31)*36;
    const auto page=reinterpret_cast<std::uintptr_t>(*page_cell);
    const auto masked=static_cast<std::uint8_t>(*marker&0x48);
    *marker=masked;
    *reinterpret_cast<volatile std::uint8_t*>(page+offset+4)=low;
    std::int32_t result=static_cast<std::int32_t>(descriptor);
    if (!masked && (low&0x80) && (*reinterpret_cast<volatile std::uint8_t*>(&flags)&2)) {
        scratch.share_or_position=static_cast<DWORD>(rts_lseek_lk_1001b057(descriptor,-1,2));
        bool failed=false;
        if (scratch.share_or_position==UINT32_MAX) failed=*rts_doserrno()!=0x83;
        else {
            auto* character=reinterpret_cast<volatile std::uint8_t*>(&sharing)+3;
            *character&=0;
            const auto read=rts_read_lk_1001b20b(descriptor,const_cast<std::uint8_t*>(character),1);
            if (read==0 && *character==0x1a && rts_chsize_lk_10022a3c(descriptor,scratch.share_or_position)==-1) failed=true;
            if (!failed && rts_lseek_lk_1001b057(descriptor,0,0)==-1) failed=true;
        }
        if (failed) {rts_close(descriptor);result=-1;}
    }
    if (result!=-1 && *marker==0 && (*reinterpret_cast<volatile std::uint8_t*>(&flags)&8)) {
        auto* field=reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(*page_cell)+offset+4);
        *field|=0x20;
    }
    rts_unlock_handle_1001fc02(descriptor);
    return result;
}
}
