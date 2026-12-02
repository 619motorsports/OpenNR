#include "crt_termination.h"
#include "crt_stream_state.h"
#include "crt_descriptor_state.h"
#include "crt_stream_write.h"
#include "crt_formatted_output.h"
#include "crt_memory.h"
#include "crt_stream_open.h"
#include <intrin.h>

// === src/core/crt_stream_cleanup.cpp ===
namespace nr2003::core {

void __cdecl crt_stream_cleanup_006c7c78() {
    crt_flush_all_006d2fa6();
    if (crt_exit_returns_00f9f234 != 0) crt_close_all_006d2e6c();
}

}

// === src/core/crt_stream_flush.cpp ===
namespace nr2003::core {

// NR2003.exe 0x006D2FA6 through 0x006D2FAE.
std::int32_t __cdecl crt_flush_all_006d2fa6() {
    return crt_flush_streams_006d2faf(1);
}

// NR2003.exe 0x006D2FAF through 0x006D3052.
std::int32_t __cdecl crt_flush_streams_006d2faf(std::int32_t mode) {
    std::uint32_t flushed = 0;
    std::int32_t result = 0;
    crt_lock_006d0236(2);
    std::int32_t index = 0;
    while (index < crt_stream_count_00fafca0) {
        auto* stream = crt_stream_table_00faec94[index];
        if (stream != nullptr &&
            (*reinterpret_cast<volatile std::uint8_t*>(&stream->flags) & 0x83) != 0) {
            crt_lock_stream_index_006c7cbb(index, stream);
            stream = crt_stream_table_00faec94[index];
            const auto flags = stream->flags;
            if ((flags & 0x83) != 0) {
                if (mode == 1) {
                    if (crt_flush_stream_006d2f1c(stream) != -1) {
                        ++flushed;
                    }
                } else if (mode == 0 && (flags & 2) != 0) {
                    if (crt_flush_stream_006d2f1c(stream) == -1) {
                        result = -1;
                    }
                }
            }
            crt_unlock_stream_index_006c7d0d(index, crt_stream_table_00faec94[index]);
        }
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1U);
    }
    crt_unlock_006d0297(2);
    return mode == 1 ? static_cast<std::int32_t>(flushed) : result;
}

}

// === src/core/crt_stream_close.cpp ===
namespace nr2003::core {

// NR2003.exe 0x006D2E6C through 0x006D2EEC.
std::int32_t __cdecl crt_close_all_006d2e6c() {
    std::uint32_t closed = 0;
    crt_lock_006d0236(2);
    std::int32_t index = 3;
    while (index < crt_stream_count_00fafca0) {
        auto* stream = crt_stream_table_00faec94[index];
        if (stream != nullptr) {
            if ((*reinterpret_cast<volatile std::uint8_t*>(&stream->flags) & 0x83) != 0) {
                if (crt_close_stream_006c8c99(stream) != -1) {
                    ++closed;
                }
            }
            if (index >= 20) {
                stream = crt_stream_table_00faec94[index];
                DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(
                    reinterpret_cast<std::uint8_t*>(stream) + 0x20));
                crt_free_006c6751(crt_stream_table_00faec94[index]);
                crt_stream_table_00faec94[index] = nullptr;
            }
        }
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1U);
    }
    crt_unlock_006d0297(2);
    return static_cast<std::int32_t>(closed);
}

}

// === src/core/crt_stream_close_single.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006C8C99..006C8CC9. Retain the original byte test and full-word clear.
__declspec(noinline) std::int32_t __cdecl crt_close_stream_006c8c99(CrtStream* stream) {
    const auto address = reinterpret_cast<std::uint32_t>(stream);
    if ((*reinterpret_cast<const volatile std::uint8_t*>(address + 12u) & 0x40u) != 0) {
        *reinterpret_cast<volatile std::uint32_t*>(address + 12u) &= 0u;
        return -1;
    }
    auto* const captured = reinterpret_cast<CrtStream*>(address);
    crt_lock_stream_006c7c8c(captured);
    const auto result = crt_close_stream_locked_006c8cca(captured);
    crt_unlock_stream_006c7cde(captured);
    return result;
}

// Main 006C8CCA..006C8D15. Descriptor failure retains the auxiliary allocation.
__declspec(noinline) std::int32_t __cdecl crt_close_stream_locked_006c8cca(CrtStream* stream) {
    const auto address = reinterpret_cast<std::uint32_t>(stream);
    std::int32_t result = -1;
    if ((*reinterpret_cast<const volatile std::uint8_t*>(address + 12u) & 0x83u) != 0) {
        auto* const captured = reinterpret_cast<CrtStream*>(address);
        result = crt_flush_buffer_006d2f4a(captured);
        crt_free_stream_buffer_006d43b5(captured);
        const auto descriptor = *reinterpret_cast<const volatile std::int32_t*>(address + 16u);
        if (crt_close_descriptor_006d42d5(descriptor) < 0) result = -1;
        else {
            const auto allocation = *reinterpret_cast<const volatile std::uint32_t*>(address + 28u);
            if (allocation != 0) {
                crt_free_006c6751(reinterpret_cast<void*>(allocation));
                *reinterpret_cast<volatile std::uint32_t*>(address + 28u) &= 0u;
            }
        }
    }
    *reinterpret_cast<volatile std::uint32_t*>(address + 12u) &= 0u;
    return result;
}

}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)

// === src/core/crt_stream_lock_pointer.cpp ===
#pragma runtime_checks("", off)
// Prevent tail-call setup from overwriting the original stream argument.
#pragma optimize("", off)
namespace nr2003::core {

// Main 006C7C8C..006C7CBA. The upper static-stream address is inclusive.
__declspec(noinline) void __cdecl crt_lock_stream_006c7c8c(CrtStream* stream) {
    const auto address = reinterpret_cast<std::uint32_t>(stream);
    const auto base = reinterpret_cast<std::uint32_t>(crt_static_streams_0075cc90);
    if (address >= base && address <= base + 0x260u)
        crt_lock_006d0236(static_cast<std::int32_t>(((address - base) >> 5) + 28u));
    else EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(address + 32u));
}

// Main 006C7CDE..006C7D0C. Retain the same unaligned-address selection as entry.
__declspec(noinline) void __cdecl crt_unlock_stream_006c7cde(CrtStream* stream) {
    const auto address = reinterpret_cast<std::uint32_t>(stream);
    const auto base = reinterpret_cast<std::uint32_t>(crt_static_streams_0075cc90);
    if (address >= base && address <= base + 0x260u)
        crt_unlock_006d0297(static_cast<std::int32_t>(((address - base) >> 5) + 28u));
    else LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(address + 32u));
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/crt_stream_free_buffer.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D43B5..006D43DF. Capture full flags; clear only the low word after free.
__declspec(noinline) void __cdecl crt_free_stream_buffer_006d43b5(CrtStream* stream) {
    using Word = std::uint32_t;
    const Word address = reinterpret_cast<Word>(stream);
    const Word flags = *reinterpret_cast<const volatile Word*>(address + 12u);
    if ((flags & 0x83u) != 0 && (flags & 8u) != 0) {
        const Word buffer = *reinterpret_cast<const volatile Word*>(address + 8u);
        crt_free_006c6751(reinterpret_cast<void*>(buffer));
        *reinterpret_cast<volatile std::uint16_t*>(address + 12u) &= 0xfbf7u;
        *reinterpret_cast<volatile Word*>(address) = 0;
        *reinterpret_cast<volatile Word*>(address + 8u) = 0;
        *reinterpret_cast<volatile Word*>(address + 4u) = 0;
    }
}

}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)

// === src/core/crt_stream_locks.cpp ===
namespace nr2003::core {

// NR2003.exe 0x006C7CBB through 0x006C7CDD.
void __cdecl crt_lock_stream_index_006c7cbb(std::int32_t index,
                                            CrtStream *stream) {
  if (index < 20) {
    crt_lock_006d0236(
        static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 28U));
  } else {
    EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION *>(
        reinterpret_cast<std::uint8_t *>(stream) + 0x20));
  }
}

// NR2003.exe 0x006C7D0D through 0x006C7D2F.
void __cdecl crt_unlock_stream_index_006c7d0d(std::int32_t index,
                                              CrtStream *stream) {
  if (index < 20) {
    crt_unlock_006d0297(
        static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 28U));
  } else {
    LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION *>(
        reinterpret_cast<std::uint8_t *>(stream) + 0x20));
  }
}

} // namespace nr2003::core

// === src/core/crt_stream_single_flush.cpp ===
namespace nr2003::core {

// NR2003.exe 0x006D2F1C through 0x006D2F49.
std::int32_t __cdecl crt_flush_stream_006d2f1c(CrtStream* stream) {
    if (crt_flush_buffer_006d2f4a(stream) != 0) return -1;
    const auto* flag_bytes = reinterpret_cast<const volatile std::uint8_t*>(&stream->flags);
    if ((flag_bytes[1] & 0x40) != 0) {
        return crt_commit_descriptor_006d7641(stream->descriptor) == 0 ? 0 : -1;
    }
    return 0;
}

}

// === src/core/crt_stream_buffer_flush.cpp ===
namespace nr2003::core {

// NR2003.exe 0x006D2F4A through 0x006D2FA5.
std::int32_t __cdecl crt_flush_buffer_006d2f4a(CrtStream *stream) {
  std::int32_t result = 0;
  const std::uint32_t flags = stream->flags;
  if ((flags & 3U) == 2U && (flags & 0x108U) != 0U) {
    const std::int32_t pending =
        static_cast<std::int32_t>(stream->current - stream->buffer);
    if (pending > 0) {
      const std::int32_t written = crt_write_descriptor_006d3dac(
          stream->descriptor, stream->buffer, static_cast<std::uint32_t>(pending));
      if (written == pending) {
        if ((stream->flags & 0x80U) != 0U)
          stream->flags &= ~2U;
      } else {
        stream->flags |= 0x20U;
        result = -1;
      }
    }
  }
  stream->remaining = 0;
  stream->current = stream->buffer;
  return result;
}

} // namespace nr2003::core

// === src/core/crt_stream_write.cpp ===
namespace nr2003::core {

// NR2003.exe 006C8B60, 47 bytes. Lock even when the product wraps to zero.
std::uint32_t __cdecl crt_write_stream_006c8b60(
    const void* input, std::uint32_t size, std::uint32_t count, CrtStream* stream) {
    crt_lock_stream_006c7c8c(stream);
    const auto result = crt_write_stream_locked_006c8b8f(input, size, count, stream);
    crt_unlock_stream_006c7cde(stream);
    return result;
}

// NR2003.exe 006C8B8F, 266 bytes.
std::uint32_t __cdecl crt_write_stream_locked_006c8b8f(
    const void* input, std::uint32_t size, std::uint32_t count, CrtStream* stream) {
    const auto total = size * count;
    if (total == 0) return 0;
    auto remaining = total;
    auto source = reinterpret_cast<std::uintptr_t>(input);
    auto* const capacity = reinterpret_cast<const volatile std::uint32_t*>(stream->unknown_14 + 4);
    const auto* flag_word = reinterpret_cast<const volatile std::uint16_t*>(&stream->flags);
    auto block = (*flag_word & 0x10c) != 0 ? *capacity : 0x1000u;
    do {
        const auto buffered = stream->flags & 0x108;
        const auto available = buffered ? static_cast<std::uint32_t>(stream->remaining) : 0u;
        if (available != 0) {
            const auto copied = remaining < available ? remaining : available;
            crt_move_006d3fa0(stream->current, reinterpret_cast<const void*>(source), copied);
            auto* const room = reinterpret_cast<volatile std::uint32_t*>(&stream->remaining);
            *room -= copied;
            auto* const current = reinterpret_cast<std::uint8_t* volatile*>(&stream->current);
            *current = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(*current) + copied);
            remaining -= copied;
            source += copied;
        } else if (remaining >= block) {
            if (buffered && crt_flush_buffer_006d2f4a(stream) != 0) break;
            const auto requested = block != 0 ? remaining - remaining % block : remaining;
            const auto written = static_cast<std::uint32_t>(
                crt_write_descriptor_006d3dac(stream->descriptor, reinterpret_cast<const void*>(source), requested));
            if (written != 0xffffffffu) {
                source += written;
                remaining -= written;
            }
            if (written == 0xffffffffu || written < requested) {
                stream->flags |= 0x20;
                break;
            }
        } else {
            const auto byte = *reinterpret_cast<const volatile std::int8_t*>(source);
            if (crt_flush_character_006cc4ac(byte, stream) == -1) break;
            ++source;
            block = *capacity;
            --remaining;
            if (static_cast<std::int32_t>(block) <= 0) block = 1;
        }
    } while (remaining != 0);
    return remaining == 0 ? count : (total - remaining) / size;
}

}

// === src/core/crt_stream_select.cpp ===
namespace nr2003::core {
namespace {
CrtStream* volatile& slot(CrtStream** table, std::uint32_t index) {
    return *reinterpret_cast<CrtStream* volatile*>(reinterpret_cast<std::uintptr_t>(table)+index*4u);
}
std::uint8_t flags_byte(CrtStream* file) {
    return *reinterpret_cast<volatile std::uint8_t*>(&file->flags);
}
CRITICAL_SECTION* stream_lock(CrtStream* file) {
    return reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<std::uintptr_t>(file)+32u);
}
}

// Main 006D3CE4..006D3DAB, 200 bytes. Every lock/allocation edge can change the table.
CrtStream* __cdecl crt_find_free_stream_006d3ce4() {
    CrtStream* selected=nullptr;
    crt_lock_006d0236(2);
    std::uint32_t index=0;
    if (crt_stream_count_00fafca0>0) {
        do {
            auto* file=slot(crt_stream_table_00faec94,index);
            if (!file) {
                auto* allocated=static_cast<CrtStream*>(crt_allocate_006c683a(0x38));
                slot(crt_stream_table_00faec94,index)=allocated;
                file=slot(crt_stream_table_00faec94,index);
                if (file) {
                    InitializeCriticalSection(stream_lock(file));
                    EnterCriticalSection(stream_lock(slot(crt_stream_table_00faec94,index)));
                    selected=slot(crt_stream_table_00faec94,index);
                }
                break;
            }
            if ((flags_byte(file)&0x83u)==0) {
                crt_lock_stream_index_006c7cbb(static_cast<std::int32_t>(index),file);
                auto* table=crt_stream_table_00faec94;
                file=slot(table,index);
                if ((flags_byte(file)&0x83u)==0) {
                    selected=slot(table,index);
                    break;
                }
                crt_unlock_stream_index_006c7d0d(static_cast<std::int32_t>(index),file);
            }
            ++index;
        } while (static_cast<std::int32_t>(index)<crt_stream_count_00fafca0);
    }
    if (selected) {
        auto* words=reinterpret_cast<volatile std::uint32_t*>(selected);
        words[4]|=UINT32_MAX;
        words[1]=0;
        words[3]=0;
        words[2]=0;
        words[0]=0;
        words[7]=0;
    }
    crt_unlock_006d0297(2);
    return selected;
}

}

// === src/core/crt_stream_open.cpp ===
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
#pragma runtime_checks("", restore)
#pragma optimize("", on)
