#include "rts_profile_file_operations.h"

namespace nr::physics {
namespace {

struct FileArguments {
    void* volatile first;
    void* volatile second;
    void* volatile third;
    void* volatile fourth;
    volatile std::uint32_t operation;
};
static_assert(sizeof(FileArguments) == 20);
static_assert(offsetof(FileArguments, operation) == 16);

}

// rts.dll 10005BF0, 101 bytes in two ranges. The actual callback owns the result slot.
std::uint32_t __cdecl rts_profile_close_file_10005bf0(void* file) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1)
        return rts_profile_close_direct_10005640(*reinterpret_cast<void* volatile*>(&file));
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    FileArguments arguments;
    arguments.first = &file;
    arguments.operation = 6;
    arguments.second = nullptr;
    arguments.third = nullptr;
    arguments.fourth = nullptr;
    void* result;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, &result, reinterpret_cast<std::uint32_t*>(&arguments));
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(result));
}

// rts.dll 10006680, 111 bytes in two ranges. Three frame words point to the incoming argument slots.
std::uint32_t __cdecl rts_profile_read_file_10006680(void* file, void* output, std::uint32_t bytes) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        const auto count = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
        auto* input = *reinterpret_cast<void* volatile*>(&file);
        auto* buffer = *reinterpret_cast<void* volatile*>(&output);
        return rts_profile_read_direct_10005ab0(input, buffer, count);
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    FileArguments arguments;
    arguments.first = &file;
    arguments.second = &output;
    arguments.operation = 23;
    arguments.third = &bytes;
    arguments.fourth = nullptr;
    void* result;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, &result, reinterpret_cast<std::uint32_t*>(&arguments));
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(result));
}

// rts.dll 100069F0, 101 bytes in two ranges. The native size result remains a complete DWORD.
std::uint32_t __cdecl rts_profile_file_size_100069f0(void* file) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1)
        return rts_profile_size_direct_10005b20(*reinterpret_cast<void* volatile*>(&file));
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    FileArguments arguments;
    arguments.first = &file;
    arguments.operation = 28;
    arguments.second = nullptr;
    arguments.third = nullptr;
    arguments.fourth = nullptr;
    void* result;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, &result, reinterpret_cast<std::uint32_t*>(&arguments));
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(result));
}

}
