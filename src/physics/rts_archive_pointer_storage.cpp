#include "rts_archive_transfer_data.h"
#include "rts_persistent_fields.h"
#include "rts_startup_providers.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
extern "C" __declspec(noinline) std::uint32_t __fastcall rts_archive_transfer_pointer_only_10001f50(
    void* archive, void*, void** volatile output, std::uint32_t volatile bytes) {
    if (word(archive, 5) == 0) {
        auto* destination = output;
        word(destination) = 0;
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, const_cast<std::uint32_t*>(&bytes), 4) != 1) return 0;
        if (bytes != 0) {
            const auto status = rts_memory_allocate_1000c530(reinterpret_cast<void**>(const_cast<void***>(&output)), bytes);
            const auto allocated = address(output);
            const auto published = status != 0 ? allocated : 0u;
            word(destination) = published;
            if (published == 0) return 0;
            const auto size = bytes;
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
        if (bytes == 0 || word(output) == 0) bytes = 0;
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, const_cast<std::uint32_t*>(&bytes), 4) != 1) return 0;
    }
    return 1;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
