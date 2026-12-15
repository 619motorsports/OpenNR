#include "rts_ptr32_compat.h"
#include "../platform/msvc_alias.h"
#include "rts_profile_file_open.h"
#include "rts_directory_operation.h"

#ifdef _WIN32
#include <intrin.h>

#if !defined(__clang__) || !defined(_M_IX86)
#error The file open and callback entries require the Clang i686 directory frame profile.
#endif
#endif

#ifdef __clang__
#define NR_RTS_MUSTTAIL [[clang::musttail]]
#else
#define NR_RTS_MUSTTAIL
#endif

namespace nr::physics {
namespace {

using Word = std::uint32_t;
NR_ASSERT_LAYOUT_32((sizeof(void*) == sizeof(Word)), "");

__forceinline bool direct_file_operation() {
    return static_cast<RtsMemoryPredicate volatile&>(rts_memory_direct_enabled_1002bb9c)() == 1;
}

__forceinline bool dispatch_file_operation_enabled() {
    if (static_cast<RtsMemoryPredicate volatile&>(rts_memory_dispatch_enabled_1002bb98)() == 1)
        return true;
    static_cast<RtsMemoryPredicate volatile&>(rts_memory_unavailable_1002bb94)();
    return false;
}

// The dispatcher owns the result word. The argument words point to the
// incoming cdecl stack slots, not copies of their values.
template<Word Command, bool TwoArguments = false>
__forceinline Word dispatch_file_operation(const volatile Word* homes) {
    volatile Word packet[6];
    packet[1] = nr::physics::rts_ptr_to_u32(homes);
    if constexpr (TwoArguments) {
        packet[3] = 0;
        packet[4] = 0;
        packet[5] = Command;
        packet[2] = nr::physics::rts_ptr_to_u32(homes + 1);
    } else {
        packet[5] = Command;
        packet[2] = 0;
        packet[3] = 0;
        packet[4] = 0;
    }
    auto* result = const_cast<Word*>(packet);
    static_cast<RtsMemoryDispatch volatile&>(rts_memory_dispatch_1002bba0)(
        rts_directory_operation_10005290, reinterpret_cast<void**>(result), result + 1);
    return packet[0];
}

} // namespace

// 10006360, fileSetFailedLoadCallback. The raw provider stores the pointer bits.
Word __cdecl rts_file_set_failed_callback_10006360(Word callback) {
#ifndef _WIN32
    volatile Word homes[1] = {callback};
#else
    (void)callback;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
#endif
    if (direct_file_operation()) {
        NR_RTS_MUSTTAIL return rts_directory_raw_10006330(homes[0]);
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<4>(homes) : 0;
}

// 100063D0, fileGetFailedLoadCallback.
Word __cdecl rts_file_get_failed_callback_100063d0(RtsFailedLoadCallback* output) {
#ifndef _WIN32
    if (direct_file_operation()) {
        return rts_file_get_failed_callback_direct_10006340(output);
    }
    volatile Word homes[1] = {nr::physics::rts_ptr_to_u32(output)};
    return dispatch_file_operation_enabled() ? dispatch_file_operation<5>(homes) : 0;
#else
    (void)output;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (direct_file_operation()) {
        NR_RTS_MUSTTAIL return rts_file_get_failed_callback_direct_10006340(
            reinterpret_cast<RtsFailedLoadCallback*>(homes[0]));
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<5>(homes) : 0;
#endif
}

// 10006440, fileOpenModify. The native 10005A60 bridge selects mode 2.
Word __cdecl rts_file_open_modify_10006440(Word output, Word name_arg) {
#ifndef _WIN32
    volatile Word homes[2] = {output, name_arg};
#else
    (void)output;
    (void)name_arg;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
#endif
    if (direct_file_operation()) {
        const auto name = homes[1];
        NR_RTS_MUSTTAIL return rts_directory_raw_10005a60(homes[0], name);
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<19, true>(homes) : 0;
}

// 100064C0, fileOpenRead.
Word __cdecl rts_file_open_raw_100064c0(void** output, const char* name_arg) {
#ifndef _WIN32
    if (direct_file_operation()) {
        return rts_file_open_direct_10005a70(output, name_arg);
    }
    volatile Word homes[2] = {nr::physics::rts_ptr_to_u32(output), nr::physics::rts_ptr_to_u32(name_arg)};
    return dispatch_file_operation_enabled() ? dispatch_file_operation<20, true>(homes) : 0;
#else
    (void)output;
    (void)name_arg;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (direct_file_operation()) {
        const auto* name = reinterpret_cast<const char*>(homes[1]);
        NR_RTS_MUSTTAIL return rts_file_open_direct_10005a70(reinterpret_cast<void**>(homes[0]), name);
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<20, true>(homes) : 0;
#endif
}

// 10006540, fileOpenAppend. The native 10005A80 bridge selects mode 8.
Word __cdecl rts_file_open_append_10006540(Word output, Word name_arg) {
#ifndef _WIN32
    volatile Word homes[2] = {output, name_arg};
#else
    (void)output;
    (void)name_arg;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
#endif
    if (direct_file_operation()) {
        const auto name = homes[1];
        NR_RTS_MUSTTAIL return rts_directory_raw_10005a80(homes[0], name);
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<21, true>(homes) : 0;
}

// Each stock bridge is a five-byte jump to the next provider.
Word __cdecl rts_profile_open_read_10008340(void** output, const char* name) {
    NR_RTS_MUSTTAIL return rts_profile_open_bridge_10008720(output, name);
}

__declspec(noinline) Word __cdecl rts_profile_open_bridge_10008720(void** output, const char* name) {
    NR_RTS_MUSTTAIL return rts_profile_open_shared_10009430(output, name);
}

__declspec(noinline) Word __cdecl rts_file_open_direct_10005a70(void** output, const char* name) {
    NR_RTS_MUSTTAIL return rts_file_open_native_100073e0(output, name);
}

// rts.dll 10006340, 18 bytes. Read the supplied slot before the shared callback value.
__declspec(noinline) Word __cdecl rts_file_get_failed_callback_direct_10006340(RtsFailedLoadCallback* output) {
    auto* slot = *reinterpret_cast<RtsFailedLoadCallback* volatile*>(&output);
    const auto callback = *reinterpret_cast<RtsFailedLoadCallback volatile*>(rts_file_failed_load_callback_1003bdf0);
    *reinterpret_cast<RtsFailedLoadCallback volatile*>(slot) = callback;
    return 1;
}

}
