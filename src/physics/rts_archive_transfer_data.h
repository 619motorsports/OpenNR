#pragma once
#include <cstdint>

namespace nr::physics {
extern "C" __declspec(noinline) std::uint32_t __fastcall rts_archive_transfer_bytes_10001e20(
    void*, void*, void*, std::uint32_t);
extern "C" __declspec(noinline) std::uint32_t __fastcall rts_archive_transfer_string_10001e60(
    void*, void*, char**);
extern "C" __declspec(noinline) std::uint32_t __fastcall rts_archive_transfer_pointer_10001ea0(
    void*, void*, void**, std::uint32_t);
extern "C" __declspec(noinline) std::uint32_t __fastcall rts_archive_transfer_pointer_only_10001f50(
    void*, void*, void**, std::uint32_t);
}
