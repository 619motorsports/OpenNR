#include "rts_directory_operation.h"
#include "rts_directory_state.h"
#include "rts_persistent_fields.h"
#include "rts_profile_file_open.h"
#include "rts_startup_providers.h"
#include "../menus/rts_streaming_source.h"

#if defined(NR2003_RTS_DIRECTORY_FRAMES)
#ifdef _WIN32
#if !defined(__clang__) || !defined(_M_IX86)
#error The directory public frames require the selected Clang i686 profile.
#endif
#endif
#ifdef __clang__
#define NR_RTS_MUSTTAIL [[clang::musttail]]
#else
#define NR_RTS_MUSTTAIL
#endif
#include <intrin.h>

namespace nr2003::menus {

// RTS 10006900..10006971: 105 code bytes plus nine unreachable alignment NOPs.
// Read the public homes after the predicates. The direct route reuses the
// caller's return address and homes instead of making a second call frame.
__declspec(noinline) std::uint32_t __cdecl seek_stream_file_10006900(void*, std::uint32_t) {
    using namespace nr::physics;
    using Word = std::uint32_t;
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
        NR_RTS_MUSTTAIL return seek_stream_file_direct_10005af0(reinterpret_cast<void*>(home[0]), home[1]);
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }

    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    // Only the five argument words are initialized. The callback owns result.
    // The selected compiler determines the gap from this packet to the homes.
    volatile Word packet[6];
    packet[1] = reinterpret_cast<std::uintptr_t>(home);
    packet[3] = 0;
    packet[4] = 0;
    packet[5] = 0x1a;
    packet[2] = reinterpret_cast<std::uintptr_t>(home + 1);
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290,
        reinterpret_cast<void**>(const_cast<Word*>(packet)),
        const_cast<Word*>(packet + 1));
    return packet[0];
}

} // namespace nr2003::menus

namespace nr::physics {

// RTS 100060D0..1000613D: 101 code bytes plus nine unreachable alignment NOPs.
__declspec(noinline) std::uint32_t __cdecl rts_archive_file_position_100060d0(void*) {
    using Word = std::uint32_t;
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
        // The raw provider declares its one cdecl machine word as a DWORD.
        // This ABI-only view permits musttail without changing that declaration.
        using Direct = std::uint32_t (__cdecl*)(void*);
        NR_RTS_MUSTTAIL return reinterpret_cast<Direct>(rts_directory_raw_10005870)(
            reinterpret_cast<void*>(home[0]));
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }

    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    volatile Word packet[6];
    packet[1] = reinterpret_cast<std::uintptr_t>(home);
    packet[5] = 0x0e;
    packet[2] = 0;
    packet[3] = 0;
    packet[4] = 0;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290,
        reinterpret_cast<void**>(const_cast<Word*>(packet)),
        const_cast<Word*>(packet + 1));
    return packet[0];
}

} // namespace nr::physics

#else

namespace nr::physics {

// RTS 10005290..100055B3, 804 bytes; 33-entry data table at 100055B4.
// Native body SHA256: 2f921dafeb3f17727926539ed51f1db89b5c7696602078c25524c124af650feb.
void __cdecl rts_directory_operation_10005290(std::int32_t* output, std::uint32_t* operation) {
    using persistent_detail::pointer;
    using persistent_detail::word;
    const auto* captured = pointer(word(&operation));
    const auto command = word(captured, 16);
    std::uint32_t result = 0;
    std::uint8_t byte_result = 0;

    switch (command) {
    case 0: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        byte_result = static_cast<std::uint8_t>(rts_directory_raw_10005e50(first));
        break;
    }
    case 1: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = static_cast<std::uint32_t>(rts_change_directory_direct_10007bb0(reinterpret_cast<const char*>(first)));
        break;
    }
    case 2:
        result = rts_file_push_directory_direct_10007e60();
        break;
    case 3:
        result = rts_file_pop_directory_direct_10007ea0();
        break;
    case 4: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_directory_raw_10006330(first);
        break;
    }
    case 5: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_file_get_failed_callback_direct_10006340(reinterpret_cast<RtsFailedLoadCallback*>(first));
        break;
    }
    case 6: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_profile_close_direct_10005640(pointer(first));
        break;
    }
    case 7: {
        const auto* second_home = pointer(word(captured, 4));
        const auto* first_home = pointer(word(captured));
        const auto second = word(second_home);
        const auto first = word(first_home);
        result = rts_directory_raw_10005660(first, second);
        break;
    }
    case 8: {
        const auto* second_home = pointer(word(captured, 4));
        const auto second = word(second_home);
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_directory_raw_10005670(first, second);
        break;
    }
    case 9: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_directory_raw_10005690(first);
        break;
    }
    case 10: {
        const auto* second_home = pointer(word(captured, 4));
        const auto* first_home = pointer(word(captured));
        const auto second = word(second_home);
        const auto first = word(first_home);
        result = rts_directory_raw_100056b0(first, second);
        break;
    }
    case 11: {
        const auto* second_home = pointer(word(captured, 4));
        const auto second = word(second_home);
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_directory_raw_10005800(first, second);
        break;
    }
    case 12: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_directory_raw_10005830(first);
        break;
    }
    case 13: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_directory_raw_10005850(first);
        break;
    }
    case 14: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_directory_raw_10005870(first);
        break;
    }
    case 15: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_file_get_directory_direct_10005880(reinterpret_cast<char*>(first));
        break;
    }
    case 16: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_directory_raw_100058a0(first);
        break;
    }
    case 17: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_directory_raw_100058c0(first);
        break;
    }
    case 18: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_file_get_drive_direct_10005a40(reinterpret_cast<std::uint32_t*>(first));
        break;
    }
    case 19: {
        const auto* second_home = pointer(word(captured, 4));
        const auto* first_home = pointer(word(captured));
        const auto second = word(second_home);
        const auto first = word(first_home);
        result = rts_directory_raw_10005a60(first, second);
        break;
    }
    case 20: {
        const auto* second_home = pointer(word(captured, 4));
        const auto second = word(second_home);
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_file_open_direct_10005a70(reinterpret_cast<void**>(first), reinterpret_cast<const char*>(second));
        break;
    }
    case 21: {
        const auto* second_home = pointer(word(captured, 4));
        const auto* first_home = pointer(word(captured));
        const auto second = word(second_home);
        const auto first = word(first_home);
        result = rts_directory_raw_10005a80(first, second);
        break;
    }
    case 22: {
        const auto* fourth_home = pointer(word(captured, 12));
        const auto fourth = word(fourth_home);
        const auto* third_home = pointer(word(captured, 8));
        const auto third = word(third_home);
        const auto* second_home = pointer(word(captured, 4));
        const auto second = word(second_home);
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_directory_raw_10005a90(first, second, third, fourth);
        break;
    }
    case 23: {
        const auto* third_home = pointer(word(captured, 8));
        const auto third = word(third_home);
        const auto* second_home = pointer(word(captured, 4));
        const auto* first_home = pointer(word(captured));
        const auto second = word(second_home);
        const auto first = word(first_home);
        result = rts_profile_read_direct_10005ab0(pointer(first), pointer(second), third);
        break;
    }
    case 24: {
        const auto* second_home = pointer(word(captured, 4));
        const auto second = word(second_home);
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_directory_raw_10005ad0(first, second);
        break;
    }
    case 25: {
        const auto* second_home = pointer(word(captured, 4));
        const auto* first_home = pointer(word(captured));
        const auto second = word(second_home);
        const auto first = word(first_home);
        result = rts_directory_raw_10005ae0(first, second);
        break;
    }
    case 26: {
        const auto* second_home = pointer(word(captured, 4));
        const auto second = word(second_home);
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = nr2003::menus::seek_stream_file_direct_10005af0(pointer(first), second);
        break;
    }
    case 27: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_file_set_drive_direct_10005b00(first);
        break;
    }
    case 28: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_profile_size_direct_10005b20(pointer(first));
        break;
    }
    case 29: {
        const auto* third_home = pointer(word(captured, 8));
        const auto third = word(third_home);
        const auto* second_home = pointer(word(captured, 4));
        const auto second = word(second_home);
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_directory_raw_10005b30(first, second, third);
        break;
    }
    case 30: {
        const auto* second_home = pointer(word(captured, 4));
        const auto* first_home = pointer(word(captured));
        const auto second = word(second_home);
        const auto first = word(first_home);
        result = rts_directory_raw_10008360(first, second);
        break;
    }
    case 31: {
        const auto* first_home = pointer(word(captured));
        const auto first = word(first_home);
        result = rts_directory_raw_10008420(first);
        break;
    }
    case 32:
        rts_directory_raw_10008430();
        result = 1;
        break;
    default:
        break;
    }

    auto* target = pointer(word(&output));
    if (command == 0) *reinterpret_cast<volatile std::uint8_t*>(target) = byte_result;
    else word(target) = result;
}

} // namespace nr::physics

#endif
