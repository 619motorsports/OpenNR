#include "../platform/msvc_alias.h"
#include "rts_concrete_file.h"
#include "rts_profile.h"

// Give each x86 member entry an address-only linker spelling so the tables
// contain direct code addresses, not C++ member-pointer objects or wrappers.
#define RTS_FILE_ENTRY(name, owner, signature) \
    extern "C" void __cdecl name##_entry(); \
    __pragma(comment(linker, "/alternatename:_" #name "_entry=?" #name "@" #owner "@physics@nr@@" #signature))

RTS_FILE_ENTRY(close_10006d60, RtsRawFileOpaque, QAEIXZ)
RTS_FILE_ENTRY(position_10006fc0, RtsRawFileOpaque, QAEIXZ)
RTS_FILE_ENTRY(read_10007110, RtsRawFileOpaque, QAEIPAIPAXI@Z)
RTS_FILE_ENTRY(read_exact_10007180, RtsRawFileOpaque, QAEIPAXI@Z)
RTS_FILE_ENTRY(seek_current_100071d0, RtsRawFileOpaque, QAEII@Z)
RTS_FILE_ENTRY(seek_end_10007210, RtsRawFileOpaque, QAEII@Z)
RTS_FILE_ENTRY(seek_start_10007250, RtsRawFileOpaque, QAEII@Z)
RTS_FILE_ENTRY(size_10007290, RtsRawFileOpaque, QAEIXZ)
RTS_FILE_ENTRY(write_exact_10007300, RtsRawFileOpaque, QAEIPBXI@Z)
RTS_FILE_ENTRY(buffered_position_10007390, RtsRawFileOpaque, QAEIXZ)
RTS_FILE_ENTRY(read_buffered_10007530, RtsRawFileOpaque, QAEIPAIPAXI@Z)
RTS_FILE_ENTRY(read_buffered_exact_10007660, RtsRawFileOpaque, QAEIPAXI@Z)
RTS_FILE_ENTRY(seek_buffered_current_100077b0, RtsRawFileOpaque, QAEII@Z)
RTS_FILE_ENTRY(seek_buffered_end_10007810, RtsRawFileOpaque, QAEII@Z)
RTS_FILE_ENTRY(seek_buffered_start_10007850, RtsRawFileOpaque, QAEII@Z)
RTS_FILE_ENTRY(reject_buffered_write_10007890, RtsRawFileOpaque, QAEIPBXI@Z)
RTS_FILE_ENTRY(name_10007aa0, RtsRawFileOpaque, QAEPBDXZ)
RTS_FILE_ENTRY(set_name_10007ab0, RtsRawFileOpaque, QAEXPBDI@Z)
RTS_FILE_ENTRY(suffix_10007ae0, RtsRawFileOpaque, QAEPBDXZ)
RTS_FILE_ENTRY(delete_buffered_10007af0, RtsRawFileOpaque, QAEPAU123@I@Z)
RTS_FILE_ENTRY(delete_base_10007b20, RtsRawFileOpaque, QAEPAU123@I@Z)
RTS_FILE_ENTRY(delete_stream_10007b40, RtsRawFileOpaque, QAEPAU123@I@Z)

RTS_FILE_ENTRY(close_10008690, RtsArchiveFileOpaque, QAEIXZ)
RTS_FILE_ENTRY(position_10008700, RtsArchiveFileOpaque, QAEIXZ)
RTS_FILE_ENTRY(read_at_most_10008ad0, RtsArchiveFileOpaque, QAEIPAIPAXI@Z)
RTS_FILE_ENTRY(read_exact_10008bc0, RtsArchiveFileOpaque, QAEIPAXI@Z)
RTS_FILE_ENTRY(seek_current_10008d20, RtsArchiveFileOpaque, QAEII@Z)
RTS_FILE_ENTRY(seek_end_10008d60, RtsArchiveFileOpaque, QAEII@Z)
RTS_FILE_ENTRY(seek_start_10008d90, RtsArchiveFileOpaque, QAEII@Z)
RTS_FILE_ENTRY(reject_write_10008dc0, RtsArchiveFileOpaque, QAEIPBXI@Z)
RTS_FILE_ENTRY(size_10008dd0, RtsArchiveFileOpaque, QAEIXZ)
RTS_FILE_ENTRY(delete_1000a4e0, RtsArchiveFileOpaque, QAEPAXI@Z)

#undef RTS_FILE_ENTRY

namespace nr::physics {

NR_ASSERT_LAYOUT_32((sizeof(std::uintptr_t) == 4 && alignof(std::uintptr_t) == 4), "");

// RTS 10025250..10025283.
const std::uintptr_t rts_file_raw_table_10025250[13]{
    reinterpret_cast<std::uintptr_t>(&delete_buffered_10007af0_entry),
    reinterpret_cast<std::uintptr_t>(&close_10006d60_entry),
    reinterpret_cast<std::uintptr_t>(&read_buffered_exact_10007660_entry),
    reinterpret_cast<std::uintptr_t>(&read_buffered_10007530_entry),
    reinterpret_cast<std::uintptr_t>(&reject_buffered_write_10007890_entry),
    reinterpret_cast<std::uintptr_t>(&seek_buffered_start_10007850_entry),
    reinterpret_cast<std::uintptr_t>(&seek_buffered_end_10007810_entry),
    reinterpret_cast<std::uintptr_t>(&seek_buffered_current_100077b0_entry),
    reinterpret_cast<std::uintptr_t>(&buffered_position_10007390_entry),
    reinterpret_cast<std::uintptr_t>(&size_10007290_entry),
    reinterpret_cast<std::uintptr_t>(&name_10007aa0_entry),
    reinterpret_cast<std::uintptr_t>(&set_name_10007ab0_entry),
    reinterpret_cast<std::uintptr_t>(&suffix_10007ae0_entry),
};

// RTS 10025284..100252B7.
const std::uintptr_t rts_file_stream_table_10025284[13]{
    reinterpret_cast<std::uintptr_t>(&delete_stream_10007b40_entry),
    reinterpret_cast<std::uintptr_t>(&close_10006d60_entry),
    reinterpret_cast<std::uintptr_t>(&read_exact_10007180_entry),
    reinterpret_cast<std::uintptr_t>(&read_10007110_entry),
    reinterpret_cast<std::uintptr_t>(&write_exact_10007300_entry),
    reinterpret_cast<std::uintptr_t>(&seek_start_10007250_entry),
    reinterpret_cast<std::uintptr_t>(&seek_end_10007210_entry),
    reinterpret_cast<std::uintptr_t>(&seek_current_100071d0_entry),
    reinterpret_cast<std::uintptr_t>(&position_10006fc0_entry),
    reinterpret_cast<std::uintptr_t>(&size_10007290_entry),
    reinterpret_cast<std::uintptr_t>(&name_10007aa0_entry),
    reinterpret_cast<std::uintptr_t>(&set_name_10007ab0_entry),
    reinterpret_cast<std::uintptr_t>(&suffix_10007ae0_entry),
};

// RTS 100252B8..100252EB.
const std::uintptr_t rts_file_base_table_100252b8[13]{
    reinterpret_cast<std::uintptr_t>(&delete_base_10007b20_entry),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&name_10007aa0_entry),
    reinterpret_cast<std::uintptr_t>(&set_name_10007ab0_entry),
    reinterpret_cast<std::uintptr_t>(&suffix_10007ae0_entry),
};

// RTS 100252EC..1002531F.
const std::uintptr_t rts_file_archive_table_100252ec[13]{
    reinterpret_cast<std::uintptr_t>(&delete_1000a4e0_entry),
    reinterpret_cast<std::uintptr_t>(&close_10008690_entry),
    reinterpret_cast<std::uintptr_t>(&read_exact_10008bc0_entry),
    reinterpret_cast<std::uintptr_t>(&read_at_most_10008ad0_entry),
    reinterpret_cast<std::uintptr_t>(&reject_write_10008dc0_entry),
    reinterpret_cast<std::uintptr_t>(&seek_start_10008d90_entry),
    reinterpret_cast<std::uintptr_t>(&seek_end_10008d60_entry),
    reinterpret_cast<std::uintptr_t>(&seek_current_10008d20_entry),
    reinterpret_cast<std::uintptr_t>(&position_10008700_entry),
    reinterpret_cast<std::uintptr_t>(&size_10008dd0_entry),
    reinterpret_cast<std::uintptr_t>(&name_10007aa0_entry),
    reinterpret_cast<std::uintptr_t>(&set_name_10007ab0_entry),
    reinterpret_cast<std::uintptr_t>(&suffix_10007ae0_entry),
};

}
