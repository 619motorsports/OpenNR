#include "rts_ptr32_compat.h"
#include "../platform/msvc_alias.h"
#include "rts_native_stream_operations.h"
#include "rts_native_lowio.h"
#include "../network/rts_message_format.h"
#include "rts_native_crt_startup.h"
#include "rts_concrete_file.h"
#include "rts_native_scan.h"
#include "rts_native_stream_open.h"
#include "rts_native_descriptor_open.h"
#include <intrin.h>
#include "rts_profile_native_error.h"
#include "rts_native_stdio.h"
#include "rts_native_io_startup.h"
#include "rts_native_tls_startup.h"
#include "rts_native_multibyte.h"
#include "rts_native_float_startup.h"
#include "rts_native_float_conversion.h"
#include "rts_native_float_binary.h"
#include "rts_native_heap_resize.h"
#include "rts_deferred_loader.h"
#include <cstdarg>
#include "core/crt_scan_algorithm.h"

// === src/physics/rts_native_stream_position.cpp ===
namespace nr::physics {

// rts.dll 1001730A, 34 bytes. The native wrapper captures one stream across both lock calls.
std::int32_t __cdecl rts_tell_stream_1001730a(RtsFile* stream) {
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    rts_lock_file(file);
    const auto result = rts_tell_stream_locked_1001732c(file);
    rts_unlock_file(file);
    return result;
}

// rts.dll 1001732C, 353 bytes. The actual incoming stream word becomes the read-buffer adjustment.
std::int32_t __cdecl rts_tell_stream_locked_1001732c(RtsFile* stream) {
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    const auto descriptor = file->descriptor;
    if (file->count < 0) file->count = 0;
    auto position = static_cast<std::uint32_t>(nr2003::network::rts_seek_descriptor_1001aff2(descriptor, 0, 1));
    if (static_cast<std::int32_t>(position) < 0) return -1;
    const auto flags = file->flags;
    if ((flags & 0x108u) == 0) return static_cast<std::int32_t>(position - static_cast<std::uint32_t>(file->count));
    const auto cursor = reinterpret_cast<std::uintptr_t>(file->cursor);
    const auto base = reinterpret_cast<std::uintptr_t>(file->base);
    auto offset = static_cast<std::uint32_t>(cursor - base);
    if ((flags & 3u) != 0) {
        if ((rts_lowio_entry(descriptor)->flags & 0x80u) != 0) {
            for (auto current = base; current < cursor; ++current) {
                if (*reinterpret_cast<const volatile std::uint8_t*>(current) == '\n') ++offset;
            }
        }
    } else if ((flags & 0x80u) == 0) {
        *rts_errno() = 22;
        return -1;
    }
    if (position == 0) return static_cast<std::int32_t>(offset);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&file->flags) & 1u) != 0) {
        const auto available = static_cast<std::uint32_t>(file->count);
        if (available == 0) {
            offset = 0;
        } else {
            *reinterpret_cast<volatile std::uint32_t*>(&stream) = static_cast<std::uint32_t>(cursor - base) + available;
            if ((rts_lowio_entry(descriptor)->flags & 0x80u) != 0) {
                const auto end = static_cast<std::uint32_t>(nr2003::network::rts_seek_descriptor_1001aff2(descriptor, 0, 2));
                bool extra;
                if (end == position) {
                    auto current = reinterpret_cast<std::uintptr_t>(file->base);
                    const auto limit = current + *reinterpret_cast<volatile std::uint32_t*>(&stream);
                    while (current < limit) {
                        if (*reinterpret_cast<const volatile std::uint8_t*>(current) == '\n') ++*reinterpret_cast<volatile std::uint32_t*>(&stream);
                        ++current;
                    }
                    extra = (reinterpret_cast<volatile std::uint8_t*>(&file->flags)[1] & 0x20u) != 0;
                } else {
                    nr2003::network::rts_seek_descriptor_1001aff2(descriptor, static_cast<std::int32_t>(position), 0);
                    auto capacity = 512u;
                    const auto buffered = *reinterpret_cast<volatile std::uint32_t*>(&stream);
                    if (buffered > capacity || (*reinterpret_cast<volatile std::uint8_t*>(&file->flags) & 8u) == 0
                        || (reinterpret_cast<volatile std::uint8_t*>(&file->flags)[1] & 4u) != 0) {
                        capacity = static_cast<std::uint32_t>(file->buffer_size);
                    }
                    *reinterpret_cast<volatile std::uint32_t*>(&stream) = capacity;
                    extra = (rts_lowio_entry(descriptor)->flags & 4u) != 0;
                }
                if (extra) ++*reinterpret_cast<volatile std::uint32_t*>(&stream);
            }
            position -= *reinterpret_cast<volatile std::uint32_t*>(&stream);
        }
    }
    return static_cast<std::int32_t>(offset + position);
}

// rts.dll 100175A4, 44 bytes. Reload all three actual argument words after locking.
std::int32_t __cdecl rts_seek_stream_100175a4(RtsFile* stream, std::int32_t distance, std::uint32_t origin) {
    rts_lock_file(*reinterpret_cast<RtsFile* volatile*>(&stream));
    const auto where = *reinterpret_cast<volatile std::uint32_t*>(&origin);
    const auto offset = *reinterpret_cast<volatile std::int32_t*>(&distance);
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    const auto result = rts_seek_stream_locked_100175d0(file, offset, where);
    rts_unlock_file(*reinterpret_cast<RtsFile* volatile*>(&stream));
    return result;
}

// rts.dll 100175D0, 141 bytes. Relative seek updates the actual incoming distance word after tell.
__declspec(noinline) std::int32_t __cdecl rts_seek_stream_locked_100175d0(RtsFile* stream, std::int32_t distance, std::uint32_t origin) {
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    const auto flags = file->flags;
    if ((flags & 0x83u) == 0) {
        *rts_errno() = 22;
        return -1;
    }
    auto where = *reinterpret_cast<volatile std::uint32_t*>(&origin);
    if (where != 0 && where != 1 && where != 2) {
        *rts_errno() = 22;
        return -1;
    }
    file->flags = flags & 0xffffffefu;
    if (where == 1) {
        const auto position = static_cast<std::uint32_t>(rts_tell_stream_locked_1001732c(file));
        *reinterpret_cast<volatile std::uint32_t*>(&distance) += position;
        where = 0;
    }
    rts_flush(file);
    const auto current_flags = file->flags;
    if ((current_flags & 0x80u) != 0) file->flags = current_flags & 0xfffffffcu;
    else if ((current_flags & 1u) != 0 && (current_flags & 8u) != 0 && (current_flags & 0x400u) == 0) file->buffer_size = 512;
    const auto offset = *reinterpret_cast<volatile std::int32_t*>(&distance);
    const auto handle = file->descriptor;
    const auto result = nr2003::network::rts_seek_descriptor_1001aff2(handle, offset, where);
    return result != -1 ? 0 : -1;
}

}

// === src/physics/rts_native_stream_write.cpp ===
namespace nr::physics {

// rts.dll 1001765D, 47 bytes. Retain actual argument reloads after lock and before unlock.
std::uint32_t __cdecl rts_write_stream_1001765d(const void* input, std::uint32_t size, std::uint32_t count, RtsFile* stream) {
    rts_lock_file(*reinterpret_cast<RtsFile* volatile*>(&stream));
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    const auto elements = *reinterpret_cast<volatile std::uint32_t*>(&count);
    const auto width = *reinterpret_cast<volatile std::uint32_t*>(&size);
    const auto* buffer = *reinterpret_cast<const void* volatile*>(&input);
    const auto result = rts_write_stream_locked_1001768c(buffer, width, elements, file);
    rts_unlock_file(*reinterpret_cast<RtsFile* volatile*>(&stream));
    return result;
}

// rts.dll 1001768C, 266 bytes. The actual stream word becomes capacity, and the input word advances in place.
__declspec(noinline) std::uint32_t __cdecl rts_write_stream_locked_1001768c(const void* input, std::uint32_t size, std::uint32_t count, RtsFile* stream) {
    const auto width = *reinterpret_cast<volatile std::uint32_t*>(&size);
    const auto total = width * *reinterpret_cast<volatile std::uint32_t*>(&count);
    auto* buffer = *reinterpret_cast<const void* volatile*>(&input);
    *reinterpret_cast<const void* volatile*>(&input) = buffer;
    auto remaining = total;
    if (total == 0) return 0;
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    const auto flags = *reinterpret_cast<volatile std::uint16_t*>(&file->flags);
    *reinterpret_cast<volatile std::uint32_t*>(&stream) = (flags & 0x10cu) != 0
        ? static_cast<std::uint32_t>(file->buffer_size) : 0x1000u;
    do {
        const auto buffered = file->flags & 0x108u;
        if (buffered != 0) {
            const auto available = static_cast<std::uint32_t>(file->count);
            if (available != 0) {
                const auto copied = remaining < available ? remaining : available;
                rts_memcpy_1001b3f0(file->cursor, *reinterpret_cast<const void* volatile*>(&input), copied);
                file->count = static_cast<std::int32_t>(static_cast<std::uint32_t>(file->count) - copied);
                file->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(file->cursor) + copied);
                remaining -= copied;
                *reinterpret_cast<volatile std::uint32_t*>(&input) += copied;
                continue;
            }
        }
        const auto capacity = *reinterpret_cast<volatile std::uint32_t*>(&stream);
        if (remaining >= capacity) {
            if (buffered != 0 && rts_flush(file) != 0) break;
            const auto current_capacity = *reinterpret_cast<volatile std::uint32_t*>(&stream);
            const auto bytes = current_capacity == 0 ? remaining : remaining - remaining % current_capacity;
            const auto* current = *reinterpret_cast<const void* volatile*>(&input);
            const auto descriptor = file->descriptor;
            const auto written = static_cast<std::uint32_t>(rts_write_1001a567(descriptor, current, bytes));
            if (written == UINT32_MAX) {
                file->flags |= 0x20u;
                break;
            }
            *reinterpret_cast<volatile std::uint32_t*>(&input) += written;
            remaining -= written;
            if (written < bytes) {
                file->flags |= 0x20u;
                break;
            }
        } else {
            const auto* current = *reinterpret_cast<const std::int8_t* volatile*>(&input);
            const auto character = *reinterpret_cast<const volatile std::int8_t*>(current);
            if (nr2003::network::rts_flush_character_10018341(character, file) == -1) break;
            ++*reinterpret_cast<volatile std::uint32_t*>(&input);
            const auto next_capacity = static_cast<std::uint32_t>(file->buffer_size);
            --remaining;
            *reinterpret_cast<volatile std::uint32_t*>(&stream) = next_capacity;
            if (static_cast<std::int32_t>(next_capacity) <= 0) *reinterpret_cast<volatile std::uint32_t*>(&stream) = 1;
        }
    } while (remaining != 0);
    if (remaining == 0) return *reinterpret_cast<volatile std::uint32_t*>(&count);
    return (total - remaining) / *reinterpret_cast<volatile std::uint32_t*>(&size);
}

}

// === src/physics/rts_native_stream_read.cpp ===
namespace nr::physics {

// rts.dll 1001748D, 47 bytes (fread).
std::uint32_t __cdecl rts_read_stream_1001748d(
    void* output, std::uint32_t size, std::uint32_t count, RtsFile* stream) {
    rts_lock_file(stream);
    const std::uint32_t result = rts_read_stream_locked_100174bc(output, size, count, stream);
    rts_unlock_file(stream);
    return result;
}

// rts.dll 100174BC, 232 bytes (_fread_lk).
std::uint32_t __cdecl rts_read_stream_locked_100174bc(
    void* output, std::uint32_t size, std::uint32_t count, RtsFile* stream) {
    const std::uint32_t total = size * count;
    if (total == 0) {
        return 0;
    }

    std::uint32_t remaining = total;
    auto* dest = static_cast<std::uint8_t*>(output);
    std::uint32_t bufsize = ((stream->flags & 0x10cu) != 0)
        ? static_cast<std::uint32_t>(stream->buffer_size)
        : 0x1000u;

    while (remaining != 0) {
        if ((stream->flags & 0x10cu) != 0 && stream->count != 0) {
            const std::uint32_t available = static_cast<std::uint32_t>(stream->count);
            const std::uint32_t nread = (remaining < available) ? remaining : available;
            rts_memcpy_1001b3f0(dest, stream->cursor, nread);
            remaining -= nread;
            stream->count -= static_cast<std::int32_t>(nread);
            stream->cursor += nread;
            dest += nread;
        } else if (remaining >= bufsize) {
            const std::uint32_t nread = (bufsize != 0)
                ? (remaining - (remaining % bufsize))
                : remaining;
            const std::int32_t got = rts_read_1001b1a6(stream->descriptor, dest, nread);
            if (got == 0) {
                stream->flags |= 0x10u;
                return (total - remaining) / size;
            }
            if (got == -1) {
                stream->flags |= 0x20u;
                return (total - remaining) / size;
            }
            remaining -= static_cast<std::uint32_t>(got);
            dest += got;
        } else {
            const std::uint32_t ch = rts_filbuf_1001b0ca(stream);
            if (ch == UINT32_MAX) {
                return (total - remaining) / size;
            }
            *dest++ = static_cast<std::uint8_t>(ch);
            bufsize = static_cast<std::uint32_t>(stream->buffer_size);
            --remaining;
        }
    }

    return count;
}

}

// === src/physics/rts_native_stream_open.cpp ===
namespace nr::physics {
namespace {
RtsFile* volatile& slot(RtsFile* volatile* table, std::uint32_t index) {
    return table[index];
}
std::uint8_t flags_byte(RtsFile* file) {
    return *reinterpret_cast<volatile std::uint8_t*>(&file->flags);
}
CRITICAL_SECTION* stream_lock(RtsFile* file) {
    return reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<std::uintptr_t>(file)+sizeof(RtsFile));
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
                auto* allocated=static_cast<RtsFile*>(rts_profile_crt_malloc_100191be(sizeof(RtsFile)+sizeof(CRITICAL_SECTION)));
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

// RTS 10017284..100172B4, 49 bytes (_fsopen).
RtsFile* __cdecl rts_open_stream_shared_10017284(const char* filename, const char* mode, std::int32_t sharing) {
    RtsFile* stream = rts_getstream_1001ad1a();
    if (stream == nullptr) {
        return nullptr;
    }
    RtsFile* result = rts_openfile_1001abaa(filename, mode, sharing, stream);
    rts_unlock_file(stream);
    return result;
}
}

// === src/physics/rts_native_descriptor_open.cpp ===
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
NR_ASSERT_LAYOUT_32((sizeof(OpenScratch)==28 && offsetof(OpenScratch,share_or_position)==12), "");
NR_ASSERT_LAYOUT_32((offsetof(OpenScratch,access)==16 && offsetof(OpenScratch,creation)==20 && offsetof(OpenScratch,flags)==27), "");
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
    const auto offset=(descriptor&31)*sizeof(RtsLowIo);
    const auto page=reinterpret_cast<std::uintptr_t>(*page_cell);
    const auto masked=static_cast<std::uint8_t>(*marker&0x48);
    *marker=masked;
    *reinterpret_cast<volatile std::uint8_t*>(page+offset+offsetof(RtsLowIo, flags))=low;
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
        auto* field=reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(*page_cell)+offset+offsetof(RtsLowIo, flags));
        *field|=0x20;
    }
    rts_unlock_handle_1001fc02(descriptor);
    return result;
}
}

// === src/physics/rts_native_descriptor_allocate.cpp ===
namespace nr::physics {
namespace {
std::uintptr_t address(const void* pointer) {return reinterpret_cast<std::uintptr_t>(pointer);}
RtsLowIo* entry(std::uintptr_t pointer) {return reinterpret_cast<RtsLowIo*>(pointer);}
constexpr std::size_t kLowIoPageBytes = 32u * sizeof(RtsLowIo);
}

// RTS 1001F89C..1001F9BE, 291 bytes. A rejected entry reloads its page end.
std::uint32_t __cdecl rts_alloc_osfhandle_1001f89c() {
    std::uint32_t result=UINT32_MAX;
    rts_profile_lock_1001a7ec(18);
    for (std::uint32_t page=0;page<64;++page) {
        auto* cell=&rts_lowio_pages_10059260[page];
        auto cursor=address(*cell);
        if (!cursor) {
            auto* memory=rts_profile_crt_malloc_100191be(static_cast<std::uint32_t>(kLowIoPageBytes));
            if (memory) {
                rts_lowio_limit_10059360+=32;
                *cell=memory;
                cursor=address(memory);
                auto end=cursor+kLowIoPageBytes;
                while (cursor<end) {
                    auto* record=entry(cursor);
                    record->flags&=0;
                    record->handle=INVALID_HANDLE_VALUE;
                    record->lock_initialized&=0;
                    *reinterpret_cast<volatile std::uint8_t*>(record->unknown_05)=10;
                    const auto base=address(*cell);
                    cursor+=sizeof(RtsLowIo);
                    end=base+kLowIoPageBytes;
                }
                result=page<<5;
                rts_lock_handle_1001fba3(result);
            }
            break;
        }
        auto end=cursor+kLowIoPageBytes;
        while (cursor<end) {
            auto* record=entry(cursor);
            if ((record->flags&1)==0) {
                if (record->lock_initialized==0) {
                    rts_profile_lock_1001a7ec(17);
                    if (record->lock_initialized==0) {
                        InitializeCriticalSection(&record->lock);
                        ++record->lock_initialized;
                    }
                    rts_profile_unlock_1001a84d(17);
                }
                auto* lock=&record->lock;
                EnterCriticalSection(lock);
                if ((record->flags&1)==0) {
                    record->handle=INVALID_HANDLE_VALUE;
                    const auto delta=static_cast<std::intptr_t>(cursor-address(*cell));
                    result=static_cast<std::uint32_t>(delta/static_cast<std::intptr_t>(sizeof(RtsLowIo)))+(page<<5);
                    if (result!=UINT32_MAX) goto done;
                    break;
                }
                LeaveCriticalSection(lock);
            }
            const auto base=address(*cell);
            cursor+=sizeof(RtsLowIo);
            end=base+kLowIoPageBytes;
        }
    }
done:
    rts_profile_unlock_1001a84d(18);
    return result;
}

// RTS 1001F9BF..1001FA3A, 124 bytes. Capture the handle before SetStdHandle.
std::int32_t __cdecl rts_set_osfhandle_1001f9bf(std::uint32_t descriptor,HANDLE volatile handle) {
    if (descriptor<rts_lowio_limit_10059360) {
        const auto page=static_cast<std::int32_t>(descriptor)>>5;
        auto* cell=&rts_lowio_pages_10059260[page];
        const auto offset=(descriptor&31)*sizeof(RtsLowIo);
        if (entry(address(*cell)+offset)->handle==INVALID_HANDLE_VALUE) {
            const auto type=*static_cast<volatile std::int32_t*>(&rts_application_type_10058b58);
            const auto captured=handle;
            if (type==1 && descriptor<3) {
                const DWORD standard=descriptor==0?STD_INPUT_HANDLE:descriptor==1?STD_OUTPUT_HANDLE:STD_ERROR_HANDLE;
                SetStdHandle(standard,captured);
            }
            entry(address(*cell)+offset)->handle=captured;
            return 0;
        }
    }
    *rts_errno()=9;
    *reinterpret_cast<volatile std::uint32_t*>(rts_doserrno())&=0;
    return -1;
}
}

// === src/physics/rts_native_descriptor_resize.cpp ===
namespace nr::physics {
namespace {
struct ResizeScratch {
    std::uint8_t bytes[4096];
    volatile std::uint32_t position;
};
NR_ASSERT_LAYOUT_32((sizeof(ResizeScratch)==4100 && offsetof(ResizeScratch,position)==4096), "");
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

// === src/physics/rts_native_fatal.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

// RTS 10016732.
extern "C" std::int32_t __cdecl rts_profile_purecall_10016732() {
    return nr::physics::rts_profile_crt_fatal_10017da5(25);
}

namespace nr::physics {
namespace {
__declspec(noinline) bool error_banner_needed() {
    const auto mode = *static_cast<volatile std::int32_t*>(&rts_error_mode_10058b54);
    return mode == 1 || (mode == 0 && *static_cast<volatile std::int32_t*>(&rts_application_type_10058b58) == 1);
}
}
// RTS 10017DA5. Keep the message word passed beside the exit code.
std::int32_t __cdecl rts_profile_crt_fatal_10017da5(std::int32_t message) {
    if (error_banner_needed()) rts_FF_MSGBANNER();
    auto pending = message;
    rts_write_message(pending);
    using ExitWithPendingWord = std::int32_t (__cdecl*)(std::int32_t, std::int32_t);
    const auto callback = reinterpret_cast<ExitWithPendingWord>(static_cast<RtsExitFunction volatile&>(rts_error_exit_1002c600));
    return callback(255, pending);
}
// RTS 1001C83D..1001C875, 57 bytes.
void __cdecl rts_FF_MSGBANNER() {
    if (error_banner_needed()) {
        rts_NMSG_WRITE(252);
        auto callback = *static_cast<volatile RtsTermFunction*>(&rts_error_banner_callback_10058d48);
        if (callback) callback();
        rts_NMSG_WRITE(255);
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/rts_native_exit.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr::physics {

// RTS 10018D75/10018D7E, nine bytes each.
__declspec(noinline) void __cdecl rts_lockexit() {
    rts_profile_lock_1001a7ec(13);
}

__declspec(noinline) void __cdecl rts_unlockexit() {
    rts_profile_unlock_1001a84d(13);
}

// RTS 10018D87, 26 bytes. The end home stays live across each callback.
__declspec(noinline) void __cdecl rts_initterm(RtsTermFunction* begin, RtsTermFunction* volatile end) {
    auto cursor = reinterpret_cast<std::uintptr_t>(begin);
    while (cursor < reinterpret_cast<std::uintptr_t>(end)) {
        const auto callback = *reinterpret_cast<RtsTermFunction volatile*>(cursor);
        if (callback != nullptr) callback();
        cursor += sizeof(RtsTermFunction);
    }
}

// RTS 10018CD0, 165 bytes. Only the callable-exit byte is published.
__declspec(noinline) void __cdecl rts_doexit(volatile std::int32_t code,
                                           volatile std::int32_t quick,
                                           volatile std::int32_t callable) {
    auto& process_exit = static_cast<volatile std::int32_t&>(rts_process_exit_10058b9c);
    auto& exit_in_progress = static_cast<volatile std::int32_t&>(rts_exit_in_progress_10058b98);
    auto& callable_exit = static_cast<volatile std::uint8_t&>(rts_callable_exit_10058b94);
    auto* volatile& begin = rts_onexit_begin_1005a390;
    auto* volatile& end = rts_onexit_end_1005a38c;

    rts_lockexit();
    if (process_exit == 1) {
        const auto status = static_cast<UINT>(code);
        TerminateProcess(GetCurrentProcess(), status);
    }
    const bool quick_exit = quick != 0;
    const auto callable_exit_value = callable;
    exit_in_progress = 1;
    callable_exit = static_cast<std::uint8_t>(callable_exit_value);
    if (!quick_exit) {
        const auto first = reinterpret_cast<std::uintptr_t>(begin);
        if (first != 0) {
            auto cursor = reinterpret_cast<std::uintptr_t>(end) - sizeof(RtsTermFunction);
            if (cursor >= first) {
                do {
                    const auto callback = *reinterpret_cast<RtsTermFunction volatile*>(cursor);
                    if (callback != nullptr) callback();
                    cursor -= sizeof(RtsTermFunction);
                } while (cursor >= reinterpret_cast<std::uintptr_t>(begin));
            }
        }
        rts_initterm(rts_preterm_1002b0f4, rts_preterm_1002b0f4 + 2);
    }
    rts_initterm(rts_term_1002b100, rts_term_1002b100 + 1);
    if (callable_exit_value != 0) {
        rts_unlockexit();
        return;
    }
    const auto status = static_cast<UINT>(code);
    process_exit = 1;
    // A real API call view keeps the native continuation if an interceptor returns.
    void (WINAPI* volatile exit_process)(UINT) = ExitProcess;
    exit_process(status);
}

// RTS 10018CA1, 17 bytes. Quick, non-callable termination.
__declspec(noinline) void __cdecl rts_exit(std::int32_t code) {
    rts_doexit(code, 1, 0);
}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/rts_native_message.cpp ===
namespace nr::physics {

// rts.dll 0x10021c64, 137 bytes (__crtMessageBoxA).
std::int32_t __cdecl rts_crtMessageBoxA(const char* text, const char* caption, std::uint32_t flags) {
    if (rts_message_box_10058dc8 == nullptr) {
        const HMODULE module = LoadLibraryA(rts_user_library_10026090);
        if (module == nullptr) {
            return 0;
        }
        rts_message_box_10058dc8 = GetProcAddress(module, rts_message_api_name_10026084);
        if (rts_message_box_10058dc8 == nullptr) {
            return 0;
        }
        rts_active_window_10058dcc = GetProcAddress(module, rts_active_api_name_10026074);
        rts_last_active_popup_10058dd0 = GetProcAddress(module, rts_popup_api_name_10026060);
    }
    HWND window = nullptr;
    if (rts_active_window_10058dcc != nullptr) {
        window = reinterpret_cast<HWND (WINAPI*)()>(rts_active_window_10058dcc)();
        if (window != nullptr && rts_last_active_popup_10058dd0 != nullptr) {
            window = reinterpret_cast<HWND (WINAPI*)(HWND)>(rts_last_active_popup_10058dd0)(window);
        }
    }
    return reinterpret_cast<int (WINAPI*)(HWND, LPCSTR, LPCSTR, UINT)>(rts_message_box_10058dc8)(
        window, text, caption, flags);
}

void rts_write_message(std::int32_t& error) {
    std::uint32_t index = 0;
    while (index < 18 && error != rts_runtime_messages_1002ce90[index].number) {
        ++index;
    }
    // Original final comparison reads the adjacent old-region owner when no entry matches.
    const std::int32_t number = index == 18
        ? static_cast<std::int32_t>(rts_profile_old_region_1002cf20[0])
        : rts_runtime_messages_1002ce90[index].number;
    if (error != number) {
        return;
    }
    const char* message = index == 18
        ? reinterpret_cast<const char*>(rts_profile_old_region_1002cf20[1])
        : rts_runtime_messages_1002ce90[index].text;
    if (rts_error_mode_10058b54 == 1 ||
        (rts_error_mode_10058b54 == 0 && rts_application_type_10058b58 == 1)) {
        const DWORD length = rts_strlen(message);
        WriteFile(GetStdHandle(STD_ERROR_HANDLE), message, length,
                  reinterpret_cast<DWORD*>(&error), nullptr);
        return;
    }
    if (error == 252) {
        return;
    }
    char filename[260];
    char buffer[160];
    if (GetModuleFileNameA(nullptr, filename, 260) == 0) {
        rts_strcpy(filename, rts_runtime_unknown_program_10025998);
    }
    char* program = filename;
    if (rts_strlen(filename) + 1 > 60) {
        program = filename + rts_strlen(filename) - 59;
        rts_strncpy(program, rts_runtime_ellipsis_10025994, 3);
    }
    rts_strcpy(buffer, rts_runtime_prefix_10025978);
    rts_strcat(buffer, program);
    rts_strcat(buffer, rts_runtime_separator_10025974);
    rts_strcat(buffer, message);
    rts_crtMessageBoxA(buffer, rts_runtime_title_1002594c, 0x12010);
}

// RTS 1001C876. WriteFile can replace the copied message number.
void __cdecl rts_NMSG_WRITE(std::int32_t error) {
    rts_write_message(error);
}

}

// === src/physics/rts_native_error_data.cpp ===
namespace nr::physics {



const char rts_runtime_title_1002594c[37] = "Microsoft Visual C++ Runtime Library";
const char rts_runtime_separator_10025974[3] = "\n\n";
const char rts_runtime_prefix_10025978[26] = "Runtime Error!\n\nProgram: ";
const char rts_runtime_ellipsis_10025994[4] = "...";
const char rts_runtime_unknown_program_10025998[23] = "<program name unknown>";
const char rts_popup_api_name_10026060[19] = "GetLastActivePopup";
const char rts_active_api_name_10026074[16] = "GetActiveWindow";
const char rts_message_api_name_10026084[12] = "MessageBoxA";
const char rts_user_library_10026090[11] = "user32.dll";

}

// === src/physics/rts_native_stdio_flush.cpp ===
namespace nr::physics {

// rts.dll 0x10016f86, nine bytes (_flushall).
std::int32_t __cdecl rts_flushall() { return rts_flushall_mode(1); }

// rts.dll 0x10016f8f, 164 bytes. Reload the real table after each native lock/callee.
std::int32_t __cdecl rts_flushall_mode(std::int32_t mode) {
    std::int32_t flushed = 0;
    std::int32_t result = 0;
    rts_profile_lock_1001a7ec(2);
    for (std::int32_t index = 0; index < rts_stream_limit_1005a380; ++index) {
        auto* stream = rts_stream_table_10059364[index];
        if (stream != nullptr && (*reinterpret_cast<const volatile std::uint8_t*>(&stream->flags) & 0x83) != 0) {
            rts_lock_file_index(index, stream);
            stream = rts_stream_table_10059364[index];
            const auto flags = stream->flags;
            if ((flags & 0x83) != 0) {
                if (mode == 1) {
                    if (rts_fflush_lk(stream) != -1) ++flushed;
                } else if (mode == 0 && (flags & 2) != 0) {
                    if (rts_fflush_lk(stream) == -1) result = -1;
                }
            }
            rts_unlock_file_index(index, rts_stream_table_10059364[index]);
        }
    }
    rts_profile_unlock_1001a84d(2);
    return mode == 1 ? flushed : result;
}

// rts.dll 0x10016efc, 46 bytes (_fflush_lk).
std::int32_t __cdecl rts_fflush_lk(RtsFile* stream) {
    if (rts_flush(stream) != 0) return -1;
    const auto flag_byte = reinterpret_cast<const volatile std::uint8_t*>(&stream->flags)[1];
    if ((flag_byte & 0x40) != 0) return rts_commit(stream->descriptor) != 0 ? -1 : 0;
    return 0;
}

// rts.dll 0x10016f2a, 92 bytes (_flush).
std::int32_t __cdecl rts_flush(RtsFile* stream) {
    std::int32_t result = 0;
    const auto flags = stream->flags;
    if ((flags & 3) == 2 && (flags & 0x108) != 0) {
        const auto base = stream->base;
        const auto pending = nr::physics::rts_ptr_to_u32(stream->cursor) - nr::physics::rts_ptr_to_u32(base);
        if (static_cast<std::int32_t>(pending) > 0) {
            const auto written = rts_write_1001a567(stream->descriptor, base, pending);
            if (static_cast<std::uint32_t>(written) == pending) {
                const auto current_flags = stream->flags;
                if ((current_flags & 0x80) != 0) stream->flags = current_flags & 0xfffffffd;
            } else {
                stream->flags |= 0x20;
                result = -1;
            }
        }
    }
    const auto reset_base = stream->base;
    stream->count = 0;
    stream->cursor = reset_base;
    return result;
}

}

// === src/physics/rts_native_stdio_lock.cpp ===
namespace nr::physics {

// rts.dll 0x1001a430, 47 bytes. The upper bound is the last record start, not its end.
void __cdecl rts_lock_file(RtsFile* stream) {
    const auto address = reinterpret_cast<std::uintptr_t>(stream);
    const auto first = reinterpret_cast<std::uintptr_t>(rts_iob_1002c860);
    if (address >= first && address <= first + 19 * sizeof(RtsFile)) {
        rts_profile_lock_1001a7ec(static_cast<std::int32_t>((address - first) / sizeof(RtsFile)) + 28);
    } else {
        EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(address + sizeof(RtsFile)));
    }
}

// rts.dll 0x1001a482, 47 bytes.
void __cdecl rts_unlock_file(RtsFile* stream) {
    const auto address = reinterpret_cast<std::uintptr_t>(stream);
    const auto first = reinterpret_cast<std::uintptr_t>(rts_iob_1002c860);
    if (address >= first && address <= first + 19 * sizeof(RtsFile)) {
        rts_profile_unlock_1001a84d(static_cast<std::int32_t>((address - first) / sizeof(RtsFile)) + 28);
    } else {
        LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(address + sizeof(RtsFile)));
    }
}

// rts.dll 0x1001a45f, 35 bytes. Preserve the original signed comparison.
void __cdecl rts_lock_file_index(std::int32_t index, RtsFile* stream) {
    if (index < 20) rts_profile_lock_1001a7ec(index + 28);
    else EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<std::uintptr_t>(stream) + sizeof(RtsFile)));
}

// rts.dll 0x1001a4b1, 35 bytes.
void __cdecl rts_unlock_file_index(std::int32_t index, RtsFile* stream) {
    if (index < 20) rts_profile_unlock_1001a84d(index + 28);
    else LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<std::uintptr_t>(stream) + sizeof(RtsFile)));
}

}

// === src/physics/rts_native_stdio_close.cpp ===
namespace nr::physics {

// rts.dll 0x1001a41c: 20-byte entry plus actual 129-byte tail at 0x1001f81b.
std::int32_t __cdecl rts_flushall_1001a41c() {
    const auto flushed = rts_flushall();
    if (rts_callable_exit_10058b94 == 0) return flushed;
    std::int32_t closed = 0;
    rts_profile_lock_1001a7ec(2);
    for (std::int32_t index = 3; index < rts_stream_limit_1005a380; ++index) {
        auto* stream = rts_stream_table_10059364[index];
        if (stream != nullptr) {
            if ((*reinterpret_cast<const volatile std::uint8_t*>(&stream->flags) & 0x83) != 0 &&
                rts_fclose(stream) != -1) ++closed;
            if (index >= 20) {
                stream = rts_stream_table_10059364[index];
                DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<std::uintptr_t>(stream) + sizeof(RtsFile)));
                rts_profile_crt_free_1001a9b6(rts_stream_table_10059364[index]);
                // Native 1001F881 reads the fresh table slot before clearing it.
                rts_stream_table_10059364[index] = nullptr;
            }
        }
    }
    rts_profile_unlock_1001a84d(2);
    return closed;
}

// rts.dll 0x10017207, 49 bytes (fclose).
std::int32_t __cdecl rts_fclose(RtsFile* stream) {
    if ((*reinterpret_cast<const volatile std::uint8_t*>(&stream->flags) & 0x40) != 0) {
        stream->flags &= 0u;
        return -1;
    }
    rts_lock_file(stream);
    const auto result = rts_fclose_lk(stream);
    rts_unlock_file(stream);
    return result;
}

// rts.dll 0x10017238, 76 bytes (_fclose_lk).
std::int32_t __cdecl rts_fclose_lk(RtsFile* stream) {
    std::int32_t result = -1;
    if ((*reinterpret_cast<const volatile std::uint8_t*>(&stream->flags) & 0x83) != 0) {
        result = rts_flush(stream);
        rts_freebuf(stream);
        if (rts_close(stream->descriptor) < 0) result = -1;
        else {
            const auto temporary = stream->temporary_name;
            if (temporary != nullptr) {
                rts_profile_crt_free_1001a9b6(temporary);
                // Native 10017276 clears the pointer with a DWORD read and write.
                *reinterpret_cast<volatile std::uint32_t*>(
                    reinterpret_cast<std::uintptr_t>(stream) + 0x1cu) &= 0u;
            }
        }
    }
    stream->flags &= 0u;
    return result;
}

// rts.dll 0x1001ab7f, 43 bytes (_freebuf). The flag update is a WORD operation.
void __cdecl rts_freebuf(RtsFile* stream) {
    const auto flags = stream->flags;
    if ((flags & 0x83) != 0 && (flags & 8) != 0) {
        rts_profile_crt_free_1001a9b6(stream->base);
        auto* low_flags = reinterpret_cast<volatile std::uint16_t*>(&stream->flags);
        *low_flags &= 0xfbf7;
        stream->cursor = nullptr;
        stream->base = nullptr;
        stream->count = 0;
    }
}

}

// === src/physics/rts_native_stdio_lowio.cpp ===
namespace nr::physics {
namespace {

std::uint8_t descriptor_flags(std::uint32_t descriptor) {
    return rts_lowio_entry(descriptor)->flags;
}

}

// rts.dll 0x1001a9ad, nine bytes (_doserrno).
std::uint32_t* __cdecl rts_doserrno() { return static_cast<std::uint32_t*>(rts_getptd()) + 3; }

// rts.dll 0x1001aa9f, 93 bytes (_close).
std::int32_t __cdecl rts_close(std::uint32_t descriptor) {
    if (descriptor < rts_lowio_limit_10059360 && (descriptor_flags(descriptor) & 1) != 0) {
        rts_lock_handle_1001fba3(descriptor);
        const auto result = rts_close_lk_1001aafc(descriptor);
        rts_unlock_handle_1001fc02(descriptor);
        return result;
    }
    *rts_errno() = 9;
    *rts_doserrno() = 0;
    return -1;
}

// rts.dll 0x1001a4d4, 147 bytes (_commit). Retain the second flag read after locking.
std::int32_t __cdecl rts_commit(std::uint32_t descriptor) {
    if (descriptor >= rts_lowio_limit_10059360 || (descriptor_flags(descriptor) & 1) == 0) {
        *rts_errno() = 9;
        return -1;
    }
    rts_lock_handle_1001fba3(descriptor);
    std::int32_t result = -1;
    if ((descriptor_flags(descriptor) & 1) != 0) {
        const auto handle = rts_get_osfhandle_1001faba(descriptor);
        const DWORD error = FlushFileBuffers(handle) == 0 ? GetLastError() : 0;
        if (error == 0) result = 0;
        else *rts_doserrno() = error;
    }
    if (result != 0) *rts_errno() = 9;
    rts_unlock_handle_1001fc02(descriptor);
    return result;
}

}

// === src/physics/rts_native_lowio_error.cpp ===
namespace nr::physics {


// rts.dll 0x1001a931, 115 bytes (_dosmaperr). The duplicate error-six entry stays in place.
void __cdecl rts_dosmaperr(std::uint32_t error) {
    *rts_doserrno() = error;
    for (std::uint32_t index = 0; index < 45; ++index) {
        if (error == rts_os_error_map_1002cba0[index].os_error) {
            auto* slot = rts_errno();
            const auto mapped = rts_os_error_map_1002cba0[index].c_error;
            *slot = mapped;
            return;
        }
    }
    if (error >= 19 && error <= 36) *rts_errno() = 13;
    else if (error >= 188 && error <= 202) *rts_errno() = 8;
    else *rts_errno() = 22;
}

}

// === src/physics/rts_native_lowio_handle.cpp ===
namespace nr::physics {

// rts.dll 0x1001faba, 66 bytes (_get_osfhandle).
HANDLE __cdecl rts_get_osfhandle_1001faba(std::uint32_t descriptor) {
    if (descriptor < rts_lowio_limit_10059360) {
        auto* entry = rts_lowio_entry(descriptor);
        if ((entry->flags & 1) != 0) return entry->handle;
    }
    *rts_errno() = 9;
    *rts_doserrno() = 0;
    return INVALID_HANDLE_VALUE;
}

// rts.dll 0x1001fa3b, 127 bytes (_free_osfhnd). Reload the page after SetStdHandle.
std::int32_t __cdecl rts_free_osfhandle_1001fa3b(std::uint32_t descriptor) {
    if (descriptor < rts_lowio_limit_10059360) {
        auto* entry = rts_lowio_entry(descriptor);
        if ((entry->flags & 1) != 0 && entry->handle != INVALID_HANDLE_VALUE) {
            if (rts_application_type_10058b58 == 1) {
                if (descriptor == 0) SetStdHandle(STD_INPUT_HANDLE, nullptr);
                else if (descriptor == 1) SetStdHandle(STD_OUTPUT_HANDLE, nullptr);
                else if (descriptor == 2) SetStdHandle(STD_ERROR_HANDLE, nullptr);
            }
            rts_lowio_entry(descriptor)->handle = INVALID_HANDLE_VALUE;
            return 0;
        }
    }
    *rts_errno() = 9;
    *rts_doserrno() = 0;
    return -1;
}

// rts.dll 0x1001aafc, 131 bytes (_close_lk).
std::int32_t __cdecl rts_close_lk_1001aafc(std::uint32_t descriptor) {
    DWORD error = 0;
    if (rts_get_osfhandle_1001faba(descriptor) != INVALID_HANDLE_VALUE) {
        bool shared = false;
        if (descriptor == 1 || descriptor == 2) {
            const auto stderr_handle = rts_get_osfhandle_1001faba(2);
            shared = rts_get_osfhandle_1001faba(1) == stderr_handle;
        }
        if (!shared) {
            const auto handle = rts_get_osfhandle_1001faba(descriptor);
            if (CloseHandle(handle) == 0) error = GetLastError();
        }
    }
    rts_free_osfhandle_1001fa3b(descriptor);
    rts_lowio_entry(descriptor)->flags = 0;
    if (error != 0) {
        rts_dosmaperr(error);
        return -1;
    }
    return 0;
}

// rts.dll 0x1001b057, 115 bytes (_lseek_lk).
std::int32_t __cdecl rts_lseek_lk_1001b057(std::uint32_t descriptor, std::int32_t distance, std::uint32_t origin) {
    const HANDLE handle = rts_get_osfhandle_1001faba(descriptor);
    if (handle == INVALID_HANDLE_VALUE) {
        *rts_errno() = 9;
        return -1;
    }

    const DWORD position = SetFilePointer(handle, distance, nullptr, origin);
    const DWORD error = (position == INVALID_SET_FILE_POINTER) ? GetLastError() : 0;
    if (error != 0) {
        rts_dosmaperr(error);
        return -1;
    }

    rts_lowio_entry(descriptor)->flags &= static_cast<std::uint8_t>(~0x02u);
    return static_cast<std::int32_t>(position);
}

}

// === src/physics/rts_native_lowio_lock.cpp ===
namespace nr::physics {

// rts.dll 0x1001fba3, 95 bytes (_lock_fhandle).
void __cdecl rts_lock_handle_1001fba3(std::uint32_t descriptor) {
    auto* entry = rts_lowio_entry(descriptor);
    if (entry->lock_initialized == 0) {
        rts_profile_lock_1001a7ec(0x11);
        if (entry->lock_initialized == 0) {
            InitializeCriticalSection(&entry->lock);
            ++entry->lock_initialized;
        }
        rts_profile_unlock_1001a84d(0x11);
    }
    EnterCriticalSection(&rts_lowio_entry(descriptor)->lock);
}

// rts.dll 0x1001fc02, 34 bytes (_unlock_fhandle).
void __cdecl rts_unlock_handle_1001fc02(std::uint32_t descriptor) {
    LeaveCriticalSection(&rts_lowio_entry(descriptor)->lock);
}

}

// === src/physics/rts_native_lowio_write.cpp ===
namespace nr::physics {

// rts.dll 0x1001a567, 101 bytes (_write).
std::int32_t __cdecl rts_write_1001a567(std::uint32_t descriptor, const void* buffer, std::uint32_t count) {
    if (descriptor < rts_lowio_limit_10059360 && (rts_lowio_entry(descriptor)->flags & 1) != 0) {
        rts_lock_handle_1001fba3(descriptor);
        const auto result = rts_write_lk_1001a5cc(descriptor, buffer, count);
        rts_unlock_handle_1001fc02(descriptor);
        return result;
    }
    *rts_errno() = 9;
    *rts_doserrno() = 0;
    return -1;
}

// rts.dll 0x1001a5cc, 395 bytes (_write_lk), with the original 1028-byte scratch extent.
std::int32_t __cdecl rts_write_lk_1001a5cc(std::uint32_t descriptor, const void* buffer, std::uint32_t count) {
    char translated[1028];
    volatile char* output = translated;
    std::uint32_t total = 0;
    std::uint32_t inserted = 0;
    DWORD written;
    if (count == 0) return 0;
    if ((rts_lowio_entry(descriptor)->flags & 0x20) != 0) rts_lseek_lk_1001b057(descriptor, 0, 2);
    DWORD error = 0;
    const auto* source = static_cast<const volatile char*>(buffer);
    if ((rts_lowio_entry(descriptor)->flags & 0x80) != 0) {
        std::uint32_t consumed = 0;
        for (;;) {
            std::uint32_t filled = 0;
            do {
                if (consumed >= count) break;
                const char byte = source[consumed++];
                if (byte == '\n') {
                    ++inserted;
                    output[filled++] = '\r';
                }
                output[filled++] = byte;
            } while (filled < 1024);
            const auto handle = rts_lowio_entry(descriptor)->handle;
            if (WriteFile(handle, translated, filled, &written, nullptr) == 0) {
                error = GetLastError();
                break;
            }
            total += written;
            if (static_cast<std::int32_t>(written) < static_cast<std::int32_t>(filled) || consumed >= count) break;
        }
    } else {
        const auto handle = rts_lowio_entry(descriptor)->handle;
        if (WriteFile(handle, buffer, count, &written, nullptr) == 0) error = GetLastError();
        else total = written;
    }
    // Original counts include insertions from a short or unwritten final chunk.
    if (total != 0) return static_cast<std::int32_t>(total - inserted);
    if (error != 0) {
        if (error == 5) {
            *rts_errno() = 9;
            *rts_doserrno() = 5;
        } else rts_dosmaperr(error);
        return -1;
    }
    if ((rts_lowio_entry(descriptor)->flags & 0x40) != 0 && source[0] == 0x1a) return 0;
    *rts_errno() = 28;
    *rts_doserrno() = 0;
    return -1;
}

}

// === src/physics/rts_native_io_initialize.cpp ===
namespace nr::physics {
namespace {

NR_ASSERT_LAYOUT_32((sizeof(STARTUPINFOA) == 68), "");
NR_ASSERT_LAYOUT_32((offsetof(STARTUPINFOA, cbReserved2) == 50), "");
NR_ASSERT_LAYOUT_32((offsetof(STARTUPINFOA, lpReserved2) == 52), "");

// Shared readable form of the two original page-initialization loops.
void initialize_page(void* page, void* volatile* owner) {
    auto cursor = reinterpret_cast<std::uintptr_t>(page);
    auto end = cursor + 32 * sizeof(RtsLowIo);
    while (cursor < end) {
        auto* entry = reinterpret_cast<RtsLowIo*>(cursor);
        entry->flags = 0;
        entry->handle = INVALID_HANDLE_VALUE;
        entry->lock_initialized = 0;
        entry->unknown_05[0] = 10;
        const auto next_base = reinterpret_cast<std::uintptr_t>(*owner);
        cursor += sizeof(RtsLowIo);
        end = next_base + 32 * sizeof(RtsLowIo);
    }
}

}

// rts.dll 0x1001ade2, 444 bytes (_ioinit). Retain the unchecked inherited-handle layout.
void __cdecl rts_ioinit() {
    auto* first_page = rts_profile_crt_malloc_100191be(32 * sizeof(RtsLowIo));
    if (first_page == nullptr) rts_profile_crt_fatal_10017da5(27);
    rts_lowio_pages_10059260[0] = first_page;
    rts_lowio_limit_10059360 = 32;
    initialize_page(first_page, &rts_lowio_pages_10059260[0]);
    STARTUPINFOA startup;
    GetStartupInfoA(&startup);
    const auto inherited_data = startup.cbReserved2 != 0 ? startup.lpReserved2 : nullptr;
    if (inherited_data != nullptr) {
        const auto raw_count = *reinterpret_cast<const volatile std::uint32_t*>(inherited_data);
        const auto* flags = reinterpret_cast<const volatile std::uint8_t*>(inherited_data) + 4;
        auto* handles = reinterpret_cast<const volatile HANDLE*>(reinterpret_cast<std::uintptr_t>(flags) + raw_count);
        auto inherited = static_cast<std::int32_t>(raw_count);
        if (inherited >= 2048) inherited = 2048;
        std::uint32_t page_index = 1;
        while (static_cast<std::int32_t>(rts_lowio_limit_10059360) < inherited) {
            auto* page = rts_profile_crt_malloc_100191be(32 * sizeof(RtsLowIo));
            if (page == nullptr) {
                inherited = static_cast<std::int32_t>(rts_lowio_limit_10059360);
                break;
            }
            rts_lowio_limit_10059360 += 32;
            rts_lowio_pages_10059260[page_index] = page;
            initialize_page(page, &rts_lowio_pages_10059260[page_index]);
            ++page_index;
        }
        for (std::int32_t descriptor = 0; descriptor < inherited; ++descriptor) {
            const auto handle = *handles;
            if (handle != INVALID_HANDLE_VALUE) {
                const auto inherited_flags = *flags;
                if ((inherited_flags & 1) != 0 &&
                    ((inherited_flags & 8) != 0 || GetFileType(handle) != FILE_TYPE_UNKNOWN)) {
                    auto* entry = rts_lowio_entry(static_cast<std::uint32_t>(descriptor));
                    entry->handle = *handles;
                    entry->flags = *flags;
                }
            }
            ++handles;
            ++flags;
        }
    }
    for (std::uint32_t descriptor = 0; descriptor < 3; ++descriptor) {
        auto* entry = rts_lowio_entry(descriptor);
        if (entry->handle == INVALID_HANDLE_VALUE) {
            entry->flags = 0x81;
            const DWORD standard = descriptor == 0 ? STD_INPUT_HANDLE : descriptor == 1 ? STD_OUTPUT_HANDLE : STD_ERROR_HANDLE;
            const auto handle = GetStdHandle(standard);
            DWORD type = FILE_TYPE_UNKNOWN;
            if (handle != INVALID_HANDLE_VALUE) type = GetFileType(handle);
            if (handle != INVALID_HANDLE_VALUE && type != FILE_TYPE_UNKNOWN) {
                type &= 0xff;
                entry->handle = handle;
                if (type == FILE_TYPE_CHAR) entry->flags |= 0x40;
                else if (type == FILE_TYPE_PIPE) entry->flags |= 8;
            } else entry->flags |= 0x40;
        } else entry->flags |= 0x80;
    }
    SetHandleCount(rts_lowio_limit_10059360);
}

}

// === src/physics/rts_native_io_terminate.cpp ===
namespace nr::physics {

// rts.dll 0x1001af9e, 84 bytes (_ioterm). The original leaves the descriptor limit untouched.
void __cdecl rts_ioterm() {
    for (std::uint32_t page = 0; page < 64; ++page) {
        auto cursor = reinterpret_cast<std::uintptr_t>(rts_lowio_pages_10059260[page]);
        if (cursor != 0) {
            auto end = cursor + 32 * sizeof(RtsLowIo);
            while (cursor < end) {
                auto* entry = reinterpret_cast<RtsLowIo*>(cursor);
                if (entry->lock_initialized != 0) DeleteCriticalSection(&entry->lock);
                const auto next_base = reinterpret_cast<std::uintptr_t>(rts_lowio_pages_10059260[page]);
                cursor += sizeof(RtsLowIo);
                end = next_base + 32 * sizeof(RtsLowIo);
            }
            rts_profile_crt_free_1001a9b6(rts_lowio_pages_10059260[page]);
            rts_lowio_pages_10059260[page] = nullptr;
        }
    }
}

}

// === src/physics/rts_native_stdio_initialize.cpp ===
namespace nr::physics {

// rts.dll 0x1001a374, 168 bytes (_initstdio). Preserve the original fallback and partial initialization.
void __cdecl rts_initstdio() {
    auto limit = rts_stream_limit_1005a380;
    if (limit == 0) {
        limit = 512;
        rts_stream_limit_1005a380 = limit;
    } else if (limit < 20) {
        limit = 20;
        rts_stream_limit_1005a380 = limit;
    }
    auto* table = static_cast<RtsFile* volatile*>(rts_calloc(static_cast<std::uint32_t>(limit), sizeof(RtsFile*)));
    rts_stream_table_10059364 = table;
    if (table == nullptr) {
        rts_stream_limit_1005a380 = 20;
        table = static_cast<RtsFile* volatile*>(rts_calloc(20, sizeof(RtsFile*)));
        rts_stream_table_10059364 = table;
        if (table == nullptr) rts_profile_crt_fatal_10017da5(26);
    }
    for (std::uint32_t index = 0; index < 20; ++index) {
        rts_stream_table_10059364[index] = &rts_iob_1002c860[index];
    }
    for (std::uint32_t descriptor = 0; descriptor < 3; ++descriptor) {
        const auto handle = rts_lowio_entry(descriptor)->handle;
        if (handle == INVALID_HANDLE_VALUE || handle == nullptr) {
            rts_iob_1002c860[descriptor].descriptor = 0xffffffff;
        }
    }
}

}

// === src/physics/rts_native_tls_initialize.cpp ===
namespace nr::physics {

// rts.dll 0x1001bfed, 84 bytes (_mtinit). Original failure paths retain prior allocations and locks.
std::int32_t __cdecl rts_mtinit() {
    rts_profile_initialize_locks_1001a757();
    const auto index = TlsAlloc();
    rts_profile_tls_index_1002ce88 = index;
    if (index == TLS_OUT_OF_INDEXES) return 0;
    auto* thread = static_cast<std::uint32_t*>(rts_calloc(1, 116));
    if (thread == nullptr) return 0;
    if (TlsSetValue(rts_profile_tls_index_1002ce88, thread) == 0) return 0;
    rts_initptd(thread);
    const auto id = GetCurrentThreadId();
    reinterpret_cast<volatile std::uint32_t*>(thread)[1] |= 0xffffffff;
    reinterpret_cast<volatile std::uint32_t*>(thread)[0] = id;
    return 1;
}

}

// === src/physics/rts_native_tls_terminate.cpp ===
namespace nr::physics {

// rts.dll 0x1001c041, 30 bytes (_mtterm). Capture the index after the actual lock destruction.
void __cdecl rts_mtterm() {
    rts_profile_destroy_locks_1001a780();
    const auto index = rts_profile_tls_index_1002ce88;
    if (index != TLS_OUT_OF_INDEXES) {
        TlsFree(index);
        *reinterpret_cast<volatile std::uint32_t*>(&rts_profile_tls_index_1002ce88) |= TLS_OUT_OF_INDEXES;
    }
}

}

// === src/physics/rts_native_thread_release.cpp ===
namespace nr::physics {
namespace {

// Shared readable form of the six original conditional buffer-release sequences.
void free_buffer(void* thread, std::uint32_t offset) {
    auto* bytes = static_cast<std::uint8_t*>(thread);
    const auto buffer = *reinterpret_cast<void* volatile*>(bytes + offset);
    if (buffer != nullptr) rts_profile_crt_free_1001a9b6(buffer);
}

}

// rts.dll 0x1001c0d9, 160 bytes (_freeptd). The original skips release when its TLS index is invalid.
void __cdecl rts_freeptd(void* thread) {
    const auto index = rts_profile_tls_index_1002ce88;
    if (index == TLS_OUT_OF_INDEXES) return;
    if (thread == nullptr) thread = TlsGetValue(index);
    if (thread != nullptr) {
        free_buffer(thread, 0x24);
        free_buffer(thread, 0x28);
        free_buffer(thread, 0x30);
        free_buffer(thread, 0x38);
        free_buffer(thread, 0x40);
        free_buffer(thread, 0x44);
        const auto actions = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(thread) + 0x50);
        if (actions != rts_XcptActTab) rts_profile_crt_free_1001a9b6(actions);
        rts_profile_crt_free_1001a9b6(thread);
    }
    // The native frees can change the canonical index; the original reloads it here.
    TlsSetValue(rts_profile_tls_index_1002ce88, nullptr);
}

}

// === src/physics/rts_native_crt_initialize.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr::physics {

// RTS 10017C2F, 217 bytes. The published version is reloaded after heap setup.
__declspec(noinline) std::int32_t __stdcall rts_CRT_INIT(HINSTANCE, std::uint32_t reason, void*) {
    auto& osver = static_cast<volatile std::uint32_t&>(rts_osver);
    auto& winmajor = static_cast<volatile std::uint32_t&>(rts_winmajor);
    auto& winminor = static_cast<volatile std::uint32_t&>(rts_winminor);
    auto& winver = static_cast<volatile std::uint32_t&>(rts_winver);
    auto& attach_count = static_cast<volatile std::int32_t&>(rts_dll_process_attach_count);
    auto& attach_bits = reinterpret_cast<volatile std::uint32_t&>(attach_count);
    auto& exit_in_progress = static_cast<volatile std::int32_t&>(rts_exit_in_progress_10058b98);

    if (reason == DLL_PROCESS_ATTACH) {
        osver = GetVersion();
        if (rts_profile_initialize_heap_1001c732(1) == 0) return 0;
        const auto version = osver;
        const auto minor = reinterpret_cast<const volatile std::uint8_t*>(&osver)[1];
        osver >>= 16;
        const auto major = version & 0xff;
        winmajor = major;
        winminor = minor;
        winver = (major << 8) + minor;
        if (rts_mtinit() == 0) {
            rts_profile_destroy_heap_1001c78f();
            return 0;
        }
        static_cast<char* volatile&>(rts_acmdln) = GetCommandLineA();
        static_cast<char* volatile&>(rts_environment_block) = rts_crtGetEnvironmentStringsA();
        rts_ioinit();
        rts_setargv();
        rts_setenvp();
        rts_cinit();
        ++attach_bits;
        return 1;
    }
    if (reason == DLL_PROCESS_DETACH) {
        if (attach_count <= 0) return 0;
        --attach_bits;
        if (exit_in_progress == 0) rts_cexit();
        rts_ioterm();
        rts_mtterm();
        rts_profile_destroy_heap_1001c78f();
    } else if (reason == DLL_THREAD_DETACH) {
        rts_freeptd(nullptr);
    }
    return 1;
}

// RTS 10018C63, 45 bytes. The real iterator consumes two formal words per call.
__declspec(noinline) void __cdecl rts_cinit() {
    const auto initialize_fp = static_cast<RtsTermFunction volatile&>(rts_fp_initialization);
    if (initialize_fp != nullptr) initialize_fp();
    rts_initterm(rts_crt_initializers, rts_crt_initializers + 4);
    rts_initterm(rts_cpp_initializers, rts_cpp_initializers + 55);
}

// RTS 10018CB2, 15 bytes. Full cleanup with a callable return.
__declspec(noinline) void __cdecl rts_cexit() {
    rts_doexit(0, 0, 1);
}

// RTS 10021A15, 28 bytes. The real backend result is deliberately ignored.
__declspec(noinline) void __cdecl rts_initmbctable() {
    auto& initialized = static_cast<volatile std::int32_t&>(rts_mbctable_initialized);
    if (initialized == 0) {
        rts_setmbcp_1002162d(-3);
        initialized = 1;
    }
}

// RTS 1001C837, 6 bytes. The genuine default callback returns one.
__declspec(noinline) std::int32_t __stdcall rts_DllMain_1001c837(HINSTANCE, std::uint32_t, void*) {
    return 1;
}

// RTS 10017D08, 157 bytes. Reload the raw hook after CRT teardown.
__declspec(noinline) std::int32_t __stdcall rts_DllMainCRTStartup_10017d08(
    HINSTANCE module, std::uint32_t reason, void* reserved) {
    if (reason == DLL_PROCESS_DETACH &&
        static_cast<volatile std::int32_t&>(rts_dll_process_attach_count) == 0) return 0;

    if (reason == DLL_PROCESS_ATTACH || reason == DLL_THREAD_ATTACH) {
        const auto hook = static_cast<RtsDllEntry volatile&>(rts_raw_dll_main_1005a398);
        if (hook != nullptr && hook(module, reason, reserved) == 0) return 0;
        if (rts_CRT_INIT(module, reason, reserved) == 0) return 0;
    }

    auto result = rts_DllMain_1001c837(module, reason, reserved);
    if (reason == DLL_PROCESS_ATTACH && result == 0) {
        rts_CRT_INIT(module, DLL_PROCESS_DETACH, reserved);
    }
    if (reason == DLL_PROCESS_DETACH || reason == DLL_THREAD_DETACH) {
        if (rts_CRT_INIT(module, reason, reserved) == 0) result = 0;
        if (result != 0) {
            const auto hook = static_cast<RtsDllEntry volatile&>(rts_raw_dll_main_1005a398);
            if (hook != nullptr) result = hook(module, reason, reserved);
        }
    }
    return result;
}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/rts_native_environment.cpp ===
namespace nr::physics {

// rts.dll 0x1001c48b, 306 bytes (__crtGetEnvironmentStringsA). The first successful probe selects the API.
char* __cdecl rts_crtGetEnvironmentStringsA() {
    WCHAR* wide = nullptr;
    char* narrow = nullptr;
    const auto api = rts_environment_api;
    if (api == 0) {
        wide = GetEnvironmentStringsW();
        if (wide != nullptr) {
            rts_environment_api = 1;
        } else {
            narrow = GetEnvironmentStringsA();
            if (narrow == nullptr) return nullptr;
            rts_environment_api = 2;
        }
    } else if (api != 1 && api != 2) {
        return nullptr;
    }
    if (wide != nullptr || api == 1) {
        if (wide == nullptr) wide = GetEnvironmentStringsW();
        if (wide == nullptr) return nullptr;
        auto* end = wide;
        if (*reinterpret_cast<volatile WCHAR*>(end) != 0) {
            do {
                do { ++end; } while (*reinterpret_cast<volatile WCHAR*>(end) != 0);
                ++end;
            } while (*reinterpret_cast<volatile WCHAR*>(end) != 0);
        }
        const auto count = (static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(end) -
                            reinterpret_cast<std::uintptr_t>(wide)) >> 1) + 1;
        const auto size = WideCharToMultiByte(0, 0, wide, count, nullptr, 0, nullptr, nullptr);
        char* result = nullptr;
        if (size != 0) {
            result = static_cast<char*>(rts_profile_crt_malloc_100191be(static_cast<std::uint32_t>(size)));
            if (result != nullptr && WideCharToMultiByte(0, 0, wide, count, result, size, nullptr, nullptr) == 0) {
                rts_profile_crt_free_1001a9b6(result);
                result = nullptr;
            }
        }
        FreeEnvironmentStringsW(wide);
        return result;
    }
    if (narrow == nullptr) narrow = GetEnvironmentStringsA();
    if (narrow == nullptr) return nullptr;
    auto* end = narrow;
    if (*reinterpret_cast<volatile char*>(end) != 0) {
        do {
            do { ++end; } while (*reinterpret_cast<volatile char*>(end) != 0);
            ++end;
        } while (*reinterpret_cast<volatile char*>(end) != 0);
    }
    const auto size = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(end) -
                                               reinterpret_cast<std::uintptr_t>(narrow) + 1);
    auto* result = static_cast<char*>(rts_profile_crt_malloc_100191be(size));
    if (result != nullptr) rts_memcpy_1001b3f0(result, narrow, size);
    FreeEnvironmentStringsA(narrow);
    return result;
}

// rts.dll 0x1001c185, 185 bytes (_setenvp). The original dereferences a null environment block on failure.
void __cdecl rts_setenvp() {
    if (rts_mbctable_initialized == 0) rts_initmbctable();
    auto* cursor = rts_environment_block;
    std::uint32_t count = 0;
    for (;;) {
        const auto first = *reinterpret_cast<volatile char*>(cursor);
        if (first == 0) break;
        if (first != '=') ++count;
        cursor += rts_strlen(cursor) + 1;
    }
    auto** output = static_cast<char**>(rts_profile_crt_malloc_100191be((count + 1u) * sizeof(char*)));
    rts_environ = output;
    if (output == nullptr) rts_profile_crt_fatal_10017da5(9);
    cursor = rts_environment_block;
    while (*reinterpret_cast<volatile char*>(cursor) != 0) {
        const auto size = rts_strlen(cursor) + 1;
        if (*reinterpret_cast<volatile char*>(cursor) != '=') {
            auto* copy = static_cast<char*>(rts_profile_crt_malloc_100191be(size));
            *output = copy;
            if (copy == nullptr) rts_profile_crt_fatal_10017da5(9);
            rts_strcpy(*output, cursor);
            ++output;
        }
        cursor += size;
    }
    rts_profile_crt_free_1001a9b6(rts_environment_block);
    rts_environment_block = nullptr;
    *output = nullptr;
    rts_environment_initialized = 1;
}

}

// === src/physics/rts_native_arguments.cpp ===
namespace nr::physics {

// rts.dll 0x1001c23e, 153 bytes (_setargv). Both passes use the actual multibyte classification table.
void __cdecl rts_setargv() {
    if (rts_mbctable_initialized == 0) rts_initmbctable();
    GetModuleFileNameA(nullptr, rts_module_filename, 260);
    const auto* command = reinterpret_cast<const std::uint8_t*>(rts_acmdln);
    rts_pgmptr = rts_module_filename;
    const auto* input = reinterpret_cast<const std::uint8_t*>(rts_module_filename);
    if (*reinterpret_cast<const volatile std::uint8_t*>(command) != 0) input = command;
    std::int32_t arguments;
    std::int32_t characters;
    rts_parse_cmdline(input, nullptr, nullptr, &arguments, &characters);
    const auto size = static_cast<std::uint32_t>(characters) +
                      static_cast<std::uint32_t>(arguments) * static_cast<std::uint32_t>(sizeof(char*));
    auto** result = static_cast<char**>(rts_profile_crt_malloc_100191be(size));
    if (result == nullptr) rts_profile_crt_fatal_10017da5(8);
    auto* text = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(result) +
                                       static_cast<std::size_t>(static_cast<std::uint32_t>(arguments)) * sizeof(char*));
    rts_parse_cmdline(input, result, text, &arguments, &characters);
    rts_argv = result;
    rts_argc = static_cast<std::int32_t>(static_cast<std::uint32_t>(arguments) - 1);
}

// rts.dll 0x1001c2d7, 436 bytes (parse_cmdline). The quoted-program count pass retains its original lead-byte advance.
void __cdecl rts_parse_cmdline(const std::uint8_t* command, char** argv, char* destination,
                               std::int32_t* argument_count, std::int32_t* character_count) {
    auto* input = reinterpret_cast<const volatile std::uint8_t*>(command);
    auto* output = reinterpret_cast<volatile std::uint8_t*>(destination);
    auto* arguments = reinterpret_cast<volatile std::uint32_t*>(argument_count);
    auto* characters = reinterpret_cast<volatile std::uint32_t*>(character_count);
    auto* pointers = reinterpret_cast<char* volatile*>(argv);
    *characters &= 0;
    *arguments = 1;
    if (pointers != nullptr) {
        *pointers++ = const_cast<char*>(reinterpret_cast<const volatile char*>(output));
    }
    if (*input == '"') {
        for (;;) {
            const auto byte = input[1];
            ++input;
            if (byte == '"' || byte == 0) break;
            if ((reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[byte + 1] & 4) != 0) {
                ++*characters;
                if (output != nullptr) {
                    *output++ = *input;
                    ++input;
                }
            }
            ++*characters;
            if (output != nullptr) *output++ = *input;
        }
        ++*characters;
        if (output != nullptr) {
            *output &= 0;
            ++output;
        }
        if (*input == '"') ++input;
    } else {
        for (;;) {
            ++*characters;
            if (output != nullptr) *output++ = *input;
            const auto byte = *input++;
            if ((reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[byte + 1] & 4) != 0) {
                ++*characters;
                if (output != nullptr) *output++ = *input;
                ++input;
            }
            if (byte == ' ' || byte == 0 || byte == '\t') {
                if (byte == 0) --input;
                else if (output != nullptr) output[-1] &= 0;
                break;
            }
        }
    }
    bool quoted = false;
    while (*input != 0) {
        for (;;) {
            const auto byte = *input;
            if (byte != ' ' && byte != '\t') break;
            ++input;
        }
        if (*input == 0) break;
        if (pointers != nullptr) *pointers++ = const_cast<char*>(reinterpret_cast<const volatile char*>(output));
        ++*arguments;
        for (;;) {
            bool copy = true;
            std::uint32_t slashes = 0;
            while (*input == '\\') {
                ++input;
                ++slashes;
            }
            if (*input == '"') {
                if ((slashes & 1) == 0) {
                    if (quoted && input[1] == '"') ++input;
                    else copy = false;
                    quoted = !quoted;
                }
                slashes >>= 1;
            }
            while (slashes != 0) {
                if (output != nullptr) *output++ = '\\';
                ++*characters;
                --slashes;
            }
            const auto byte = *input;
            if (byte == 0 || (!quoted && (byte == ' ' || byte == '\t'))) break;
            if (copy) {
                if (output != nullptr) {
                    if ((reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[byte + 1] & 4) != 0) {
                        *output++ = byte;
                        ++input;
                        ++*characters;
                    }
                    *output++ = *input;
                } else if ((reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[byte + 1] & 4) != 0) {
                    ++input;
                    ++*characters;
                }
                ++*characters;
            }
            ++input;
        }
        if (output != nullptr) {
            *output &= 0;
            ++output;
        }
        ++*characters;
    }
    if (pointers != nullptr) *reinterpret_cast<volatile std::uint32_t*>(pointers) &= 0;
    ++*arguments;
}

}

// === src/physics/rts_native_multibyte.cpp ===
namespace nr::physics {
namespace {

void clear_classification() {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(rts_mbctype);
    for (std::uint32_t i = 0; i < 64; ++i) words[i] = 0;
    reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[256] = 0;
}

}

// rts.dll 0x100217da, 74 bytes (GetCodePage), including the two actual native API tails.
std::uint32_t __cdecl rts_GetCodePage(std::int32_t requested) {
    *reinterpret_cast<volatile std::uint32_t*>(&rts_mbcp_default) &= 0;
    if (requested == -2) {
        rts_mbcp_default = 1;
        return GetOEMCP();
    }
    if (requested == -3) {
        rts_mbcp_default = 1;
        return GetACP();
    }
    if (requested == -4) {
        const auto codepage = rts_locale_codepage;
        rts_mbcp_default = 1;
        return codepage;
    }
    return static_cast<std::uint32_t>(requested);
}

// rts.dll 0x10021824, 51 bytes (CPtoLCID).
std::uint32_t __cdecl rts_CPtoLCID(std::uint32_t codepage) {
    switch (codepage) {
    case 932: return 0x411;
    case 936: return 0x804;
    case 949: return 0x412;
    case 950: return 0x404;
    default: return 0;
    }
}

// rts.dll 0x10021857, 41 bytes (setSBCS). This reset does not clear the separate case-map owner.
void __cdecl rts_setSBCS() {
    clear_classification();
    rts_mbcodepage = 0;
    rts_ismbcodepage = 0;
    rts_mblcid = 0;
    rts_mbulinfo[0] = 0;
    rts_mbulinfo[1] = 0;
    rts_mbulinfo[2] = 0;
}

// rts.dll 0x1002162d, 429 bytes (_setmbcp). Every return releases actual lock twenty-five.
std::int32_t __cdecl rts_setmbcp_1002162d(std::int32_t requested) {
    rts_profile_lock_1001a7ec(25);
    const auto codepage = rts_GetCodePage(requested);
    if (codepage == rts_mbcodepage) {
        rts_profile_unlock_1001a84d(25);
        return 0;
    }
    if (codepage != 0) {
        std::uint32_t record = 0;
        while (record < 5 && reinterpret_cast<volatile RtsCodePageRecord*>(rts_code_page_records)[record].codepage != codepage) ++record;
        if (record < 5) {
            clear_classification();
            for (std::uint32_t group = 0; group < 4; ++group) {
                auto* range = reinterpret_cast<volatile std::uint8_t*>(rts_code_page_records[record].ranges[group]);
                if (range[0] != 0) {
                    do {
                        const auto end = range[1];
                        if (end == 0) break;
                        std::uint32_t character = range[0];
                        if (character <= end) {
                            const auto flags = reinterpret_cast<volatile std::uint8_t*>(rts_mbctype_flags)[group];
                            do {
                                reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[character + 1] |= flags;
                                ++character;
                            } while (character <= end);
                        }
                        range += 2;
                    } while (range[0] != 0);
                }
            }
            rts_ismbcodepage = 1;
            rts_mbcodepage = codepage;
            const auto locale = rts_CPtoLCID(codepage);
            auto* info = reinterpret_cast<volatile std::uint32_t*>(rts_code_page_records[record].case_info);
            auto* target = reinterpret_cast<volatile std::uint32_t*>(rts_mbulinfo);
            target[0] = info[0];
            target[1] = info[1];
            *reinterpret_cast<volatile std::uint32_t*>(&rts_mblcid) = locale;
            target[2] = info[2];
        } else {
            CPINFO info;
            if (GetCPInfo(codepage, &info) == 1) {
                *reinterpret_cast<volatile std::uint32_t*>(&rts_mblcid) &= 0;
                clear_classification();
                rts_mbcodepage = codepage;
                if (info.MaxCharSize > 1) {
                    if (info.LeadByte[0] != 0) {
                        auto* range = info.LeadByte + 1;
                        do {
                            const auto end = *range;
                            if (end == 0) break;
                            for (std::uint32_t character = range[-1]; character <= end; ++character) {
                                reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[character + 1] |= 4;
                            }
                            range += 2;
                        } while (range[-1] != 0);
                    }
                    for (std::uint32_t character = 1; character < 255; ++character) {
                        reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[character + 1] |= 8;
                    }
                    rts_mblcid = rts_CPtoLCID(codepage);
                    rts_ismbcodepage = 1;
                } else {
                    *reinterpret_cast<volatile std::uint32_t*>(&rts_ismbcodepage) &= 0;
                }
                rts_mbulinfo[0] = 0;
                rts_mbulinfo[1] = 0;
                rts_mbulinfo[2] = 0;
            } else if (rts_mbcp_default == 0) {
                rts_profile_unlock_1001a84d(25);
                return -1;
            } else {
                rts_setSBCS();
            }
        }
    } else {
        rts_setSBCS();
    }
    rts_setSBUpLow();
    rts_profile_unlock_1001a84d(25);
    return 0;
}

// rts.dll 0x10021880, 389 bytes (setSBUpLow). Wrapper failure leaves the original partial local arrays untouched.
void __cdecl rts_setSBUpLow() {
    CPINFO info;
    if (GetCPInfo(rts_mbcodepage, &info) == 1) {
        char input[256];
        char lower[256];
        char upper[256];
        std::uint16_t classification[256];
        for (std::uint32_t i = 0; i < 256; ++i) reinterpret_cast<volatile std::uint8_t*>(input)[i] = static_cast<std::uint8_t>(i);
        input[0] = ' ';
        auto start = info.LeadByte[0];
        if (start != 0) {
            auto* range = info.LeadByte + 1;
            do {
                const auto end = *range;
                if (start <= end) {
                    const auto count = std::uint32_t(end) - start + 1;
                    auto* cursor = input + start;
                    for (std::uint32_t words = count >> 2; words != 0; --words) {
                        *reinterpret_cast<volatile std::uint32_t*>(cursor) = 0x20202020;
                        cursor += 4;
                    }
                    for (std::uint32_t bytes = count & 3; bytes != 0; --bytes) *reinterpret_cast<volatile char*>(cursor++) = ' ';
                }
                range += 2;
                start = range[-1];
            } while (start != 0);
        }
        rts_crtGetStringTypeA(1, input, 256, classification, rts_mbcodepage, rts_mblcid, 0);
        rts_crtLCMapStringA(rts_mblcid, 256, input, 256, lower, 256, rts_mbcodepage, 0);
        rts_crtLCMapStringA(rts_mblcid, 512, input, 256, upper, 256, rts_mbcodepage, 0);
        for (std::uint32_t i = 0; i < 256; ++i) {
            const auto type = reinterpret_cast<volatile std::uint16_t*>(classification)[i];
            if ((type & 1) != 0) {
                reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[i + 1] |= 0x10;
                rts_mbcasemap[i] = reinterpret_cast<volatile std::uint8_t*>(lower)[i];
            } else if ((type & 2) != 0) {
                reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[i + 1] |= 0x20;
                rts_mbcasemap[i] = reinterpret_cast<volatile std::uint8_t*>(upper)[i];
            } else {
                reinterpret_cast<volatile std::uint8_t*>(rts_mbcasemap)[i] &= 0;
            }
        }
    } else {
        for (std::uint32_t i = 0; i < 256; ++i) {
            if (i >= 'A' && i <= 'Z') {
                reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[i + 1] |= 0x10;
                rts_mbcasemap[i] = static_cast<std::uint8_t>(i + 32);
            } else if (i >= 'a' && i <= 'z') {
                reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[i + 1] |= 0x20;
                rts_mbcasemap[i] = static_cast<std::uint8_t>(i - 32);
            } else {
                reinterpret_cast<volatile std::uint8_t*>(rts_mbcasemap)[i] &= 0;
            }
        }
    }
}

}

// === src/physics/rts_native_onexit_initialize.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr::physics {

// RTS 100167CB, 47 bytes. Publish before failure handling and reload after writes.
__declspec(noinline) void __cdecl rts_initialize_onexit_100167cb() {
    auto* volatile& begin = rts_onexit_begin_1005a390;
    auto* volatile& end = rts_onexit_end_1005a38c;
    auto* buffer = static_cast<RtsTermFunction*>(rts_profile_crt_malloc_100191be(0x80));
    begin = buffer;
    if (buffer == nullptr) {
        rts_profile_crt_fatal_10017da5(0x18);
        buffer = begin;
    }
    *reinterpret_cast<volatile std::uint32_t*>(buffer) &= 0u;
    end = begin;
}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/rts_native_copy.cpp ===
namespace nr::physics {
namespace {

void copy_byte(std::uint32_t destination, std::uint32_t source) {
    const auto value = *reinterpret_cast<const volatile std::uint8_t*>(source);
    *reinterpret_cast<volatile std::uint8_t*>(destination) = value;
}

void copy_word(std::uint32_t destination, std::uint32_t source) {
    const auto value = *reinterpret_cast<const volatile std::uint32_t*>(source);
    *reinterpret_cast<volatile std::uint32_t*>(destination) = value;
}

}

// rts.dll 0x1001b3f0, 821 physical bytes: 664 instruction bytes, 120 table bytes, and 37 padding bytes.
void* __cdecl rts_memcpy_1001b3f0(void* destination, const void* source, std::uint32_t count) {
#ifndef _WIN32
    return std::memmove(destination, source, count);
#else
    auto output = nr::physics::rts_ptr_to_u32(destination);
    auto input = nr::physics::rts_ptr_to_u32(source);
    const auto end = input + count;
    if (output > input && output < end) {
        input += count - 4;
        output += count - 4;
        const auto alignment = output & 3;
        if (alignment != 0 && count >= 4) {
            for (std::uint32_t i = 0; i < alignment; ++i) copy_byte(output + 3 - i, input + 3 - i);
            input -= alignment;
            output -= alignment;
            count -= alignment;
        }
        const auto words = count >> 2;
        const auto tail = count & 3;
        if (words >= 8) {
            for (std::uint32_t i = 0; i < words; ++i) {
                copy_word(output, input);
                output -= 4;
                input -= 4;
            }
        } else {
            // The original negative word index selects the complete eight-entry backward table.
            switch (words) {
            case 7: copy_word(output - words * 4 + 28, input - words * 4 + 28); [[fallthrough]];
            case 6: copy_word(output - words * 4 + 24, input - words * 4 + 24); [[fallthrough]];
            case 5: copy_word(output - words * 4 + 20, input - words * 4 + 20); [[fallthrough]];
            case 4: copy_word(output - words * 4 + 16, input - words * 4 + 16); [[fallthrough]];
            case 3: copy_word(output - words * 4 + 12, input - words * 4 + 12); [[fallthrough]];
            case 2: copy_word(output - words * 4 + 8, input - words * 4 + 8); [[fallthrough]];
            case 1: copy_word(output - words * 4 + 4, input - words * 4 + 4); [[fallthrough]];
            case 0: break;
            }
            output -= words * 4;
            input -= words * 4;
        }
        for (std::uint32_t i = 0; i < tail; ++i) copy_byte(output + 3 - i, input + 3 - i);
    } else {
        const auto alignment = output & 3;
        if (alignment != 0 && count >= 4) {
            const auto leading = 4 - alignment;
            for (std::uint32_t i = 0; i < leading; ++i) copy_byte(output + i, input + i);
            output += leading;
            input += leading;
            count -= leading;
        }
        const auto words = count >> 2;
        const auto tail = count & 3;
        if (words >= 8) {
            for (std::uint32_t i = 0; i < words; ++i) {
                copy_word(output, input);
                output += 4;
                input += 4;
            }
        } else {
            switch (words) {
            case 7: copy_word(output + words * 4 - 28, input + words * 4 - 28); [[fallthrough]];
            case 6: copy_word(output + words * 4 - 24, input + words * 4 - 24); [[fallthrough]];
            case 5: copy_word(output + words * 4 - 20, input + words * 4 - 20); [[fallthrough]];
            case 4: copy_word(output + words * 4 - 16, input + words * 4 - 16); [[fallthrough]];
            case 3: copy_word(output + words * 4 - 12, input + words * 4 - 12); [[fallthrough]];
            case 2: copy_word(output + words * 4 - 8, input + words * 4 - 8); [[fallthrough]];
            case 1: copy_word(output + words * 4 - 4, input + words * 4 - 4); [[fallthrough]];
            case 0: break;
            }
            output += words * 4;
            input += words * 4;
        }
        for (std::uint32_t i = 0; i < tail; ++i) copy_byte(output + i, input + i);
    }
    return destination;
#endif
}

}

// === src/physics/rts_native_float_startup_data.cpp ===
namespace nr::physics {

// rts.dll 0x100255b0/0x100255b8/0x100255c0, exact original double values.
const double rts_fdiv_threshold = 1.0;
const double rts_fdiv_numerator = 4195835.0;
const double rts_fdiv_denominator = 3145727.0;
// rts.dll 0x100255c8/0x100255e4, exact original native API query names.
const char rts_processor_feature_name[26] = "IsProcessorFeaturePresent";
const char rts_processor_library[9] = "KERNEL32";

}

// === src/physics/rts_native_float_conversion_data.cpp ===
namespace nr::physics {

const double rts_float_zero_100255f0 = 0.0;
const char rts_exponent_template_100255f8[6] = "e+000";

}

// === src/physics/rts_native_tolower.cpp ===
#ifdef _WIN32
#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);
#endif

namespace nr::physics {
// RTS 10017968: publish the result before cleanup, then read the public slot again.
std::int32_t __cdecl rts_tolower_10017968(std::int32_t) {
    using U = std::uint32_t;
    auto* const home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U locale = *reinterpret_cast<const volatile U*>(&rts_profile_locale_ids_10058c1c[2]);
    if (locale == 0) {
        const auto input = static_cast<std::int32_t>(home[0]);
        return input >= 'A' && input <= 'Z' ? input + 32 : input;
    }
    auto* const readers = reinterpret_cast<volatile LONG*>(&rts_profile_locale_readers_10059254);
    InterlockedIncrement(readers);
    const auto writers = *reinterpret_cast<const volatile std::int32_t*>(&rts_profile_locale_writers_10059250);
    // Keep the genuine import target captured before either cleanup branch.
    LONG (WINAPI* volatile decrement)(volatile LONG*) = InterlockedDecrement;
    const bool locked = writers != 0;
    if (locked) {
        decrement(readers);
        rts_profile_lock_1001a7ec(19);
    }
    const auto input = static_cast<std::int32_t>(home[0]);
    home[0] = static_cast<U>(rts_profile_tolower_100179d7(input));
    if (locked)
        rts_profile_unlock_1001a84d(19);
    else
        decrement(readers);
    return static_cast<std::int32_t>(home[0]);
}
}

// === src/physics/rts_native_cropzeros.cpp ===
namespace nr::physics {

// rts.dll 0x10019f73, 78 bytes.
void __cdecl rts_cropzeros_10019f73(char* text) {
    const auto decimal = *reinterpret_cast<volatile char*>(&rts_decimal_point_1002c840);
    char current = rts_float_read(text);
    while (current != 0 && current != decimal) current = rts_float_read(++text);
    current = rts_float_read(text++);
    if (current == 0) return;
    current = rts_float_read(text);
    while (current != 0 && current != 'e' && current != 'E') current = rts_float_read(++text);
    char* tail = text;
    do { --text; } while (rts_float_read(text) == '0');
    if (rts_float_read(text) == decimal) --text;
    do {
        current = rts_float_read(tail++);
        rts_float_byte(++text) = current;
    } while (current != 0);
}

}

// === src/physics/rts_native_float_vector.cpp ===
namespace nr::physics {

// rts.dll 0x1001a2c9, 81 bytes. The caller uses only the output buffer.
void __cdecl rts_cfltcvt_1001a2c9(const double* value, char* buffer, std::int32_t format,
                                 std::int32_t precision, std::int32_t capitals) {
    if (format == 'e' || format == 'E') rts_cftoe_1001a017(value, buffer, precision, capitals);
    else if (format == 'f') rts_cftof_1001a13a(value, buffer, precision);
    else rts_cftog_1001a236(value, buffer, precision, capitals);
}

// rts.dll 0x10019fd9, 62 bytes.
void __cdecl rts_fassign_10019fd9(std::int32_t is_double, void* destination, const char* text) {
    auto* output = static_cast<volatile std::uint32_t*>(destination);
    if (is_double != 0) {
        std::uint32_t converted[2];
        rts_atodbl_1001f188(converted, text);
        output[0] = converted[0];
        output[1] = converted[1];
    } else {
        rts_atoflt_1001f1e3(&text, text);
        output[0] = *reinterpret_cast<volatile std::uint32_t*>(&text);
    }
}

// rts.dll 0x10019f19, 90 bytes.
void __cdecl rts_forcdecpt_10019f19(char* text) {
    if (rts_tolower_10017968(static_cast<signed char>(rts_float_read(text))) != 'e') {
        for (;;) {
            ++text;
            const bool multibyte = rts_profile_multibyte_width_1002c83c > 1;
            const auto character = static_cast<signed char>(rts_float_read(text));
            const auto digit = multibyte
                ? rts_isctype(character, 4)
                : *reinterpret_cast<const volatile std::uint8_t*>(
                    reinterpret_cast<const char*>(rts_profile_character_pointer_1002c630) + character * 2) & 4;
            if (digit == 0) break;
        }
    }
    const auto decimal = *reinterpret_cast<volatile char*>(&rts_decimal_point_1002c840);
    char previous = rts_float_read(text);
    rts_float_byte(text) = decimal;
    ++text;
    char written;
    do {
        const auto next = rts_float_read(text);
        rts_float_byte(text) = previous;
        previous = next;
        written = rts_float_read(text++);
    } while (written != 0);
}

// rts.dll 0x10019fc1, 24 bytes. Ordered comparison includes both signed zeros.
std::int32_t __cdecl rts_positive_10019fc1(const double* value) {
    return *value >= rts_float_zero_100255f0;
}

}

// === src/physics/rts_native_float_format.cpp ===
namespace nr::physics {
// rts.dll 0x1001a017, 97 bytes. The original scratch extent is 24 + 16 bytes.
char* __cdecl rts_cftoe_1001a017(const double* value, char* buffer, std::int32_t precision,
                               std::int32_t capitals) {
    char digits[24];
    RtsStrflt record;
    const double argument = *value;
    rts_fltout_1001f287(argument, &record, digits);
    rts_fptostr_1001f210(buffer + (precision > 0) + (record.sign == '-'),
                       rts_float_add(precision, 1), &record);
    return rts_cftoe_l_1001a078(buffer, precision, capitals, &record, 0);
}

// rts.dll 0x1001a13a, 85 bytes.
char* __cdecl rts_cftof_1001a13a(const double* value, char* buffer, std::int32_t precision) {
    char digits[24];
    RtsStrflt record;
    const double argument = *value;
    rts_fltout_1001f287(argument, &record, digits);
    rts_fptostr_1001f210(buffer + (record.sign == '-'),
                       rts_float_add(record.decimal_point, precision), &record);
    return rts_cftof_l_1001a18f(buffer, precision, &record, 0);
}

// rts.dll 0x1001a236, 147 bytes.
void __cdecl rts_cftog_1001a236(const double* value, char* buffer, std::int32_t precision,
                              std::int32_t capitals) {
    char digits[24];
    RtsStrflt record;
    const double argument = *value;
    rts_fltout_1001f287(argument, &record, digits);
    const auto before = rts_float_add(record.decimal_point, -1);
    char* rounded = buffer + (record.sign == '-');
    rts_fptostr_1001f210(rounded, precision, &record);
    const auto after = rts_float_add(record.decimal_point, -1);
    if (after < -4 || after >= precision) {
        rts_cftoe_l_1001a078(buffer, precision, capitals, &record, 1);
    } else {
        if (before < after) {
            char character;
            do { character = rts_float_read(rounded++); } while (character != 0);
            rts_float_byte(rounded - 2) &= character;
        }
        rts_cftof_l_1001a18f(buffer, precision, &record, 1);
    }
}

// rts.dll 0x1001a078, 194 bytes.
char* __cdecl rts_cftoe_l_1001a078(char* buffer, std::int32_t precision, std::int32_t capitals,
                                 RtsStrflt* record, char mode) {
    if (mode != 0) rts_float_insert_1001a31a(buffer + (record->sign == '-'), precision > 0);
    char* cursor = buffer;
    if (record->sign == '-') {
        rts_float_byte(cursor++) = '-';
    }
    if (precision > 0) {
        rts_float_byte(cursor) = rts_float_read(cursor + 1);
        ++cursor;
        rts_float_byte(cursor) = *reinterpret_cast<volatile char*>(&rts_decimal_point_1002c840);
    }
    char* tail = rts_strcpy(rts_float_offset(cursor, rts_float_add(precision, mode == 0)),
                            rts_exponent_template_100255f8);
    if (capitals != 0) rts_float_byte(tail) = 'E';
    if (rts_float_read(record->digits) != '0') {
        auto exponent = rts_float_add(record->decimal_point, -1);
        if (exponent < 0) {
            exponent = static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(exponent));
            rts_float_byte(tail + 1) = '-';
        }
        if (exponent >= 100) {
            rts_float_byte(tail + 2) += static_cast<char>(exponent / 100);
            exponent %= 100;
        }
        if (exponent >= 10) {
            rts_float_byte(tail + 3) += static_cast<char>(exponent / 10);
            exponent %= 10;
        }
        rts_float_byte(tail + 4) += static_cast<char>(exponent);
    }
    return buffer;
}

// rts.dll 0x1001a18f, 167 bytes.
char* __cdecl rts_cftof_l_1001a18f(char* buffer, std::int32_t precision, RtsStrflt* record, char mode) {
    const auto decimal = record->decimal_point;
    if (mode != 0 && rts_float_add(decimal, -1) == precision) {
        char* end = rts_float_offset(buffer + (record->sign == '-'), rts_float_add(decimal, -1));
        rts_float_byte(end) = '0';
        rts_float_byte(end + 1) &= 0;
    }
    char* cursor = buffer;
    if (record->sign == '-') rts_float_byte(cursor++) = '-';
    if (record->decimal_point <= 0) {
        rts_float_insert_1001a31a(cursor, 1);
        rts_float_byte(cursor++) = '0';
    } else cursor = rts_float_offset(cursor, record->decimal_point);
    if (precision > 0) {
        rts_float_insert_1001a31a(cursor, 1);
        rts_float_byte(cursor) = *reinterpret_cast<volatile char*>(&rts_decimal_point_1002c840);
        const auto point = record->decimal_point;
        ++cursor;
        if (point < 0) {
            const auto count = static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(point));
            if (mode != 0 || precision >= count) precision = count;
            rts_float_insert_1001a31a(cursor, precision);
            rts_profile_fill_bytes_1001e930(cursor, '0', static_cast<std::uint32_t>(precision));
        }
    }
    return buffer;
}

}

// === src/physics/rts_native_float_parse.cpp ===
namespace nr::physics {

// rts.dll 0x1001f188 and 0x1001f1e3, 45 bytes each. Keep partial parser output uninitialized.
std::int32_t __cdecl rts_atodbl_1001f188(void* output, const char* text) {
    RtsExtended12 value;
    rts_strgtold12_10022243(&value, &text, text, 0, 0, 0, 0);
    return rts_ld12tod_1001f0e2(&value, output);
}
std::int32_t __cdecl rts_atoflt_1001f1e3(void* output, const char* text) {
    RtsExtended12 value;
    rts_strgtold12_10022243(&value, &text, text, 0, 0, 0, 0);
    return rts_ld12tof_1001f0f8(&value, output);
}

// rts.dll 0x1001f0e2 and 0x1001f0f8, 22 bytes each; preserve the backend status.
std::int32_t __cdecl rts_ld12tod_1001f0e2(const RtsExtended12* value, void* output) {
    return rts_ld12cvt_1001ef76(value, output, &rts_double_descriptor_1002ef60);
}
std::int32_t __cdecl rts_ld12tof_1001f0f8(const RtsExtended12* value, void* output) {
    return rts_ld12cvt_1001ef76(value, output, &rts_single_descriptor_1002ef78);
}

}

// === src/physics/rts_native_extended_convert.cpp ===
namespace nr::physics {

// rts.dll 0x1001f10e, 122 bytes. Keep the original midpoint rule and high/WORD/low store order.
std::int32_t __cdecl rts_ld12told_1001f10e(const RtsExtended12* input, RtsExtended10* output) {
    const auto* bytes = reinterpret_cast<const volatile std::uint8_t*>(input);
    const auto sign_exponent = *reinterpret_cast<const volatile std::uint16_t*>(bytes + 10);
    const auto high = *reinterpret_cast<const volatile std::uint32_t*>(bytes + 6);
    const auto low = *reinterpret_cast<const volatile std::uint32_t*>(bytes + 2);
    const auto extra = *reinterpret_cast<const volatile std::uint16_t*>(bytes);
    RtsWord96 fraction{{high, low, std::uint32_t(extra) << 16}};
    auto exponent = sign_exponent & 0x7fff;
    std::uint32_t rounded_high;
    if (rts_round96_1001ee1b(&fraction, 64) != 0) {
        rounded_high = 0x80000000;
        ++exponent;
    } else rounded_high = fraction.words[0];
    const auto status = static_cast<std::uint16_t>(exponent) == 0x7fff ? 1 : 0;
    auto* stored = reinterpret_cast<volatile RtsExtended10*>(output);
    stored->high = rounded_high;
    stored->exponent = static_cast<std::uint16_t>((sign_exponent & 0x8000) | exponent);
    stored->low = fraction.words[1];
    return status;
}

// rts.dll 0x10022714, 60 bytes. Combine the parser status with the native extended-rounding status.
std::uint32_t __cdecl rts_strgtold_10022714(RtsExtended10* output, const char** end,
                                         const char* text, std::int32_t keep_extra) {
    RtsExtended12 value;
    auto status = static_cast<std::uint32_t>(rts_strgtold12_10022243(&value, end, text, keep_extra, 0, 0, 0));
    if (rts_ld12told_1001f10e(&value, output) == 1) status |= 2;
    return status;
}

}

// === src/physics/rts_native_heap_resize_data.cpp ===


// === src/physics/rts_native_tokenize.cpp ===
namespace nr::physics {

// 10017B04. The private CRT keeps one continuation pointer per thread.
char* __cdecl rts_strtok_10017b04(char* text, const char* separators) {
    auto* const thread = static_cast<std::uint8_t*>(rts_getptd());
    auto& next = *reinterpret_cast<char**>(thread + 0x18);
    std::uint8_t bits[32]{};
    std::uint8_t ch;
    do {
        ch = static_cast<std::uint8_t>(*separators++);
        bits[ch >> 3] |= static_cast<std::uint8_t>(1u << (ch & 7));
    } while (ch);
    const auto is_separator = [&](std::uint8_t byte) {
        return (bits[byte >> 3] & (1u << (byte & 7))) != 0;
    };

    auto* cursor = text ? text : next;
    while (*cursor && is_separator(static_cast<std::uint8_t>(*cursor))) ++cursor;
    auto* const first = cursor;
    while (*cursor && !is_separator(static_cast<std::uint8_t>(*cursor))) ++cursor;
    if (*cursor) *cursor++ = '\0';
    next = cursor;
    return first != cursor ? first : nullptr;
}

// rts.dll 0x10017bb0, 62 bytes. The complete local bitmap holds all 256 possible BYTE values.
std::uint32_t __cdecl rts_strspn_10017bb0(const char* text, const char* accepted) {
    std::uint32_t bits[8]{};
    auto* set = reinterpret_cast<const volatile std::uint8_t*>(accepted);
    for (;;) {
        const auto character = *set;
        if (character == 0) break;
        ++set;
        bits[character >> 5] |= 1U << (character & 31);
    }
    auto* cursor = reinterpret_cast<const volatile std::uint8_t*>(text);
    std::uint32_t length = 0;
    for (;;) {
        const auto character = *cursor;
        if (character == 0) return length;
        ++cursor;
        if ((bits[character >> 5] & (1U << (character & 31))) == 0) return length;
        ++length;
    }
}

}

// === src/physics/rts_native_scan_string.cpp ===
namespace nr::physics {

// rts.dll 0x10016938, 52 bytes. Only the original four fields enter the string stream.
std::int32_t __cdecl rts_sscanf_10016938(const char* input, const char* format, ...) {
#ifndef _WIN32
    va_list arguments;
    va_start(arguments, format);
    const auto result = std::vsscanf(input, format, arguments);
    va_end(arguments);
    return result;
#else
    RtsFile stream;
    stream.flags = 0x49;
    stream.base = const_cast<char*>(input);
    stream.cursor = const_cast<char*>(input);
    stream.count = static_cast<std::int32_t>(rts_strlen(input));
    va_list arguments;
    va_start(arguments, format);
    const auto result = rts_input_100192f8(&stream, format, reinterpret_cast<void* const*>(arguments));
    va_end(arguments);
    return result;
#endif
}

}

// === src/physics/rts_native_scan_primitives.cpp ===
namespace nr::physics {

// rts.dll 0x10016a3f, 40 bytes. Keep the shared profile/scanner BYTE classification.
std::int32_t __cdecl rts_profile_isspace_10016a3f(std::int32_t character) {
    if (*reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c) > 1)
        return rts_isctype(character, 8);
    auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
    return *reinterpret_cast<const volatile std::uint8_t*>(
        reinterpret_cast<const std::uint8_t*>(table) + character * 2) & 8;
}

// rts.dll 0x10019d1d, 55 bytes. Preserve the original BYTE table read.
std::uint32_t __cdecl rts_scan_hex_digit_10019d1d(std::uint32_t character) {
    std::uint32_t digit;
    if (*reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c) > 1) {
        digit = rts_isctype(static_cast<std::int32_t>(character), 4);
    } else {
        auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
        digit = *reinterpret_cast<const volatile std::uint8_t*>(
            reinterpret_cast<const std::uint8_t*>(table) + static_cast<std::int32_t>(character) * 2) & 4;
    }
    return digit != 0 ? character : (character & 0xffffffdf) - 7;
}

// rts.dll 0x10019d54, 26 bytes.
std::uint32_t __cdecl rts_scan_get_10019d54(RtsFile* stream) {
    const auto count = static_cast<std::int32_t>(std::uint32_t(stream->count) - 1);
    stream->count = count;
    if (count < 0) return rts_filbuf_1001b0ca(stream);
    const auto cursor = stream->cursor;
    const auto character = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
    stream->cursor = cursor + 1;
    return character;
}

// rts.dll 0x10019d6e, 23 bytes.
void __cdecl rts_scan_unget_10019d6e(std::uint32_t character, RtsFile* stream) {
    if (character != UINT32_MAX) rts_ungetc_1001e9d8(character, stream);
}

// rts.dll 0x10019d85, 36 bytes.
std::uint32_t __cdecl rts_scan_skip_space_10019d85(std::uint32_t* consumed, RtsFile* stream) {
    std::uint32_t character;
    do {
        ++*reinterpret_cast<volatile std::uint32_t*>(consumed);
        character = rts_scan_get_10019d54(stream);
    } while (rts_profile_isspace_10016a3f(static_cast<std::int32_t>(character)) != 0);
    return character;
}

}

// === src/physics/rts_native_scan_integer.cpp ===
namespace nr::physics {

// rts.dll 0x1001a340, 52 bytes (_allmul).
std::uint64_t __stdcall rts_multiply64_1001a340(std::uint64_t lhs, std::uint64_t rhs) {
    return lhs * rhs;
}

// rts.dll 0x1001e990, 31 bytes (_allshl). Portable placeholder.
void __cdecl rts_shift_left_1001e990() {}

// Typed C++ wrapper matching rts_shift_left_1001e990 semantics.
std::uint64_t __cdecl rts_scan_shift_left(std::uint64_t value, std::uint8_t count) {
    if (count >= 64) {
        return 0;
    }
    return value << count;
}

}

// === src/physics/rts_native_scan_stream.cpp ===
namespace nr::physics {
namespace {

struct RtsScanImage {
    static std::uint32_t width() {
        return *reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c);
    }
    static std::uint8_t decimal_point() {
        return *reinterpret_cast<volatile std::uint8_t*>(&rts_decimal_point_1002c840);
    }
    static std::uint32_t classify(std::uint32_t character, std::uint32_t mask) {
        if (static_cast<std::int32_t>(width()) > 1)
            return rts_isctype(static_cast<std::int32_t>(character), mask);
        auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
        return *reinterpret_cast<const volatile std::uint8_t*>(
            reinterpret_cast<const std::uint8_t*>(table) + static_cast<std::int32_t>(character) * 2) & mask;
    }
    static bool is_space(std::uint32_t character) { return rts_profile_isspace_10016a3f(character) != 0; }
    static bool is_lead_byte(std::uint32_t character) {
        auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
        return (*reinterpret_cast<const volatile std::uint8_t*>(
            reinterpret_cast<const std::uint8_t*>(table) + (character & 0xff) * 2 + 1) & 0x80) != 0;
    }
    static std::uint32_t get(RtsFile* stream) { return rts_scan_get_10019d54(stream); }
    static void unget(std::uint32_t character, RtsFile* stream) { rts_scan_unget_10019d6e(character, stream); }
    static std::uint32_t skip_space(std::uint32_t* count, RtsFile* stream) {
        return rts_scan_skip_space_10019d85(count, stream);
    }
    static const char* character_set() { return rts_scan_character_set_1002c620; }
    static const char* space_set() { return rts_scan_space_set_1002c618; }
    static void clear_bitmap(std::uint8_t (&map)[32]) { rts_profile_fill_bytes_1001e930(map, 0, sizeof map); }
    static void to_wide(wchar_t* output, const char* input) { rts_mbtowc_1001e808(output, input, width()); }
    static void assign_float(int wide, void* output, const char* text) {
        rts_float_dispatch.assign(wide, output, text);
    }
    static std::uint32_t hex_digit(std::uint32_t character) { return rts_scan_hex_digit_10019d1d(character); }
    static std::uint64_t shift_left(std::uint64_t number, std::uint8_t bits) {
        return rts_scan_shift_left(number, bits);
    }
    static std::uint64_t multiply_by_ten(std::uint64_t number) { return rts_multiply64_1001a340(number, 10); }
};

}

// rts.dll 100192F8..10019D1D. Only the parser is shared with the other images.
std::int32_t __cdecl rts_input_100192f8(RtsFile* stream, const char* format_text, void* const* arguments) {
    return crt_detail::scan_stream<RtsScanImage>(stream, format_text, arguments);
}

}

// === src/physics/rts_native_input_stream.cpp ===
namespace nr::physics {

// rts.dll 0x1001e9d8, 110 bytes. A failed string pushback retains the native cursor change.
std::uint32_t __cdecl rts_ungetc_1001e9d8(std::uint32_t character, RtsFile* stream) {
    if (character == UINT32_MAX) return UINT32_MAX;
    const auto flags = stream->flags;
    if ((flags & 1) == 0 && ((flags & 0x80) == 0 || (flags & 2) != 0)) return UINT32_MAX;
    if (stream->base == nullptr) rts_getbuf_1001cc5b(stream);
    const auto initial_cursor = stream->cursor;
    if (initial_cursor == stream->base) {
        if (stream->count != 0) return UINT32_MAX;
        stream->cursor = initial_cursor + 1;
    }
    if ((*reinterpret_cast<const volatile std::uint8_t*>(&stream->flags) & 0x40) == 0) {
        --stream->cursor;
        *reinterpret_cast<volatile std::uint8_t*>(stream->cursor) = static_cast<std::uint8_t>(character);
    } else {
        --stream->cursor;
        const auto cursor = stream->cursor;
        if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) != static_cast<std::uint8_t>(character)) {
            stream->cursor = cursor + 1;
            return UINT32_MAX;
        }
    }
    const auto completed_flags = stream->flags;
    stream->count = static_cast<std::int32_t>(std::uint32_t(stream->count) + 1);
    stream->flags = (completed_flags & 0xffffffef) | 1;
    return character & 0xff;
}

// rts.dll 0x1001b0ca, 220 bytes. The genuine bad-descriptor base has no guessed extent.
std::uint32_t __cdecl rts_filbuf_1001b0ca(RtsFile* stream) {
    const auto flags = stream->flags;
    if ((flags & 0x83) == 0 || (flags & 0x40) != 0) return UINT32_MAX;
    if ((flags & 2) != 0) {
        stream->flags = flags | 0x20;
        return UINT32_MAX;
    }
    stream->flags = flags | 1;
    if ((flags & 0x10c) == 0) rts_getbuf_1001cc5b(stream);
    else stream->cursor = stream->base;
    const auto capacity = stream->buffer_size;
    const auto count = rts_read_1001b1a6(stream->descriptor, stream->base, static_cast<std::uint32_t>(capacity));
    stream->count = count;
    if (count == 0 || count == -1) {
        stream->flags |= count == 0 ? 0x10 : 0x20;
        stream->count = 0;
        return UINT32_MAX;
    }
    const auto read_flags = stream->flags;
    if ((read_flags & 0x82) == 0) {
        const auto descriptor = stream->descriptor;
        const auto entry_flags = descriptor == UINT32_MAX
            ? *reinterpret_cast<const volatile std::uint8_t*>(rts_bad_lowio_1002cd08 + 4)
            : rts_lowio_entry(descriptor)->flags;
        if ((entry_flags & 0x82) == 0x82) stream->flags = read_flags | 0x2000;
    }
    if (stream->buffer_size == 0x200) {
        const auto buffer_flags = stream->flags;
        if ((buffer_flags & 8) != 0 && (buffer_flags & 0x400) == 0) stream->buffer_size = 0x1000;
    }
    const auto cursor = stream->cursor;
    stream->count = static_cast<std::int32_t>(std::uint32_t(count) - 1);
    const auto character = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
    stream->cursor = cursor + 1;
    return character;
}

// rts.dll 0x1001cc5b, 68 bytes. Allocation failure retains the two-byte stream-local buffer.
void __cdecl rts_getbuf_1001cc5b(RtsFile* stream) {
    ++rts_stream_buffer_requests_10058ba0;
    const auto allocated = static_cast<char*>(rts_profile_crt_malloc_100191be(4096));
    stream->base = allocated;
    if (allocated == nullptr) {
        stream->flags |= 4;
        stream->base = reinterpret_cast<char*>(const_cast<std::uint32_t*>(&stream->character_buffer));
        stream->buffer_size = 2;
    } else {
        stream->flags |= 8;
        stream->buffer_size = 4096;
    }
    const auto base = stream->base;
    stream->count &= 0;
    stream->cursor = base;
}

}

// === src/physics/rts_native_input_read.cpp ===
namespace nr::physics {

// rts.dll 0x1001b1a6, 101 bytes (_read).
std::int32_t __cdecl rts_read_1001b1a6(std::uint32_t descriptor, void* output, std::uint32_t count) {
    if (descriptor >= rts_lowio_limit_10059360 || (rts_lowio_entry(descriptor)->flags & 0x01u) == 0) {
        *rts_errno() = 9;
        *rts_doserrno() = 0;
        return -1;
    }

    rts_lock_handle_1001fba3(descriptor);
    const std::int32_t result = rts_read_lk_1001b20b(descriptor, output, count);
    rts_unlock_handle_1001fc02(descriptor);
    return result;
}

// rts.dll 0x1001b20b, 473 bytes (_read_lk).
std::int32_t __cdecl rts_read_lk_1001b20b(std::uint32_t descriptor, void* output, std::uint32_t count) {
    if (count == 0) {
        return 0;
    }

    auto* entry = rts_lowio_entry(descriptor);
    if ((entry->flags & 0x02u) != 0) {
        return 0;
    }

    std::int32_t bytes_read = 0;
    auto* dest = static_cast<std::uint8_t*>(output);
    auto* read_buf = dest;

    if ((entry->flags & 0x48u) != 0 && entry->unknown_05[0] != '\n') {
        --count;
        *dest = entry->unknown_05[0];
        read_buf = dest + 1;
        bytes_read = 1;
        rts_lowio_entry(descriptor)->unknown_05[0] = '\n';
    }

    DWORD os_read = 0;
    if (!ReadFile(rts_lowio_entry(descriptor)->handle, read_buf, count, &os_read, nullptr)) {
        const DWORD error = GetLastError();
        if (error == ERROR_ACCESS_DENIED) {
            *rts_errno() = 9;
            *rts_doserrno() = ERROR_ACCESS_DENIED;
            return -1;
        }
        if (error == ERROR_BROKEN_PIPE) {
            return 0;
        }
        rts_dosmaperr(error);
        return -1;
    }

    bytes_read += static_cast<std::int32_t>(os_read);
    entry = rts_lowio_entry(descriptor);
    if ((entry->flags & 0x80u) == 0) {
        return bytes_read;
    }

    if (os_read != 0 && *dest == '\n') {
        entry->flags |= 0x04u;
    } else {
        entry->flags &= static_cast<std::uint8_t>(~0x04u);
    }

    auto* src = static_cast<std::uint8_t*>(output);
    auto* end = src + bytes_read;
    auto* out = static_cast<std::uint8_t*>(output);

    while (src < end) {
        const std::uint8_t ch = *src;
        if (ch == 0x1au) {
            entry = rts_lowio_entry(descriptor);
            if ((entry->flags & 0x40u) == 0) {
                entry->flags |= 0x02u;
            }
            break;
        }

        if (ch != '\r') {
            *out++ = ch;
            ++src;
            continue;
        }

        if (src < end - 1) {
            if (src[1] == '\n') {
                src += 2;
                *out++ = '\n';
            } else {
                *out++ = '\r';
                ++src;
            }
            continue;
        }

        ++src;
        std::uint8_t peek = 0;
        DWORD peek_read = 0;
        const BOOL ok = ReadFile(rts_lowio_entry(descriptor)->handle, &peek, 1, &peek_read, nullptr);
        if ((!ok && GetLastError() != 0) || peek_read == 0) {
            *out++ = '\r';
        } else if ((rts_lowio_entry(descriptor)->flags & 0x48u) != 0) {
            if (peek == '\n') {
                *out++ = '\n';
            } else {
                *out++ = '\r';
                rts_lowio_entry(descriptor)->unknown_05[0] = peek;
            }
        } else if (out == static_cast<std::uint8_t*>(output) && peek == '\n') {
            *out++ = '\n';
        } else {
            rts_lseek_lk_1001b057(descriptor, -1, FILE_CURRENT);
            if (peek != '\n') {
                *out++ = '\r';
            }
        }
    }

    return static_cast<std::int32_t>(out - static_cast<std::uint8_t*>(output));
}

}

// === src/physics/rts_native_multibyte_character.cpp ===
namespace nr::physics {

// rts.dll 0x1001e808, 93 bytes. Retain the actual locale reader/writer boundary.
std::int32_t __cdecl rts_mbtowc_1001e808(wchar_t* output, const char* input, std::uint32_t count) {
    auto* readers = reinterpret_cast<volatile LONG*>(&rts_profile_locale_readers_10059254);
    InterlockedIncrement(readers);
    const bool locked = *reinterpret_cast<volatile std::int32_t*>(&rts_profile_locale_writers_10059250) != 0;
    if (locked) {
        InterlockedDecrement(readers);
        rts_profile_lock_1001a7ec(19);
    }
    const auto result = rts_mbtowc_lk_1001e865(output, input, count);
    if (locked) rts_profile_unlock_1001a84d(19);
    else InterlockedDecrement(readers);
    return result;
}

// rts.dll 0x1001e865, 201 bytes. Keep the native failed-conversion fallback and partial output.
std::int32_t __cdecl rts_mbtowc_lk_1001e865(wchar_t* output, const char* input, std::uint32_t count) {
    if (input == nullptr || count == 0) return 0;
    const auto character = *reinterpret_cast<const volatile std::uint8_t*>(input);
    if (character == 0) {
        if (output != nullptr) *reinterpret_cast<volatile wchar_t*>(output) = 0;
        return 0;
    }
    if (*reinterpret_cast<volatile std::uint32_t*>(rts_profile_locale_ids_10058c1c + 2) == 0) {
        if (output != nullptr) *reinterpret_cast<volatile wchar_t*>(output) = character;
        return 1;
    }
    auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
    if ((*reinterpret_cast<const volatile std::uint8_t*>(
            reinterpret_cast<const std::uint8_t*>(table) + character * 2 + 1) & 0x80) != 0) {
        auto width = *reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c);
        if (width > 1) {
            if (static_cast<std::int32_t>(count) < width) goto failed;
            const auto converted = MultiByteToWideChar(rts_locale_codepage, 9, input, width, reinterpret_cast<LPWSTR>(output), output ? 1 : 0);
            width = *reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c);
            if (converted != 0) return width;
        }
        if (static_cast<std::uint32_t>(width) <= count &&
                *reinterpret_cast<const volatile std::uint8_t*>(input + 1) != 0) return width;
    } else if (MultiByteToWideChar(rts_locale_codepage, 9, input, 1, reinterpret_cast<LPWSTR>(output), output ? 1 : 0) != 0) {
        return 1;
    }
failed:
    *rts_errno() = 42;
    return -1;
}

}

// === src/physics/rts_native_strgtold.cpp ===
namespace nr::physics {

// rts.dll 0x10022243, 1185 bytes. The native states retain their rollback and rounding rules.
std::int32_t __cdecl rts_strgtold12_10022243(RtsExtended12* output, const char** end,
    const char* text, std::int32_t keep_extra, std::int32_t default_exponent,
    std::int32_t default_fraction, std::int32_t implicit_exponent) {
    enum State { initial, leading_zero, signed_value, integer, fraction, initial_point,
                 exponent_marker, exponent_sign, exponent_zero, exponent_digits, done, implicit_sign };
    State state = initial;
    std::int8_t digits[25];
    auto* next_digit = digits;
    std::uint32_t digit_count = 0;
    std::uint32_t sign = 0;
    bool valid = false;
    bool point_seen = false;
    bool exponent_seen = false;
    std::int32_t exponent_direction = 1;
    std::int32_t exponent_value = 0;
    std::int32_t scale = 0;
    const char* rollback = text;
    const char* cursor = text;
    const auto read = [](const char* p) {
        return *reinterpret_cast<const volatile std::uint8_t*>(p);
    };
    const auto is_digit = [](std::uint8_t character) {
        if (*reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c) > 1) {
            return rts_isctype(character, 4) != 0;
        }
        auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
        return (*reinterpret_cast<const volatile std::uint8_t*>(
                    reinterpret_cast<const std::uint8_t*>(table) + character * 2) & 4) != 0;
    };
    const auto nonzero_digit = [](std::uint8_t character) {
        return static_cast<std::int8_t>(character) >= '1' && static_cast<std::int8_t>(character) <= '9';
    };
    const auto decimal = [] {
        return *reinterpret_cast<volatile std::uint8_t*>(&rts_decimal_point_1002c840);
    };
    for (;;) {
        const auto character = read(cursor);
        if (character != ' ' && character != '\t' && character != '\n' && character != '\r') break;
        ++cursor;
    }
    const char* finished;
    for (;;) {
        auto character = read(cursor++);
        switch (state) {
        case initial:
        case signed_value:
            if (nonzero_digit(character)) {
                state = integer;
                --cursor;
            } else if (character == decimal()) {
                state = initial_point;
            } else if (state == initial && character == '+') {
                sign = 0;
                state = signed_value;
            } else if (state == initial && character == '-') {
                sign = 0x8000;
                state = signed_value;
            } else if (character == '0') {
                state = leading_zero;
            } else {
                finished = state == signed_value ? rollback : cursor - 1;
                goto parsed;
            }
            break;
        case leading_zero:
            valid = true;
            if (nonzero_digit(character)) {
                state = integer;
                --cursor;
                break;
            }
            if (character == decimal()) {
                state = fraction;
                break;
            }
            if (character == '0') break;
            goto after_mantissa;
        case integer:
            valid = true;
            while (is_digit(character)) {
                if (digit_count < 25) {
                    ++digit_count;
                    *next_digit++ = static_cast<std::int8_t>(character - '0');
                } else scale = rts_float_add(scale, 1);
                character = read(cursor++);
            }
            if (character == decimal()) {
                state = fraction;
                break;
            }
            goto after_mantissa;
        case fraction:
            valid = true;
            point_seen = true;
            if (digit_count == 0) {
                while (character == '0') {
                    scale = rts_float_add(scale, -1);
                    character = read(cursor++);
                }
            }
            while (is_digit(character)) {
                if (digit_count < 25) {
                    ++digit_count;
                    scale = rts_float_add(scale, -1);
                    *next_digit++ = static_cast<std::int8_t>(character - '0');
                }
                character = read(cursor++);
            }
            goto after_mantissa;
        case initial_point:
            point_seen = true;
            if (is_digit(character)) {
                state = fraction;
                --cursor;
                break;
            }
            finished = rollback;
            goto parsed;
        case exponent_marker:
            rollback = cursor - 2;
            if (nonzero_digit(character)) {
                state = exponent_digits;
                --cursor;
            } else if (character == '+') {
                state = exponent_sign;
            } else if (character == '-') {
                exponent_direction = -1;
                state = exponent_sign;
            } else if (character == '0') {
                state = exponent_zero;
            } else {
                finished = rollback;
                goto parsed;
            }
            break;
        case exponent_sign:
            if (nonzero_digit(character)) {
                state = exponent_digits;
                --cursor;
            } else if (character == '0') {
                state = exponent_zero;
            } else {
                finished = rollback;
                goto parsed;
            }
            break;
        case exponent_zero:
            exponent_seen = true;
            while (character == '0') character = read(cursor++);
            if (nonzero_digit(character)) {
                state = exponent_digits;
                --cursor;
                break;
            }
            finished = cursor - 1;
            goto parsed;
        case exponent_digits:
            exponent_seen = true;
            exponent_value = 0;
            while (is_digit(character)) {
                exponent_value = static_cast<std::int32_t>(
                    static_cast<std::uint32_t>(exponent_value) * 10 +
                    static_cast<std::int8_t>(character) - '0');
                if (exponent_value > 5200) {
                    exponent_value = 5201;
                    break;
                }
                character = read(cursor++);
            }
            while (is_digit(character)) character = read(cursor++);
            finished = cursor - 1;
            goto parsed;
        case implicit_sign:
            if (implicit_exponent == 0) {
                state = done;
                finished = --cursor;
                goto parsed;
            }
            rollback = cursor - 1;
            if (character == '+') {
                state = exponent_sign;
            } else if (character == '-') {
                exponent_direction = -1;
                state = exponent_sign;
            } else {
                finished = rollback;
                goto parsed;
            }
            break;
        case done:
            finished = cursor;
            goto parsed;
        }
        continue;
    after_mantissa:
        if (character == '+' || character == '-') {
            state = implicit_sign;
            --cursor;
        } else if ((static_cast<std::int8_t>(character) >= 'D' && static_cast<std::int8_t>(character) <= 'E') ||
                   (static_cast<std::int8_t>(character) >= 'd' && static_cast<std::int8_t>(character) <= 'e')) {
            state = exponent_marker;
        } else {
            finished = cursor - 1;
            goto parsed;
        }
    }
parsed:
    *reinterpret_cast<const char* volatile*>(end) = finished;
    std::uint32_t low = 0, middle = 0, high = 0, result_exponent = 0;
    std::int32_t status = valid ? 0 : 4;
    if (valid) {
        if (digit_count > 24) {
            // The native code increments digit 24 from its own value, then discards digit 25.
            if (digits[23] >= 5) ++digits[23];
            digit_count = 24;
            --next_digit;
            scale = rts_float_add(scale, 1);
        }
        if (digit_count != 0) {
            while (*--next_digit == 0) {
                --digit_count;
                scale = rts_float_add(scale, 1);
            }
            struct { RtsWord96 words; std::uint32_t untouched; } value;
            rts_digits12_1002217c(digits, digit_count, &value.words);
            if (exponent_direction < 0) exponent_value = static_cast<std::int32_t>(0u - exponent_value);
            auto power = rts_float_add(exponent_value, scale);
            if (!exponent_seen) power = rts_float_add(power, default_exponent);
            if (!point_seen) power = rts_float_add(power, static_cast<std::int32_t>(0u - default_fraction));
            if (power > 5200) {
                high = 0x80000000;
                result_exponent = 0x7fff;
                status = 2;
            } else if (power < -5200) {
                status = 1;
            } else {
                rts_scale10_10023c8c(reinterpret_cast<RtsExtended12*>(&value.words), power, keep_extra);
                const auto* bytes = reinterpret_cast<const volatile std::uint8_t*>(&value);
                low = *reinterpret_cast<const volatile std::uint32_t*>(bytes);
                middle = *reinterpret_cast<const volatile std::uint32_t*>(bytes + 2);
                high = *reinterpret_cast<const volatile std::uint32_t*>(bytes + 6);
                result_exponent = *reinterpret_cast<const volatile std::uint32_t*>(bytes + 10);
            }
        }
    }
    auto* bytes = reinterpret_cast<volatile std::uint8_t*>(output);
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 6) = high;
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 2) = middle;
    *reinterpret_cast<volatile std::uint16_t*>(bytes + 10) = static_cast<std::uint16_t>(result_exponent | sign);
    *reinterpret_cast<volatile std::uint16_t*>(bytes) = static_cast<std::uint16_t>(low);
    return status;
}

}
