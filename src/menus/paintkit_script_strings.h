#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::paintkit::script {

using StringHandle = std::uint32_t;
using WideUnit = std::uint16_t;
using Count = std::int32_t;

struct Host;

struct Message {
    std::uint32_t size;
    std::uint32_t id;
    std::uint32_t argumentCount;
};

struct HostVtable {
    std::uintptr_t slotsBeforeSend[4];
    Count (__thiscall* send)(Host*, Message*);
};

struct Host {
    const HostVtable* vtable;
};

struct StringEntry {
    WideUnit* data;
    Count references;
    Count length;
    Count capacity;
};

// At ScriptEngine +0x08. The engine installs host during subscriber init
// and frees all remaining buffers and records with std::free during teardown.
struct StringPool {
    static constexpr Count slotCount = 2000;

    Count nextSlot = 1;
    StringEntry* slots[slotCount]{}; // Slot zero stays null.
    Host* host;

    StringHandle __thiscall create(const WideUnit* source) noexcept;
    StringHandle __thiscall retainOrMaterialize(StringHandle handle) noexcept;
    void __thiscall release(StringHandle* handle) noexcept;
    Count __thiscall assign(StringHandle* destination, const StringHandle* source) noexcept;
    void __thiscall append(StringHandle* destination, const StringHandle* source) noexcept;
    Count __thiscall equal(StringHandle left, StringHandle right) const noexcept;
    WideUnit* __thiscall data(StringHandle handle) const noexcept;
    Count __thiscall length(StringHandle handle) const noexcept;
    StringEntry* __thiscall find(StringHandle handle) const noexcept;
    StringEntry* __thiscall detachForWrite(StringHandle* handle) noexcept;
    Count __thiscall copyRange(StringHandle* destination, const StringHandle* source,
                               Count first, Count last) noexcept;
    Count __thiscall insert(StringHandle* destination, const StringHandle* source,
                             Count position) noexcept;
    Count __thiscall erase(StringHandle* handle, Count first, Count last) noexcept;
    Count __thiscall resize(StringHandle* handle, Count newLength) noexcept;
    Count __thiscall replaceFromUtf8(StringHandle* handle, const std::uint8_t* source,
                                     Count bytes) noexcept;

private:
    void __thiscall retainExisting(StringHandle handle) noexcept;
};

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "Paintkit uses the Win32 x86 ABI");
NR_ASSERT_LAYOUT_32((sizeof(Message) == 0x0c && offsetof(Message, argumentCount) == 0x08), "");
NR_ASSERT_LAYOUT_32((offsetof(HostVtable, send) == 0x10), "");
NR_ASSERT_LAYOUT_32((sizeof(StringEntry) == 0x10 && offsetof(StringEntry, references) == 0x04 &&
              offsetof(StringEntry, length) == 0x08 && offsetof(StringEntry, capacity) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(StringPool, slots) == 0x04 && offsetof(StringPool, host) == 0x1f44 &&
              sizeof(StringPool) == 0x1f48), "");

} // namespace nr2003::paintkit::script
