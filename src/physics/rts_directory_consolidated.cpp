#include "rts_ptr32_compat.h"
#include "../platform/msvc_alias.h"
#include "rts_directory_enumeration.h"
#include "rts_directory_find.h"
#include "rts_directory_state.h"
#include "../network/rts_runtime_startup.h"
#include "rts_directory_crt.h"
#include <intrin.h>
#include "rts_directory_change.h"

// === src/physics/rts_directory_enumeration.cpp ===
namespace nr::physics {

// rts.dll 10005F70, 105 bytes.
std::uint32_t __cdecl rts_directory_first_10005f70(char* output, const char* pattern) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        return rts_directory_raw_10005800(
            reinterpret_cast<std::uintptr_t>(output),
            reinterpret_cast<std::uintptr_t>(pattern));
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    std::uint32_t result = 0;
    std::uint32_t arguments[5] = {
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&output)),
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&pattern)),
        0,
        0,
        0x0b,
    };
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, reinterpret_cast<void**>(&result), arguments);
    return *reinterpret_cast<volatile std::uint32_t*>(&result);
}

// rts.dll 10006060, 101 bytes.
std::uint32_t __cdecl rts_directory_next_10006060(char* output) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        return rts_directory_raw_10005850(reinterpret_cast<std::uintptr_t>(output));
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    std::uint32_t result = 0;
    std::uint32_t arguments[5] = {
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&output)),
        0,
        0,
        0,
        0x0d,
    };
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, reinterpret_cast<void**>(&result), arguments);
    return *reinterpret_cast<volatile std::uint32_t*>(&result);
}

}

// === src/physics/rts_directory_dispatch.cpp ===
namespace nr::physics {
namespace {

struct DirectoryArguments {
    void* volatile first;
    void* volatile second;
    void* volatile third;
    void* volatile fourth;
    volatile std::uint32_t operation;
};
NR_ASSERT_LAYOUT_32((sizeof(DirectoryArguments) == 20), "");
NR_ASSERT_LAYOUT_32((offsetof(DirectoryArguments, operation) == 16), "");

std::uint32_t dispatch_directory_op(void* first, std::uint32_t operation) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    std::uint32_t result = 0;
    DirectoryArguments arguments{};
    arguments.first = first;
    arguments.second = nullptr;
    arguments.third = nullptr;
    arguments.fourth = nullptr;
    arguments.operation = operation;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290,
        reinterpret_cast<void**>(&result),
        reinterpret_cast<std::uint32_t*>(&arguments));
    return *reinterpret_cast<volatile std::uint32_t*>(&result);
}

}

// rts.dll 10006140, 101 bytes in two ranges.
std::uint32_t __cdecl rts_file_get_directory_10006140(char* output) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        return rts_file_get_directory_direct_10005880(output);
    }
    return dispatch_directory_op(&output, 0x0f);
}

// rts.dll 100062C0, 101 bytes in two ranges.
std::uint32_t __cdecl rts_file_get_drive_100062c0(std::uint32_t* output) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        return rts_file_get_drive_direct_10005a40(output);
    }
    return dispatch_directory_op(&output, 18);
}

// rts.dll 10006980, 101 bytes in two ranges.
std::uint32_t __cdecl rts_file_set_drive_10006980(std::uint32_t drive) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        return rts_file_set_drive_direct_10005b00(drive);
    }
    return dispatch_directory_op(&drive, 27);
}

// rts.dll 10007F50, 97 bytes in two ranges.
std::uint32_t __cdecl rts_file_push_directory_10007f50() {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        return rts_file_push_directory_direct_10007e60();
    }
    return dispatch_directory_op(nullptr, 2);
}

// rts.dll 10007FC0, 97 bytes in two ranges.
std::uint32_t __cdecl rts_file_pop_directory_10007fc0() {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        return rts_file_pop_directory_direct_10007ea0();
    }
    return dispatch_directory_op(nullptr, 3);
}


}

// === src/physics/rts_directory_state.cpp ===
namespace nr::physics {

// rts.dll 10005880, 25 bytes.
std::uint32_t __cdecl rts_file_get_directory_direct_10005880(char *output) {
  return nr2003::network::rts_runtime_getcwd_10017f78(output, 0x403) != nullptr
             ? 1u
             : 0u;
}

// rts.dll 10005A40, 18 bytes. The output argument reload follows the CRT call.
std::uint32_t __cdecl
rts_file_get_drive_direct_10005a40(std::uint32_t *output) {
  const auto drive = rts_get_drive_10017128();
  **reinterpret_cast<std::uint32_t *volatile *>(&output) = drive - 1u;
  return 1;
}

// rts.dll 10005B00, 20 bytes.
std::uint32_t __cdecl rts_file_set_drive_direct_10005b00(std::uint32_t drive) {
  return rts_set_drive_1001716b(drive + 1u) == 0 ? 1u : 0u;
}

// rts.dll 10007E60, 61 bytes. Failure decrements the live counter, not its
// captured value.
std::uint32_t __cdecl rts_file_push_directory_direct_10007e60() {
  const auto depth = rts_directory_depth_1002b3c4;
  if (depth >= 7)
    return 0;
  const auto next = static_cast<std::uint32_t>(depth) + 1u;
  rts_directory_depth_1002b3c4 = static_cast<std::int32_t>(next);
  auto *output = reinterpret_cast<char *>(
      reinterpret_cast<std::uintptr_t>(rts_directory_stack_1003ced8) +
      next * 0x201u);
  if (nr2003::network::rts_runtime_getcwd_10017f78(output, 0x200) != nullptr)
    return 1;
  rts_directory_depth_1002b3c4 = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(rts_directory_depth_1002b3c4) - 1u);
  return 0;
}

// rts.dll 10007EA0, 47 bytes. The callback can change the live counter.
std::uint32_t __cdecl rts_file_pop_directory_direct_10007ea0() {
  const auto depth = rts_directory_depth_1002b3c4;
  if (depth < 0)
    return 0;
  const auto path = reinterpret_cast<const char *>(
      reinterpret_cast<std::uintptr_t>(rts_directory_stack_1003ced8) +
      static_cast<std::uint32_t>(depth) * 0x201u);
  const auto result = rts_change_directory_direct_10007bb0(path);
  rts_directory_depth_1002b3c4 = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(rts_directory_depth_1002b3c4) - 1u);
  return static_cast<std::uint32_t>(result);
}

} // namespace nr::physics

// === src/physics/rts_directory_crt.cpp ===
namespace nr::physics {

// rts.dll 10017128, 67 bytes.
std::uint32_t __cdecl rts_get_drive_10017128() {
    char directory[260];
    if (GetCurrentDirectoryA(260, directory) == 0) return 0;
    if (*reinterpret_cast<const volatile char*>(directory + 1) != ':') {
#ifndef _WIN32
        return 3u;
#else
        return 0;
#endif
    }
    const auto letter = *reinterpret_cast<const volatile std::uint8_t*>(directory);
    return static_cast<std::uint32_t>(rts_toupper(letter)) - 0x40u;
}

// rts.dll 1001716B, 115 bytes. The directory string uses the actual incoming argument word.
std::int32_t __cdecl rts_set_drive_1001716b(std::uint32_t drive) {
    const auto number = *reinterpret_cast<volatile std::uint32_t*>(&drive);
    if (static_cast<std::int32_t>(number) < 1 || static_cast<std::int32_t>(number) > 31) {
        *rts_errno() = 13;
        *rts_doserrno() = 15;
        return -1;
    }
#ifndef _WIN32
    return 0;
#else
    rts_profile_lock_1001a7ec(12);
    auto* path = reinterpret_cast<volatile std::uint8_t*>(&drive);
    path[2] = 0;
    path[0] = static_cast<std::uint8_t>(number + 0x40u);
    path[1] = ':';
    std::int32_t result = 0;
    if (SetCurrentDirectoryA(reinterpret_cast<const char*>(&drive)) == 0) {
        rts_dosmaperr(GetLastError());
        result = -1;
    }
    rts_profile_unlock_1001a84d(12);
    return result;
#endif
}

}

namespace nr2003::network {

// rts.dll 10017F78, 39 bytes. Reuse the canonical startup declaration.
char* __cdecl rts_runtime_getcwd_10017f78(char* output, std::uint32_t capacity) {
    nr::physics::rts_profile_lock_1001a7ec(12);
    const auto bytes = *reinterpret_cast<volatile std::uint32_t*>(&capacity);
    auto* destination = *reinterpret_cast<char* volatile*>(&output);
    auto* result = nr::physics::rts_get_directory_locked_10017fc8(0, destination, bytes);
    nr::physics::rts_profile_unlock_1001a84d(12);
    return result;
}

}

// === src/physics/rts_directory_crt_path.cpp ===
namespace nr::physics {

// rts.dll 10017FC8, 213 bytes. Keep signed capacity comparisons and late incoming-slot reads.
char* __cdecl rts_get_directory_locked_10017fc8(std::uint32_t drive, char* destination, std::uint32_t capacity) {
    const auto number = *reinterpret_cast<volatile std::uint32_t*>(&drive);
    char directory[260];
    std::uint32_t length;
    if (number != 0) {
        if (rts_drive_present_1001809d(number) == 0) {
            *rts_doserrno() = 15;
            *rts_errno() = 13;
            return nullptr;
        }
        auto* path = reinterpret_cast<volatile std::uint8_t*>(&drive);
        path[3] = 0;
        path[0] = static_cast<std::uint8_t>(number + 0x40u);
        path[1] = ':';
        path[2] = '.';
        char* filename;
        length = GetFullPathNameA(reinterpret_cast<const char*>(&drive), 260, directory, &filename);
    } else length = GetCurrentDirectoryA(260, directory);
    if (length == 0) return nullptr;
    ++length;
    if (length > 260u) return nullptr;
    if (destination == nullptr) {
        const auto bytes = *reinterpret_cast<volatile std::uint32_t*>(&capacity);
        const auto allocated = static_cast<std::int32_t>(length) <= static_cast<std::int32_t>(bytes) ? bytes : length;
        destination = static_cast<char*>(rts_profile_crt_malloc_100191be(allocated));
        if (destination == nullptr) {
            *rts_errno() = 12;
            return nullptr;
        }
    } else if (static_cast<std::int32_t>(length) > static_cast<std::int32_t>(*reinterpret_cast<volatile std::uint32_t*>(&capacity))) {
        *rts_errno() = 34;
        return nullptr;
    }
    return rts_strcpy(destination, directory);
}

// rts.dll 1001809D, 55 bytes. The root string uses the actual incoming argument word.
std::uint32_t __cdecl rts_drive_present_1001809d(std::uint32_t drive) {
    const auto number = *reinterpret_cast<volatile std::uint32_t*>(&drive);
    if (number == 0) return 1;
    auto* path = reinterpret_cast<volatile std::uint8_t*>(&drive);
    path[3] = 0;
    path[0] = static_cast<std::uint8_t>(number + 0x40u);
    path[1] = ':';
    path[2] = '\\';
    const auto type = GetDriveTypeA(reinterpret_cast<const char*>(&drive));
    return type != 0 && type != 1 ? 1u : 0u;
}

}

// === src/physics/rts_directory_find.cpp ===
namespace nr::physics {

// RTS 10025390, 10025394, 10025398, and 100253AC.
const std::uint32_t rts_find_hidden_10025390[] = {FILE_ATTRIBUTE_HIDDEN};
const std::uint32_t rts_find_system_10025394[] = {FILE_ATTRIBUTE_SYSTEM};
const std::uint32_t rts_find_directory_10025398[] = {FILE_ATTRIBUTE_DIRECTORY};
const std::uint32_t rts_find_offline_100253ac[] = {FILE_ATTRIBUTE_OFFLINE};

// rts.dll 10005E30, 20 bytes. Reset the search mode before closing the actual finder.
void __cdecl rts_directory_find_done_10005e30() {
    rts_directory_find_mode_1003bde8 = 0;
    reinterpret_cast<RtsFileFinder*>(rts_directory_finder_1003bd78)->close_1000d0d0();
}

// rts.dll 100056E0, 288 bytes. The initial result overwrites the actual incoming pattern word.
std::uint32_t __cdecl rts_find_directory_entry_100056e0(std::int32_t mode, char* output, const char* pattern) {
    auto* finder = reinterpret_cast<RtsFileFinder*>(rts_directory_finder_1003bd78);
    const auto* initial_pattern = *reinterpret_cast<const char* volatile*>(&pattern);
    const auto started = initial_pattern != nullptr;
    std::uint32_t result = started ? finder->first_1000d0e0(initial_pattern) : finder->next_1000d270();
    *reinterpret_cast<volatile std::uint32_t*>(&pattern) = result;
    if (result == 1) {
        const auto captured_mode = *reinterpret_cast<volatile std::int32_t*>(&mode);
        do {
            const auto attributes = finder->attribute_1000d300();
            const auto offline = *reinterpret_cast<const volatile std::uint32_t*>(rts_find_offline_100253ac);
            const auto system = *reinterpret_cast<const volatile std::uint32_t*>(rts_find_system_10025394);
            const auto hidden = *reinterpret_cast<const volatile std::uint32_t*>(rts_find_hidden_10025390);
            if ((attributes & (offline | system | hidden)) == 0) {
                const auto directory = *reinterpret_cast<const volatile std::uint32_t*>(rts_find_directory_10025398);
                bool accepted;
                if (captured_mode == 1) {
                    accepted = false;
                    if ((attributes & directory) != 0 &&
                        !rts_find_equal_bytes(finder->name_1000d310(), rts_find_dot_1002b278, 2) &&
                        !rts_find_equal_bytes(finder->name_1000d310(), rts_find_parent_1002b27c, 3)) accepted = true;
                } else accepted = (attributes & directory) == 0;
                if (accepted) {
                    const auto* name = finder->name_1000d310();
                    auto* destination = *reinterpret_cast<char* volatile*>(&output);
                    rts_find_copy_text(destination, name);
                    break;
                }
            }
            result = finder->next_1000d270();
        } while (result == 1);
    }
    if (started && *reinterpret_cast<volatile std::uint32_t*>(&pattern) == 1 && result == 0)
        rts_directory_find_done_10005e30();
    return result;
}

// rts.dll 100056B0, 43 bytes.
std::uint32_t __cdecl rts_directory_raw_100056b0(std::uint32_t output, std::uint32_t pattern) {
    if (rts_directory_find_mode_1003bde8 != 0) return 0;
    const auto result = rts_find_directory_entry_100056e0(0, reinterpret_cast<char*>(output), reinterpret_cast<const char*>(pattern));
    if (result == 1) rts_directory_find_mode_1003bde8 = 1;
    return result;
}

// rts.dll 10005800, 48 bytes.
std::uint32_t __cdecl rts_directory_raw_10005800(std::uint32_t output, std::uint32_t pattern) {
    if (rts_directory_find_mode_1003bde8 != 0) return 0;
    const auto result = rts_find_directory_entry_100056e0(1, reinterpret_cast<char*>(output), reinterpret_cast<const char*>(pattern));
    if (result == 1) rts_directory_find_mode_1003bde8 = 2;
    return result;
}

// rts.dll 10005830, 30 bytes.
std::uint32_t __cdecl rts_directory_raw_10005830(std::uint32_t output) {
    if (rts_directory_find_mode_1003bde8 != 1) return 0;
    return rts_find_directory_entry_100056e0(0, reinterpret_cast<char*>(output), nullptr);
}

// rts.dll 10005850, 30 bytes.
std::uint32_t __cdecl rts_directory_raw_10005850(std::uint32_t output) {
    if (rts_directory_find_mode_1003bde8 != 2) return 0;
    return rts_find_directory_entry_100056e0(1, reinterpret_cast<char*>(output), nullptr);
}

}

// === src/physics/rts_directory_find_handle.cpp ===
namespace nr::physics {

// rts.dll 10014D70, 14 bytes.
void* __thiscall RtsFindHandle::assign_10014d70(void* const* handle) {
    rts_find_field<void*>(this, sizeof(void*)) = *reinterpret_cast<void* const volatile*>(handle);
    return this;
}

// rts.dll 10014D80, 4 bytes.
void* __thiscall RtsFindHandle::get_10014d80() { return rts_find_field<void*>(this, sizeof(void*)); }

// rts.dll 10014D90, 17 bytes.
bool __thiscall RtsFindHandle::valid_10014d90() {
    const auto handle = rts_find_field<void*>(this, sizeof(void*));
    const auto invalid = rts_find_field<void*>(this, 0);
    return handle != invalid;
}

// rts.dll 10014DD0, 6 bytes.
void __thiscall RtsFindHandle::invalidate_10014dd0() { rts_find_field<void*>(this, sizeof(void*)) = rts_find_field<void*>(this, 0); }

// rts.dll 10014CB0, 30 bytes. Invalidate after FindClose, including failure.
std::int32_t __thiscall RtsFindHandle::close_10014cb0() {
    const auto result = FindClose(get_10014d80());
    invalidate_10014dd0();
    return result;
}

// rts.dll 10014CD0, 51 bytes. The returned handle overwrites the incoming data-pointer word.
std::int32_t __thiscall RtsFindHandle::first_10014cd0(const char* pattern, void* data) {
    *reinterpret_cast<void* volatile*>(&data) = FindFirstFileA(pattern, static_cast<WIN32_FIND_DATAA*>(data));
    assign_10014d70(reinterpret_cast<void* const*>(&data));
    return valid_10014d90();
}

// rts.dll 10014D10, 20 bytes.
std::int32_t __thiscall RtsFindHandle::next_10014d10(void* data) {
    const auto captured = *reinterpret_cast<void* volatile*>(&data);
    return FindNextFileA(get_10014d80(), static_cast<WIN32_FIND_DATAA*>(captured));
}

}

class WHandleAccess {
public:
    WHandleAccess(const WHandleAccess&);
    void* TheHandle();

private:
    void* invalid_;
    void* handle_;
};

class WProcess;

class WHandle : public WHandleAccess {
public:
    int DuplicateHandle(WProcess*, WHandle*, WProcess*, unsigned long, int, unsigned long);
};

NR_ASSERT_LAYOUT_32((sizeof(WHandleAccess) == 8 && sizeof(WHandle) == 8), "");

// RTS 10014D50. The copy starts invalid, even when the source holds a live handle.
WHandleAccess::WHandleAccess(const WHandleAccess& source) {
    auto* invalid = static_cast<const volatile WHandleAccess&>(source).invalid_;
    auto* destination = static_cast<volatile WHandleAccess*>(this);
    destination->invalid_ = invalid;
    destination->handle_ = invalid;
}

// RTS 1000CF50. This non-const entry shares the same layout as the conversion operator.
void* WHandleAccess::TheHandle() {
    return static_cast<volatile WHandleAccess*>(this)->handle_;
}

// RTS 10014E20. Win32 receives the original options home as its output address.
#pragma runtime_checks("", off)
__declspec(noinline) int WHandle::DuplicateHandle(
    WProcess*, WHandle*, WProcess*, unsigned long, int, unsigned long) {
    using nr::physics::RtsFindHandle;
    using Word = std::uint32_t;
    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto options = home[5];
    const auto access = home[3];
    const auto inherit = home[4];
    const auto target = reinterpret_cast<RtsFindHandle*>(home[2])->get_10014d80();
    auto* const output = reinterpret_cast<void**>(const_cast<Word*>(home + 5));
    const auto source = reinterpret_cast<RtsFindHandle*>(home[1])->get_10014d80();
    const auto process = reinterpret_cast<RtsFindHandle*>(home[0])->get_10014d80();
    const auto result = ::DuplicateHandle(process, source, target, output, access, inherit, options);
    reinterpret_cast<RtsFindHandle*>(this)->assign_10014d70(output);
    return result;
}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)

// === src/physics/rts_directory_find_object.cpp ===
namespace nr::physics {

// rts.dll 1000D0D0, 13 bytes.
bool __thiscall RtsFileFinder::close_1000d0d0() { return rts_find_field<RtsFindHandle*>(this, 0)->close_10014cb0() != 0; }

// rts.dll 1000D0E0, 46 bytes.
bool __thiscall RtsFileFinder::first_1000d0e0(const char* pattern) {
    auto* data = rts_find_field<void*>(this, sizeof(void*));
    auto* handle = rts_find_field<RtsFindHandle*>(this, 0);
    auto* path = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(data) + 0x13eu);
    *reinterpret_cast<volatile char*>(path) = 0;
    rts_find_field<char*>(data, 0x242) = path;
    rts_find_field<char>(data, 0x34a) = 0;
    return handle->first_10014cd0(*reinterpret_cast<const char* volatile*>(&pattern), data) != 0;
}

// rts.dll 1000D110, 156 bytes. Reload the path cursor after the canonical bounded copy.
bool __thiscall RtsFileFinder::advance_path_1000d110() {
    auto* data = rts_find_field<void*>(this, sizeof(void*));
    const auto* start = rts_find_field<char*>(data, 0x242);
    auto* separator = rts_strchr(start, ';');
    if (separator == nullptr) separator = const_cast<char*>(start) + rts_find_text_bytes(start) - 1u;
    auto* path = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(data) + 0x34au);
    rts_strncpy(path, start, static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(separator) - reinterpret_cast<std::uintptr_t>(start)));
    const auto late_start = reinterpret_cast<std::uintptr_t>(rts_find_field<char*>(data, 0x242));
    auto* end = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(data) - late_start + reinterpret_cast<std::uintptr_t>(separator) + 0x34au);
    if (*reinterpret_cast<volatile char*>(end - 1) != '\\') *reinterpret_cast<volatile char*>(end++) = '\\';
    rts_find_field<char*>(data, 0x242) = separator + 1;
    rts_find_copy_text(end, reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(data) + 0x246u));
    const auto result = rts_find_field<RtsFindHandle*>(this, 0)->first_10014cd0(path, data);
    *reinterpret_cast<volatile char*>(end) = 0;
    return result != 0;
}

// rts.dll 1000D1B0, 183 bytes.
bool __thiscall RtsFileFinder::first_paths_1000d1b0(const char* paths, const char* pattern) {
    const auto* input = *reinterpret_cast<const char* volatile*>(&paths);
    if (rts_find_text_bytes(input) > 260) return false;
    auto* data = rts_find_field<void*>(this, sizeof(void*));
    auto* cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(data) + 0x13eu);
    rts_find_copy_text(cursor, input);
    rts_find_field<char*>(data, 0x242) = cursor;
    const auto* mask = *reinterpret_cast<const char* volatile*>(&pattern);
    if (rts_find_text_bytes(mask) > 260) return false;
    rts_find_copy_text(reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(data) + 0x246u), mask);
    if (*reinterpret_cast<volatile char*>(rts_find_field<char*>(data, 0x242)) == 0) return false;
    do {
        if (advance_path_1000d110()) {
            do {
                if ((attribute_1000d300() & 0x16u) == 0) return true;
            } while (next_1000d270());
        }
        data = rts_find_field<void*>(this, sizeof(void*));
    } while (*reinterpret_cast<volatile char*>(rts_find_field<char*>(data, 0x242)) != 0);
    return false;
}

// rts.dll 1000D270, 142 bytes. The alternate-path branch filters hidden, system, and directory entries.
bool __thiscall RtsFileFinder::next_1000d270() {
    auto* data = rts_find_field<void*>(this, sizeof(void*));
    if (rts_find_field<std::uint8_t>(data, 0x13e) == 0) return rts_find_field<RtsFindHandle*>(this, 0)->next_10014d10(data) != 0;
    for (;;) {
        data = rts_find_field<void*>(this, sizeof(void*));
        auto result = rts_find_field<RtsFindHandle*>(this, 0)->next_10014d10(data);
        while (result != 0) {
            if ((attribute_1000d300() & 0x16u) == 0) return true;
            data = rts_find_field<void*>(this, sizeof(void*));
            result = rts_find_field<RtsFindHandle*>(this, 0)->next_10014d10(data);
        }
        data = rts_find_field<void*>(this, sizeof(void*));
        if (*reinterpret_cast<volatile char*>(rts_find_field<char*>(data, 0x242)) == 0) return false;
        bool advanced;
        do {
            advanced = advance_path_1000d110();
            if (advanced) {
                if ((attribute_1000d300() & 0x16u) == 0) return true;
                break;
            }
            data = rts_find_field<void*>(this, sizeof(void*));
        } while (*reinterpret_cast<volatile char*>(rts_find_field<char*>(data, 0x242)) != 0);
        if (!advanced) return false;
    }
}

// rts.dll 1000D300, 15 bytes.
std::uint32_t __thiscall RtsFileFinder::attribute_1000d300() {
    const auto value = rts_find_field<std::uint32_t>(rts_find_field<void*>(this, sizeof(void*)), 0);
    return value == 0 ? 0x80u : value;
}

// rts.dll 1000D310, 7 bytes.
const char* __thiscall RtsFileFinder::name_1000d310() {
    return reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(rts_find_field<void*>(this, sizeof(void*))) + 0x2cu);
}

// RTS 1000D320. Return the path buffer inside the active find data.
const char* __thiscall RtsFileFinder::path_name_1000d320() const {
    auto* const data = rts_find_field<void*>(const_cast<RtsFileFinder*>(this), sizeof(void*));
    return reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(data) + 0x34au);
}

}

// === src/physics/rts_directory_remove.cpp ===
namespace nr::physics {

// rts.dll 100058C0, 375 bytes. Restore the saved directory on the native failure paths.
std::uint32_t __cdecl rts_directory_raw_100058c0(std::uint32_t path) {
    char entry[1032];
    char directory[1032];
    if (rts_file_get_directory_direct_10005880(directory) == 0) return 0;
    const auto captured = *reinterpret_cast<volatile std::uint32_t*>(&path);
    const auto* input = reinterpret_cast<const char*>(captured);
    if (rts_change_directory_direct_10007bb0(input) == 0) return 0;
    auto result = rts_directory_raw_100056b0(nr::physics::rts_ptr_to_u32(entry), nr::physics::rts_ptr_to_u32(rts_remove_files_1002b280));
    while (result == 1) {
        rts_directory_find_done_10005e30();
        if (rts_directory_raw_10005690(nr::physics::rts_ptr_to_u32(entry)) == 0) {
            rts_change_directory_direct_10007bb0(directory);
            return 0;
        }
        result = rts_directory_raw_100056b0(nr::physics::rts_ptr_to_u32(entry), nr::physics::rts_ptr_to_u32(rts_remove_files_1002b280));
    }
    for (;;) {
        if (rts_directory_raw_10005800(nr::physics::rts_ptr_to_u32(entry), nr::physics::rts_ptr_to_u32(rts_remove_directories_1002b284)) != 1) break;
        bool found = false;
        do {
            if (!rts_find_equal_bytes(entry, rts_remove_dot_1002b286, 2) &&
                !rts_find_equal_bytes(entry, rts_remove_parent_1002b288, 3)) {
                found = true;
                break;
            }
        } while (rts_directory_raw_10005850(nr::physics::rts_ptr_to_u32(entry)) == 1);
        rts_directory_find_done_10005e30();
        if (!found) break;
        if (rts_directory_raw_100058c0(nr::physics::rts_ptr_to_u32(entry)) == 0) {
            rts_change_directory_direct_10007bb0(directory);
            return 0;
        }
    }
    if (rts_change_directory_direct_10007bb0(directory) == 0) return 0;
    return rts_remove_directory_crt_100170fe(input) == 0;
}

// rts.dll 100170FE, 42 bytes. Preserve the native zero-last-error success path.
std::int32_t __cdecl rts_remove_directory_crt_100170fe(const char* path) {
    const auto error = RemoveDirectoryA(path) != 0 ? 0u : GetLastError();
    if (error != 0) {
        rts_dosmaperr(error);
        return -1;
    }
    return 0;
}

}

// === src/physics/rts_directory_change.cpp ===
namespace nr::physics {
namespace {

std::uint32_t scan_directory_text(const char* text) {
    std::uint32_t remaining = UINT32_MAX;
    std::uint8_t byte;
    do {
        byte = *reinterpret_cast<const volatile std::uint8_t*>(text++);
        --remaining;
    } while (remaining != 0 && byte != 0);
    return ~remaining;
}

void copy_directory_prefix(char* output, const char* input) {
    std::uint8_t byte;
    do {
        byte = *reinterpret_cast<const volatile std::uint8_t*>(input++);
        *reinterpret_cast<volatile std::uint8_t*>(output++) = byte;
    } while (byte != 0);
}

void append_directory_text(char* output, const char* input) {
    auto bytes = scan_directory_text(input);
    auto destination = reinterpret_cast<std::uintptr_t>(output) + scan_directory_text(output) - 1u;
    auto source = reinterpret_cast<std::uintptr_t>(input);
    auto words = bytes >> 2;
    while (words != 0) {
        *reinterpret_cast<volatile std::uint32_t*>(destination) = *reinterpret_cast<const volatile std::uint32_t*>(source);
        destination += 4u;
        source += 4u;
        --words;
    }
    bytes &= 3u;
    while (bytes != 0) {
        *reinterpret_cast<volatile std::uint8_t*>(destination++) = *reinterpret_cast<const volatile std::uint8_t*>(source++);
        --bytes;
    }
}

}


// rts.dll 10007BB0, 678 bytes. Retain the native alternate-drive paths and late state reads.
std::int32_t __cdecl rts_change_directory_direct_10007bb0(const char* path) {
    const auto* input = *reinterpret_cast<const char* volatile*>(&path);
    const auto first = static_cast<std::int32_t>(*reinterpret_cast<const volatile std::int8_t*>(input));
    std::uint32_t drive = UINT32_MAX;
    std::uint32_t result = 1;
    bool alternate = false;
    char directory[1028];
    if (rts_toupper(first) >= 'A' && *reinterpret_cast<const volatile char*>(input + 1) == ':')
        drive = static_cast<std::uint32_t>(rts_toupper(first)) - static_cast<std::uint32_t>('A');
    if (*reinterpret_cast<volatile std::uint8_t*>(rts_file_alternate_enabled_1003def0) != 0) {
        if (drive != UINT32_MAX) {
            const auto prefix_letter = static_cast<std::int32_t>(*reinterpret_cast<const volatile std::int8_t*>(nr2003::network::rts_file_drive_prefix_1003c600));
            const auto prefix = rts_toupper(prefix_letter);
            if (prefix == rts_toupper(first)) {
                const auto compared = rts_profile_compare_prefix_10018240(input, rts_start_directory_1003c608,
                    scan_directory_text(rts_start_directory_1003c608) - 1u);
                alternate = true;
                if (compared == 0) {
                    copy_directory_prefix(directory, rts_directory_alternate_root_1003bdf8);
                    append_directory_text(directory, reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(input) + scan_directory_text(rts_start_directory_1003c608) - 1u));
                } else {
                    copy_directory_prefix(directory, rts_directory_alternate_base_1003c1fc);
                    append_directory_text(directory, input + 2);
                }
            } else {
                alternate = false;
                *reinterpret_cast<volatile std::uint8_t*>(rts_file_alternate_active_1003def8) = 0;
            }
        } else {
            std::uint32_t current;
            if (rts_file_get_drive_100062c0(&current) == 1) {
                if (*reinterpret_cast<volatile std::uint32_t*>(&current) ==
                    *reinterpret_cast<volatile std::uint32_t*>(rts_file_primary_drive_1003deec)) {
                    const auto compared = rts_profile_compare_prefix_10018240(input, rts_start_directory_1003c608 + 2,
                        scan_directory_text(rts_start_directory_1003c608) - 3u);
                    alternate = true;
                    if (compared == 0) {
                        copy_directory_prefix(directory, rts_directory_alternate_root_1003bdf8);
                        append_directory_text(directory, reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(input) + scan_directory_text(rts_start_directory_1003c608) - 3u));
                    } else {
                        copy_directory_prefix(directory, rts_directory_alternate_base_1003c1fc);
                        append_directory_text(directory, input);
                    }
                } else {
                    alternate = false;
                    *reinterpret_cast<volatile std::uint8_t*>(rts_file_alternate_active_1003def8) = 0;
                }
            }
        }
    }
    if (*reinterpret_cast<volatile std::uint8_t*>(rts_file_alternate_enabled_1003def0) != 0 && alternate) {
        if (rts_change_directory_crt_100181b0(directory) == 0) {
            const auto primary = *reinterpret_cast<volatile std::uint32_t*>(rts_file_primary_drive_1003deec);
            *reinterpret_cast<volatile std::uint8_t*>(rts_file_alternate_active_1003def8) = 1;
            rts_file_set_drive_10006980(primary);
        } else *reinterpret_cast<volatile std::uint8_t*>(rts_file_alternate_active_1003def8) = 0;
    }
    const auto changed = rts_change_directory_crt_100181b0(input);
    if (rts_file_log_enabled_10007a70() != 0) rts_file_log_10007a80(rts_directory_log_operation_1002b3cc, input);
    if (changed != 0) return 0;
    if (drive != UINT32_MAX) result = rts_file_set_drive_10006980(drive);
    return static_cast<std::int32_t>(result);
}

}

// === src/physics/rts_directory_change_crt.cpp ===
namespace nr::physics {

// rts.dll 100181B0, 134 bytes. The drive environment name reuses the incoming pointer word.
std::int32_t __cdecl rts_change_directory_crt_100181b0(const char* path) {
    char directory[264];
    if (SetCurrentDirectoryA(path) != 0 && GetCurrentDirectoryA(261, directory) != 0) {
#ifdef _WIN32
        const auto first = *reinterpret_cast<const volatile std::uint8_t*>(directory);
        if ((first != '\\' && first != '/') ||
            first != *reinterpret_cast<const volatile std::uint8_t*>(directory + 1)) {
            char name[4];
            name[0] = '=';
            const auto upper = rts_multibyte_upper_1001cbe0(first);
            name[1] = static_cast<char>(upper);
            name[2] = ':';
            name[3] = '\0';
            if (SetEnvironmentVariableA(name, directory) == 0) goto failure;
        }
#endif
        return 0;
    }
#ifdef _WIN32
failure:
#endif
    rts_dosmaperr(GetLastError());
    return -1;
}

// rts.dll 1001CBE0, 123 bytes. Preserve the two argument-word BYTES passed to the actual locale mapper.
std::uint32_t __cdecl rts_multibyte_upper_1001cbe0(std::uint32_t character) {
    const auto input = *reinterpret_cast<volatile std::uint32_t*>(&character);
    if (input <= 255u) {
        if ((*reinterpret_cast<volatile std::uint8_t*>(rts_mbctype + input + 1u) & 0x20u) == 0x20u)
            return *reinterpret_cast<volatile std::uint8_t*>(rts_mbcasemap + input);
    } else {
        auto* word = reinterpret_cast<volatile std::uint8_t*>(&character);
        word[3] = static_cast<std::uint8_t>(input);
        const auto lead = static_cast<std::uint8_t>(input >> 8);
        word[2] = lead;
        if ((*reinterpret_cast<volatile std::uint8_t*>(rts_mbctype + lead + 1u) & 4u) != 0) {
            std::uint8_t mapped[2];
            const auto codepage = *reinterpret_cast<volatile std::uint32_t*>(&rts_mbcodepage);
            const auto locale = *reinterpret_cast<volatile std::uint32_t*>(&rts_mblcid);
            if (rts_crtLCMapStringA(locale, 512, reinterpret_cast<const char*>(&character) + 2, 2,
                reinterpret_cast<char*>(mapped), 2, codepage, 1) != 0) {
                const auto high = *reinterpret_cast<volatile std::uint8_t*>(mapped);
                const auto low = *reinterpret_cast<volatile std::uint8_t*>(mapped + 1);
                return (static_cast<std::uint32_t>(high) << 8) + low;
            }
        }
    }
    return input;
}

}
