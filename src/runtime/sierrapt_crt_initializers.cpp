#include "sierrapt_config.h"
#include "sierra_key_digest.h"
#include "sierra_key_reader.h"
#include "core/crt_scan_algorithm.h"

#include <cstdarg>
#include <cstring>
#include <new>
#include <stdexcept>
#include <typeinfo>

namespace sierra_pt {
void __cdecl crt_free_1004be04(void*);
void* __cdecl framework_allocate_1005c1eb(std::uint32_t);
}

// VC6 TypeDescriptor 1007D960 names ::exception, not std::exception.
class exception {
public:
    exception() noexcept;
    explicit exception(const char* const& source);
    exception(const exception& source);
    virtual ~exception() noexcept;
    virtual const char* what() const noexcept;
    static void operator delete(void* storage) noexcept;

private:
    const char* message_;
    int ownsMessage_;
};
static_assert(sizeof(exception) == 0x0c);

// 1004B9CD, 1004BA37, 1004BA81, 1004BA97; deleting destructor 1004B9DE.
exception::exception() noexcept : message_(nullptr), ownsMessage_(0) {}

namespace {
// 1004B9FA and the owned-message path in 1004BA37 use the same private allocator.
const char* copy_exception_message(const char* source) {
    const auto size = std::strlen(source) + 1;
    auto* const message = static_cast<char*>(sierra_pt::framework_allocate_1005c1eb(size));
    if (message) std::memcpy(message, source, size);
    return message;
}
} // namespace

exception::exception(const char* const& source) : message_(copy_exception_message(source)), ownsMessage_(1) {}

exception::exception(const exception& source)
    : message_(source.ownsMessage_ ? copy_exception_message(source.message_) : source.message_),
      ownsMessage_(source.ownsMessage_) {}

exception::~exception() noexcept {
    if (ownsMessage_) sierra_pt::crt_free_1004be04(const_cast<char*>(message_));
}

const char* exception::what() const noexcept {
    return message_ ? message_ : "Unknown exception";
}

void exception::operator delete(void* storage) noexcept {
    sierra_pt::crt_free_1004be04(storage);
}

namespace {
using sierra_pt::SierraCountedString;

// 1000BB50 with an empty destination, offset 0 and count 0xffffffff.
// Its zero-extended reference count cannot be less than -1, so this is a deep copy.
void copy_exception_detail_1000bb50(SierraCountedString& target, const SierraCountedString& source) {
    const auto length = source.length;
    if (length > 0xfffffffdu) sierra_pt::throw_transport_string_length_10056720();
    if (!length) return;
    // 1000BEB0 and 10017AF0 both catch only the rounded allocation and retry at exact length.
    sierra_pt::grow_counted_string_10017af0(target, length);
    std::memcpy(target.bytes, source.bytes, length);
    target.length = length;
    target.bytes[length] = '\0';
}

struct ExceptionDetail {
    explicit ExceptionDetail(BYTE allocator) : value{allocator, nullptr, 0, 0} {}
    explicit ExceptionDetail(const SierraCountedString& source) : ExceptionDetail(source.allocator) {
        copy_exception_detail_1000bb50(value, source);
    }
    ~ExceptionDetail() { sierra_pt::reset_counted_string_10017be0(value); }

    SierraCountedString value;
};

// VC6 x86 uses absolute pointers in RTTI and exception records.
struct Vc6MemberDisplacement {
    int member, virtualBasePointer, virtualBaseOffset;
};
constexpr Vc6MemberDisplacement primaryBase{0, -1, 0};

struct Vc6BaseClass {
    const std::type_info* type;
    unsigned bases;
    Vc6MemberDisplacement displacement;
    unsigned attributes;
};

struct Vc6Hierarchy {
    unsigned signature, attributes, count;
    const Vc6BaseClass* const* bases;
};

struct Vc6Locator {
    unsigned signature, offset, constructorDisplacement;
    const std::type_info* type;
    const Vc6Hierarchy* hierarchy;
};

// Use only the compiler's type-name records. The modern std classes do not own these objects.
constexpr auto* exceptionType = &typeid(::exception);
constexpr auto* logicErrorType = &typeid(std::logic_error);
constexpr auto* lengthErrorType = &typeid(std::length_error);
constexpr Vc6BaseClass exceptionBase{exceptionType, 0, primaryBase, 0};
constexpr Vc6BaseClass logicErrorBase{logicErrorType, 1, primaryBase, 0};
constexpr Vc6BaseClass lengthErrorBase{lengthErrorType, 2, primaryBase, 0};

constexpr const Vc6BaseClass* logicBases[]{&logicErrorBase, &exceptionBase};
constexpr const Vc6BaseClass* lengthBases[]{&lengthErrorBase, &logicErrorBase, &exceptionBase};
constexpr Vc6Hierarchy logicHierarchy{0, 0, 2, logicBases};
constexpr Vc6Hierarchy lengthHierarchy{0, 0, 3, lengthBases};
constexpr Vc6Locator logicLocator{0, 0, 0, logicErrorType, &logicHierarchy};   // 1006FA18
constexpr Vc6Locator lengthLocator{0, 0, 0, lengthErrorType, &lengthHierarchy}; // 1006F9E0

struct Vc6StringErrorVtable;

struct Vc6StringError {
    explicit Vc6StringError(const SierraCountedString&);
    Vc6StringError(const Vc6StringError&);
    ~Vc6StringError() noexcept;

    void set_vtable(const Vc6StringErrorVtable&) noexcept;

    // The two native classes have distinct entry points with the same cleanup.
    template<bool Length>
    void unwind() noexcept { this->~Vc6StringError(); }
    template<bool Length>
    Vc6StringError* deleting_destructor(unsigned flags) noexcept {
        unwind<Length>();
        if (flags & 1) ::exception::operator delete(this);
        return this;
    }
    const char* what() const noexcept { return detail.value.bytes ? detail.value.bytes : ""; }
    [[noreturn]] void raise_logic() const;
    [[noreturn]] void raise_length() const;

    ::exception base;
    ExceptionDetail detail;
};

struct Vc6StringErrorVtable {
    const Vc6Locator* locator;
    Vc6StringError* (Vc6StringError::*deletingDestructor)(unsigned) noexcept;
    const char* (Vc6StringError::*what)() const noexcept;
    void (Vc6StringError::*raise)() const;
};

constexpr Vc6StringErrorVtable logicVtable{
    &logicLocator, &Vc6StringError::deleting_destructor<false>, &Vc6StringError::what, &Vc6StringError::raise_logic};
constexpr Vc6StringErrorVtable lengthVtable{
    &lengthLocator, &Vc6StringError::deleting_destructor<true>, &Vc6StringError::what, &Vc6StringError::raise_length};
static_assert(sizeof(Vc6BaseClass) == 0x18 && sizeof(Vc6Hierarchy) == 0x10 && sizeof(Vc6Locator) == 0x14);
static_assert(sizeof(Vc6StringErrorVtable) == 0x10 && offsetof(Vc6StringErrorVtable, deletingDestructor) == 4);
static_assert(sizeof(Vc6StringError) == 0x1c && offsetof(Vc6StringError, detail) == 0xc);

void Vc6StringError::set_vtable(const Vc6StringErrorVtable& table) noexcept {
    const auto* const slots = &table.deletingDestructor;
    std::memcpy(reinterpret_cast<char*>(&base), &slots, sizeof slots);
}

// 1005677A calls the owning ::exception constructor with the empty string at 10080230.
Vc6StringError::Vc6StringError(const SierraCountedString& source) : base(""), detail(source) {
    set_vtable(logicVtable);
}

Vc6StringError::Vc6StringError(const Vc6StringError& source)
    : base(source.base), detail(source.detail.value) {
    set_vtable(logicVtable);
}

Vc6StringError::~Vc6StringError() noexcept {
    set_vtable(logicVtable);
    // Destroy the counted detail before the ::exception prefix.
}

// The native copy calls put the destination in ECX and the source on the stack.
// The fastcall bridge leaves EDX unused and removes the one stack argument.
using Vc6Copy = void* (__fastcall*)(void*, void*, const void*);

void* __fastcall copy_exception_1004ba37(void* target, void*, const void* source) {
    return ::new (target) ::exception(*static_cast<const ::exception*>(source));
}

void* __fastcall copy_logic_error_10056861(void* target, void*, const void* source) {
    return ::new (target) Vc6StringError(*static_cast<const Vc6StringError*>(source));
}

void* __fastcall copy_length_error_10056934(void* target, void*, const void* source) {
    auto* const copy = ::new (target) Vc6StringError(*static_cast<const Vc6StringError*>(source));
    copy->set_vtable(lengthVtable);
    return copy;
}

struct Vc6CatchableType {
    unsigned properties;
    const std::type_info* type;
    Vc6MemberDisplacement displacement;
    int size;
    Vc6Copy copy;
};

template<unsigned Count>
struct Vc6CatchableArray {
    int count;
    const Vc6CatchableType* types[Count];
};

struct Vc6ThrowInfo {
    unsigned attributes;
    void (Vc6StringError::*unwind)() noexcept;
    void (__cdecl* forwardCompat)();
    const void* types;
};

constexpr Vc6CatchableType exceptionCatch{0, exceptionType, primaryBase, 0x0c, copy_exception_1004ba37};
constexpr Vc6CatchableType logicCatch{0, logicErrorType, primaryBase, 0x1c, copy_logic_error_10056861};
constexpr Vc6CatchableType lengthCatch{0, lengthErrorType, primaryBase, 0x1c, copy_length_error_10056934};
constexpr Vc6CatchableArray<2> logicCatches{2, {&logicCatch, &exceptionCatch}};
constexpr Vc6CatchableArray<3> lengthCatches{3, {&lengthCatch, &logicCatch, &exceptionCatch}};
constexpr Vc6ThrowInfo logicThrow{0, &Vc6StringError::unwind<false>, nullptr, &logicCatches}; // 10077CA0
constexpr Vc6ThrowInfo lengthThrow{0, &Vc6StringError::unwind<true>, nullptr, &lengthCatches}; // 10077C30
static_assert(sizeof(Vc6CatchableType) == 0x1c && offsetof(Vc6CatchableType, copy) == 0x18);
static_assert(sizeof(Vc6CatchableArray<2>) == 0x0c && sizeof(Vc6CatchableArray<3>) == 0x10);
static_assert(sizeof(Vc6ThrowInfo) == 0x10 && offsetof(Vc6ThrowInfo, types) == 0x0c);

// 1004BAA4 hands the stack object to C++ exception handling. Only that handler destroys it.
[[noreturn]] void raise_vc6_string_error(Vc6StringError* object, const Vc6ThrowInfo& info) {
    const ULONG_PTR words[]{0x19930520, reinterpret_cast<ULONG_PTR>(object), reinterpret_cast<ULONG_PTR>(&info)};
    RaiseException(0xe06d7363, EXCEPTION_NONCONTINUABLE, 3, words);
    __assume(0);
}

[[noreturn]] void Vc6StringError::raise_logic() const {
    alignas(Vc6StringError) std::byte storage[sizeof(Vc6StringError)];
    raise_vc6_string_error(::new (storage) Vc6StringError(*this), logicThrow);
}

[[noreturn]] void Vc6StringError::raise_length() const {
    alignas(Vc6StringError) std::byte storage[sizeof(Vc6StringError)];
    auto* const copy = ::new (storage) Vc6StringError(*this);
    copy->set_vtable(lengthVtable);
    raise_vc6_string_error(copy, lengthThrow);
}
} // namespace

namespace WONAPI {

// Vtable 1006B260: deleting destructor 100422C0, inherited what() 1004BA97.
class ArithmeticException : public ::exception {
public:
    explicit ArithmeticException(const SierraCountedString& source);
    ArithmeticException(const ArithmeticException& source);
    ~ArithmeticException() noexcept override;

private:
    ExceptionDetail detail_;
};
static_assert(sizeof(ArithmeticException) == 0x1c);

ArithmeticException::ArithmeticException(const SierraCountedString& source)
    : detail_(source) {}

// 100422E0 copies the base first, then gives the new object its own counted detail.
ArithmeticException::ArithmeticException(const ArithmeticException& source)
    : exception(source), detail_(source.detail_.value) {}

// 10031390 releases the counted detail before the base.
ArithmeticException::~ArithmeticException() noexcept = default;
} // namespace WONAPI

namespace sierra_pt {
// 10056720. The temporary has its own private string allocation and unwinds
// separately from the exception object handed to the x86 exception handler.
[[noreturn]] void __cdecl throw_transport_string_length_10056720() {
    constexpr char message[] = "string too long";
    constexpr auto length = sizeof(message) - 1;
    ExceptionDetail text(0);
    grow_counted_string_10017af0(text.value, length);
    std::memcpy(text.value.bytes, message, sizeof(message));
    text.value.length = length;

    alignas(Vc6StringError) std::byte storage[sizeof(Vc6StringError)];
    auto* const error = ::new (storage) Vc6StringError(text.value);
    error->set_vtable(lengthVtable);
    raise_vc6_string_error(error, lengthThrow);
}

// 10042893..100428F3: ThrowInfo 100764F0 lists WONAPI::ArithmeticException
// (1007E158) and ::exception (1007D960). FuncInfo 100765D8 has cleanup but no catch blocks.
[[noreturn]] void __cdecl throw_key_arithmetic_exception_10042810(const SierraCountedString& detail) {
    throw WONAPI::ArithmeticException(detail);
}

extern volatile int crt_character_width_1007f204;
extern volatile std::uint32_t crt_decimal_point_1007f208;
extern const WORD* volatile crt_character_classes_1007eff8;
extern LCID crt_ctype_locale_10083464;
extern UINT crt_locale_page_10083474;
extern volatile LONG crt_locale_readers_10084a70, crt_locale_writers_10084a6c;
extern CrtCallback volatile crt_float_entries_1007f210[6];
int __cdecl crt_classify_1004dbd7(int, int);
void __cdecl crt_lock_1004cefe(int);
void __cdecl crt_unlock_1004cf5f(int);

char crt_scan_space_set_1007faf0[6]{' ', '\t', '-', '\r', ']', '\0'};
char crt_scan_character_set_1007faf8[2]{']', '\0'};

namespace {

// 1004C610. Start with byte reads and only probe words at aligned addresses.
std::uint32_t __cdecl crt_strlen_1004c610(const char* text) {
    const auto start = reinterpret_cast<std::uintptr_t>(text);
    auto cursor = start;
    while (cursor & 3) {
        if (*reinterpret_cast<const volatile char*>(cursor) == '\0') return cursor - start;
        ++cursor;
    }
    for (;; cursor += 4) {
        const auto probe = *reinterpret_cast<const volatile std::uint32_t*>(cursor);
        if (((~probe ^ (probe + 0x7efefeffu)) & 0x81010100u) == 0) continue;
        const auto word = *reinterpret_cast<const volatile std::uint32_t*>(cursor);
        if ((word & 0x000000ff) == 0) return cursor - start;
        if ((word & 0x0000ff00) == 0) return cursor - start + 1;
        if ((word & 0x00ff0000) == 0) return cursor - start + 2;
        if ((word & 0xff000000) == 0) return cursor - start + 3;
    }
}

// 100515DA has one direct caller. It passes a read-only string stream.
struct ScanStringStream {
    const char* cursor;
    int count;
    const char* base;
    int flags;
    int descriptor, single_byte, size;
    const char* temporary_name;
};
static_assert(sizeof(ScanStringStream) == 0x20 && offsetof(ScanStringStream, count) == 4 &&
              offsetof(ScanStringStream, base) == 8 && offsetof(ScanStringStream, flags) == 0xc);

bool is_scan_lead_byte(std::uint32_t byte) {
    const auto* classes = reinterpret_cast<const volatile BYTE*>(crt_character_classes_1007eff8);
    return (classes[(byte & 0xff) * 2 + 1] & 0x80) != 0;
}

// 10054E6B. An invalid lead-byte sequence can leave the output word unchanged.
int __cdecl crt_mbtowc_unlocked_10054e6b(wchar_t* output, const char* input, std::uint32_t count) {
    if (!input || !count) return 0;
    const auto byte = *reinterpret_cast<const volatile BYTE*>(input);
    if (!byte) {
        if (output) *output = 0;
        return 0;
    }
    if (!crt_ctype_locale_10083464) {
        if (output) *output = byte;
        return 1;
    }

    constexpr DWORD flags = MB_PRECOMPOSED | MB_ERR_INVALID_CHARS;
    if (is_scan_lead_byte(byte)) {
        auto width = crt_character_width_1007f204;
        if (width > 1) {
            if (static_cast<std::int32_t>(count) < width) {
                *crt_errno_1004ccf7() = 42;
                return -1;
            }
            const auto converted = MultiByteToWideChar(crt_locale_page_10083474, flags, input, width,
                                                        output, output ? 1 : 0);
            width = crt_character_width_1007f204;
            if (converted) return width;
        }
        if (static_cast<std::uint32_t>(width) <= count &&
            *reinterpret_cast<const volatile BYTE*>(input + 1) != 0) return width;
    } else if (MultiByteToWideChar(crt_locale_page_10083474, flags, input, 1, output, output ? 1 : 0)) {
        return 1;
    }
    *crt_errno_1004ccf7() = 42;
    return -1;
}

// 10054E0E enters the locale reader gate even in the C locale.
int __cdecl crt_mbtowc_10054e0e(wchar_t* output, const char* input, std::uint32_t count) {
    InterlockedIncrement(&crt_locale_readers_10084a70);
    const bool locked = crt_locale_writers_10084a6c != 0;
    if (locked) {
        InterlockedDecrement(&crt_locale_readers_10084a70);
        crt_lock_1004cefe(19);
    }
    const auto result = crt_mbtowc_unlocked_10054e6b(output, input, count);
    if (locked) crt_unlock_1004cf5f(19);
    else InterlockedDecrement(&crt_locale_readers_10084a70);
    return result;
}

struct SierraScanImage {
    static std::uint8_t decimal_point() {
        return *reinterpret_cast<const volatile std::uint8_t*>(&crt_decimal_point_1007f208);
    }
    static std::uint32_t classify(std::uint32_t byte, std::uint32_t mask) {
        const auto index = static_cast<std::int32_t>(byte);
        if (crt_character_width_1007f204 > 1) return crt_classify_1004dbd7(index, mask);
        return *reinterpret_cast<const volatile BYTE*>(crt_character_classes_1007eff8 + index) & mask;
    }
    static bool is_space(std::uint32_t byte) { return classify(byte, 8) != 0; }
    static bool is_lead_byte(std::uint32_t byte) { return is_scan_lead_byte(byte); }
    // 10052036 decrements first. The string branch of 1005208B returns EOF unchanged.
    static std::uint32_t get(ScanStringStream* stream) {
        stream->count = static_cast<int>(static_cast<unsigned>(stream->count) - 1u);
        if (stream->count < 0) return UINT32_MAX;
        const auto byte = *reinterpret_cast<const volatile BYTE*>(stream->cursor);
        ++stream->cursor;
        return byte;
    }
    // 10052050 and the string branch of 10054F5F never write to the input.
    static void unget(std::uint32_t byte, ScanStringStream* stream) {
        if (byte == UINT32_MAX) return;
        auto* cursor = stream->cursor;
        if (cursor != stream->base) --cursor;
        else if (stream->count != 0) return;
        if (*reinterpret_cast<const volatile BYTE*>(cursor) != static_cast<BYTE>(byte)) return;
        stream->cursor = cursor;
        stream->count = static_cast<int>(static_cast<unsigned>(stream->count) + 1u);
        stream->flags = (stream->flags & ~0x10) | 1;
    }
    static std::uint32_t skip_space(std::uint32_t* count, ScanStringStream* stream) {
        std::uint32_t byte;
        do {
            ++*count;
            byte = get(stream);
        } while (classify(byte, 8));
        return byte;
    }
    static const char* character_set() { return crt_scan_character_set_1007faf8; }
    static const char* space_set() { return crt_scan_space_set_1007faf0; }
    static void clear_bitmap(std::uint8_t (&map)[32]) { std::memset(map, 0, sizeof map); }
    static void to_wide(wchar_t* output, const char* input) {
        crt_mbtowc_10054e0e(output, input, crt_character_width_1007f204);
    }
    static void assign_float(int wide, void* output, const char* text) {
        using Assign = void* (__cdecl*)(int, void*, const char*);
        reinterpret_cast<Assign>(crt_float_entries_1007f210[2])(wide, output, text);
    }
    static std::uint32_t hex_digit(std::uint32_t byte) {
        return classify(byte, 4) ? byte : (byte & ~0x20u) - 7;
    }
    static std::uint64_t shift_left(std::uint64_t value, std::uint8_t bits) { return value << bits; }
    static std::uint64_t multiply_by_ten(std::uint64_t value) { return value * 10u; }
};

int __cdecl crt_scan_stream_100515da(ScanStringStream* stream, const char* format, void* const* arguments) {
    return nr::crt_detail::scan_stream<SierraScanImage>(stream, format, arguments);
}

} // namespace

// 1004B31F. The native string stream initializes four of its eight fields.
int __cdecl crt_scan_text_1004b31f(const char* text, const char* format, ...) {
    ScanStringStream stream;
    stream.flags = 0x49;
    stream.base = text;
    stream.cursor = text;
    stream.count = static_cast<int>(crt_strlen_1004c610(text));
    std::va_list arguments;
    va_start(arguments, format);
    const auto result = crt_scan_stream_100515da(&stream, format, reinterpret_cast<void* const*>(arguments));
    va_end(arguments);
    return result;
}

void __cdecl initialize_framework_thread_slot_1005f499();
void __cdecl initialize_framework_module_cell_1005f69a();
void __cdecl initialize_framework_tls_100488ec();
void __cdecl register_framework_window_state_1005ec63();
void __cdecl register_ctl3d_thread_cleanup_1005fb61();
void __cdecl register_ctl3d_process_cleanup_1005fb82();
void __cdecl initialize_framework_aux_data_1005fba3();
void __cdecl initialize_handle_pool_1005e474();
void __cdecl initialize_cstring_pool_1005bab4();
void __cdecl initialize_cstring_pool_1005bae3();
void __cdecl initialize_insert_after_top_1005891c();
void __cdecl initialize_insert_after_bottom_1005895a();
void __cdecl initialize_insert_after_topmost_10058998();
void __cdecl initialize_insert_after_notopmost_100589d6();
void __cdecl initialize_cstring_pool_1005bb15();
void __cdecl initialize_cstring_pool_1005bb47();
void __cdecl initialize_framework_pool_1005e7bc();
void __cdecl initialize_framework_pool_1005e7fc();
void __cdecl initialize_framework_pool_1005e842();
void __cdecl initialize_framework_pool_1005e90d();
void construct_framework_literal(char*&, const char*);
void destroy_framework_string_1005bd0c(char* const volatile&);
void __cdecl initialize_message_host_100278f0();
void __cdecl initialize_message_path_10027a50();
void __cdecl initialize_resource_exception_1005e647();
void __cdecl initialize_user_exception_1005e67f();
void __cdecl initialize_memory_exception_1005fa7a();
void __cdecl initialize_not_supported_exception_1005fab2();

volatile std::uint8_t shared_cleanup_guard_100836e8;
volatile std::uint8_t secondary_cleanup_guard_10084a74;
UINT drag_list_message_10082c4c;
std::uint32_t oem_multibyte_enabled_100832f4;
HGDIOBJ framework_gdi_object_100832f8;
std::uint8_t framework_gdi_exit_status_100832fc;
char* default_version_100807e0;
volatile std::uint8_t version_exit_guard_100807dc;
const char* layout_pattern_1007ddd8 = "CVCNCVCNCVCNCVCNNNNN";
std::uint32_t layout_pattern_length_10080cd8;

using sierra_detail::IntegerStorage;
IntegerStorage integer_zero_100811e8, integer_one_100811c8;
volatile std::uint8_t integer_guard_10081208;
CRITICAL_SECTION socket_stats_lock_100807f0;
volatile BYTE socket_stats_lock_guard_10080808;
static_assert(sizeof(CRITICAL_SECTION) == 0x18);

struct UpdateTransport;
UpdateTransport* __fastcall construct_update_transport_10033260(void*, void*, BYTE, BYTE, BYTE);
UpdateTransport* update_transport_100807d8;

using KeyString = SierraCountedString;
using KeyReader = sierra_detail::KeyReader<KeyString>;
static_assert(sizeof(KeyReader) == 0x18 && offsetof(KeyReader, valid) == 0x14);
KeyReader* __fastcall construct_key_reader_10046930(KeyReader*, void*, const void*, std::uint32_t, BYTE);
BYTE __fastcall read_key_integer_10046d70(KeyReader*, void*, IntegerStorage*);
IntegerStorage* __fastcall make_key_reduction_10043a70(
    const IntegerStorage*, void*, IntegerStorage*, std::int32_t*);

using sierra_detail::KeyDigest;
static_assert(offsetof(KeyDigest, bitCountLow) == 0x90);

struct StartupKeyState {
    KeyString seed, hashBuffer;
    KeyDigest hashState;
    KeyString auxiliary;
    std::byte beforeIntegers[0x10];
    IntegerStorage integers[6];
    std::int32_t reductionBits, modulusBytes;
    BYTE privateFieldsLoaded, loaded;
};
static_assert(sizeof(StartupKeyState) == 0x1a4 && offsetof(StartupKeyState, auxiliary) == 0xb8 &&
              offsetof(StartupKeyState, integers) == 0xd8 && offsetof(StartupKeyState, loaded) == 0x1a1);
StartupKeyState* __fastcall construct_key_base_10047f20(StartupKeyState*, void*);
BYTE __fastcall load_private_key_100454d0(StartupKeyState*, void*, const void*, std::uint32_t);
BYTE __fastcall load_public_key_10045640(StartupKeyState*, void*, const void*, std::uint32_t);
StartupKeyState* __fastcall construct_key_state_100453c0(
    StartupKeyState*, void*, const void*, std::uint32_t, bool);
StartupKeyState key_state_10080ce0;
volatile BYTE key_exit_guard_10080ea8;

namespace {
// The native callbacks at 10004D10 and 10048D5F both return immediately.
void __cdecl finish_shared_scope_10004d10() {}
void __cdecl finish_secondary_scope_10048d5f() {}

void* __fastcall delete_integer_100412a0(IntegerStorage*, void*, unsigned);
const sierra_detail::IntegerMethods integerMethods_1006b250{
    finish_shared_scope_10004d10, finish_shared_scope_10004d10, delete_integer_100412a0
};

void* __fastcall delete_integer_100412a0(IntegerStorage* storage, void*, unsigned flags) {
    sierra_detail::destroy_integer<crt_free_1004be04>(*storage, integerMethods_1006b250);
    if (flags & 1) crt_free_1004be04(storage);
    return storage;
}

void __cdecl initialize_integer_zero_10043490() {
    sierra_detail::construct_integer(integer_zero_100811e8, integerMethods_1006b250, 0);
    crt_atexit_10049414(sierra_detail::finish_integer<
        integer_zero_100811e8, integerMethods_1006b250, integer_guard_10081208, 1, crt_free_1004be04>);
}

void __cdecl initialize_integer_one_100434e0() {
    sierra_detail::construct_integer(integer_one_100811c8, integerMethods_1006b250, 1);
    crt_atexit_10049414(sierra_detail::finish_integer<
        integer_one_100811c8, integerMethods_1006b250, integer_guard_10081208, 2, crt_free_1004be04>);
}

void __cdecl release_socket_stats_lock_1001f070() {
    const BYTE flags = socket_stats_lock_guard_10080808;
    if (flags & 1) return;
    socket_stats_lock_guard_10080808 = flags | 1;
    DeleteCriticalSection(&socket_stats_lock_100807f0);
}

void __cdecl initialize_socket_stats_lock_1001f040() {
    InitializeCriticalSection(&socket_stats_lock_100807f0);
    crt_atexit_10049414(release_socket_stats_lock_1001f070);
}

// The native entries register even when the shared flag is already set.
template <std::uint32_t Entry>
void __cdecl initialize_shared_scope() {
    const auto flags = shared_cleanup_guard_100836e8;
    if ((flags & 1) == 0) shared_cleanup_guard_100836e8 = flags | 1;
    crt_atexit_10049414(finish_shared_scope_10004d10);
}

void __cdecl register_drag_list_message_10058906() {
    drag_list_message_10082c4c = RegisterWindowMessageA("commctrl_DragListMsg");
}

void __cdecl initialize_oem_code_page_1005fcdd() {
    CPINFO info;
    GetCPInfo(GetOEMCP(), &info);
    oem_multibyte_enabled_100832f4 = info.MaxCharSize > 1;
}

void __cdecl finish_framework_gdi_1005e3aa() {
    if (const auto object = framework_gdi_object_100832f8) {
        DeleteObject(object);
        framework_gdi_object_100832f8 = nullptr;
    }
}

void __cdecl register_gdi_cleanup_1005e3b5() {
    framework_gdi_exit_status_100832fc = static_cast<std::uint8_t>(crt_atexit_10049414(finish_framework_gdi_1005e3aa));
}

void __cdecl initialize_shared_cleanup_guards_10056a34() {
    if ((shared_cleanup_guard_100836e8 & 1) == 0) shared_cleanup_guard_100836e8 |= 1;
    crt_atexit_10049414(finish_shared_scope_10004d10);
    if ((secondary_cleanup_guard_10084a74 & 1) == 0) secondary_cleanup_guard_10084a74 |= 1;
    crt_atexit_10049414(finish_secondary_scope_10048d5f);
}

void __cdecl destroy_default_version_10017c90() {
    const auto flags = version_exit_guard_100807dc;
    if (flags & 1) return;
    version_exit_guard_100807dc = flags | 1;
    destroy_framework_string_1005bd0c(default_version_100807e0);
}

void __cdecl initialize_default_version_10017c60() {
    construct_framework_literal(default_version_100807e0, "0.0.0.0");
    crt_atexit_10049414(destroy_default_version_10017c90);
}

// 10017420 publishes the result after construction and does not register cleanup.
void __cdecl initialize_update_transport_10017420() {
    auto* const storage = framework_allocate_1005c1eb(0xd8);
    UpdateTransport* transport = nullptr;
    if (storage) {
        try {
            transport = construct_update_transport_10033260(storage, nullptr, 1, 1, 0);
        } catch (...) {
            crt_free_1004be04(storage);
            throw;
        }
    }
    update_transport_100807d8 = transport;
}

// SierraPt 1007DAA0 and SierraUp 004C3F30 contain the same 817 bytes.
alignas(4) char key_data_1007daa0[] =
#include "sierraup-startup-key.inc"
    ;
static_assert(sizeof(key_data_1007daa0) == 0x331);

// SierraPt 10041540 imports the magnitude and clears the sign.
void import_key_integer(IntegerStorage& value, const KeyString& bytes) {
    sierra_detail::import_integer_bytes<framework_allocate_1005c1eb, crt_free_1004be04>(
        value, bytes.bytes, bytes.length);
}

[[noreturn]] void throw_key_division_by_zero(const IntegerStorage& modulus) {
    struct Detail {
        KeyString value;
        ~Detail() { reset_counted_string_10017be0(value); }
    } detail{{static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&modulus)), nullptr, 0, 0}};
    constexpr char message[] = "div: Divide by zero"; // 1007E1DC
    grow_counted_string_10017af0(detail.value, sizeof(message) - 1);
    std::memcpy(detail.value.bytes, message, sizeof(message));
    detail.value.length = sizeof(message) - 1;
    throw_key_arithmetic_exception_10042810(detail.value);
}

BYTE load_key(StartupKeyState& state, const void* data, std::uint32_t size, bool privateFields) {
    state.privateFieldsLoaded = 0;
    state.loaded = 0;
    struct Reader {
        KeyReader value;
        Reader(const void* data, std::uint32_t size) {
            construct_key_reader_10046930(&value, nullptr, data, size, 1);
        }
        ~Reader() { reset_counted_string_10017be0(value.input); }
    } input(data, size);
    const unsigned fields = privateFields ? 5 : 4;
    for (unsigned i = 0; i < fields; ++i) {
        if (!read_key_integer_10046d70(&input.value, nullptr, &state.integers[i])) return 0;
    }

    state.modulusBytes = sierra_detail::integer_bit_length(state.integers[0]) / 8;
    {
        struct Reduction {
            IntegerStorage value;
            explicit Reduction(StartupKeyState& state) {
                make_key_reduction_10043a70(&state.integers[0], nullptr, &value, &state.reductionBits);
            }
            ~Reduction() {
                sierra_detail::destroy_integer<crt_free_1004be04>(value, integerMethods_1006b250);
            }
        } reduction(state);
        // 100412C0 copies capacity, used words and sign.
        sierra_detail::copy_integer<framework_allocate_1005c1eb, crt_free_1004be04>(
            state.integers[5], reduction.value);
    }
    if (privateFields) state.privateFieldsLoaded = 1;
    state.loaded = 1;
    return 1;
}

// 10035980 releases the base strings in reverse order.
void destroy_key_base_10035980(StartupKeyState& state) {
    reset_counted_string_10017be0(state.auxiliary);
    reset_counted_string_10017be0(state.hashBuffer);
    reset_counted_string_10017be0(state.seed);
}

// 10035C70 drops the six integers before the base.
void destroy_key_state_10035c70(StartupKeyState& state) {
    for (unsigned i = 6; i; --i)
        sierra_detail::destroy_integer<crt_free_1004be04>(state.integers[i - 1], integerMethods_1006b250);
    destroy_key_base_10035980(state);
}

// 10037090 calls 10035C70 only once.
void __cdecl finish_key_state_10037090() {
    const BYTE flags = key_exit_guard_10080ea8;
    if (flags & 1) return;
    key_exit_guard_10080ea8 = flags | 1;
    destroy_key_state_10035c70(key_state_10080ce0);
}

// 10037050 constructs the key state before registering its exit callback.
void __cdecl initialize_key_state_10037050() {
    construct_key_state_100453c0(&key_state_10080ce0, nullptr, key_data_1007daa0, sizeof(key_data_1007daa0), false);
    crt_atexit_10049414(finish_key_state_10037090);
}

// 100397F0 reads the current pattern pointer.
void __cdecl initialize_pattern_length_100397f0() {
    layout_pattern_length_10080cd8 = static_cast<std::uint32_t>(std::strlen(layout_pattern_1007ddd8));
}
}

// 10043A70 publishes the bit count before copy-constructing the caller's result.
IntegerStorage* __fastcall make_key_reduction_10043a70(
    const IntegerStorage* modulus, void*, IntegerStorage* result, std::int32_t* reductionBits) {
    return sierra_detail::StartupReduction<framework_allocate_1005c1eb, crt_free_1004be04,
        integerMethods_1006b250, throw_key_division_by_zero>::construct(*modulus, *result, *reductionBits);
}

// 10046930 owns the input and consumes an optional sequence prefix.
KeyReader* __fastcall construct_key_reader_10046930(
    KeyReader* reader, void*, const void* data, std::uint32_t size, BYTE sequence) {
    auto& input = reader->input;
    input = {sequence, nullptr, 0, 0};
    if (size > 0xfffffffdu) throw_transport_string_length_10056720();
    if (size) {
        grow_counted_string_10017af0(input, size);
        std::memcpy(input.bytes, data, size);
        input.length = size;
        input.bytes[size] = '\0';
    }
    reader->cursor = 0;
    reader->valid = 1;
    try {
        if (sequence && sierra_detail::key_byte<grow_counted_string_10017af0>(*reader, true) == 0x30)
            sierra_detail::skip_key_sequence_length<grow_counted_string_10017af0>(*reader);
    } catch (...) {
        reset_counted_string_10017be0(input);
        throw;
    }
    return reader;
}

// 10046D70 reads one INTEGER with the same rules as SierraUp 0048A130.
BYTE __fastcall read_key_integer_10046d70(KeyReader* reader, void*, IntegerStorage* value) {
    return sierra_detail::read_key_integer<
        grow_counted_string_10017af0, reset_counted_string_10017be0, import_key_integer>(*reader, *value);
}

BYTE __fastcall load_private_key_100454d0(StartupKeyState* state, void*, const void* data, std::uint32_t size) {
    return load_key(*state, data, size, true);
}

BYTE __fastcall load_public_key_10045640(StartupKeyState* state, void*, const void* data, std::uint32_t size) {
    return load_key(*state, data, size, false);
}

namespace {

struct KeyTextOwner {
    KeyString value{};
    ~KeyTextOwner() { reset_counted_string_10017be0(value); }
};

bool key_text_is_shared(const KeyString& text) {
    return text.bytes && reinterpret_cast<const BYTE*>(text.bytes)[-1] != 0;
}

// 100179D0 can keep a private buffer even when shrinking it to zero.
bool reserve_key_text(KeyString& text, std::uint32_t length, bool replace) {
    if (length > 0xfffffffdu) throw_transport_string_length_10056720();
    if (replace) text.length = 0;
    else if (length < text.length) text.length = length;
    const auto shared = key_text_is_shared(text);
    if (!length) {
        if (replace || shared) reset_counted_string_10017be0(text);
        else if (text.bytes) text.bytes[0] = 0;
        return false;
    }
    if (shared || text.capacity < length || (replace && text.capacity > 0x1fu)) {
        if (replace && !shared) reset_counted_string_10017be0(text);
        grow_counted_string_10017af0(text, length);
    }
    return true;
}

void assign_key_text(KeyString& text, const void* bytes, std::uint32_t length) {
    if (!reserve_key_text(text, length, true)) return;
    std::memcpy(text.bytes, bytes, length);
    text.length = length;
    text.bytes[length] = 0;
}

void drain_key_hash_buffer(KeyString& buffer) {
    if (!buffer.length) return;
    if (key_text_is_shared(buffer)) reserve_key_text(buffer, buffer.length, false);
    reserve_key_text(buffer, 0, false);
}

void append_key_hash_bytes(KeyString& buffer, const char* bytes, std::uint32_t count) {
    if (0xffffffffu - buffer.length <= count) throw_transport_string_length_10056720();
    if (!count) return;
    const auto previous = buffer.length;
    const auto length = previous + count;
    reserve_key_text(buffer, length, false);
    std::memcpy(buffer.bytes + previous, bytes, count);
    buffer.length = length;
    buffer.bytes[length] = 0;
}

// 100472D0 and 100475D0: send whole blocks through the owned byte buffer.
void feed_key_digest(StartupKeyState& state, const KeyString& input) {
    auto& digest = state.hashState;
    auto& buffer = state.hashBuffer;
    const auto oldLow = digest.bitCountLow;
    const auto bits = input.length * 8u;
    digest.bitCountLow = oldLow + bits;
    digest.bitCountHigh += (bits & 0x80000000u ? 0xffffffffu : 0u) + (digest.bitCountLow < oldLow);

    const auto mixBuffer = [&] {
        std::memcpy(digest.message, buffer.bytes, sizeof(digest.message));
        drain_key_hash_buffer(buffer);
        digest.mix();
    };
    auto* bytes = input.bytes;
    auto count = input.length;
    const auto used = (oldLow >> 3) & 63u;
    if (used) {
        const auto filled = used + count;
        if (static_cast<std::int32_t>(filled) < 64) {
            append_key_hash_bytes(buffer, bytes, count);
            return;
        }
        const auto first = 64u - used;
        append_key_hash_bytes(buffer, bytes, first);
        mixBuffer();
        bytes += first;
        count = filled - 64;
    }
    while (static_cast<std::int32_t>(count) >= 64) {
        append_key_hash_bytes(buffer, bytes, 64);
        mixBuffer();
        bytes += 64;
        count -= 64;
    }
    append_key_hash_bytes(buffer, bytes, count);
}

// 10046EA0 / 10046FD0: the second block leaves the last eight scratch bytes alone.
void finish_key_digest(StartupKeyState& state, KeyString& output) {
    auto& buffer = state.hashBuffer;
    auto& digest = state.hashState;
    KeyTextOwner remainder{{buffer.allocator, nullptr, 0, 0}};
    assign_key_text(remainder.value, buffer.bytes, buffer.length);
    drain_key_hash_buffer(buffer);

    auto used = remainder.value.length;
    if (used) std::memcpy(digest.tail, remainder.value.bytes, used);
    digest.tail[used++] = 0x80;
    if (used > 56) {
        std::memset(digest.tail + used, 0, 64 - used);
        std::memcpy(digest.message, digest.tail, 64);
        digest.mix();
        used = 0;
    }
    std::memset(digest.tail + used, 0, 56 - used);
    std::memcpy(digest.message, digest.tail, 56);
    digest.message[14] = digest.bitCountLow;
    digest.message[15] = digest.bitCountHigh;
    digest.mix();

    KeyTextOwner encoded;
    assign_key_text(encoded.value, digest.chain, sizeof(digest.chain));
    digest.reset();
    output.allocator = encoded.value.allocator;
    assign_key_text(output, encoded.value.bytes, encoded.value.length);
}

} // namespace

// 10047FE0 reuses any existing seed before mixing the new counted sample.
void __fastcall set_key_seed_10047fe0(StartupKeyState* state, void*, const KeyString* sample) {
    if (state->seed.length) feed_key_digest(*state, state->seed);
    feed_key_digest(*state, *sample);
    KeyTextOwner output;
    finish_key_digest(*state, output.value);
    assign_key_text(state->seed, output.value.bytes, output.value.length);
}

// 10047F20 clears the three strings but keeps the digest scratch bytes.
StartupKeyState* __fastcall construct_key_base_10047f20(StartupKeyState* state, void*) {
    state->seed = {};
    state->hashBuffer = {};
    state->hashState.reset();
    state->auxiliary = {};
    try {
        struct Seed {
            KeyString value;
            Seed() { collect_key_seed_100483a0(&value); }
            ~Seed() { reset_counted_string_10017be0(value); }
        } sample;
        set_key_seed_10047fe0(state, nullptr, &sample.value);
    } catch (...) {
        destroy_key_base_10035980(*state);
        throw;
    }
    return state;
}

// 100453C0 leaves the load result in the receiver, not the return value.
StartupKeyState* __fastcall construct_key_state_100453c0(
    StartupKeyState* state, void*, const void* data, std::uint32_t size, bool privateFields) {
    construct_key_base_10047f20(state, nullptr);
    for (auto& value : state->integers)
        sierra_detail::construct_integer(value, integerMethods_1006b250, 0);
    try {
        if (privateFields) load_private_key_100454d0(state, nullptr, data, size);
        else load_public_key_10045640(state, nullptr, data, size);
    } catch (...) {
        destroy_key_state_10035c70(*state);
        throw;
    }
    return state;
}

// The exact 100 writable slots at 1007A000, in native order.
#define SIERRAPT_CPP_ROWS(NULL_SLOT, KNOWN, SHARED, TEXT) \
    NULL_SLOT() \
    KNOWN(initialize_handle_pool_1005e474) \
    KNOWN(initialize_cstring_pool_1005bab4) \
    KNOWN(initialize_cstring_pool_1005bae3) \
    KNOWN(initialize_cstring_pool_1005bb15) \
    KNOWN(initialize_cstring_pool_1005bb47) \
    KNOWN(initialize_framework_pool_1005e7bc) \
    KNOWN(initialize_framework_pool_1005e7fc) \
    KNOWN(initialize_framework_pool_1005e842) \
    KNOWN(initialize_framework_pool_1005e90d) \
    KNOWN(initialize_framework_thread_slot_1005f499) \
    KNOWN(initialize_framework_module_cell_1005f69a) \
    KNOWN(initialize_framework_tls_100488ec) \
    KNOWN(register_framework_window_state_1005ec63) \
    KNOWN(register_ctl3d_thread_cleanup_1005fb61) \
    KNOWN(register_ctl3d_process_cleanup_1005fb82) \
    SHARED(100013c0) \
    SHARED(10001740) \
    TEXT(10001770, 100017a0, display_name_10080270, "%DISPLAY_NAME%") \
    TEXT(100017b0, 100017e0, host_name_1008026c, "%HOST_NAME%") \
    TEXT(100017f0, 10001820, patch_name_10080268, "%PATCH_NAME%") \
    TEXT(10001830, 10001860, host_text_10080264, "%HOST_TEXT%") \
    TEXT(10001870, 100018a0, patch_size_10080260, "%PATCH_SIZE%") \
    TEXT(100018b0, 100018e0, patch_size_units_1008025c, "%PATCH_SIZE_UNITS%") \
    TEXT(100018f0, 10001920, tcp_port_10080258, "%TCP_PORT%") \
    TEXT(10001930, 10001960, current_version_10080254, "%CUR_VERSION%") \
    TEXT(10001970, 100019a0, new_version_10080250, "%NEW_VERSION%") \
    TEXT(100019b0, 100019e0, patch_settings_1008024c, "PatchSettings.cfg") \
    TEXT(100019f0, 10001a20, patch_list_10080248, "PatchList") \
    TEXT(10001a30, 10001a60, default_host_10080244, "DefaultHost") \
    TEXT(10001a70, 10001aa0, monitored_10080240, "Monitored") \
    TEXT(10001ab0, 10001ae0, last_version_1008023c, "LastVersion") \
    TEXT(10001af0, 10001b20, ftp_patch_into_10080238, "FtpPatchInto") \
    KNOWN(initialize_patch_description_default_10001b30) \
    SHARED(10003290) \
    SHARED(10004e70) \
    SHARED(10005480) \
    SHARED(10006ec0) \
    SHARED(10007240) \
    SHARED(10007460) \
    SHARED(10008dc0) \
    TEXT(10008df0, 10008e20, hours_10080690, "%HOURS%") \
    TEXT(10008e30, 10008e60, minutes_1008068c, "%MINUTES%") \
    TEXT(10008e70, 10008ea0, seconds_10080688, "%SECONDS%") \
    TEXT(10008eb0, 10008ee0, percent_done_10080684, "%PERCENT_DONE%") \
    TEXT(10008ef0, 10008f20, received_10080680, "%RECEIVED%") \
    TEXT(10008f30, 10008f60, total_size_1008067c, "%TOTAL_SIZE%") \
    SHARED(1000c040) \
    SHARED(1000d2c0) \
    SHARED(1000d4e0) \
    SHARED(1000ed20) \
    SHARED(1000f560) \
    SHARED(1000fe00) \
    SHARED(10010270) \
    SHARED(100115f0) \
    SHARED(10013ef0) \
    SHARED(10014cb0) \
    SHARED(10015a10) \
    SHARED(10016610) \
    SHARED(100173f0) \
    KNOWN(initialize_update_transport_10017420) \
    KNOWN(initialize_updater_app_100174a0) \
    SHARED(100175c0) \
    SHARED(100175f0) \
    SHARED(100179a0) \
    SHARED(10017c30) \
    KNOWN(initialize_default_version_10017c60) \
    SHARED(10017e80) \
    SHARED(100187f0) \
    SHARED(1001cf60) \
    KNOWN(initialize_socket_stats_lock_1001f040) \
    SHARED(10023730) \
    SHARED(10024840) \
    KNOWN(initialize_message_host_100278f0) \
    KNOWN(initialize_message_path_10027a50) \
    KNOWN(initialize_proxy_address_10029c00) \
    KNOWN(initialize_proxy_filename_10029ca0) \
    SHARED(1002f830) \
    SHARED(10033150) \
    SHARED(10033a10) \
    SHARED(100353e0) \
    KNOWN(initialize_key_state_10037050) \
    KNOWN(initialize_pattern_length_100397f0) \
    SHARED(10040f70) \
    KNOWN(initialize_integer_zero_10043490) \
    KNOWN(initialize_integer_one_100434e0) \
    SHARED(100487e0) \
    KNOWN(register_drag_list_message_10058906) \
    KNOWN(initialize_insert_after_top_1005891c) \
    KNOWN(initialize_insert_after_bottom_1005895a) \
    KNOWN(initialize_insert_after_topmost_10058998) \
    KNOWN(initialize_insert_after_notopmost_100589d6) \
    KNOWN(initialize_resource_exception_1005e647) \
    KNOWN(initialize_user_exception_1005e67f) \
    KNOWN(initialize_memory_exception_1005fa7a) \
    KNOWN(initialize_not_supported_exception_1005fab2) \
    KNOWN(initialize_framework_aux_data_1005fba3) \
    KNOWN(initialize_oem_code_page_1005fcdd) \
    KNOWN(register_gdi_cleanup_1005e3b5) \
    KNOWN(initialize_shared_cleanup_guards_10056a34)

#undef TEXT
#define NULL_SLOT()
#define KNOWN(provider)
#define SHARED(address)
#define TEXT(entry, cleanup, owner, text) \
    char* owner; \
    static void __cdecl release_text_##cleanup() { destroy_framework_string_1005bd0c(owner); } \
    static void __cdecl initialize_text_##entry() { \
        construct_framework_literal(owner, text); \
        crt_atexit_10049414(release_text_##cleanup); \
    }
SIERRAPT_CPP_ROWS(NULL_SLOT, KNOWN, SHARED, TEXT)
#undef NULL_SLOT
#undef KNOWN
#undef SHARED
#undef TEXT

#define NULL_SLOT() nullptr,
#define KNOWN(provider) provider,
#define SHARED(address) initialize_shared_scope<0x##address>,
#define TEXT(entry, cleanup, owner, text) initialize_text_##entry,
CrtCallback crt_cpp_initializers_1007a000[] = {SIERRAPT_CPP_ROWS(NULL_SLOT, KNOWN, SHARED, TEXT)};
#undef NULL_SLOT
#undef KNOWN
#undef SHARED
#undef TEXT
#undef SIERRAPT_CPP_ROWS

static_assert(sizeof crt_cpp_initializers_1007a000 / sizeof(CrtCallback) == 100);
}
