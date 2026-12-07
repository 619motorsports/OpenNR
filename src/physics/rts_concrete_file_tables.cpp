#include "../platform/msvc_alias.h"
#include "rts_concrete_file.h"
#include "rts_profile.h"
#include <cstring>

#ifdef _WIN32
// Give each x86 member entry an address-only linker spelling so the tables
// contain direct code addresses, not C++ member-pointer objects or wrappers.
#define RTS_FILE_ENTRY(name, owner, signature) \
    extern "C" void __cdecl name##_entry(); \
    __pragma(comment(linker, "/alternatename:_" #name "_entry=?" #name "@" #owner "@physics@nr@@" #signature))
#define RTS_FILE_ADDR(name, owner) reinterpret_cast<std::uintptr_t>(&name##_entry)
#else
namespace {
template <typename Mfn>
inline std::uintptr_t rts_mfn_addr(Mfn fn) {
    struct MfnRepr { std::uintptr_t ptr; std::ptrdiff_t adj; };
    static_assert(sizeof(Mfn) == sizeof(MfnRepr));
    MfnRepr repr{};
    std::memcpy(&repr, &fn, sizeof(repr));
    return repr.ptr;
}
} // namespace
#define RTS_FILE_ENTRY(name, owner, signature)
#define RTS_FILE_ADDR(name, owner) rts_mfn_addr(&nr::physics::owner::name)
#endif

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
    RTS_FILE_ADDR(delete_buffered_10007af0, RtsRawFileOpaque),
    RTS_FILE_ADDR(close_10006d60, RtsRawFileOpaque),
    RTS_FILE_ADDR(read_buffered_exact_10007660, RtsRawFileOpaque),
    RTS_FILE_ADDR(read_buffered_10007530, RtsRawFileOpaque),
    RTS_FILE_ADDR(reject_buffered_write_10007890, RtsRawFileOpaque),
    RTS_FILE_ADDR(seek_buffered_start_10007850, RtsRawFileOpaque),
    RTS_FILE_ADDR(seek_buffered_end_10007810, RtsRawFileOpaque),
    RTS_FILE_ADDR(seek_buffered_current_100077b0, RtsRawFileOpaque),
    RTS_FILE_ADDR(buffered_position_10007390, RtsRawFileOpaque),
    RTS_FILE_ADDR(size_10007290, RtsRawFileOpaque),
    RTS_FILE_ADDR(name_10007aa0, RtsRawFileOpaque),
    RTS_FILE_ADDR(set_name_10007ab0, RtsRawFileOpaque),
    RTS_FILE_ADDR(suffix_10007ae0, RtsRawFileOpaque),
};

// RTS 10025284..100252B7.
const std::uintptr_t rts_file_stream_table_10025284[13]{
    RTS_FILE_ADDR(delete_stream_10007b40, RtsRawFileOpaque),
    RTS_FILE_ADDR(close_10006d60, RtsRawFileOpaque),
    RTS_FILE_ADDR(read_exact_10007180, RtsRawFileOpaque),
    RTS_FILE_ADDR(read_10007110, RtsRawFileOpaque),
    RTS_FILE_ADDR(write_exact_10007300, RtsRawFileOpaque),
    RTS_FILE_ADDR(seek_start_10007250, RtsRawFileOpaque),
    RTS_FILE_ADDR(seek_end_10007210, RtsRawFileOpaque),
    RTS_FILE_ADDR(seek_current_100071d0, RtsRawFileOpaque),
    RTS_FILE_ADDR(position_10006fc0, RtsRawFileOpaque),
    RTS_FILE_ADDR(size_10007290, RtsRawFileOpaque),
    RTS_FILE_ADDR(name_10007aa0, RtsRawFileOpaque),
    RTS_FILE_ADDR(set_name_10007ab0, RtsRawFileOpaque),
    RTS_FILE_ADDR(suffix_10007ae0, RtsRawFileOpaque),
};

// RTS 100252B8..100252EB.
const std::uintptr_t rts_file_base_table_100252b8[13]{
    RTS_FILE_ADDR(delete_base_10007b20, RtsRawFileOpaque),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    RTS_FILE_ADDR(name_10007aa0, RtsRawFileOpaque),
    RTS_FILE_ADDR(set_name_10007ab0, RtsRawFileOpaque),
    RTS_FILE_ADDR(suffix_10007ae0, RtsRawFileOpaque),
};

// RTS 100252EC..1002531F.
const std::uintptr_t rts_file_archive_table_100252ec[13]{
    RTS_FILE_ADDR(delete_1000a4e0, RtsArchiveFileOpaque),
    RTS_FILE_ADDR(close_10008690, RtsArchiveFileOpaque),
    RTS_FILE_ADDR(read_exact_10008bc0, RtsArchiveFileOpaque),
    RTS_FILE_ADDR(read_at_most_10008ad0, RtsArchiveFileOpaque),
    RTS_FILE_ADDR(reject_write_10008dc0, RtsArchiveFileOpaque),
    RTS_FILE_ADDR(seek_start_10008d90, RtsArchiveFileOpaque),
    RTS_FILE_ADDR(seek_end_10008d60, RtsArchiveFileOpaque),
    RTS_FILE_ADDR(seek_current_10008d20, RtsArchiveFileOpaque),
    RTS_FILE_ADDR(position_10008700, RtsArchiveFileOpaque),
    RTS_FILE_ADDR(size_10008dd0, RtsArchiveFileOpaque),
    RTS_FILE_ADDR(name_10007aa0, RtsRawFileOpaque),
    RTS_FILE_ADDR(set_name_10007ab0, RtsRawFileOpaque),
    RTS_FILE_ADDR(suffix_10007ae0, RtsRawFileOpaque),
};
#undef RTS_FILE_ADDR

}
