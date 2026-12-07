// Portable Unix (Linux x86_64 / macOS arm64) public symbol exports for librts.so / librts.dylib.
// On Windows, src/runtime/rts_exports.def aliases these public API names directly to the
// internal recovered implementations. On ELF/Mach-O (Itanium C++ ABI), this file defines
// the corresponding public C++ and C entry points forwarding to the exact same internal symbols.

#ifndef _WIN32

#include "runtime/rts.h"
#include "runtime/rts_startup.h"
#include "physics/rts_ptr32_compat.h"
#include "physics/rts_profile.h"

#include <cstdint>
#include <cstring>

namespace nr2003::menus {
struct ResourceNodeBase {
    void __thiscall remove_10012af0(ResourceNodeBase*);
};
ResourceNodeBase* __fastcall successor_100024c0(ResourceNodeBase*);
std::uint32_t __cdecl seek_stream_file_10006900(void*, std::uint32_t);
} // namespace nr2003::menus

namespace nr2003::network {
const char* __cdecl rts_file_find_last_character_100171e0(const char* text, std::int32_t ch) {
    return std::strrchr(text, ch);
}
struct RtsPDevice {
    RtsPDevice* __thiscall construct_1000cf60();
    void __thiscall destroy_1000cfa0();
    std::uint32_t __thiscall open_1000cfd0(const char*);
    std::uint32_t __thiscall close_1000cfc0();
    std::uint32_t __thiscall control_1000d030(std::uint32_t, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t*);
};
} // namespace nr2003::network

namespace nr::physics {

struct RtsArchiveLifecycle {
    std::uint32_t __thiscall open_file_10001bc0(void*, std::uint32_t);
    std::uint32_t __thiscall open_name_10001b60(const char*, std::uint32_t);
    std::uint32_t __thiscall close_10001cb0();
};

struct RtsArchiveHashView {
    void __thiscall free_table_100022f0();
};

struct RtsPiffParseEntry;

// Forwarders for MSVC /alternatename aliases in rts_profile.h
void __thiscall RtsProfileOpaque::remove_node_10012af0(void* node) {
    reinterpret_cast<nr2003::menus::ResourceNodeBase*>(this)->remove_10012af0(
        static_cast<nr2003::menus::ResourceNodeBase*>(node));
}

void* __fastcall rts_profile_next_node_100024c0(void* node) {
    return nr2003::menus::successor_100024c0(static_cast<nr2003::menus::ResourceNodeBase*>(node));
}

// Internal RTS implementations
bool __cdecl release_persistent_10001ad0(void*);
void** __cdecl rts_loading_info_head_10001ac0();
std::uint32_t __cdecl rts_archive_begin_10008110();
void __cdecl rts_archive_end_100082e0();
std::int32_t __cdecl rts_memory_allocate_1000c530(void**, std::uint32_t);
void __cdecl rts_memory_free_1000c5b0(void*);
std::uint32_t __cdecl rts_profile_open_read_10008340(void**, const char*);
std::uint32_t __cdecl rts_profile_close_file_10005bf0(void*);
const char* __cdecl rts_file_name_10006a60(void*);
const char* __cdecl rts_file_short_name_10006a70(void*);
std::int32_t __cdecl rts_memory_change_directory_10007ee0(const char*);
const char* __cdecl rts_memory_start_directory_10008040();
std::uint32_t __cdecl rts_file_get_directory_10006140(char*);
std::uint32_t __cdecl rts_profile_file_size_100069f0(void*);
std::uint32_t __cdecl rts_read_uint16_100067c0(void*, void*);
std::uint32_t __cdecl rts_archive_read_int16_10006760(void*, void*);
std::uint32_t __cdecl rts_read_float_10006720(void*, void*);
std::uint32_t __cdecl rts_profile_read_file_10006680(void*, void*, std::uint32_t);
std::uint32_t __cdecl rts_archive_file_write_10006a80(void*, const void*, std::uint32_t);
std::uint32_t __cdecl rts_file_read_int32_10006780(void*, void*);
std::uint32_t __cdecl rts_archive_read_uint32_100067e0(void*, void*);
std::uint32_t __cdecl rts_read_uint8_100067a0(void*, void*);
std::uint32_t __cdecl rts_file_seek_current_10006800(void*, std::int32_t);
std::uint32_t __cdecl rts_archive_file_position_100060d0(void*);
std::uint32_t __cdecl rts_file_push_directory_10007f50();
std::uint32_t __cdecl rts_file_pop_directory_10007fc0();
std::uint32_t __cdecl rts_file_set_failed_callback_10006360(std::uint32_t);
std::uint32_t __cdecl rts_file_get_failed_callback_100063d0(std::uint32_t (**)(std::uint32_t));
std::uint32_t __cdecl rts_file_read_compressed_10003250(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_piff_peek_1000d4c0(std::uint32_t*, std::uint32_t*, std::int32_t*, void*);
std::uint32_t __cdecl rts_piff_parse_1000d630(void*, RtsPiffParseEntry*, std::int32_t, void*);
std::uint32_t __cdecl rts_piff_header_1000d530(std::uint32_t*, std::uint32_t*, std::int32_t*, void*);
std::uint32_t __cdecl rts_piff_read_chunk_1000d580(void*, std::uint32_t, std::uint32_t, std::int32_t, void*);
std::uint8_t __cdecl rts_file_cdrom_present_10007ed0();
const char* __cdecl rts_file_cdrom_home_10008030();
std::uint32_t __cdecl rts_directory_first_10005f70(char*, const char*);
std::uint32_t __cdecl rts_directory_next_10006060(char*);
void __cdecl rts_directory_find_done_10005e30();
std::uint32_t __cdecl rts_file_exists_10005e80(const char*);
void __cdecl rts_papy_exit_process_10004fe0(std::uint32_t, bool);
double __cdecl rts_seconds_past_expiration_100042b0();
std::uint32_t __cdecl rts_memory_windows_version_10014b60();
const char* __cdecl rts_confidentiality_message_100042c0();
std::uint32_t __cdecl rts_set_profile_defaults_10011ea0();
std::int32_t __cdecl rts_memory_load_profiles_10010b50(std::int32_t, const char*);
std::uint32_t __cdecl rts_save_profiles_10010e30(std::int32_t, const char*);
nr2003::core::SeriesProfileValue* __fastcall rts_ProfileValue_construct(
    nr2003::core::SeriesProfileValue*, void*, std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);

extern "C" {
std::uint32_t __fastcall rts_archive_transfer_bytes_10001e20(void*, void*, void*, std::uint32_t);
std::uint32_t __fastcall rts_archive_transfer_persistent_10002000(void*, void*, void**);
std::uint32_t __fastcall rts_archive_transfer_string_10001e60(void*, void*, char**);
std::uint32_t __fastcall rts_archive_transfer_pointer_10001ea0(void*, void*, void**, std::uint32_t);
std::uint32_t __fastcall rts_archive_transfer_pointer_only_10001f50(void*, void*, void**, std::uint32_t);
void __cdecl rts_test_stack_usage_begin_10005160(const char*, std::uint32_t);
void __cdecl rts_test_stack_usage_end_10005190(const char*, std::uint32_t);
}

} // namespace nr::physics

extern "C" unsigned long long __cdecl rts_timestamp_10012f00();
const char* __cdecl rts_product_name_10014970();

// -----------------------------------------------------------------------------
// Public C++ class exports declared in rts.h / rts_startup.h / rendserv
// -----------------------------------------------------------------------------

class RBNodeBase {
public:
    void Remove(RBNodeBase* node);
};

void RBNodeBase::Remove(RBNodeBase* node) {
    reinterpret_cast<nr2003::menus::ResourceNodeBase*>(this)->remove_10012af0(
        reinterpret_cast<nr2003::menus::ResourceNodeBase*>(node));
}

bool PersistentObject::release(PersistentObject* obj) {
    return nr::physics::release_persistent_10001ad0(obj);
}

PersistentLoadingInfo** PersistentLoadingInfo::getHead() {
    return reinterpret_cast<PersistentLoadingInfo**>(nr::physics::rts_loading_info_head_10001ac0());
}

success Archive::OpenArchive(PapyFile* file, DiskDirection dir) {
    return static_cast<success>(reinterpret_cast<nr::physics::RtsArchiveLifecycle*>(this)->open_file_10001bc0(
        file, static_cast<std::uint32_t>(dir)));
}

success Archive::OpenArchive(const char* name, DiskDirection dir) {
    return static_cast<success>(reinterpret_cast<nr::physics::RtsArchiveLifecycle*>(this)->open_name_10001b60(
        name, static_cast<std::uint32_t>(dir)));
}

success Archive::CloseArchive() {
    return static_cast<success>(reinterpret_cast<nr::physics::RtsArchiveLifecycle*>(this)->close_10001cb0());
}

success Archive::transferBytes(void* data, unsigned int bytes) {
    return static_cast<success>(nr::physics::rts_archive_transfer_bytes_10001e20(this, nullptr, data, bytes));
}

success Archive::transferPersistentObject(PersistentObject** obj) {
    return static_cast<success>(nr::physics::rts_archive_transfer_persistent_10002000(
        this, nullptr, reinterpret_cast<void**>(obj)));
}

success Archive::transferString(char** str) {
    return static_cast<success>(nr::physics::rts_archive_transfer_string_10001e60(this, nullptr, str));
}

success Archive::transferPointer(void** ptr, unsigned int bytes) {
    return static_cast<success>(nr::physics::rts_archive_transfer_pointer_10001ea0(this, nullptr, ptr, bytes));
}

success Archive::transferPointerButNotData(void** ptr, unsigned int bytes) {
    return static_cast<success>(nr::physics::rts_archive_transfer_pointer_only_10001f50(this, nullptr, ptr, bytes));
}

void ArchiveHashTable::freeTable() {
    reinterpret_cast<nr::physics::RtsArchiveHashView*>(this)->free_table_100022f0();
}

PDevice::PDevice() {
    reinterpret_cast<nr2003::network::RtsPDevice*>(this)->construct_1000cf60();
}

PDevice::~PDevice() {
    reinterpret_cast<nr2003::network::RtsPDevice*>(this)->destroy_1000cfa0();
}

bool PDevice::CreateFileA(const char* name) {
    return reinterpret_cast<nr2003::network::RtsPDevice*>(this)->open_1000cfd0(name) != 0;
}

bool PDevice::CloseHandle() {
    return reinterpret_cast<nr2003::network::RtsPDevice*>(this)->close_1000cfc0() != 0;
}

bool PDevice::DeviceIoControl(unsigned long code, void* in_buf, unsigned long in_size,
                              void* out_buf, unsigned long out_size, unsigned long* returned) {
    std::uint32_t out_bytes = 0;
    const std::uint32_t ok = reinterpret_cast<nr2003::network::RtsPDevice*>(this)->control_1000d030(
        static_cast<std::uint32_t>(code), in_buf, static_cast<std::uint32_t>(in_size),
        out_buf, static_cast<std::uint32_t>(out_size), &out_bytes);
    if (returned) *returned = out_bytes;
    return ok != 0;
}

ProfileValue::~ProfileValue() {
    reinterpret_cast<nr2003::core::SeriesProfileValue*>(this)->destroy_rts_10012810();
}

void ProfileValue::Initialize(int file_id, const char* const section, const char* const key,
                              const char* const comment, SaveOption value_opt, SaveOption default_opt) {
    reinterpret_cast<nr2003::core::SeriesProfileValue*>(this)->initialize_rts_100127b0(
        file_id, section, key, comment, static_cast<std::int32_t>(value_opt), static_cast<std::int32_t>(default_opt));
}

void ProfileValue::Uninitialize() {
    reinterpret_cast<nr2003::core::SeriesProfileValue*>(this)->uninitialize_rts_10012800();
}

success ProfileManager::SetDefaults() {
    return static_cast<success>(nr::physics::rts_set_profile_defaults_10011ea0());
}

success ProfileManager::Load(int id, const char* const name) {
    return static_cast<success>(nr::physics::rts_memory_load_profiles_10010b50(id, name));
}

success ProfileManager::Save(int id, const char* const name) {
    return static_cast<success>(nr::physics::rts_save_profiles_10010e30(id, name));
}

// -----------------------------------------------------------------------------
// Public free-function exports declared in rts.h / rts_startup.h
// -----------------------------------------------------------------------------

success libfileBegin() { return static_cast<success>(nr::physics::rts_archive_begin_10008110()); }
void libfileEnd() { nr::physics::rts_archive_end_100082e0(); }

success _memAlloc(void** out, unsigned long bytes) {
    return static_cast<success>(nr::physics::rts_memory_allocate_1000c530(out, static_cast<std::uint32_t>(bytes)));
}

void _memFree(void* ptr) { nr::physics::rts_memory_free_1000c5b0(ptr); }

success libfileOpenRead(PapyFile** out, const char* name) {
    return static_cast<success>(nr::physics::rts_profile_open_read_10008340(reinterpret_cast<void**>(out), name));
}

success fileClose(PapyFile* file) { return static_cast<success>(nr::physics::rts_profile_close_file_10005bf0(file)); }
const char* fileName(PapyFile* file) { return nr::physics::rts_file_name_10006a60(file); }
const char* fileShortName(PapyFile* file) { return nr::physics::rts_file_short_name_10006a70(file); }
success fileChDir(const char* dir) { return static_cast<success>(nr::physics::rts_memory_change_directory_10007ee0(dir)); }
const char* fileGetHomeDir() { return nr::physics::rts_memory_start_directory_10008040(); }
success fileGetDir(char* out) { return static_cast<success>(nr::physics::rts_file_get_directory_10006140(out)); }
unsigned long fileSize(PapyFile* file) { return nr::physics::rts_profile_file_size_100069f0(file); }
success fileReadUint16(PapyFile* file, unsigned short* out) { return static_cast<success>(nr::physics::rts_read_uint16_100067c0(file, out)); }
success fileReadInt16(PapyFile* file, short* out) { return static_cast<success>(nr::physics::rts_archive_read_int16_10006760(file, out)); }
success fileReadFloat(PapyFile* file, float* out) { return static_cast<success>(nr::physics::rts_read_float_10006720(file, out)); }
success _fileReadExact(PapyFile* file, void* dst, unsigned long bytes) {
    return static_cast<success>(nr::physics::rts_profile_read_file_10006680(file, dst, static_cast<std::uint32_t>(bytes)));
}
success fileWrite(PapyFile* file, const void* src, unsigned long bytes) {
    return static_cast<success>(nr::physics::rts_archive_file_write_10006a80(file, src, static_cast<std::uint32_t>(bytes)));
}
success _fileReadInt32(PapyFile* file, long* out) {
    std::int32_t v = 0;
    const auto r = nr::physics::rts_file_read_int32_10006780(file, &v);
    if (out) *out = static_cast<long>(v);
    return static_cast<success>(r);
}
success _fileReadUint32(PapyFile* file, unsigned long* out) {
    std::uint32_t v = 0;
    const auto r = nr::physics::rts_archive_read_uint32_100067e0(file, &v);
    if (out) *out = static_cast<unsigned long>(v);
    return static_cast<success>(r);
}
success fileReadUint8(PapyFile* file, unsigned char* out) { return static_cast<success>(nr::physics::rts_read_uint8_100067a0(file, out)); }
success fileSeekFromCurrent(PapyFile* file, long offset) {
    return static_cast<success>(nr::physics::rts_file_seek_current_10006800(file, static_cast<std::int32_t>(offset)));
}
success fileSeekFromStart(PapyFile* file, long offset) {
    return static_cast<success>(nr2003::menus::seek_stream_file_10006900(file, static_cast<std::uint32_t>(offset)));
}
unsigned long fileGetCurrentPosition(PapyFile* file) { return nr::physics::rts_archive_file_position_100060d0(file); }
success filePushDir() { return static_cast<success>(nr::physics::rts_file_push_directory_10007f50()); }
success filePopDir() { return static_cast<success>(nr::physics::rts_file_pop_directory_10007fc0()); }
success fileSetFailedLoadCallback(eFailedLoadReturnFlags (*cb)(int)) {
    return static_cast<success>(nr::physics::rts_file_set_failed_callback_10006360(
        nr::physics::rts_ptr_to_u32(reinterpret_cast<const void*>(cb))));
}
success fileGetFailedLoadCallback(eFailedLoadReturnFlags (**out)(int)) {
    return static_cast<success>(nr::physics::rts_file_get_failed_callback_100063d0(
        reinterpret_cast<std::uint32_t (**)(std::uint32_t)>(out)));
}
success fileReadCompressed(PapyFile* file, char* dst, unsigned long dst_bytes, unsigned long src_bytes) {
    return static_cast<success>(nr::physics::rts_file_read_compressed_10003250(
        file, dst, static_cast<std::uint32_t>(dst_bytes), static_cast<std::uint32_t>(src_bytes)));
}
success piffPeekChunkHeader(unsigned long* id, unsigned long* size, long* count, PapyFile* file) {
    std::uint32_t id32 = 0, sz32 = 0;
    std::int32_t cnt32 = 0;
    const auto r = nr::physics::rts_piff_peek_1000d4c0(&id32, &sz32, &cnt32, file);
    if (id) *id = id32;
    if (size) *size = sz32;
    if (count) *count = cnt32;
    return static_cast<success>(r);
}
success piffParseContainer(void* ctx, piffParseList* list, int count, PapyFile* file) {
    return static_cast<success>(nr::physics::rts_piff_parse_1000d630(
        ctx, reinterpret_cast<nr::physics::RtsPiffParseEntry*>(list), count, file));
}
success piffReadChunkHeader(unsigned long* id, unsigned long* size, long* count, PapyFile* file) {
    std::uint32_t id32 = 0, sz32 = 0;
    std::int32_t cnt32 = 0;
    const auto r = nr::physics::rts_piff_header_1000d530(&id32, &sz32, &cnt32, file);
    if (id) *id = id32;
    if (size) *size = sz32;
    if (count) *count = cnt32;
    return static_cast<success>(r);
}
success piffReadChunk(void* dst, unsigned long id, unsigned long size, long count, PapyFile* file) {
    return static_cast<success>(nr::physics::rts_piff_read_chunk_1000d580(
        dst, static_cast<std::uint32_t>(id), static_cast<std::uint32_t>(size), static_cast<std::int32_t>(count), file));
}
bool fileCdromPresent() { return nr::physics::rts_file_cdrom_present_10007ed0() != 0; }
const char* fileGetCdromHomeDir() { return nr::physics::rts_file_cdrom_home_10008030(); }
success fileFindFirstDir(char* out, const char* pattern) { return static_cast<success>(nr::physics::rts_directory_first_10005f70(out, pattern)); }
success fileFindNextDir(char* out) { return static_cast<success>(nr::physics::rts_directory_next_10006060(out)); }
void fileFindDone() { nr::physics::rts_directory_find_done_10005e30(); }
bool fileExists(const char* name) { return nr::physics::rts_file_exists_10005e80(name) != 0; }
void PapyExitProcess(unsigned int code, bool error) { nr::physics::rts_papy_exit_process_10004fe0(code, error); }
double secondsPastExpiration() { return nr::physics::rts_seconds_past_expiration_100042b0(); }
int versionGetWindowsVersion() { return static_cast<int>(nr::physics::rts_memory_windows_version_10014b60()); }
const char* productName() { return rts_product_name_10014970(); }
const char* confidentialityMessage() { return nr::physics::rts_confidentiality_message_100042c0(); }

extern "C" {
unsigned long long rdtsc() { return rts_timestamp_10012f00(); }
void testStackUsageBegin(const char* name, unsigned long size) {
    nr::physics::rts_test_stack_usage_begin_10005160(name, static_cast<std::uint32_t>(size));
}
void testStackUsageEnd(const char* name, unsigned long size) {
    nr::physics::rts_test_stack_usage_end_10005190(name, static_cast<std::uint32_t>(size));
}

// Forwarders for librendserv.so's rendserv_profile.cpp RTS imports
void* rendserv_rts_profile_construct(
    void* self, void* unused, std::int32_t file_id, const char* section, const char* key,
    const char* comment, std::int32_t value_option, std::int32_t default_option) {
    return nr::physics::rts_ProfileValue_construct(
        static_cast<nr2003::core::SeriesProfileValue*>(self), unused,
        file_id, section, key, comment, value_option, default_option);
}

void rendserv_rts_profile_initialize(
    void* self, void*, std::int32_t file_id, const char* section, const char* key,
    const char* comment, std::int32_t value_option, std::int32_t default_option) {
    static_cast<nr2003::core::SeriesProfileValue*>(self)->initialize_rts_100127b0(
        file_id, section, key, comment, value_option, default_option);
}

void rendserv_rts_profile_uninitialize(void* self) {
    static_cast<nr2003::core::SeriesProfileValue*>(self)->uninitialize_rts_10012800();
}

void rendserv_rts_profile_destroy(void* self) {
    static_cast<nr2003::core::SeriesProfileValue*>(self)->destroy_rts_10012810();
}

// Address-only symbols bound via NR_MSVC_ALIAS on Windows
extern const unsigned char rts_module_base_initialize_entry[1] = {};
extern const unsigned char rts_module_base_uninitialize_entry[1] = {};
extern const unsigned char rts_module_base_found_file_entry[1] = {};
extern const unsigned char rts_module_base_found_command_entry[1] = {};
} // extern "C"

#endif // !_WIN32
