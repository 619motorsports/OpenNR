#include "rts_archive_transfer_data.h"
#include "rts_persistent_fields.h"
#include "rts_memory_allocate_internal.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
static std::uint32_t transfer_pointer_only_packet(void* archive, void* frame) {
    const auto bytes = word(frame, -4);
    auto* data = pointer(word(frame, -8));
    return rts_archive_transfer_bytes_10001e20(archive, nullptr, data, bytes);
}
static std::uint32_t __cdecl transfer_pointer_only_body(void* archive, volatile std::uint32_t* home, void* frame) {
    if (word(archive, 5) == 0) {
        auto* destination = pointer(home[0]);
        word(frame, -4) = 4;
        word(frame, -8) = address(const_cast<std::uint32_t*>(home + 1));
        word(destination) = 0;
        if (transfer_pointer_only_packet(archive, frame) != 1) return 0;
        const auto bytes = home[1];
        if (bytes) {
            word(frame, -4) = bytes;
            word(frame, -8) = address(const_cast<std::uint32_t*>(home));
            const auto status = rts_memory_allocate_from_home(static_cast<volatile std::uint32_t*>(add(frame, -8)));
            const auto raw = home[0];
            const auto published = status != 0 ? raw : 0u;
            word(destination) = published;
            if (!published) return 0;
            const auto size = home[1];
            auto* current = pointer(published);
            for (auto count = size >> 2u; count != 0; --count) {
                word(current) = 0;
                current = add(current, 4);
            }
            for (auto count = size & 3u; count != 0; --count) {
                *static_cast<volatile std::uint8_t*>(current) = 0;
                current = add(current, 1);
            }
        }
    } else {
        if (home[1] == 0 || word(pointer(home[0])) == 0) home[1] = 0;
        word(frame, -4) = 4;
        word(frame, -8) = address(const_cast<std::uint32_t*>(home + 1));
        if (transfer_pointer_only_packet(archive, frame) != 1) return 0;
    }
    return 1;
}

// Protect allocator home S-16, operation S-48, and dispatcher packet S-60.
extern "C" __declspec(naked) std::uint32_t __fastcall rts_archive_transfer_pointer_only_10001f50(
    void*, void*, void**, std::uint32_t) {
    __asm {
        push esi
        push edi
        mov eax, esp
        sub esp, 34h
        push eax
        lea edx, [eax+0ch]
        push edx
        push ecx
        call transfer_pointer_only_body
        add esp, 40h
        pop edi
        pop esi
        ret 8
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
