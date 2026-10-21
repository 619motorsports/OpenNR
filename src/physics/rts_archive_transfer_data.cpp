#include "rts_archive_transfer_data.h"
#include "rts_archive_manager.h"
#include "rts_startup_providers.h"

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

extern "C" __declspec(noinline) std::uint32_t __fastcall rts_archive_transfer_pointer_10001ea0(
    void* archive, void*, void** volatile output, std::uint32_t volatile bytes) {
    auto* destination = output;
    const auto mode = archive_word(static_cast<std::uint8_t*>(archive) + 5u);
    if (mode == 0) {
        archive_word(destination) = 0;
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, const_cast<std::uint32_t*>(&bytes), 4) != 1) return 0;
        if (bytes == 0) return 1;
        const auto status = rts_memory_allocate_1000c530(reinterpret_cast<void**>(const_cast<void***>(&output)), bytes);
        const auto allocated = reinterpret_cast<std::uintptr_t>(output);
        const auto published = status != 0 ? allocated : 0u;
        archive_word(destination) = published;
        if (published == 0) return 0;
    } else {
        if (bytes == 0 || archive_word(destination) == 0) bytes = 0;
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, const_cast<std::uint32_t*>(&bytes), 4) != 1) return 0;
    }
    const auto amount = bytes;
    if (amount != 0) {
        auto* data = reinterpret_cast<void*>(archive_word(destination));
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, data, amount) != 1) return 0;
    }
    return 1;
}

extern "C" __declspec(noinline) std::uint32_t __fastcall rts_archive_transfer_string_10001e60(
    void* archive, void*, char** output) {
    std::uint32_t bytes = 0;
    if (archive_word(static_cast<std::uint8_t*>(archive) + 5u) != 0 && output != nullptr) {
        auto* current = reinterpret_cast<const volatile std::uint8_t*>(archive_word(output));
        if (current != nullptr) {
            std::uint32_t remaining = 0xffffffffu;
            while (remaining != 0) {
                const auto value = *current++;
                --remaining;
                if (value == 0) break;
            }
            bytes = ~remaining;
        }
    }
    return rts_archive_transfer_pointer_10001ea0(archive, nullptr, reinterpret_cast<void**>(output), bytes);
}
}
