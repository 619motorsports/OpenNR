#include "rts_profile_file_open.h"

namespace nr::physics {
namespace {

struct OpenArguments {
    void* volatile first;
    void* volatile second;
    void* volatile third;
    void* volatile fourth;
    volatile std::uint32_t operation;
};
static_assert(sizeof(OpenArguments) == 20);
static_assert(offsetof(OpenArguments, operation) == 16);

}

// rts.dll 10008340/5 bytes and 10008720/5 bytes. Both native bridges retain the real backend.
std::uint32_t __cdecl rts_profile_open_read_10008340(void** output, const char* filename) {
    return rts_profile_open_bridge_10008720(output, filename);
}

std::uint32_t __cdecl rts_profile_open_bridge_10008720(void** output, const char* filename) {
    return rts_profile_open_shared_10009430(output, filename);
}

// rts.dll 100064C0, 105 bytes in two ranges. The frame points to the logical incoming slots.
std::uint32_t __cdecl rts_file_open_raw_100064c0(void** output, const char* filename) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        const auto* name = *reinterpret_cast<const char* volatile*>(&filename);
        auto** slot = *reinterpret_cast<void** volatile*>(&output);
        return rts_file_open_direct_10005a70(slot, name);
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    OpenArguments arguments;
    arguments.first = &output;
    arguments.third = nullptr;
    arguments.fourth = nullptr;
    arguments.operation = 20;
    arguments.second = &filename;
    void* result;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, &result, reinterpret_cast<std::uint32_t*>(&arguments));
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(result));
}

// rts.dll 10005A70, 5 bytes. The original direct provider is another native bridge.
std::uint32_t __cdecl rts_file_open_direct_10005a70(void** output, const char* filename) {
    return rts_file_open_native_100073e0(output, filename);
}

// rts.dll 100063D0, 101 bytes in two ranges. The getter returns the complete callback result.
std::uint32_t __cdecl rts_file_get_failed_callback_100063d0(RtsFailedLoadCallback* output) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1)
        return rts_file_get_failed_callback_direct_10006340(*reinterpret_cast<RtsFailedLoadCallback* volatile*>(&output));
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    OpenArguments arguments;
    arguments.first = &output;
    arguments.operation = 5;
    arguments.second = nullptr;
    arguments.third = nullptr;
    arguments.fourth = nullptr;
    void* result;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, &result, reinterpret_cast<std::uint32_t*>(&arguments));
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(result));
}

// rts.dll 10006340, 18 bytes. Read the supplied slot before the shared callback value.
std::uint32_t __cdecl rts_file_get_failed_callback_direct_10006340(RtsFailedLoadCallback* output) {
    auto* slot = *reinterpret_cast<RtsFailedLoadCallback* volatile*>(&output);
    const auto callback = *reinterpret_cast<RtsFailedLoadCallback volatile*>(rts_file_failed_load_callback_1003bdf0);
    *reinterpret_cast<RtsFailedLoadCallback volatile*>(slot) = callback;
    return 1;
}

}
