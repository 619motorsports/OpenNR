#include "crt_stream_open.h"
#include "crt_formatted_output.h"
#include <intrin.h>

namespace nr2003::core {
// Main 006C8B4D, 19 bytes. The existing ordinary opener uses the shared entry.
CrtStream* __cdecl crt_open_stream_006c8b4d(const char* path, const char* mode) {
    return crt_open_shared_stream_006c8b1c(path,mode,0x40);
}

// Main 006D3B74..006D3CE3, 368 bytes. Invalid suffixes still read one following BYTE.
__declspec(noinline) CrtStream* __cdecl crt_open_stream_locked_006d3b74(const char*,
    const char*, std::uint32_t, CrtStream*) {
    auto* arguments=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto stream_flags=crt_default_stream_flags_00f9f568;
    auto* cursor=reinterpret_cast<const char*>(arguments[1]);
    std::uint32_t open_flags;
    switch (*reinterpret_cast<const volatile std::uint8_t*>(cursor)) {
    case 'r':open_flags=0;stream_flags|=1;break;
    case 'w':open_flags=0x301;stream_flags|=2;break;
    case 'a':open_flags=0x109;stream_flags|=2;break;
    default:return nullptr;
    }
    bool valid=true,commit_selected=false,access_selected=false;
    for (;;) {
        const auto option=*reinterpret_cast<const volatile std::uint8_t*>(cursor+1);
        ++cursor;
        if (!option || !valid) break;
        switch (option) {
        case '+':
            if (open_flags&2) valid=false;
            else {open_flags=(open_flags&~1u)|2;stream_flags=(stream_flags&~3u)|0x80;}
            break;
        case 'b':case 't':
            if (open_flags&0xc000) valid=false;
            else open_flags|=option=='b'?0x8000:0x4000;
            break;
        case 'c':case 'n':
            if (commit_selected) valid=false;
            else {commit_selected=true;stream_flags=option=='c'?stream_flags|0x4000:stream_flags&~0x4000u;}
            break;
        case 'S':case 'R':
            if (access_selected) valid=false;
            else {access_selected=true;open_flags|=option=='S'?0x20:0x10;}
            break;
        case 'D':case 'T': {
            const auto bit=option=='D'?0x40u:0x1000u;
            if (open_flags&bit) valid=false;
            else open_flags|=bit;
            break;
        }
        default:valid=false;break;
        }
    }
    const auto share=arguments[2];
    const auto* name=reinterpret_cast<const char*>(arguments[0]);
    const auto descriptor=crt_open_descriptor_006d7752(name,open_flags,share,0x1a4);
    if (descriptor<0) return nullptr;
    auto* file=reinterpret_cast<CrtStream*>(arguments[3]);
    ++*reinterpret_cast<volatile std::uint32_t*>(&crt_stream_buffer_requests_00f9f240);
    auto* words=reinterpret_cast<volatile std::uint32_t*>(file);
    words[3]=stream_flags;
    words[1]=0;
    words[0]=0;
    words[2]=0;
    words[7]=0;
    words[4]=static_cast<std::uint32_t>(descriptor);
    return file;
}

#pragma runtime_checks("", off)
// Keep the locked-open argument packet live until unlock in both configurations.
#pragma optimize("gt", on)
// Main 006C8B1C..006C8B4C. Capture the sharing, mode and path homes in native order.
__declspec(noinline) CrtStream* __cdecl crt_open_shared_stream_006c8b1c(const char*, const char*, std::uint32_t) {
    auto* const arguments = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* const stream = crt_find_free_stream_006d3ce4();
    if (stream == nullptr) return nullptr;
    const auto sharing = arguments[2];
    const auto* mode = reinterpret_cast<const char*>(arguments[1]);
    const auto* path = reinterpret_cast<const char*>(arguments[0]);
    auto* const result = crt_open_stream_locked_006d3b74(path, mode, sharing, stream);
    crt_unlock_stream_006c7cde(stream);
    return result;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
