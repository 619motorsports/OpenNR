#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "network/protocol_buffer_reader.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "menus/audio_backend_two.h"
#include "menus/layout_button_shared.h"
#include "menus/view_object_initialize.h"
#include "core/crt_memory.h"
#include "core/crt_error_text.h"
#include <windows.h>
#include <intrin.h>

using namespace nr2003::core;
using namespace nr2003::network;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::network {
// Main 006514B0, 26 bytes. Capture length before data, as the native frame does.
__declspec(noinline) void* __fastcall construct_protocol_reader_006514b0(
    void* object,void*,const void*,std::uint32_t) {
    auto* home=reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    const auto length=home[1];
    const auto data=home[0];
    reset_protocol_reader_006514d0(object,nullptr,reinterpret_cast<void*>(data),length);
    return object;
}

// Main 006514D0, 30 bytes. The full result clears only the data pointer's low byte.
__declspec(noinline) std::uint32_t __fastcall reset_protocol_reader_006514d0(
    void* object,void*,const void*,std::uint32_t) {
    auto* home=reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    const auto data=home[0];
    const auto length=home[1];
    const auto base=reinterpret_cast<std::uintptr_t>(object);
    *reinterpret_cast<volatile std::uint32_t*>(base+4)=data;
    *reinterpret_cast<volatile std::uint32_t*>(base+8)=length;
    *reinterpret_cast<volatile std::uint8_t*>(base+12)=0;
    *reinterpret_cast<volatile std::uint8_t*>(base+13)=0;
    rewind_protocol_reader_006519a0(object,reinterpret_cast<void*>(length));
    return data&0xffffff00u;
}

namespace {
struct ReadBufferExceptionStorage {
  void *vtable;
  const char *message;
  std::uint32_t owns_message;
  std::uint8_t allocator;
  std::uint8_t pad[3];
  char *text_data;
  std::uint32_t text_length;
  std::uint32_t text_capacity;
};
NR_ASSERT_LAYOUT_32((sizeof(ReadBufferExceptionStorage) == 0x1c), "");

// Main 0062CE50: destroys ReadBufferException string and base exception.
void __fastcall destroy_read_buffer_exception_0062ce50(void *raw, void *) {
  auto *self = static_cast<ReadBufferExceptionStorage *>(raw);
  if (self->text_data != nullptr) {
    auto *const header = reinterpret_cast<std::uint8_t *>(self->text_data - 1);
    if (*header != 0)
      --(*header);
    else
      delete_no_track_object_00401cf0(header);
  }
  self->text_data = nullptr;
  self->text_length = 0;
  self->text_capacity = 0;
  if (self->owns_message != 0)
    delete_no_track_object_00401cf0(const_cast<char *>(self->message));
}

// Main 0062CE30: scalar deleting destructor for ReadBufferException.
void *__fastcall delete_read_buffer_exception_0062ce30(void *raw, void *,
                                                       std::uint32_t flags) {
  destroy_read_buffer_exception_0062ce50(raw, nullptr);
  if ((flags & 1u) != 0)
    delete_no_track_object_00401cf0(raw);
  return raw;
}

const char *__fastcall read_buffer_exception_what(const void *raw, void *) {
  const auto *self = static_cast<const ReadBufferExceptionStorage *>(raw);
  return self->message ? self->message : "Unknown exception";
}

void *const read_buffer_exception_vtable_006fcb80[2]{
    reinterpret_cast<void *>(&delete_read_buffer_exception_0062ce30),
    reinterpret_cast<void *>(&read_buffer_exception_what)};

struct ReadBufferThrowInfo {
  std::uint32_t attributes;
  void(__fastcall *unwind)(void *, void *);
  void *forward_compat;
  const void *catchable_array;
};
struct ReadBufferCatchableArray {
  std::int32_t count;
  const void *types[1];
};
} // namespace
extern "C" const std::uint8_t protocol_native_view_00705d1c[];
namespace {
constexpr ReadBufferCatchableArray read_buffer_catchables{
    1, {protocol_native_view_00705d1c}};
constexpr ReadBufferThrowInfo read_buffer_throw_info_00705d60{
    0, destroy_read_buffer_exception_0062ce50, nullptr,
    &read_buffer_catchables};
} // namespace

// Main 006514F0, 252 bytes: advances protocol buffer reader or throws ReadBufferException.
void *__fastcall take_protocol_bytes_006514f0(void *object, void *,
                                              std::uint32_t requested) {
  auto *const base = static_cast<std::uint8_t *>(object);
  auto &offset = *reinterpret_cast<std::uint32_t *>(base + 0x00);
  auto *const data = *reinterpret_cast<std::uint8_t **>(base + 0x04);
  const auto length = *reinterpret_cast<const std::uint32_t *>(base + 0x08);

  if (length - offset < requested) {
    struct LocalString {
      std::uint8_t allocator;
      std::uint8_t pad[3];
      char *ptr;
      std::uint32_t len;
      std::uint32_t cap;
    } msg{};
    const char *const text =
        reinterpret_cast<const char *>(protocol_native_view_00757aec);
    std::uint32_t text_len = 0;
    while (text[text_len] != '\0')
      ++text_len;
    if ((reserve_native_string_00630f30(&msg, nullptr, text_len, 1) & 0xffu) != 0) {
      for (std::uint32_t i = 0; i < text_len; ++i)
        msg.ptr[i] = text[i];
      terminate_native_string_00630f10(&msg, nullptr, text_len);
    }
    ReadBufferExceptionStorage ex{};
    construct_native_exception_006c8345(&ex, nullptr);
    reset_native_string_0062e250(&ex.allocator, nullptr, 0);
    ex.vtable = const_cast<void **>(read_buffer_exception_vtable_006fcb80);
    assign_native_substring_0062e040(&ex.allocator, nullptr, &msg, 0,
                                     0xffffffffu);
    reset_native_string_0062e250(&msg, nullptr, 1);
    raise_native_cpp_exception_006c843b(&ex, &read_buffer_throw_info_00705d60);
  }

  void *const result = data + offset;
  offset += requested;
  return result;
}
// Main 00651630, 10 bytes. Only AL replaces the returned pointer bits.
__declspec(noinline) std::uint32_t __fastcall read_protocol_byte_00651630(void* object, void* secondary) {
    const auto address = nr::platform::ptr_to_u32(take_protocol_bytes_006514f0(object, secondary, 1));
    const auto value = *reinterpret_cast<const volatile std::uint8_t*>(address);
    return (address & 0xffffff00u) | value;
}
// Main 00651640, 11 bytes. Only AX replaces the returned pointer bits.
__declspec(noinline) std::uint32_t __fastcall read_protocol_word_00651640(void* object, void* secondary) {
    const auto address = nr::platform::ptr_to_u32(take_protocol_bytes_006514f0(object, secondary, 2));
    const auto value = *reinterpret_cast<const volatile std::uint16_t*>(address);
    return (address & 0xffff0000u) | value;
}
// Main 00651650, 10 bytes. Load the complete DWORD after advancing the reader.
__declspec(noinline) std::uint32_t __fastcall read_protocol_dword_00651650(void* object, void* secondary) {
    auto* address = take_protocol_bytes_006514f0(object, secondary, 4);
    return *static_cast<const volatile std::uint32_t*>(address);
}
// Main 006519A0, 7 bytes; retain published native homes.
void __fastcall rewind_protocol_reader_006519a0(void* object, void*) {
    *static_cast<volatile std::uint32_t*>(object) = 0;
}
}
#pragma runtime_checks("", restore)
