#include "core/task_thread.h"
#include "core/season_profile_fields.h"
#include "physics/persistent_archive.h"
#include "runtime/rts.h"

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
namespace nr2003::server {
extern const void* const persistent_object_table_006e87e4[3];
void __fastcall found_in_file_00401170(core::SeriesProfileValue*, void*, std::uint8_t);
void __fastcall found_on_command_line_00401180(core::SeriesProfileValue*, void*, std::uint8_t);
extern const std::uint16_t* volatile crt_ctype_0075c2c0;
extern volatile std::int32_t crt_character_width_0075c4cc;
int __cdecl crt_classify_006cb68b(int, int);
void __cdecl pure_call_006c45d0();
void __cdecl register_persistent_archive_pool(bool);
}
#else
namespace nr2003::menus {
extern void* persistent_object_table_006e97e4[3];
void __cdecl pure_call_006c4ac0();
}
namespace nr::physics { void __cdecl register_persistent_archive_pool(bool); }
#endif

namespace nr2003::core {
std::uint32_t __cdecl is_space_006c4cd1(std::int32_t);
void __thiscall profile_initialize(SeriesProfileValue*, int, const char*, const char*, const char*, int, int)
    __asm__("?Initialize@ProfileValue@@UAEXHQBD00W4SaveOption@1@1@Z");
void __thiscall profile_uninitialize(SeriesProfileValue*) __asm__("?Uninitialize@ProfileValue@@UAEXXZ");
void __thiscall profile_destroy(SeriesProfileValue*) __asm__("??1ProfileValue@@UAE@XZ");

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
namespace archive_tree = nr2003::server;
constexpr auto profile_found_file = server::found_in_file_00401170;
constexpr auto profile_found_command = server::found_on_command_line_00401180;
#else
namespace archive_tree = nr::physics;
void __thiscall profile_found_file(SeriesProfileValue*, std::uint8_t)
    __asm__("?set_found_in_file_00401170@SeriesProfileValue@core@nr2003@@QAEX_N@Z");
void __thiscall profile_found_command(SeriesProfileValue*, std::uint8_t)
    __asm__("?set_found_on_command_line_00401180@SeriesProfileValue@core@nr2003@@QAEX_N@Z");
#endif

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Node = nr::physics::PersistentArchiveNodeView;
using ArchiveFrame = nr::physics::PersistentArchiveFrame;
using Factory = PersistentObject* (__cdecl*)();

#pragma pack(push, 1)
template<class T> struct PackedField { T value; };
#pragma pack(pop)
template<class T = Word> volatile T& field(void* self, std::size_t offset) {
    return reinterpret_cast<volatile PackedField<T>*>(static_cast<Byte*>(self) + offset)->value;
}

SeriesProfileValue* __thiscall delete_profile_00401220(SeriesProfileValue* self, Byte flags) {
    profile_destroy(self);
    if ((flags & 1) && self) ::_memFree(self);
    return self;
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
constexpr auto pure_call = server::pure_call_006c45d0;
constexpr auto persistent_table = server::persistent_object_table_006e87e4;
#else
constexpr auto pure_call = menus::pure_call_006c4ac0;
constexpr auto persistent_table = menus::persistent_object_table_006e97e4;
#endif

// Main 006E97A8 / Server 006E87A8: 11 slots, ending at the two flag setters.
const void* const profile_table[] = {
    reinterpret_cast<const void*>(delete_profile_00401220),
    reinterpret_cast<const void*>(profile_initialize), reinterpret_cast<const void*>(profile_uninitialize),
    reinterpret_cast<const void*>(pure_call), reinterpret_cast<const void*>(pure_call),
    reinterpret_cast<const void*>(pure_call), reinterpret_cast<const void*>(pure_call),
    reinterpret_cast<const void*>(pure_call), reinterpret_cast<const void*>(pure_call),
    reinterpret_cast<const void*>(profile_found_file), reinterpret_cast<const void*>(profile_found_command),
};

bool profile_space(int character) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
    if (server::crt_character_width_0075c4cc > 1) return server::crt_classify_006cb68b(character, 8) != 0;
    const auto address = reinterpret_cast<std::uintptr_t>(server::crt_ctype_0075c2c0) +
        static_cast<Word>(character) * 2u;
    return (*reinterpret_cast<const volatile Byte*>(address) & 8) != 0;
#else
    return is_space_006c4cd1(character) != 0;
#endif
}

template<bool First>
void clear_archive_tree(void* self, std::size_t offset) {
    auto& root = field<Node*>(self, offset + 0xc);
    auto& count = field(self, offset);
    auto* const tree = reinterpret_cast<Node*>(static_cast<Byte*>(self) + offset);
    if (auto* const node = root) {
        constexpr auto release = First ? archive_tree::free_persistent_first_tree_00402ad0
                                       : archive_tree::free_persistent_second_tree_00402b60;
        if (auto* const left = node->left) release(tree, nullptr, left);
        auto* const right = node->right;
        node->left = nullptr;
        if (right) release(tree, nullptr, right);
        node->right = nullptr;
        archive_tree::register_persistent_archive_pool(First);
        archive_tree::register_persistent_archive_pool(First);
        ::_memFree(node);
        const auto previous = count;
        root = nullptr;
        count = previous - 1u;
    }
    root = nullptr;
    count = 0;
}
}

// DEF aliases keep EXE-local bodies separate from identically named RTS imports.
#define ENTRY(result, name, label, ...) \
    result __thiscall name(__VA_ARGS__) __asm__("?nr2003_exe_" label); \
    result __thiscall name(__VA_ARGS__)
#define GET(result, name, label, offset) \
    ENTRY(result, name, label, void* self) { return field<result>(self, offset); }
// Stock byte getters replace AL only, preserving the rest of EAX.
#define GET_BYTE(name, label, offset) \
    ENTRY(Byte, name, label, void* self); \
    __declspec(naked) Byte __thiscall name(void*) { \
        __asm mov al, [ecx + offset] \
        __asm ret \
    }

ENTRY(void*, construct_archive_00401df0, "??0Archive@@QAE@XZ", ArchiveFrame* self) {
    self->file = nullptr;
    self->field_04 = 0;
    self->field_05 = 0;
    self->close_required = 0;
    self->field_0a = 1;
    self->field_0b = 1;
    std::memset(const_cast<Word*>(self->buckets), 0, sizeof(self->buckets));
    self->field_400f = 0;
    self->first_tree.field_00 = 0;
    self->first_tree.field_04 = &self->first_tree;
    self->first_tree.left = nullptr;
    self->first_tree.right = nullptr;
    self->field_4023 = 0;
    self->second_tree.field_00 = 0;
    self->second_tree.field_04 = &self->second_tree;
    self->second_tree.left = nullptr;
    self->second_tree.right = nullptr;
    return self;
}
ENTRY(void*, construct_hash_entry_00401dd0, "??0ArchiveHashEntry@@QAE@PAXJPAV0@@Z",
      void* self, void* object, long identifier, void* next) {
    field<void*>(self, 0) = object;
    field<long>(self, 4) = identifier;
    field<void*>(self, 8) = next;
    return self;
}
ENTRY(void*, construct_loading_info_00401d80, "??0PersistentLoadingInfo@@QAE@PBDP6APAVPersistentObject@@XZ@Z",
      PersistentLoadingInfo* self, const char* name, Factory constructor) {
    field<const char*>(self, 4) = name;
    field<Factory>(self, 8) = constructor;
    PersistentLoadingInfo* volatile* const head = LoadingHeadAccess::getHead();
    auto* const previous = *head;
    *head = self;
    field<PersistentLoadingInfo*>(self, 0) = previous;
    return self;
}
ENTRY(void*, construct_persistent_00401d30, "??0PersistentObject@@QAE@XZ", void* self) {
    field(self, 4) = 0;
    field<const void*>(self, 0) = persistent_table;
    return self;
}
ENTRY(SeriesProfileValue*, construct_profile_00401150, "??0ProfileValue@@QAE@XZ", SeriesProfileValue* self) {
    auto& words = *reinterpret_cast<ProfileStartupWords*>(self);
    clear_profile_startup_fields(words);
    words.table = profile_table;
    return self;
}
ENTRY(void*, construct_queue_00401cb0, "??0messageQueue@@QAE@HPAE@Z", void* self, int capacity, Byte* buffer) {
    static_cast<messageQueue*>(self)->init(capacity, buffer);
    return self;
}
ENTRY(void*, construct_empty_queue_00401ca0, "??0messageQueue@@QAE@XZ", void* self) {
    field(self, 0) = 0;
    field(self, 4) = 0;
    return self;
}
ENTRY(void, destroy_archive_00401e60, "??1Archive@@QAE@XZ", ArchiveFrame* self) {
    if (self->close_required) reinterpret_cast<Archive*>(self)->CloseArchive();
    reinterpret_cast<ArchiveHashTable*>(const_cast<Word*>(self->buckets))->freeTable();
    clear_archive_tree<false>(self, 0x4023);
    clear_archive_tree<true>(self, 0x400f);
}
ENTRY(void, destroy_persistent_00401d50, "??1PersistentObject@@MAE@XZ", void* self) {
    field<const void*>(self, 0) = persistent_table;
}
GET(const char*, profile_comment_004011c0, "?Comment@ProfileValue@@QBEQBDXZ", 0x10)
GET(int, profile_default_option_004011e0, "?DefaultOption@ProfileValue@@QBE?AW4SaveOption@1@XZ", 0x18)
GET(int, profile_file_00401190, "?FileID@ProfileValue@@QBEHXZ", 0x4)
GET_BYTE(profile_found_in_file_004011f0, "?FoundInFile@ProfileValue@@QBE_NXZ", 0x1c)
GET_BYTE(profile_found_on_command_00401200, "?FoundOnCommandLine@ProfileValue@@QBE_NXZ", 0x1d)
ENTRY(const char*, program_filename_0043eae0, "?GetFileName@ProgramProfile@@QAEPBDXZ", char* self) {
    return self + 4;
}
GET(const char*, profile_key_004011b0, "?KeyName@ProfileValue@@QBEQBDXZ", 0xc)
GET(SeriesProfileValue*, profile_next_00401210, "?NextValue@ProfileValue@@QBEQAV1@XZ", 0x1e)

void __cdecl parse_string_004012a0(char* input, char* output, unsigned capacity) __asm__("?nr2003_exe_?ParseString@@YAXPAD0I@Z");
void __cdecl parse_string_004012a0(char* input, char* output, unsigned capacity) {
    copy_profile_string(output, input, capacity, profile_space, copy_n_006c4b00);
}

GET(const char*, profile_section_004011a0, "?SectionName@ProfileValue@@QBEQBDXZ", 0x8)
ENTRY(void, set_program_filename_0043eaf0, "?SetFileName@ProgramProfile@@QAEXPBD@Z", char* self, const char* name) {
    copy_n_006c4b00(self + 4, name, 256);
}
GET(int, profile_value_option_004011d0, "?ValueOption@ProfileValue@@QBE?AW4SaveOption@1@XZ", 0x14)
ENTRY(void, persistent_add_ref_00401d40, "?addRef@PersistentObject@@QAEXXZ", void* self) {
    auto& refs = field(self, 4);
    refs = refs + 1u;
}
GET(const char*, loading_class_name_00401db0, "?getClassName@PersistentLoadingInfo@@QBEPBDXZ", 0x4)
GET(Factory, loading_constructor_00401dc0, "?getConstructor@PersistentLoadingInfo@@QAEP6APAVPersistentObject@@XZXZ", 0x8)
ENTRY(Word, queue_is_empty_00401cd0, "?isEmpty@messageQueue@@QAE_NXZ", Byte* self) {
    return field(self, 4) == 0 || ::ringbufUsed(self + 8) == 0;
}
GET_BYTE(archive_must_load_mips_00401f60, "?isMustLoadMips@Archive@@QAE_NXZ", 0xa)
ENTRY(Word, archive_is_reading_00401f50, "?isReading@Archive@@QAE_NXZ", void* self) {
    return field(self, 5) == 0;
}
ENTRY(void, archive_set_load_mips_00401f70, "?setMustLoadMips@Archive@@QAEX_N@Z", void* self, Byte flag) {
    field<Byte>(self, 0xa) = flag;
}
#undef GET_BYTE
#undef GET
#undef ENTRY
}
