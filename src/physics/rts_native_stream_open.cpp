#include "rts_native_stream_open.h"
#include "rts_native_scan.h"

namespace nr::physics {
namespace {
RtsFile* volatile& slot(RtsFile* volatile* table, std::uint32_t index) {
    return *reinterpret_cast<RtsFile* volatile*>(reinterpret_cast<std::uintptr_t>(table)+index*4u);
}
std::uint8_t flags_byte(RtsFile* file) {
    return *reinterpret_cast<volatile std::uint8_t*>(&file->flags);
}
CRITICAL_SECTION* stream_lock(RtsFile* file) {
    return reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<std::uintptr_t>(file)+32u);
}
}

// RTS 1001AD1A..1001ADE1, 200 bytes. Every lock/allocation edge can change the table.
RtsFile* __cdecl rts_getstream_1001ad1a() {
    RtsFile* selected=nullptr;
    rts_profile_lock_1001a7ec(2);
    std::uint32_t index=0;
    if (rts_stream_limit_1005a380>0) {
        do {
            auto* file=slot(rts_stream_table_10059364,index);
            if (!file) {
                auto* allocated=static_cast<RtsFile*>(rts_profile_crt_malloc_100191be(0x38));
                slot(rts_stream_table_10059364,index)=allocated;
                file=slot(rts_stream_table_10059364,index);
                if (file) {
                    InitializeCriticalSection(stream_lock(file));
                    EnterCriticalSection(stream_lock(slot(rts_stream_table_10059364,index)));
                    selected=slot(rts_stream_table_10059364,index);
                }
                break;
            }
            if ((flags_byte(file)&0x83u)==0) {
                rts_lock_file_index(static_cast<std::int32_t>(index),file);
                auto* table=rts_stream_table_10059364;
                file=slot(table,index);
                if ((flags_byte(file)&0x83u)==0) {
                    selected=slot(table,index);
                    break;
                }
                rts_unlock_file_index(static_cast<std::int32_t>(index),file);
            }
            ++index;
        } while (static_cast<std::int32_t>(index)<rts_stream_limit_1005a380);
    }
    if (selected) {
        selected->descriptor|=UINT32_MAX;
        selected->count=0;
        selected->flags=0;
        selected->base=nullptr;
        selected->cursor=nullptr;
        selected->temporary_name=nullptr;
    }
    rts_profile_unlock_1001a84d(2);
    return selected;
}

// RTS 1001ABAA..1001AD19, 368 bytes. Invalid suffixes still read one following BYTE.
RtsFile* __cdecl rts_openfile_1001abaa(const char* volatile filename,
    const char* volatile mode, std::int32_t volatile sharing, RtsFile* volatile stream) {
    auto stream_flags=rts_stream_commit_mode_10058d5c;
    auto* cursor=mode;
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
    const auto share=sharing;
    const auto* name=filename;
    const auto descriptor=rts_sopen_1001fc3b(name,open_flags,share,0x1a4);
    if (descriptor<0) return nullptr;
    auto* file=stream;
    ++rts_stream_buffer_requests_10058ba0;
    file->flags=stream_flags;
    file->count=0;
    file->cursor=nullptr;
    file->base=nullptr;
    file->temporary_name=nullptr;
    file->descriptor=static_cast<std::uint32_t>(descriptor);
    return file;
}

// RTS 10017284..100172B4, 49 bytes. Unlock retains the native pending open arguments.
__declspec(naked) RtsFile* __cdecl rts_open_stream_shared_10017284(const char*, const char*, std::int32_t) {
    __asm {
        push esi
        call rts_getstream_1001ad1a
        mov esi,eax
        test esi,esi
        jnz have_stream
        pop esi
        ret
    have_stream:
        push edi
        push esi
        push dword ptr [esp+18h]
        push dword ptr [esp+18h]
        push dword ptr [esp+18h]
        call rts_openfile_1001abaa
        push esi
        mov edi,eax
        call rts_unlock_file
        add esp,14h
        mov eax,edi
        pop edi
        pop esi
        ret
    }
}
}
