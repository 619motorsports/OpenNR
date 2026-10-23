#include "rts_archive_transfer_data.h"
#include "rts_archive_manager.h"
#include "rts_startup_providers.h"
#include "rts_memory_allocate_internal.h"
#include "rts_persistent_fields.h"

namespace nr::physics {
#pragma pack(push, 1)
struct ArchiveTransferWord { volatile std::uint32_t value; };
#pragma pack(pop)
static_assert(sizeof(ArchiveTransferWord) == 4 && alignof(ArchiveTransferWord) == 1);
static volatile std::uint32_t& archive_word(const void* p) {
    return reinterpret_cast<ArchiveTransferWord*>(const_cast<void*>(p))->value;
}

extern "C" __declspec(noinline) std::uint32_t __fastcall rts_archive_transfer_bytes_10001e20(
    void* archive, void*, void* volatile data, std::uint32_t volatile bytes) {
    const auto mode = archive_word(static_cast<std::uint8_t*>(archive) + 5u);
    const auto amount = bytes;
    auto* buffer = data;
    auto* file = reinterpret_cast<void*>(archive_word(archive));
    if (mode == 0) return rts_profile_read_file_10006680(file, buffer, amount);
    return rts_archive_file_write_10006a80(file, buffer, amount);
}

static std::uint32_t transfer_pointer_packet(void* archive, void* frame) {
    const auto amount = persistent_detail::word(frame, -4);
    auto* buffer = persistent_detail::pointer(persistent_detail::word(frame, -8));
    return rts_archive_transfer_bytes_10001e20(archive, nullptr, buffer, amount);
}

static std::uint32_t __cdecl transfer_pointer_body(void* archive, volatile std::uint32_t* home, void* frame) {
    using namespace persistent_detail;
    auto* destination = pointer(home[0]);
    const auto mode = word(archive, 5);
    if (mode == 0) {
        word(frame, -4) = 4;
        word(frame, -8) = address(const_cast<std::uint32_t*>(home + 1));
        word(destination) = 0;
        if (transfer_pointer_packet(archive, frame) != 1) return 0;
        const auto bytes = home[1];
        if (!bytes) return 1;
        word(frame, -4) = bytes;
        word(frame, -8) = address(const_cast<std::uint32_t*>(home));
        const auto status = rts_memory_allocate_from_home(static_cast<volatile std::uint32_t*>(add(frame, -8)));
        const auto raw = home[0];
        const auto published = status != 0 ? raw : 0u;
        word(destination) = published;
        if (!published) return 0;
    } else {
        if (home[1] == 0 || word(destination) == 0) home[1] = 0;
        word(frame, -4) = 4;
        word(frame, -8) = address(const_cast<std::uint32_t*>(home + 1));
        if (transfer_pointer_packet(archive, frame) != 1) return 0;
    }
    const auto amount = home[1];
    if (amount) {
        word(frame, -4) = amount;
        const auto buffer = word(destination);
        word(frame, -8) = buffer;
        if (transfer_pointer_packet(archive, frame) != 1) return 0;
    }
    return 1;
}

// Protect allocator home S-16, operation S-48, and dispatcher packet S-60.
extern "C" __declspec(naked) std::uint32_t __fastcall rts_archive_transfer_pointer_10001ea0(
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
        call transfer_pointer_body
        add esp, 40h
        pop edi
        pop esi
        ret 8
    }
}

// The nested pointer provider publishes these actual words at entry S-16/S-12.
extern "C" __declspec(naked) std::uint32_t __fastcall rts_archive_transfer_string_10001e60(
    void*, void*, char**) {
    __asm {
        mov edx, ecx
        xor ecx, ecx
        push esi
        mov esi, [esp+8]
        mov eax, [edx+5]
        push edi
        test eax, eax
        jz transfer
        test esi, esi
        jz transfer
        mov edi, [esi]
        test edi, edi
        jz transfer
        or ecx, -1
        xor eax, eax
        repne scasb
        not ecx
    transfer:
        push ecx
        push esi
        mov ecx, edx
        call rts_archive_transfer_pointer_10001ea0
        pop edi
        pop esi
        ret 4
    }
}
}
