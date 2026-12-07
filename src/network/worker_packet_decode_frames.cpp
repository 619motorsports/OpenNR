#include "../platform/ptr32.h"
#include "worker_packet_protocol.h"
#include "worker_packet_protocol_dependencies.h"
#include "protocol_buffer_reader.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "core/crt_heap_startup.h"
#include <windows.h>
#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);
using namespace nr2003::core;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::network {
// Main 0066C940, 391 bytes: decodes worker protocol greeting/payload packets.
std::uint32_t __fastcall decode_worker_packet_0066c940(
    void *object, void *, std::uint32_t data, std::uint32_t length,
    std::uint32_t output_slot) {
  auto *const self = static_cast<std::uint8_t *>(object);
  auto *const out_ptr = reinterpret_cast<void **>(output_slot);
  if (*out_ptr != nullptr) {
    auto *const old_obj = static_cast<std::uint8_t *>(*out_ptr);
    if (InterlockedDecrement(reinterpret_cast<volatile LONG *>(old_obj + 4)) <= 0) {
      auto *const vtable = *reinterpret_cast<void **const *>(old_obj);
      using DeletingDtor = void(__thiscall *)(void *, std::uint32_t);
      reinterpret_cast<DeletingDtor>(vtable[0])(old_obj, 1);
    }
    *out_ptr = nullptr;
  }

  auto &state = *reinterpret_cast<std::uint32_t *>(self + 0x2180);
  if (state == 0)
    return 0x186c7u;

  std::uint32_t status = 0;
  try {
    alignas(4) std::uint8_t reader[16]{};
    construct_protocol_reader_006514b0(reader, nullptr,
                                       reinterpret_cast<const void *>(data),
                                       length);
    const auto header_type = read_protocol_dword_00651650(reader, nullptr);
    const auto packet_kind = read_protocol_dword_00651650(reader, nullptr);
    if (header_type != 0xcbu)
      return 0x186c8u;

    if (packet_kind == 0x32u) {
      if (state != 1u)
        return 0x186c9u;
      status = accept_worker_greeting_0066c210(
          self, nullptr, nr::platform::ptr_to_u32(reader), output_slot);
      state = 2u;
    } else if (packet_kind == 0x34u) {
      if (state != 2u)
        return 0x186cau;
      status = accept_worker_payload_0066c7b0(
          self, nullptr, nr::platform::ptr_to_u32(reader), output_slot);
    } else {
      return 0x186cbu;
    }
  } catch (...) {
    status = 0x186ccu;
  }

  if (status != 0)
    finish_worker_protocol_reply_0066c490(self, nullptr, status, output_slot);
  return status;
}
}
#pragma runtime_checks("", restore)
