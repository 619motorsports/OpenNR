#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "crt_descriptor_read.h"
#include "crt_scan.h"
#include "crt_descriptor_state.h"
#include <intrin.h>
#include "crt_descriptor_startup.h"
#include "crt_stream_open.h"
#include "crt_heap.h"
#include "crt_heap_startup.h"

// === src/core/crt_descriptor_read.cpp ===
namespace nr2003::core {

// NR2003.exe 006D44BC..006D4520, recovered _read.
std::int32_t __cdecl crt_read_descriptor_006d44bc(std::uint32_t descriptor,
                                                  void *output,
                                                  std::uint32_t count) {
  if (descriptor >= crt_descriptor_count_00faec80 ||
      (crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31].flags &
       1) == 0) {
    *thread_errno_006d0586() = 9;
    *thread_dos_errno_006d058f() = 0;
    return -1;
  }
  crt_lock_descriptor_006d7d28(descriptor);
  const auto result =
      crt_read_descriptor_locked_006d4521(descriptor, output, count);
  crt_unlock_descriptor_006d7d87(descriptor);
  return result;
}

// NR2003.exe 006D4521..006D46F9, recovered _read_lk.
__declspec(noinline) std::int32_t __cdecl
crt_read_descriptor_locked_006d4521(std::uint32_t descriptor, void *output,
                                    std::uint32_t count) {
  return descriptor_io::read_locked<
      thread_errno_006d0586, thread_dos_errno_006d058f,
      map_thread_error_006d0513, crt_seek_descriptor_locked_006d475f>(
      crt_descriptor_blocks_00faeb80, static_cast<std::int32_t>(descriptor),
      output, count,
      [](CrtDescriptor &row) -> std::uint8_t & { return row.unknown_05[0]; });
}

} // namespace nr2003::core

// === src/core/crt_descriptor_close.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D42D5, 93 bytes. The open test precedes locking and is not repeated here.
__declspec(noinline) std::int32_t __cdecl crt_close_descriptor_006d42d5(std::int32_t) {
    using Word = std::uint32_t;
    const auto value = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    if (value < static_cast<const volatile Word&>(crt_descriptor_count_00faec80)) {
        const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
        const auto slot = nr::platform::ptr_to_u32(crt_descriptor_blocks_00faeb80) + block * 4u;
        const auto record = *reinterpret_cast<const volatile Word*>(slot) + (value & 31u) * 36u;
        if ((*reinterpret_cast<const volatile std::uint8_t*>(record + 4u) & 1u) != 0) {
            const auto descriptor = static_cast<std::int32_t>(value);
            crt_lock_descriptor_006d7d28(descriptor);
            // Keep the real argument packet when the locked body is visible here.
            using Close = std::int32_t (__cdecl*)(std::int32_t);
            Close volatile close = &crt_close_descriptor_locked_006d4332;
            const auto result = close(descriptor);
            crt_unlock_descriptor_006d7d87(descriptor);
            return result;
        }
    }
    *static_cast<volatile std::int32_t*>(thread_errno_006d0586()) = 9;
    *static_cast<volatile DWORD*>(thread_dos_errno_006d058f()) &= 0u;
    return -1;
}

// Main 006D4332, 131 bytes. Handle queries and the final block load remain live across callbacks.
__declspec(noinline) std::int32_t __cdecl crt_close_descriptor_locked_006d4332(std::int32_t) {
    using Word = std::uint32_t;
    const auto value = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const auto descriptor = static_cast<std::int32_t>(value);
    DWORD error = 0;
    if (crt_descriptor_handle_006d7c3f(descriptor) != INVALID_HANDLE_VALUE) {
        bool shared = false;
        if (value == 1u || value == 2u) {
            const auto second = crt_descriptor_handle_006d7c3f(2);
            shared = crt_descriptor_handle_006d7c3f(1) == second;
        }
        if (!shared) {
            const auto handle = crt_descriptor_handle_006d7c3f(descriptor);
            if (CloseHandle(handle) == 0) error = GetLastError();
        }
    }
    crt_clear_descriptor_handle_006d7bc0(descriptor);
    const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
    const auto slot = nr::platform::ptr_to_u32(crt_descriptor_blocks_00faeb80) + block * 4u;
    const auto record = *reinterpret_cast<const volatile Word*>(slot) + (value & 31u) * 36u;
    *reinterpret_cast<volatile std::uint8_t*>(record + 4u) &= 0u;
    if (error == 0) return 0;
    map_thread_error_006d0513(error);
    return -1;
}

}

#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)

// === src/core/crt_descriptor_adopt.cpp ===
namespace nr2003::core {

// NR2003.exe 006D7C81..006D7D27, recovered _open_osfhandle.
std::int32_t __cdecl adopt_crt_descriptor_handle_006d7c81(HANDLE handle, std::uint32_t mode) {
    std::uint8_t flags = 0;
    if ((mode & 8) != 0) flags = 0x20;
    if ((mode & 0x4000) != 0) flags |= 0x80;
    if ((mode & 0x80) != 0) flags |= 0x10;
    const auto type = GetFileType(handle);
    if (type == 0) {
        map_thread_error_006d0513(GetLastError());
        return -1;
    }
    if (type == FILE_TYPE_CHAR) flags |= 0x40;
    else if (type == FILE_TYPE_PIPE) flags |= 8;
    const auto descriptor = allocate_crt_descriptor_006d7a21();
    if (descriptor == -1) {
        *thread_errno_006d0586() = 24;
        *thread_dos_errno_006d058f() = 0;
        return -1;
    }
    assign_crt_descriptor_handle_006d7b44(descriptor, handle);
    crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31].flags = flags | 1;
    crt_unlock_descriptor_006d7d87(descriptor);
    return descriptor;
}

}

// === src/core/crt_descriptor_handle.cpp ===
namespace nr2003::core {
namespace {
#pragma pack(push, 1)
struct HandleWord { volatile std::uint32_t value; };
#pragma pack(pop)
}

// Main 006D7C3F. The unsigned bound precedes the signed block index.
HANDLE __cdecl crt_descriptor_handle_006d7c3f(std::int32_t descriptor) {
    const auto value = static_cast<std::uint32_t>(descriptor);
    if (value < static_cast<volatile std::uint32_t&>(crt_descriptor_count_00faec80)) {
        const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
        const auto slot = nr::platform::ptr_to_u32(crt_descriptor_blocks_00faeb80) + block * 4u;
        const auto record = reinterpret_cast<const HandleWord*>(slot)->value + (value & 31u) * 36u;
        if (*reinterpret_cast<volatile std::uint8_t*>(record + 4u) & 1u)
            return reinterpret_cast<HANDLE>(reinterpret_cast<const HandleWord*>(record)->value);
    }
    *static_cast<volatile std::int32_t*>(thread_errno_006d0586()) = 9;
    *static_cast<volatile DWORD*>(thread_dos_errno_006d058f()) &= 0u;
    return INVALID_HANDLE_VALUE;
}

// Main 006D7BC0. SetStdHandle can replace the descriptor block before the final store.
std::int32_t __cdecl crt_clear_descriptor_handle_006d7bc0(std::int32_t descriptor) {
    const auto value = static_cast<std::uint32_t>(descriptor);
    if (value < static_cast<volatile std::uint32_t&>(crt_descriptor_count_00faec80)) {
        const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
        const auto slot = nr::platform::ptr_to_u32(crt_descriptor_blocks_00faeb80) + block * 4u;
        const auto offset = (value & 31u) * 36u;
        const auto record = reinterpret_cast<const HandleWord*>(slot)->value + offset;
        if ((*reinterpret_cast<volatile std::uint8_t*>(record + 4u) & 1u) != 0 &&
                reinterpret_cast<const HandleWord*>(record)->value != 0xffffffffu) {
            if (static_cast<volatile std::int32_t&>(crt_application_type_0075cc24) == 1 && value < 3u)
                SetStdHandle(0xfffffff6u - value, nullptr);
            auto* const current = reinterpret_cast<HandleWord*>(reinterpret_cast<const HandleWord*>(slot)->value + offset);
            current->value |= 0xffffffffu;
            return 0;
        }
    }
    *static_cast<volatile std::int32_t*>(thread_errno_006d0586()) = 9;
    *static_cast<volatile DWORD*>(thread_dos_errno_006d058f()) &= 0u;
    return -1;
}

}

// === src/core/crt_descriptor_write.cpp ===
namespace nr2003::core {

// NR2003.exe 006D3DAC..006D3E10, recovered _write.
std::int32_t __cdecl crt_write_descriptor_006d3dac(std::int32_t descriptor, const void* input, std::uint32_t count) {
    if (static_cast<std::uint32_t>(descriptor) >= crt_descriptor_count_00faec80 ||
        (crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31].flags & 1) == 0) {
        *thread_errno_006d0586() = 9;
        *thread_dos_errno_006d058f() = 0;
        return -1;
    }
    crt_lock_descriptor_006d7d28(descriptor);
    const auto result = crt_write_descriptor_locked_006d3e11(descriptor, input, count);
    crt_unlock_descriptor_006d7d87(descriptor);
    return result;
}

// NR2003.exe 006D3E11..006D3F9B, recovered _write_lk.
std::int32_t __cdecl crt_write_descriptor_locked_006d3e11(std::int32_t descriptor, const void* input, std::uint32_t count) {
    if (count == 0) return 0;
    const auto entry = [descriptor]() -> CrtDescriptor& {
        return crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31];
    };
    if ((entry().flags & 0x20) != 0) crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_END);
    std::uint32_t written = 0, inserted = 0;
    DWORD error = 0;
    DWORD received;
    const auto* source = static_cast<const volatile char*>(input);
    if ((entry().flags & 0x80) != 0) {
        std::uint32_t consumed = 0;
        // An LF at offset 1023 writes two bytes before the original limit check.
        char translated[1028];
        auto* output = static_cast<volatile char*>(translated);
        do {
            std::uint32_t size = 0;
            do {
                if (consumed >= count) break;
                const auto character = source[consumed++];
                if (character == '\n') {
                    ++inserted;
                    output[size++] = '\r';
                }
                output[size++] = character;
            } while (size < 1024);
            if (!WriteFile(entry().handle, translated, size, &received, nullptr)) {
                error = GetLastError();
                break;
            }
            written += received;
            if (static_cast<std::int32_t>(received) < static_cast<std::int32_t>(size)) break;
        } while (consumed < count);
    } else if (WriteFile(entry().handle, input, count, &received, nullptr)) written = received;
    else error = GetLastError();
    if (written != 0) return static_cast<std::int32_t>(written - inserted);
    if (error != 0) {
        if (error == ERROR_ACCESS_DENIED) {
            *thread_errno_006d0586() = 9;
            *thread_dos_errno_006d058f() = error;
        } else map_thread_error_006d0513(error);
        return -1;
    }
    if ((entry().flags & 0x40) != 0 && *source == 0x1a) return 0;
    *thread_errno_006d0586() = 28;
    *thread_dos_errno_006d058f() = 0;
    return -1;
}

}

// === src/core/crt_descriptor_open.cpp ===
namespace nr2003::core {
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
    *thread_errno_006d0586()=code;
    *reinterpret_cast<volatile std::uint32_t*>(thread_dos_errno_006d058f())&=0;
    return -1;
}
}

// Main 006D7752..006D7A20, 719 bytes. Preserve both public BYTE homes and exposed scratch offsets.
std::int32_t __cdecl crt_open_descriptor_006d7752(const char* volatile filename,
    std::uint32_t volatile flags,std::uint32_t volatile sharing,std::uint32_t volatile permissions) {
    OpenScratch scratch;
    const auto initial=flags;
    scratch.security.nLength=12;
    scratch.security.lpSecurityDescriptor=nullptr;
    scratch.security.bInheritHandle=(initial&0x80)?FALSE:TRUE;
    scratch.flags=(initial&0x80)?0x10:0;
    if (!(initial&0x8000) && ((initial&0x4000) || crt_default_file_mode_00f9f58c!=0x8000)) scratch.flags|=0x80;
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
    if ((current&0x100) && ((~crt_file_creation_mask_00f9f1fc&permissions&0x80)==0)) attributes=1;
    if (current&0x40) {attributes|=0x4000000;scratch.access|=0x10000;}
    if (current&0x1000) attributes|=0x100;
    if (current&0x20) attributes|=0x8000000;
    else if (current&0x10) attributes|=0x10000000;
    const auto descriptor=allocate_crt_descriptor_006d7a21();
    if (descriptor==-1) return argument_error(24);
    const auto creation=scratch.creation;
    const auto share=scratch.share_or_position;
    const auto access=scratch.access;
    const auto* name=filename;
    const auto handle=CreateFileA(name,access,share,&scratch.security,creation,attributes,nullptr);
    if (handle==INVALID_HANDLE_VALUE) {
        map_thread_error_006d0513(GetLastError());
        crt_unlock_descriptor_006d7d87(descriptor);
        return -1;
    }
    const auto type=GetFileType(handle);
    if (type==0) {
        CloseHandle(handle);
        map_thread_error_006d0513(GetLastError());
        crt_unlock_descriptor_006d7d87(descriptor);
        return -1;
    }
    if (type==2) scratch.flags|=0x40;
    else if (type==3) scratch.flags|=8;
    assign_crt_descriptor_handle_006d7b44(descriptor,handle);
    auto* page_cell=reinterpret_cast<CrtDescriptor* volatile*>(crt_descriptor_blocks_00faeb80)+(descriptor>>5);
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
        scratch.share_or_position=static_cast<DWORD>(crt_seek_descriptor_locked_006d475f(descriptor,-1,2));
        bool failed=false;
        if (scratch.share_or_position==UINT32_MAX) failed=*thread_dos_errno_006d058f()!=0x83;
        else {
            auto* character=reinterpret_cast<volatile std::uint8_t*>(&sharing)+3;
            *character&=0;
            const auto read=crt_read_descriptor_locked_006d4521(descriptor,const_cast<std::uint8_t*>(character),1);
            if (read==0 && *character==0x1a && crt_change_descriptor_length_locked_006d90b4(descriptor,scratch.share_or_position)==-1) failed=true;
            if (!failed && crt_seek_descriptor_locked_006d475f(descriptor,0,0)==-1) failed=true;
        }
        if (failed) {crt_close_descriptor_006d42d5(descriptor);result=-1;}
    }
    if (result!=-1 && *marker==0 && (*reinterpret_cast<volatile std::uint8_t*>(&flags)&8)) {
        auto* field=reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(*page_cell)+offset+4);
        *field|=0x20;
    }
    crt_unlock_descriptor_006d7d87(descriptor);
    return result;
}
}

// === src/core/crt_descriptor_resize.cpp ===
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
NR_ASSERT_LAYOUT_32((sizeof(ResizeScratch)==4100 && offsetof(ResizeScratch,position)==4096), "");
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
