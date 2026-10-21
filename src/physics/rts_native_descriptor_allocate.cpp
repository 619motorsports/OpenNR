#include "rts_native_descriptor_open.h"

namespace nr::physics {
namespace {
std::uint32_t address(const void* pointer) {return reinterpret_cast<std::uint32_t>(pointer);}
RtsLowIo* entry(std::uint32_t pointer) {return reinterpret_cast<RtsLowIo*>(pointer);}
}

// RTS 1001F89C..1001F9BE, 291 bytes. A rejected entry reloads its page end.
std::uint32_t __cdecl rts_alloc_osfhandle_1001f89c() {
    std::uint32_t result=UINT32_MAX;
    rts_profile_lock_1001a7ec(18);
    for (std::uint32_t page=0;page<64;++page) {
        auto* cell=&rts_lowio_pages_10059260[page];
        auto cursor=address(*cell);
        if (!cursor) {
            auto* memory=rts_profile_crt_malloc_100191be(0x480);
            if (memory) {
                rts_lowio_limit_10059360+=32;
                *cell=memory;
                cursor=address(memory);
                auto end=cursor+0x480u;
                while (cursor<end) {
                    auto* record=entry(cursor);
                    record->flags&=0;
                    *reinterpret_cast<volatile std::uint32_t*>(&record->handle)|=UINT32_MAX;
                    record->lock_initialized&=0;
                    *reinterpret_cast<volatile std::uint8_t*>(record->unknown_05)=10;
                    const auto base=address(*cell);
                    cursor+=36;
                    end=base+0x480u;
                }
                result=page<<5;
                rts_lock_handle_1001fba3(result);
            }
            break;
        }
        auto end=cursor+0x480u;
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
                    *reinterpret_cast<volatile std::uint32_t*>(&record->handle)|=UINT32_MAX;
                    const auto delta=static_cast<std::int32_t>(cursor-address(*cell));
                    result=static_cast<std::uint32_t>(delta/36)+(page<<5);
                    if (result!=UINT32_MAX) goto done;
                    break;
                }
                LeaveCriticalSection(lock);
            }
            const auto base=address(*cell);
            cursor+=36;
            end=base+0x480u;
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
        const auto offset=(descriptor&31)*36;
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
