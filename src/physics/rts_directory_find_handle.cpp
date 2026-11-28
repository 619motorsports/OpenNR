#include "rts_directory_find.h"
#include <intrin.h>

namespace nr::physics {

// rts.dll 10014D70, 14 bytes.
void* __thiscall RtsFindHandle::assign_10014d70(void* const* handle) {
    rts_find_field<void*>(this, 4) = *reinterpret_cast<void* const volatile*>(handle);
    return this;
}

// rts.dll 10014D80, 4 bytes.
void* __thiscall RtsFindHandle::get_10014d80() { return rts_find_field<void*>(this, 4); }

// rts.dll 10014D90, 17 bytes.
bool __thiscall RtsFindHandle::valid_10014d90() {
    const auto handle = rts_find_field<void*>(this, 4);
    const auto invalid = rts_find_field<void*>(this, 0);
    return handle != invalid;
}

// rts.dll 10014DD0, 6 bytes.
void __thiscall RtsFindHandle::invalidate_10014dd0() { rts_find_field<void*>(this, 4) = rts_find_field<void*>(this, 0); }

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

static_assert(sizeof(WHandleAccess) == 8 && sizeof(WHandle) == 8);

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
