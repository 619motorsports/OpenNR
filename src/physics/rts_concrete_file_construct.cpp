#include "rts_concrete_file.h"

namespace nr::physics {
namespace {

template<class T> T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

}

// rts.dll 10006CF0, 73 bytes. The prefix argument reload follows the actual string callback.
// Inlining lets MSVC reuse the raw constructor's public argument words.
__declspec(noinline) RtsRawFileOpaque* RtsRawFileOpaque::construct_base_10006cf0(const char* text, std::uint32_t prefix) {
    const auto* name = *reinterpret_cast<const char* volatile*>(&text);
    field<const std::uintptr_t*>(this, 0) = rts_file_base_table_100252b8;
    rts_strncpy(reinterpret_cast<char*>(this) + 4, name, 255);
    const auto count = *reinterpret_cast<volatile std::uint32_t*>(&prefix);
    field<std::uint32_t>(this, 0x10c) = 0;
    field<std::uint8_t>(this, 0x110) = 0;
    field<void*>(this, 0x108) = nullptr;
    field<std::uint32_t>(this, 0x104) = count;
    field<const std::uintptr_t*>(this, 0) = rts_file_stream_table_10025284;
    return this;
}

// rts.dll 10007350, 62 bytes. The complete raw constructor keeps the original table transition.
RtsRawFileOpaque* RtsRawFileOpaque::construct_10007350(const char* text, std::uint32_t prefix) {
    const auto count = *reinterpret_cast<volatile std::uint32_t*>(&prefix);
    const auto* name = *reinterpret_cast<const char* volatile*>(&text);
    construct_base_10006cf0(name, count);
    field<const std::uintptr_t*>(this, 0) = rts_file_raw_table_10025250;
    field<std::uint32_t>(this, 0x115) = 0;
    field<std::uint32_t>(this, 0x119) = 0;
    field<std::uint32_t>(this, 0x111) = 0;
    field<std::uint32_t>(this, 0x10c) = 2;
    return this;
}

// rts.dll 100085B0, 113 bytes. Preserve every native field width and initialization order.
RtsArchiveFileOpaque* RtsArchiveFileOpaque::construct_100085b0(const char* text, std::uint32_t prefix) {
    const auto* name = *reinterpret_cast<const char* volatile*>(&text);
    field<const std::uintptr_t*>(this, 0) = rts_file_base_table_100252b8;
    rts_strncpy(reinterpret_cast<char*>(this) + 4, name, 255);
    const auto count = *reinterpret_cast<volatile std::uint32_t*>(&prefix);
    field<std::uint8_t>(this, 0x128) = 0;
    field<std::uint32_t>(this, 0x120) = 0;
    field<std::uint32_t>(this, 0x118) = 0;
    field<std::uint32_t>(this, 0x114) = 0;
    field<std::uint32_t>(this, 0x10c) = 0;
    field<std::uint32_t>(this, 0x108) = 0;
    field<std::uint32_t>(this, 0x110) = 0;
    field<std::uint32_t>(this, 0x11c) = 0;
    field<std::uint32_t>(this, 0x104) = count;
    field<const std::uintptr_t*>(this, 0) = rts_file_archive_table_100252ec;
    field<std::uint32_t>(this, 0x124) = 1;
    return this;
}

// RTS 10008660, 38 bytes. Keep the receiver in the published output word.
__declspec(naked) void RtsArchiveFileOpaque::allocate_buffer_10008660() {
    __asm {
        push ecx
        push esi
        lea eax, [esp + 0x4]
        push 0x1
        push eax
        mov esi, ecx
        call rts_memory_allocate_1000c530
        mov ecx, dword ptr [esp + 0xc]
        add esp, 0x8
        neg eax
        sbb eax, eax
        and eax, ecx
        mov dword ptr [esi + 0x11c], eax
        pop esi
        pop ecx
        ret
    }
}

}
