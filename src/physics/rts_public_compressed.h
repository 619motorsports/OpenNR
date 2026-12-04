#pragma once

#include "rts_archive_file.h"
#include "rts_implode_data.h"

namespace nr::physics {

extern std::uint8_t rts_public_explode_work_1002fe08[];
extern std::uint8_t rts_public_implode_work_10032f40[];

std::uint32_t __cdecl rts_file_read_compressed_10003250(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_public_explode_input_100032b0(void*, std::uint32_t*, void*);
void __cdecl rts_public_explode_output_10003300(const void*, std::uint32_t*, void*);
std::uint32_t __cdecl rts_file_compressed_size_100030d0(const void*, std::uint32_t);
std::uint32_t __cdecl rts_public_implode_input_10003130(void*, std::uint32_t*, void*);
void __cdecl rts_public_implode_count_10003180(const void*, std::uint32_t*, void*);

std::uint32_t __cdecl rts_implode_10015540(RtsExplodeInput, RtsExplodeOutput, void*, void*, std::uint32_t*, std::uint32_t*);
void __cdecl rts_implode_encode_100156e0(void*);
std::uint32_t __cdecl rts_implode_match_10015a60(void*, const void*);
void __cdecl rts_implode_bits_10015da0(void*, std::uint32_t, std::uint32_t);
void __cdecl rts_implode_copy_10015e30(void*, const void*, std::uint32_t);
void __cdecl rts_implode_fill_10015e70(void*, std::uint32_t, std::uint32_t);
void __cdecl rts_implode_flush_10015ee0(void*);
void __cdecl rts_implode_index_10015f60(void*, const void*, const void*);

namespace implode_detail {
inline std::uint32_t address(const void* pointer) { return reinterpret_cast<std::uintptr_t>(pointer); }
inline void copy_words(void*& output, const void*& input, std::uint32_t count) {
    while (count--) {
        archive_detail::field<std::uint32_t>(output) = archive_detail::field<std::uint32_t>(const_cast<void*>(input));
        input = archive_detail::add(const_cast<void*>(input), 4);
        output = archive_detail::add(output, 4);
    }
}
inline void copy_bytes(void*& output, const void*& input, std::uint32_t count) {
    while (count--) {
        archive_detail::field<std::uint8_t>(output) = archive_detail::field<std::uint8_t>(const_cast<void*>(input));
        input = archive_detail::add(const_cast<void*>(input), 1);
        output = archive_detail::add(output, 1);
    }
}
}

}
