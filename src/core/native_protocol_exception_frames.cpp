#include "core/crt_error_text.h"
#include "core/crt_memory.h"
#include "core/game_server_view_selection.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_backend_two.h"
#include "menus/audio_object_allocate.h"
#include "menus/layout_button_shared.h"
#include "menus/view_object_initialize.h"
#include "network/protocol_buffer_reader.h"
#include <cstddef>
#include <intrin.h>
#include <windows.h>

using namespace nr2003::core;
using namespace nr2003::network;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::core {
namespace {
struct Vc6Displacement {
  std::int32_t member;
  std::int32_t virtualBasePointer;
  std::int32_t virtualBaseOffset;
};
constexpr Vc6Displacement primaryBase{0, -1, 0};

struct Vc6ExceptionType {
  const void *typeInfoTable;
  void *cachedName;
  char encodedName[sizeof(".?AVexception@@")];
};
struct Vc6BaseClass {
  const Vc6ExceptionType *type;
  std::uint32_t containedBases;
  Vc6Displacement displacement;
  std::uint32_t attributes;
};
struct Vc6Hierarchy {
  std::uint32_t signature;
  std::uint32_t attributes;
  std::uint32_t baseCount;
  const Vc6BaseClass *const *bases;
};
struct Vc6Locator {
  std::uint32_t signature;
  std::uint32_t offset;
  std::uint32_t constructorDisplacement;
  const Vc6ExceptionType *type;
  const Vc6Hierarchy *hierarchy;
};

// The private type_info destructor can free the cached name in this record.
Vc6ExceptionType exceptionType_00756e88{game_view_type_info_table_006ffaf0,
                                        nullptr, ".?AVexception@@"};
constexpr Vc6BaseClass exceptionBase_00701bc4{&exceptionType_00756e88, 0,
                                              primaryBase, 0};
constexpr const Vc6BaseClass *exceptionBases_007045d4[]{
    &exceptionBase_00701bc4};
constexpr Vc6Hierarchy exceptionHierarchy_007045e0{0, 0, 1,
                                                   exceptionBases_007045d4};
constexpr Vc6Locator exceptionLocator_007045f0{0, 0, 0, &exceptionType_00756e88,
                                               &exceptionHierarchy_007045e0};

struct NativeExceptionFields;
struct NativeExceptionMethods {
  NativeExceptionFields *(__fastcall *deletingDestructor)(
      NativeExceptionFields *, void *, std::uint32_t);
  const char *(__fastcall *what)(const NativeExceptionFields *, void *);
};
struct NativeExceptionTable {
  const Vc6Locator *locator;
  NativeExceptionMethods methods;
};
struct NativeExceptionFields {
  const NativeExceptionMethods *table;
  char *message;
  std::uint32_t ownsMessage;
};
NativeExceptionFields *__fastcall
delete_native_exception_006c8356(NativeExceptionFields *, void *,
                                 std::uint32_t);
const char *__fastcall
native_exception_what_006c842e(const NativeExceptionFields *, void *);

// Instances point to the methods at 006FFAF8, one word past the locator slot.
constexpr NativeExceptionTable exceptionTable_006ffaf4{
    &exceptionLocator_007045f0,
    {delete_native_exception_006c8356, native_exception_what_006c842e}};
constexpr char unknownException_006ffb00[]{"Unknown exception"};

static_assert(sizeof(Vc6ExceptionType) == 0x18 &&
              offsetof(Vc6ExceptionType, encodedName) == 8);
static_assert(sizeof(Vc6BaseClass) == 0x18);
static_assert(sizeof(Vc6Hierarchy) == 0x10);
static_assert(sizeof(Vc6Locator) == 0x14);
static_assert(sizeof(NativeExceptionTable) == 0x0c &&
              offsetof(NativeExceptionTable, methods) == 4);
static_assert(sizeof(NativeExceptionFields) == 0x0c);

// Main 006C8418 restores the base table before releasing an owned message.
__declspec(noinline) void
destroy_native_exception_006c8418(NativeExceptionFields *exception) {
  auto &fields = *static_cast<volatile NativeExceptionFields *>(exception);
  const auto ownsMessage = fields.ownsMessage;
  fields.table = &exceptionTable_006ffaf4.methods;
  if (ownsMessage != 0)
    delete_no_track_object_00401cf0(fields.message);
}

NativeExceptionFields *__fastcall
delete_native_exception_006c8356(NativeExceptionFields *exception, void *,
                                 std::uint32_t) {
  const auto *const flagHome =
      static_cast<const volatile std::uint8_t *>(_AddressOfReturnAddress()) +
      sizeof(void *);
  destroy_native_exception_006c8418(exception);
  if ((*flagHome & 1u) != 0)
    delete_no_track_object_00401cf0(exception);
  return exception;
}

const char *__fastcall
native_exception_what_006c842e(const NativeExceptionFields *exception, void *) {
  const auto *const message = exception->message;
  return message ? message : unknownException_006ffb00;
}

// The copy entry also serves the base catch record used by derived exceptions.
NativeExceptionFields *__fastcall
copy_native_exception_006c83af(NativeExceptionFields *exception, void *,
                               const NativeExceptionFields *source) {
  const auto &original =
      *static_cast<const volatile NativeExceptionFields *>(source);
  auto &fields = *static_cast<volatile NativeExceptionFields *>(exception);
  fields.table = &exceptionTable_006ffaf4.methods;
  const auto ownsMessage = original.ownsMessage;
  fields.ownsMessage = ownsMessage;
  if (ownsMessage == 0) {
    fields.message = original.message;
  } else {
    auto *const copy = static_cast<char *>(allocate_no_track_object_00401d10(
        crt_strlen_006cbb00(original.message) + 1));
    fields.message = copy;
    if (copy)
      crt_strcpy_006d3a20(copy, original.message);
  }
  return exception;
}

struct Vc6CatchableType {
  std::uint32_t properties;
  const Vc6ExceptionType *type;
  Vc6Displacement displacement;
  std::uint32_t objectSize;
  decltype(&copy_native_exception_006c83af) copy;
};
static_assert(sizeof(Vc6CatchableType) == 0x1c);
} // namespace

// Shared by the native catch tables, separate from the object locator graph.
extern "C" {
extern const Vc6CatchableType protocol_native_view_00705d1c{
    0, &exceptionType_00756e88, primaryBase, sizeof(NativeExceptionFields),
    copy_native_exception_006c83af};
}

extern "C" {
alignas(4) std::uint8_t protocol_native_view_00757aec[]{
    "Attempt to read past end of buffer."};
alignas(4) extern const char protocol_native_view_00700b08[]{"string too long"};
alignas(4) extern const
    char protocol_native_view_00700b3c[]{"invalid string position"};
extern const std::uint32_t protocol_native_view_00700b28 = 0xffffffffu;
}

// Main 006C8345 sets the empty base exception and returns its receiver.
void *__fastcall construct_native_exception_006c8345(void *storage, void *) {
  auto &exception = *static_cast<NativeExceptionFields *>(storage);
  exception.message = nullptr;
  exception.ownsMessage = 0;
  exception.table = &exceptionTable_006ffaf4.methods;
  return storage;
}

// Main 006C8372 reads the source again after the private allocation.
void *__fastcall copy_native_exception_message_006c8372(void *storage, void *,
                                                        const char **message) {
  auto &exception = *static_cast<NativeExceptionFields *>(storage);
  auto *const source = static_cast<const char *volatile *>(message);
  exception.table = &exceptionTable_006ffaf4.methods;
  auto *const copy = static_cast<char *>(
      allocate_no_track_object_00401d10(crt_strlen_006cbb00(*source) + 1));
  exception.message = copy;
  if (copy)
    crt_strcpy_006d3a20(copy, *source);
  exception.ownsMessage = 1;
  return storage;
}

// Main 006C843B raises the three-word VC6 exception record.
void __stdcall raise_native_cpp_exception_006c843b(void *exception,
                                                   const void *type) {
  const ULONG_PTR arguments[]{0x19930520,
                              reinterpret_cast<ULONG_PTR>(exception),
                              reinterpret_cast<ULONG_PTR>(type)};
  RaiseException(0xe06d7363, EXCEPTION_NONCONTINUABLE, 3, arguments);
}

namespace {
struct NativeStringStorage {
  std::uint8_t allocator;
  std::uint8_t pad[3];
  char *data;
  std::uint32_t length;
  std::uint32_t capacity;
};
static_assert(sizeof(NativeStringStorage) == 0x10);

struct NativeStringExceptionFields {
  NativeExceptionFields base;
  NativeStringStorage text;
};
static_assert(sizeof(NativeStringExceptionFields) == 0x1c);

struct NativeStringExceptionMethods {
  NativeStringExceptionFields *(__fastcall *deletingDestructor)(
      NativeStringExceptionFields *, void *, std::uint32_t);
  const char *(__fastcall *what)(const NativeStringExceptionFields *, void *);
  void(__fastcall *raise)(const NativeStringExceptionFields *, void *);
};

struct Vc6CatchableTypeArray2 {
  std::int32_t count;
  const Vc6CatchableType *types[2];
};
struct Vc6CatchableTypeArray3 {
  std::int32_t count;
  const Vc6CatchableType *types[3];
};
struct Vc6ThrowInfo {
  std::uint32_t attributes;
  void(__fastcall *unwind)(void *, void *);
  void *forwardCompat;
  const void *catchableTypeArray;
};

struct LogicErrorType {
  const void *typeInfoTable;
  void *cachedName;
  char encodedName[sizeof(".?AVlogic_error@std@@")];
};
struct LengthErrorType {
  const void *typeInfoTable;
  void *cachedName;
  char encodedName[sizeof(".?AVlength_error@std@@")];
};
struct OutOfRangeType {
  const void *typeInfoTable;
  void *cachedName;
  char encodedName[sizeof(".?AVout_of_range@std@@")];
};

LogicErrorType logicErrorType_00756f00{game_view_type_info_table_006ffaf0,
                                       nullptr, ".?AVlogic_error@std@@"};
LengthErrorType lengthErrorType_00756f20{game_view_type_info_table_006ffaf0,
                                         nullptr, ".?AVlength_error@std@@"};
OutOfRangeType outOfRangeType_00756f40{game_view_type_info_table_006ffaf0,
                                       nullptr, ".?AVout_of_range@std@@"};

extern const NativeStringExceptionMethods logicErrorTable_00700b1c;
extern const NativeStringExceptionMethods lengthErrorTable_00700afc;
extern const NativeStringExceptionMethods outOfRangeTable_00700b30;
extern const Vc6ThrowInfo logicErrorThrowInfo_00712cd0;
extern const Vc6ThrowInfo lengthErrorThrowInfo_00712c60;
extern const Vc6ThrowInfo outOfRangeThrowInfo_00712d88;

// Main 006D9DCE: returns string data or empty narrow string.
const char *__fastcall
native_string_exception_what_006d9dce(const NativeStringExceptionFields *self,
                                      void *) {
  return self->text.data ? self->text.data : "";
}

// Main 006D9DF8 / 006D9EAE / 006D9F96: releases embedded string then base exception.
void __fastcall destroy_native_string_exception_006d9df8(void *raw, void *) {
  auto *self = static_cast<NativeStringExceptionFields *>(raw);
  self->base.table =
      reinterpret_cast<const NativeExceptionMethods *>(&logicErrorTable_00700b1c);
  reset_native_string_0062e250(&self->text, nullptr, 1);
  destroy_native_exception_006c8418(&self->base);
}

NativeStringExceptionFields *__fastcall
delete_logic_error_006d9e35(NativeStringExceptionFields *self, void *,
                            std::uint32_t flags) {
  destroy_native_string_exception_006d9df8(self, nullptr);
  if ((flags & 1u) != 0)
    delete_no_track_object_00401cf0(self);
  return self;
}

NativeStringExceptionFields *__fastcall
delete_length_error_006d9f08(NativeStringExceptionFields *self, void *,
                             std::uint32_t flags) {
  destroy_native_string_exception_006d9df8(self, nullptr);
  if ((flags & 1u) != 0)
    delete_no_track_object_00401cf0(self);
  return self;
}

NativeStringExceptionFields *__fastcall
delete_out_of_range_006d9ff0(NativeStringExceptionFields *self, void *,
                             std::uint32_t flags) {
  destroy_native_string_exception_006d9df8(self, nullptr);
  if ((flags & 1u) != 0)
    delete_no_track_object_00401cf0(self);
  return self;
}

// Main 006D9E51: copy constructor for std::logic_error.
NativeExceptionFields *__fastcall
copy_logic_error_006d9e51(NativeExceptionFields *raw, void *,
                          const NativeExceptionFields *rawSource) {
  auto *self = reinterpret_cast<NativeStringExceptionFields *>(raw);
  const auto *source =
      reinterpret_cast<const NativeStringExceptionFields *>(rawSource);
  copy_native_exception_006c83af(&self->base, nullptr, &source->base);
  self->text.allocator = source->text.allocator;
  reset_native_string_0062e250(&self->text, nullptr, 0);
  assign_native_substring_0062e040(&self->text, nullptr, &source->text, 0,
                                   protocol_native_view_00700b28);
  self->base.table =
      reinterpret_cast<const NativeExceptionMethods *>(&logicErrorTable_00700b1c);
  return &self->base;
}

// Main 006D9F24: copy constructor for std::length_error.
NativeExceptionFields *__fastcall
copy_length_error_006d9f24(NativeExceptionFields *raw, void *,
                           const NativeExceptionFields *rawSource) {
  copy_logic_error_006d9e51(raw, nullptr, rawSource);
  raw->table = reinterpret_cast<const NativeExceptionMethods *>(
      &lengthErrorTable_00700afc);
  return raw;
}

// Main 006DA00C: copy constructor for std::out_of_range.
NativeExceptionFields *__fastcall
copy_out_of_range_006da00c(NativeExceptionFields *raw, void *,
                           const NativeExceptionFields *rawSource) {
  copy_logic_error_006d9e51(raw, nullptr, rawSource);
  raw->table = reinterpret_cast<const NativeExceptionMethods *>(
      &outOfRangeTable_00700b30);
  return raw;
}

void __fastcall raise_logic_error_006d9ddb(const NativeStringExceptionFields *self,
                                           void *) {
  NativeStringExceptionFields copy{};
  copy_logic_error_006d9e51(&copy.base, nullptr, &self->base);
  raise_native_cpp_exception_006c843b(&copy, &logicErrorThrowInfo_00712cd0);
}

void __fastcall
raise_length_error_006d9eeb(const NativeStringExceptionFields *self, void *) {
  NativeStringExceptionFields copy{};
  copy_length_error_006d9f24(&copy.base, nullptr, &self->base);
  raise_native_cpp_exception_006c843b(&copy, &lengthErrorThrowInfo_00712c60);
}

void __fastcall
raise_out_of_range_006d9fd3(const NativeStringExceptionFields *self, void *) {
  NativeStringExceptionFields copy{};
  copy_out_of_range_006da00c(&copy.base, nullptr, &self->base);
  raise_native_cpp_exception_006c843b(&copy, &outOfRangeThrowInfo_00712d88);
}

constexpr NativeStringExceptionMethods logicErrorTable_00700b1c{
    delete_logic_error_006d9e35, native_string_exception_what_006d9dce,
    raise_logic_error_006d9ddb};
constexpr NativeStringExceptionMethods lengthErrorTable_00700afc{
    delete_length_error_006d9f08, native_string_exception_what_006d9dce,
    raise_length_error_006d9eeb};
constexpr NativeStringExceptionMethods outOfRangeTable_00700b30{
    delete_out_of_range_006d9ff0, native_string_exception_what_006d9dce,
    raise_out_of_range_006d9fd3};

const Vc6CatchableType logicErrorCatchable{
    0, reinterpret_cast<const Vc6ExceptionType *>(&logicErrorType_00756f00),
    primaryBase, sizeof(NativeStringExceptionFields), copy_logic_error_006d9e51};
const Vc6CatchableType lengthErrorCatchable{
    0, reinterpret_cast<const Vc6ExceptionType *>(&lengthErrorType_00756f20),
    primaryBase, sizeof(NativeStringExceptionFields),
    copy_length_error_006d9f24};
const Vc6CatchableType outOfRangeCatchable{
    0, reinterpret_cast<const Vc6ExceptionType *>(&outOfRangeType_00756f40),
    primaryBase, sizeof(NativeStringExceptionFields),
    copy_out_of_range_006da00c};

constexpr Vc6CatchableTypeArray2 logicErrorCatchableArray{
    2, {&logicErrorCatchable, &protocol_native_view_00705d1c}};
constexpr Vc6CatchableTypeArray3 lengthErrorCatchableArray{
    3,
    {&lengthErrorCatchable, &logicErrorCatchable,
     &protocol_native_view_00705d1c}};
constexpr Vc6CatchableTypeArray3 outOfRangeCatchableArray{
    3,
    {&outOfRangeCatchable, &logicErrorCatchable,
     &protocol_native_view_00705d1c}};

constexpr Vc6ThrowInfo logicErrorThrowInfo_00712cd0{
    0, destroy_native_string_exception_006d9df8, nullptr,
    &logicErrorCatchableArray};
constexpr Vc6ThrowInfo lengthErrorThrowInfo_00712c60{
    0, destroy_native_string_exception_006d9df8, nullptr,
    &lengthErrorCatchableArray};
constexpr Vc6ThrowInfo outOfRangeThrowInfo_00712d88{
    0, destroy_native_string_exception_006d9df8, nullptr,
    &outOfRangeCatchableArray};
} // namespace

// Main 006D9D10, 89 bytes: throws std::length_error("string too long").
void __cdecl throw_native_string_length_006d9d10() {
  NativeStringStorage message{};
  reset_native_string_0062e250(&message, nullptr, 0);
  assign_native_text_00630d80(&message, nullptr, protocol_native_view_00700b08,
                              crt_strlen_006cbb00(protocol_native_view_00700b08));
  NativeStringExceptionFields exception{};
  construct_native_string_exception_006d9d6a(&exception, nullptr, &message);
  reset_native_string_0062e250(&message, nullptr, 1);
  exception.base.table = reinterpret_cast<const NativeExceptionMethods *>(
      &lengthErrorTable_00700afc);
  raise_native_cpp_exception_006c843b(&exception,
                                      &lengthErrorThrowInfo_00712c60);
}

// Main 006D9F3C, 89 bytes: throws std::out_of_range("invalid string position").
void __cdecl throw_native_string_position_006d9f3c() {
  NativeStringStorage message{};
  reset_native_string_0062e250(&message, nullptr, 0);
  assign_native_text_00630d80(&message, nullptr, protocol_native_view_00700b3c,
                              crt_strlen_006cbb00(protocol_native_view_00700b3c));
  NativeStringExceptionFields exception{};
  construct_native_string_exception_006d9d6a(&exception, nullptr, &message);
  reset_native_string_0062e250(&message, nullptr, 1);
  exception.base.table = reinterpret_cast<const NativeExceptionMethods *>(
      &outOfRangeTable_00700b30);
  raise_native_cpp_exception_006c843b(&exception,
                                      &outOfRangeThrowInfo_00712d88);
}

// Main 006D9D6A, 100 bytes: constructs std::logic_error from a native string.
void *__fastcall construct_native_string_exception_006d9d6a(void *storage,
                                                            void *,
                                                            const void *source) {
  auto *self = static_cast<NativeStringExceptionFields *>(storage);
  const char *empty = reinterpret_cast<const char *>(layout_default_selection_008ce020);
  copy_native_exception_message_006c8372(&self->base, nullptr, &empty);
  self->text.allocator = *static_cast<const std::uint8_t *>(source);
  reset_native_string_0062e250(&self->text, nullptr, 0);
  assign_native_substring_0062e040(&self->text, nullptr, source, 0,
                                   protocol_native_view_00700b28);
  self->base.table = reinterpret_cast<const NativeExceptionMethods *>(
      &logicErrorTable_00700b1c);
  return self;
}
// Main 006DAD1C, 31 bytes; retain published native homes.
__declspec(naked) void __cdecl native_cpp_exception_prolog_006dad1c() {
  __asm {
    loc_006dad1c:
        push -01h
    loc_006dad1e:
        push eax
    loc_006dad1f:
        mov eax, dword ptr fs:[00h]
    loc_006dad25:
        push eax
    loc_006dad26:
        mov eax, dword ptr [esp + 0ch]
    loc_006dad2a:
        mov dword ptr fs:[00h], esp
    loc_006dad31:
        mov dword ptr [esp + 0ch], ebp
    loc_006dad35:
        lea ebp, [esp + 0ch]
    loc_006dad39:
        push eax
    loc_006dad3a:
        ret
  }
}
} // namespace nr2003::core
#pragma runtime_checks("", restore)
