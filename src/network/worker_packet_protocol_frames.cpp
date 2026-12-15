#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "core/crt_heap_startup.h"
#include "core/game_server_view_selection.h"
#include "core/native_protocol_key_string.h"
#include "core/native_protocol_strings.h"
#include "internet_client_fields.h"
#include "menus/audio_backend_two.h"
#include "menus/audio_object_allocate.h"
#include "protocol_buffer_reader.h"
#include "protocol_stream.h"
#include "worker_backend_frames.h"
#include "worker_packet_protocol.h"
#include "worker_packet_protocol_dependencies.h"
#include <intrin.h>
#include <windows.h>
#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI
InterlockedIncrement(volatile LONG *);
extern "C" __declspec(dllimport) LONG WINAPI
InterlockedDecrement(volatile LONG *);
using namespace nr2003::core;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::network {
// Main 0066C210..0066C48D: parse auth greeting, construct AuthCertificate or
// Auth2Certificate, verify expiry and signature, and build challenge response.
std::uint32_t __fastcall
accept_worker_greeting_0066c210(void *receiver, void *, std::uint32_t reader_arg,
                                std::uint32_t out_buffer_arg) {
  auto *const self = static_cast<std::uint8_t *>(receiver);
  auto *const reader = reinterpret_cast<void *>(reader_arg);
  const auto version = static_cast<std::uint8_t>(read_protocol_byte_00651630(reader, nullptr));
  const auto mode = static_cast<std::uint8_t>(read_protocol_byte_00651630(reader, nullptr));
  (void)read_protocol_word_00651640(reader, nullptr);
  if (version != 1u) {
    return 0x186cdu;
  }
  if (mode != 0u && mode != 1u) {
    return 0x186ceu;
  }
  *reinterpret_cast<std::uint32_t *>(self + 4) = (mode == 1u) ? 2u : 3u;
  const std::uint32_t cert_len = read_protocol_word_00651640(reader, nullptr) & 0xffffu;

  std::uint8_t *cert = nullptr;
  if (self[0x217c] != 0u) {
    cert = static_cast<std::uint8_t *>(allocate_no_track_object_00401d10(0x228u));
    if (cert != nullptr) {
      const auto bytes = nr::platform::ptr_to_u32(
          take_protocol_bytes_006514f0(reader, nullptr, cert_len));
      lower_protocol_006652b0(cert, nullptr, bytes, cert_len);
      cert[0x1c8] = 0u;
      lower_protocol_0062e820(cert + 0x1c8, nullptr, 0u);
      std::uint8_t dummy[8]{};
      lower_protocol_0066f490(cert + 0x1d8, nullptr,
                              nr::platform::ptr_to_u32(&dummy[1]),
                              nr::platform::ptr_to_u32(&dummy[0]));
      lower_protocol_0066f500(cert + 0x1ec, nullptr,
                              nr::platform::ptr_to_u32(&dummy[3]),
                              nr::platform::ptr_to_u32(&dummy[2]));
      lower_protocol_0066f630(cert + 0x200, nullptr,
                              nr::platform::ptr_to_u32(&dummy[5]),
                              nr::platform::ptr_to_u32(&dummy[4]));
      lower_protocol_0066f6a0(cert + 0x214, nullptr,
                              nr::platform::ptr_to_u32(&dummy[7]),
                              nr::platform::ptr_to_u32(&dummy[6]));
      *reinterpret_cast<void **>(cert) = worker_protocol_view_006fcc4c;
      lower_protocol_0065f320(cert, nullptr);
    }
  } else {
    cert = static_cast<std::uint8_t *>(allocate_no_track_object_00401d10(0x1d0u));
    if (cert != nullptr) {
      const auto bytes = nr::platform::ptr_to_u32(
          take_protocol_bytes_006514f0(reader, nullptr, cert_len));
      lower_protocol_006652b0(cert, nullptr, bytes, cert_len);
      *reinterpret_cast<std::uint32_t *>(cert + 0x1c8) = 0u;
      *reinterpret_cast<std::uint16_t *>(cert + 0x1cc) = 0u;
      *reinterpret_cast<void **>(cert) = worker_protocol_view_006fcc3c;
      lower_protocol_0065f320(cert, nullptr);
    }
  }

  auto *const cert_slot = self + 0x2174;
  lower_protocol_006724d0(cert_slot, nullptr, nr::platform::ptr_to_u32(cert));
  auto *const stored_cert = *reinterpret_cast<std::uint8_t **>(cert_slot);
  if (stored_cert[0x18] == 0u) {
    return 0x186cfu;
  }
  auto *const context = *reinterpret_cast<std::uint8_t **>(self);
  const auto time_offset = *reinterpret_cast<std::uint32_t *>(context + 0x1c0);
  if (lower_protocol_0065f430(stored_cert, nullptr, time_offset) != 0u) {
    return 0x186d0u;
  }
  if ((lower_protocol_006657d0(context, nullptr,
                               nr::platform::ptr_to_u32(stored_cert)) &
       0xffu) == 0u) {
    return 0x186d1u;
  }
  return lower_protocol_0066bf70(self, nullptr, out_buffer_arg);
}
namespace {
using PayloadWord = std::uint32_t;
using PayloadDecrement = LONG(WINAPI *)(volatile LONG *);
using PayloadDestroy = void(__thiscall *)(void *, PayloadWord);

void release_payload_reference(PayloadWord reference) {
  if (reference == 0)
    return;
  PayloadDecrement const volatile decrement = InterlockedDecrement;
  if (decrement(reinterpret_cast<volatile LONG *>(reference + 4u)) <= 0) {
    const auto table =
        client_field<PayloadWord>(reinterpret_cast<void *>(reference), 0);
    const auto method =
        client_field<PayloadWord>(reinterpret_cast<void *>(table), 0);
    reinterpret_cast<PayloadDestroy>(method)(
        reinterpret_cast<void *>(reference), 1u);
  }
}

struct PayloadReference {
  volatile PayloadWord *slot;
  bool armed;
  ~PayloadReference() noexcept(false) {
    if (armed)
      release_payload_reference(*slot);
  }
};
} // namespace

// Main 006724D0. Release the old reference before storing the new one.
std::uint32_t __fastcall lower_protocol_006724d0(void *slot, void *,
                                                 std::uint32_t incoming) {
  auto &held = client_field<PayloadWord>(slot, 0);
  const PayloadWord previous = held;
  if (previous != incoming) {
    release_payload_reference(previous);
    if (incoming != 0) {
      decltype(&InterlockedIncrement) const volatile increment =
          InterlockedIncrement;
      increment(reinterpret_cast<volatile LONG *>(incoming + 4u));
    }
    held = incoming;
  }
  return incoming;
}

// Main 0066C7B0..0066C93C. The original reader home becomes the output slot.
__declspec(noinline) std::uint32_t __fastcall
accept_worker_payload_0066c7b0(void *object, void *, std::uint32_t,
                               std::uint32_t) {
  using U = PayloadWord;
  const U self = nr::platform::ptr_to_u32(object);
  auto *home = static_cast<volatile U *>(_AddressOfReturnAddress()) + 1;
  const U reader = home[0];
  const U first_word =
      read_protocol_word_00651640(reinterpret_cast<void *>(reader), nullptr);
  const U model = client_field<U>(object, 0);
  const U length = first_word & 0xffffu;
  const U input = nr::platform::ptr_to_u32(take_protocol_bytes_006514f0(
      reinterpret_cast<void *>(reader), nullptr, length));
  lower_protocol_006a1040(reinterpret_cast<void *>(model + 0x18u), nullptr,
                          nr::platform::ptr_to_u32(home), input, length);
  const U reference = home[0];
  PayloadReference held{home, true};
  if (reference == 0) {
    held.armed = false;
    return 0x186d3u;
  }
  const U bytes = client_field<U>(reinterpret_cast<void *>(reference), 12);
  const U buffer = client_field<U>(reinterpret_cast<void *>(reference), 8);
  volatile U decoded[4];
  construct_protocol_reader_006514b0(const_cast<U *>(decoded), nullptr,
                                     reinterpret_cast<const void *>(buffer),
                                     bytes);
  const U second_word =
      read_protocol_word_00651640(const_cast<U *>(decoded), nullptr);
  const U expected_length = client_field<U>(object, 0x211c);
  const U compare_length = second_word & 0xffffu;
  U result = 0x186d5u;
  if (compare_length == expected_length) {
    U expected = nr::platform::ptr_to_u32(worker_protocol_view_006fc618);
    const U configured = client_field<U>(object, 0x2118);
    if (configured != 0)
      expected = configured;
    const U actual = nr::platform::ptr_to_u32(take_protocol_bytes_006514f0(
        const_cast<U *>(decoded), nullptr, compare_length));
    bool equal = true;
    for (U index = 0; index != compare_length; ++index) {
      const auto left = client_field<std::uint8_t>(
          reinterpret_cast<void *>(expected + index), 0);
      const auto right = client_field<std::uint8_t>(
          reinterpret_cast<void *>(actual + index), 0);
      if (left != right) {
        equal = false;
        break;
      }
    }
    if (equal) {
      const U total = decoded[2];
      const U cursor = decoded[0];
      const U base = decoded[1];
      const U accepted =
          lower_protocol_0069ee00(reinterpret_cast<void *>(self + 8u), nullptr,
                                  base + cursor, total - cursor);
      if ((accepted & 0xffu) == 0)
        result = 0x186d4u;
      else {
        const U output = home[1];
        result =
            finish_worker_protocol_reply_0066c490(object, nullptr, 0, output);
      }
    }
  }
  const U temporary = home[0];
  held.armed = false;
  release_payload_reference(temporary);
  return result;
}

namespace {
std::uint32_t construct_worker_tree(std::uint32_t self, std::uint32_t first,
                                    std::uint32_t second,
                                    std::uint32_t node_bytes) {
  using U = std::uint32_t;
  const auto second_byte =
      client_field<std::uint8_t>(reinterpret_cast<void *>(second), 0);
  client_field<std::uint8_t>(reinterpret_cast<void *>(self), 0) = second_byte;
  const auto first_byte =
      client_field<std::uint8_t>(reinterpret_cast<void *>(first), 0);
  client_field<std::uint8_t>(reinterpret_cast<void *>(self), 1) = first_byte;
  client_field<std::uint8_t>(reinterpret_cast<void *>(self), 12) = 0;
  const U sentinel =
      nr::platform::ptr_to_u32(allocate_no_track_object_00401d10(node_bytes));
  client_field<U>(reinterpret_cast<void *>(sentinel), 4) = 0;
  client_field<std::uint8_t>(reinterpret_cast<void *>(sentinel),
                             node_bytes - 4u) = 1;
  client_field<std::uint8_t>(reinterpret_cast<void *>(sentinel),
                             node_bytes - 3u) = 0;
  client_field<U>(reinterpret_cast<void *>(self), 8) = sentinel;
  client_field<std::uint8_t>(reinterpret_cast<void *>(sentinel),
                             node_bytes - 3u) = 1;
  const U first_link = client_field<U>(reinterpret_cast<void *>(self), 8);
  client_field<U>(reinterpret_cast<void *>(first_link), 0) = 0;
  const U second_link = client_field<U>(reinterpret_cast<void *>(self), 8);
  client_field<U>(reinterpret_cast<void *>(second_link), 8) = 0;
  const U parent = client_field<U>(reinterpret_cast<void *>(self), 8);
  const U head =
      nr::platform::ptr_to_u32(allocate_no_track_object_00401d10(node_bytes));
  client_field<U>(reinterpret_cast<void *>(head), 4) = parent;
  client_field<std::uint8_t>(reinterpret_cast<void *>(head), node_bytes - 4u) =
      0;
  client_field<std::uint8_t>(reinterpret_cast<void *>(head), node_bytes - 3u) =
      0;
  client_field<U>(reinterpret_cast<void *>(self), 4) = head;
  client_field<U>(reinterpret_cast<void *>(head), 0) = head;
  const U current_head = client_field<U>(reinterpret_cast<void *>(self), 4);
  client_field<U>(reinterpret_cast<void *>(current_head), 8) = current_head;
  client_field<U>(reinterpret_cast<void *>(self), 16) = 0;
  return self;
}
} // namespace

// Main 0066F490..0066F4F9. Capture both pointer homes before publishing bytes.
__declspec(noinline) std::uint32_t __fastcall
lower_protocol_0066f490(void *object, void *, std::uint32_t, std::uint32_t) {
  const auto *home =
      static_cast<const volatile std::uint32_t *>(_AddressOfReturnAddress()) +
      1;
  const auto second = home[1];
  const auto first = home[0];
  return construct_worker_tree(nr::platform::ptr_to_u32(object), first,
                               second, 0x18u);
}

// Main 0066F500..0066F569 uses the larger node flags at2C and2D.
__declspec(noinline) std::uint32_t __fastcall
lower_protocol_0066f500(void *object, void *, std::uint32_t, std::uint32_t) {
  const auto *home =
      static_cast<const volatile std::uint32_t *>(_AddressOfReturnAddress()) +
      1;
  const auto second = home[1];
  const auto first = home[0];
  return construct_worker_tree(nr::platform::ptr_to_u32(object), first,
                               second, 0x30u);
}

// Main 0066F630..0066F699 retains the small-node publication order.
__declspec(noinline) std::uint32_t __fastcall
lower_protocol_0066f630(void *object, void *, std::uint32_t, std::uint32_t) {
  const auto *home =
      static_cast<const volatile std::uint32_t *>(_AddressOfReturnAddress()) +
      1;
  const auto second = home[1];
  const auto first = home[0];
  return construct_worker_tree(nr::platform::ptr_to_u32(object), first,
                               second, 0x18u);
}

// Main 0066F6A0..0066F709 retains the small-node publication order.
__declspec(noinline) std::uint32_t __fastcall
lower_protocol_0066f6a0(void *object, void *, std::uint32_t, std::uint32_t) {
  const auto *home =
      static_cast<const volatile std::uint32_t *>(_AddressOfReturnAddress()) +
      1;
  const auto second = home[1];
  const auto first = home[0];
  return construct_worker_tree(nr::platform::ptr_to_u32(object), first,
                               second, 0x18u);
}

// Main 0062E820..0062E864, 69 bytes. The native temporaries define no return
// lane.
__declspec(noinline) void __fastcall
lower_protocol_0062e820(void *object, void *, std::uint32_t release_arg) {
#ifndef _WIN32
  if ((release_arg & 0xffu) != 0) {
    const auto data = client_field<std::uint32_t>(object, 4);
    if (data != 0) {
      auto *const ptr = nr::platform::u32_to_ptr<std::uint8_t>(data);
      const auto references = ptr[-1];
      if (references == 0) {
        delete_no_track_object_00401cf0(ptr - 2u);
      } else {
        ptr[-1] = static_cast<std::uint8_t>(references - 1u);
      }
    }
  }
  client_field<std::uint32_t>(object, 4) = 0;
  client_field<std::uint32_t>(object, 8) = 0;
  client_field<std::uint32_t>(object, 12) = 0;
#else
  (void)release_arg;
  const auto *home =
      static_cast<const volatile std::uint32_t *>(_AddressOfReturnAddress()) +
      1;
  const auto release = *reinterpret_cast<const volatile std::uint8_t *>(home);
  if (release != 0) {
    const auto data = client_field<std::uint32_t>(object, 4);
    if (data != 0) {
      const auto references =
          client_field<std::uint8_t>(reinterpret_cast<void *>(data - 1u), 0);
      if (references == 0) {
        delete_no_track_object_00401cf0(reinterpret_cast<void *>(data - 2u));
      } else {
        client_field<std::uint8_t>(reinterpret_cast<void *>(data - 1u), 0) =
            static_cast<std::uint8_t>(references - 1u);
      }
    }
  }
  client_field<std::uint32_t>(object, 4) = 0;
  client_field<std::uint32_t>(object, 8) = 0;
  client_field<std::uint32_t>(object, 12) = 0;
#endif
}

// Main 0062E470..0062E481: publish length before reloading the buffer.
__declspec(noinline) std::uint32_t __fastcall
write_protocol_text_length_0062e470(void *text, void *, std::uint32_t length) {
  client_field<std::uint32_t>(text, 8) = length;
  auto *const bytes = client_field<void *>(text, 4);
  client_field<std::uint8_t>(bytes, length) = 0;
  return length;
}

namespace {
__forceinline void release_worker_narrow_text(void *text) {
  const auto buffer = client_field<std::uint32_t>(text, 4);
  if (buffer != 0) {
    void *const prefix = reinterpret_cast<void *>(buffer - 1u);
    auto &prefix_byte = client_field<std::uint8_t>(prefix, 0);
    const auto references = prefix_byte;
    if (references != 0)
      prefix_byte = static_cast<std::uint8_t>(references - 1u);
    else
      menus::delete_no_track_object_00401cf0(prefix);
  }
  client_field<std::uint32_t>(text, 4) = 0;
  client_field<std::uint32_t>(text, 8) = 0;
  client_field<std::uint32_t>(text, 12) = 0;
}
} // namespace

// Main [0062D5B0, 0062D5E8), 56 bytes; EH cleanup entry.
__declspec(noinline) void __fastcall
release_worker_narrow_text_0062d5b0(void *text, void *) {
  release_worker_narrow_text(text);
}

// Main [0062C420, 0062C48F), 111 bytes; EH cleanup entry.
__declspec(noinline) void __fastcall
release_worker_packet_texts_0062c420(void *packet, void *) {
  const auto receiver = reinterpret_cast<std::uintptr_t>(packet);
  release_worker_narrow_text(reinterpret_cast<void *>(receiver + 0x1058u));
  release_worker_narrow_text(reinterpret_cast<void *>(receiver + 0x1048u));
}

// Main [0062E490, 0062E5AC), 284 bytes.
__declspec(noinline) std::uint8_t __fastcall
prepare_worker_text_buffer_0062e490(void *text, void *, std::uint32_t requested,
                                    std::uint32_t mode) {
  if (requested > 0xfffffffdu)
    core::throw_native_string_length_006d9d10();

  const bool discard = static_cast<std::uint8_t>(mode) != 0;
  if (discard)
    client_field<std::uint32_t>(text, 8) = 0;
  else if (requested < client_field<std::uint32_t>(text, 8))
    client_field<std::uint32_t>(text, 8) = requested;

  const auto data = client_field<std::uint32_t>(text, 4);
  if (data != 0) {
    void *const prefix = reinterpret_cast<void *>(data - 1u);
    const auto references = client_field<std::uint8_t>(prefix, 0);
    if (references != 0) {
      if (requested != 0) {
        core::grow_protocol_key_string_00631160(text, nullptr, requested);
        return 1;
      }
      client_field<std::uint32_t>(text, 4) = 0;
      client_field<std::uint32_t>(text, 8) = 0;
      client_field<std::uint32_t>(text, 12) = 0;
      client_field<std::uint8_t>(prefix, 0) =
          static_cast<std::uint8_t>(references - 1u);
      return 0;
    }
  }

  if (requested == 0) {
    if (discard) {
      if (data != 0) {
        void *const prefix = reinterpret_cast<void *>(data - 1u);
        const auto references = client_field<std::uint8_t>(prefix, 0);
        if (references != 0) {
          client_field<std::uint32_t>(text, 4) = 0;
          client_field<std::uint32_t>(text, 12) = 0;
          client_field<std::uint32_t>(text, 8) = 0;
          client_field<std::uint8_t>(prefix, 0) =
              static_cast<std::uint8_t>(references - 1u);
          return 0;
        }
        menus::delete_no_track_object_00401cf0(prefix);
      }
      client_field<std::uint32_t>(text, 4) = 0;
      client_field<std::uint32_t>(text, 12) = 0;
      client_field<std::uint32_t>(text, 8) = 0;
    } else if (data != 0) {
      client_field<std::uint8_t>(reinterpret_cast<void *>(data), 0) = 0;
      client_field<std::uint32_t>(text, 8) = 0;
    }
    return 0;
  }

  if (!discard) {
    if (client_field<std::uint32_t>(text, 12) < requested)
      core::grow_protocol_key_string_00631160(text, nullptr, requested);
    return 1;
  }

  const auto capacity = client_field<std::uint32_t>(text, 12);
  if (capacity <= 31u && capacity >= requested)
    return 1;

  if (data != 0) {
    void *const prefix = reinterpret_cast<void *>(data - 1u);
    const auto references = client_field<std::uint8_t>(prefix, 0);
    if (references != 0)
      client_field<std::uint8_t>(prefix, 0) =
          static_cast<std::uint8_t>(references - 1u);
    else
      menus::delete_no_track_object_00401cf0(prefix);
  }
  client_field<std::uint32_t>(text, 4) = 0;
  client_field<std::uint32_t>(text, 8) = 0;
  client_field<std::uint32_t>(text, 12) = 0;
  core::grow_protocol_key_string_00631160(text, nullptr, requested);
  return 1;
}

// Forward declarations for helpers defined below (0066F350, 00670590).
std::uint32_t __fastcall lower_protocol_0066f350(void *, void *, std::uint32_t,
                                                 std::uint32_t);
std::uint32_t __fastcall lower_protocol_00670590(void *, void *, std::uint32_t,
                                                 std::uint32_t, std::uint32_t);

namespace {
struct PacketCopyTextGuard {
  std::uint32_t text;
  bool armed;
  ~PacketCopyTextGuard() noexcept(false) {
    if (armed)
      release_worker_narrow_text_0062d5b0(reinterpret_cast<void *>(text),
                                          nullptr);
  }
};
} // namespace

// Main 0066A5E0..0066A856. Forward copies retain every paired read and write.
__declspec(noinline) std::uint32_t __fastcall
lower_protocol_0066a5e0(void *object, void *, std::uint32_t) {
  using U = std::uint32_t;
  auto *const home = static_cast<volatile U *>(_AddressOfReturnAddress()) + 1;
  const U source = home[0];
  const U self = nr::platform::ptr_to_u32(object);
  for (U block = 0; block != 4; ++block) {
    for (U word = 0; word != 0x100u; ++word) {
      const U offset = block * 0x400u + word * 4u;
      const U value =
          client_field<U>(reinterpret_cast<void *>(source + offset), 0);
      client_field<U>(reinterpret_cast<void *>(self + offset), 0) = value;
    }
  }
  for (U word = 0; word != 0x12u; ++word) {
    const U offset = 0x1000u + word * 4u;
    const U value =
        client_field<U>(reinterpret_cast<void *>(source + offset), 0);
    client_field<U>(reinterpret_cast<void *>(self + offset), 0) = value;
  }
  const auto first_flag =
      client_field<std::uint8_t>(reinterpret_cast<void *>(source + 0x1048u), 0);
  client_field<std::uint8_t>(reinterpret_cast<void *>(self + 0x1048u), 0) =
      first_flag;
  client_field<U>(reinterpret_cast<void *>(self + 0x104cu), 0) = 0;
  client_field<U>(reinterpret_cast<void *>(self + 0x1050u), 0) = 0;
  client_field<U>(reinterpret_cast<void *>(self + 0x1054u), 0) = 0;
  const U count =
      client_field<U>(reinterpret_cast<void *>(source + 0x1050u), 0);
  home[0] = count;
  void *const first_text = reinterpret_cast<void *>(self + 0x1048u);
  if (self == source) {
    lower_protocol_0066f350(first_text, nullptr, count, 0xffffffffu);
    lower_protocol_0066f350(first_text, nullptr, 0, 0);
  } else {
    bool shared = false;
    if (count != 0) {
      U bytes = client_field<U>(reinterpret_cast<void *>(source + 0x104cu), 0);
      if (bytes == 0)
        bytes = nr::platform::ptr_to_u32(worker_protocol_view_006fc618);
      const U references =
          client_field<std::uint8_t>(reinterpret_cast<void *>(bytes - 1u), 0);
      // Native zero extension makes this sharing branch unreachable.
      if (static_cast<std::int32_t>(references) < -1) {
        reset_protocol_key_string_0062e5b0(first_text, nullptr, 1);
        bytes = client_field<U>(reinterpret_cast<void *>(source + 0x104cu), 0);
        if (bytes == 0)
          bytes = nr::platform::ptr_to_u32(worker_protocol_view_006fc618);
        client_field<U>(reinterpret_cast<void *>(self + 0x104cu), 0) = bytes;
        const U length =
            client_field<U>(reinterpret_cast<void *>(source + 0x1050u), 0);
        client_field<U>(reinterpret_cast<void *>(self + 0x1050u), 0) = length;
        const U capacity =
            client_field<U>(reinterpret_cast<void *>(source + 0x1054u), 0);
        client_field<U>(reinterpret_cast<void *>(self + 0x1054u), 0) = capacity;
        const auto prior =
            client_field<std::uint8_t>(reinterpret_cast<void *>(bytes - 1u), 0);
        client_field<std::uint8_t>(reinterpret_cast<void *>(bytes - 1u), 0) =
            static_cast<std::uint8_t>(prior + 1u);
        shared = true;
      }
    }
    if (!shared &&
        prepare_worker_text_buffer_0062e490(first_text, nullptr, count, 1)) {
      U bytes = client_field<U>(reinterpret_cast<void *>(source + 0x104cu), 0);
      if (bytes == 0)
        bytes = nr::platform::ptr_to_u32(worker_protocol_view_006fc618);
      const U copied = home[0];
      const U output =
          client_field<U>(reinterpret_cast<void *>(self + 0x104cu), 0);
      lower_protocol_00630d50(reinterpret_cast<void *>(output),
                              reinterpret_cast<const void *>(bytes), copied);
      write_protocol_text_length_0062e470(first_text, nullptr, copied);
    }
  }
  const auto second_flag =
      client_field<std::uint8_t>(reinterpret_cast<void *>(source + 0x1058u), 0);
  PacketCopyTextGuard cleanup{self + 0x1048u, true};
  client_field<std::uint8_t>(reinterpret_cast<void *>(self + 0x1058u), 0) =
      second_flag;
  client_field<U>(reinterpret_cast<void *>(self + 0x105cu), 0) = 0;
  client_field<U>(reinterpret_cast<void *>(self + 0x1060u), 0) = 0;
  client_field<U>(reinterpret_cast<void *>(self + 0x1064u), 0) = 0;
  lower_protocol_00670590(reinterpret_cast<void *>(self + 0x1058u), nullptr,
                          source + 0x1058u, 0, 0xffffffffu);
  for (U offset = 0x1068u; offset != 0x10b0u; offset += 4u) {
    const U value =
        client_field<U>(reinterpret_cast<void *>(source + offset), 0);
    client_field<U>(reinterpret_cast<void *>(self + offset), 0) = value;
  }
  const auto final_flag =
      client_field<std::uint8_t>(reinterpret_cast<void *>(source + 0x10b0u), 0);
  client_field<std::uint8_t>(reinterpret_cast<void *>(self + 0x10b0u), 0) =
      final_flag;
  cleanup.armed = false;
  return self;
}

extern "C" std::uint8_t worker_protocol_view_006fcc9c[];

namespace {
struct PacketConsumerGuard {
  std::uint32_t receiver;
  volatile std::uint32_t *final_home;
  std::uint32_t argument;
  volatile std::uint32_t stage;
  ~PacketConsumerGuard() noexcept(false) {
    using U = std::uint32_t;
    U current = stage;
    if (current == 3) {
      stage = 0xffffffffu;
      release_worker_narrow_text_0062d5b0(
          reinterpret_cast<void *>(argument + 0x1048u), nullptr);
      return;
    }
    if (current == 2) {
      stage = 1;
      const U payload = *final_home;
      release_worker_narrow_text_0062d5b0(
          reinterpret_cast<void *>(payload + 0x1048u), nullptr);
      current = 1;
    }
    if (current == 1) {
      stage = 0;
      client_field<U>(reinterpret_cast<void *>(receiver), 0) =
          nr::platform::ptr_to_u32(protocol_stream_view_006fc674);
      current = 0;
    }
    if (current == 0) {
      stage = 0xffffffffu;
      release_worker_packet_texts_0062c420(reinterpret_cast<void *>(argument),
                                           nullptr);
    }
  }
};
} // namespace

// Main 00665CB0..00665F1F. The by-value packet keeps its original argument
// address.
__declspec(noinline) std::uint32_t __fastcall
lower_protocol_00665cb0(void *object, void *, std::uint32_t, std::uint32_t,
                        ProtocolNativePacket10b4, std::uint32_t) {
  using U = std::uint32_t;
  const U self = nr::platform::ptr_to_u32(object);
  auto *const homes = static_cast<volatile U *>(_AddressOfReturnAddress()) + 1;
  const U argument = nr::platform::ptr_to_u32(homes) + 8u;
  auto *const final_home =
      reinterpret_cast<volatile U *>(nr::platform::ptr_to_u32(homes) + 0x10bcu);
  const U payload = self + 0x14u;
  PacketConsumerGuard cleanup{self, final_home, argument, 0xffffffffu};
  client_field<U>(object, 0) =
      nr::platform::ptr_to_u32(protocol_stream_view_006fc674);
  cleanup.stage = 0;
  client_field<U>(object, 4) = 0;
  const U input = homes[0];
  const auto flag =
      *reinterpret_cast<const volatile std::uint8_t *>(final_home);
  client_field<U>(object, 8) = input;
  const auto kind =
      *reinterpret_cast<const volatile std::uint16_t *>(homes + 1);
  client_field<std::uint16_t>(object, 0xe) = kind;
  client_field<std::uint8_t>(object, 0xc) = flag;
  client_field<std::uint16_t>(object, 0x10) = 0;
  client_field<std::uint16_t>(object, 0x12) = 0;
  for (U word = 0; word != 0x100u; ++word) {
    const U value =
        client_field<U>(reinterpret_cast<void *>(argument + word * 4u), 0);
    client_field<U>(reinterpret_cast<void *>(payload + word * 4u), 0) = value;
  }
  const auto first_flag = client_field<std::uint8_t>(
      reinterpret_cast<void *>(argument + 0x1048u), 0);
  for (U block = 1; block != 4; ++block) {
    for (U word = 0; word != 0x100u; ++word) {
      const U offset = block * 0x400u + word * 4u;
      const U value =
          client_field<U>(reinterpret_cast<void *>(argument + offset), 0);
      client_field<U>(reinterpret_cast<void *>(payload + offset), 0) = value;
    }
    if (block == 2)
      cleanup.stage = 1;
  }
  *final_home = payload;
  for (U word = 0; word != 0x12u; ++word) {
    const U offset = 0x1000u + word * 4u;
    const U value =
        client_field<U>(reinterpret_cast<void *>(argument + offset), 0);
    client_field<U>(reinterpret_cast<void *>(payload + offset), 0) = value;
  }
  void *const first_text = reinterpret_cast<void *>(payload + 0x1048u);
  client_field<std::uint8_t>(first_text, 0) = first_flag;
  reset_protocol_key_string_0062e5b0(first_text, nullptr, 0);
  lower_protocol_00670590(first_text, nullptr, argument + 0x1048u, 0,
                          0xffffffffu);
  const auto second_flag = client_field<std::uint8_t>(
      reinterpret_cast<void *>(argument + 0x1058u), 0);
  cleanup.stage = 2;
  client_field<std::uint8_t>(reinterpret_cast<void *>(payload + 0x1058u), 0) =
      second_flag;
  client_field<U>(reinterpret_cast<void *>(payload + 0x105cu), 0) = 0;
  client_field<U>(reinterpret_cast<void *>(payload + 0x1060u), 0) = 0;
  client_field<U>(reinterpret_cast<void *>(payload + 0x1064u), 0) = 0;
  lower_protocol_00670590(reinterpret_cast<void *>(payload + 0x1058u), nullptr,
                          argument + 0x1058u, 0, 0xffffffffu);
  U first = client_field<U>(reinterpret_cast<void *>(argument + 0x1068u), 0);
  U second = client_field<U>(reinterpret_cast<void *>(argument + 0x106cu), 0);
  U third = client_field<U>(reinterpret_cast<void *>(argument + 0x1070u), 0);
  {
    const U offset = 0x1068u;
    client_field<U>(reinterpret_cast<void *>(payload + offset), 0) = first;
    first =
        client_field<U>(reinterpret_cast<void *>(argument + offset + 12u), 0);
    client_field<U>(reinterpret_cast<void *>(payload + offset + 4u), 0) =
        second;
    second =
        client_field<U>(reinterpret_cast<void *>(argument + offset + 16u), 0);
    client_field<U>(reinterpret_cast<void *>(payload + offset + 8u), 0) = third;
    third =
        client_field<U>(reinterpret_cast<void *>(argument + offset + 20u), 0);
  }
  client_field<U>(reinterpret_cast<void *>(payload + 0x1074u), 0) = first;
  client_field<U>(reinterpret_cast<void *>(payload + 0x1078u), 0) = second;
  client_field<U>(reinterpret_cast<void *>(payload + 0x107cu), 0) = third;
  first = client_field<U>(reinterpret_cast<void *>(argument + 0x1080u), 0);
  second = client_field<U>(reinterpret_cast<void *>(argument + 0x1084u), 0);
  third = client_field<U>(reinterpret_cast<void *>(argument + 0x1088u), 0);
  for (U offset = 0x1080u; offset != 0x10a4u; offset += 12u) {
    client_field<U>(reinterpret_cast<void *>(payload + offset), 0) = first;
    first =
        client_field<U>(reinterpret_cast<void *>(argument + offset + 12u), 0);
    client_field<U>(reinterpret_cast<void *>(payload + offset + 4u), 0) =
        second;
    second =
        client_field<U>(reinterpret_cast<void *>(argument + offset + 16u), 0);
    client_field<U>(reinterpret_cast<void *>(payload + offset + 8u), 0) = third;
    third =
        client_field<U>(reinterpret_cast<void *>(argument + offset + 20u), 0);
  }
  client_field<U>(reinterpret_cast<void *>(payload + 0x10a4u), 0) = first;
  const auto final_flag = client_field<std::uint8_t>(
      reinterpret_cast<void *>(argument + 0x10b0u), 0);
  client_field<U>(reinterpret_cast<void *>(payload + 0x10a8u), 0) = second;
  client_field<U>(reinterpret_cast<void *>(payload + 0x10acu), 0) = third;
  client_field<std::uint8_t>(reinterpret_cast<void *>(payload + 0x10b0u), 0) =
      final_flag;
  client_field<U>(object, 0) =
      nr::platform::ptr_to_u32(worker_protocol_view_006fcc9c);
  const U clock = worker_clock_006c5825(nullptr);
  client_field<U>(object, 0x10c8u) = clock;
  cleanup.stage = 3;
  reset_protocol_key_string_0062e5b0(
      reinterpret_cast<void *>(argument + 0x1058u), nullptr, 1);
  const U buffer =
      client_field<U>(reinterpret_cast<void *>(argument + 0x104cu), 0);
  if (buffer != 0) {
    const auto references =
        client_field<std::uint8_t>(reinterpret_cast<void *>(buffer - 1u), 0);
    if (references == 0)
      delete_no_track_object_00401cf0(reinterpret_cast<void *>(buffer - 1u));
    else
      client_field<std::uint8_t>(reinterpret_cast<void *>(buffer - 1u), 0) =
          static_cast<std::uint8_t>(references - 1u);
  }
  cleanup.stage = 0xffffffffu;
  return self;
}

namespace {
struct ReplyCleanup {
  const volatile std::uint32_t *homes;
  void *outer;
  void *secondary;
  volatile std::uint32_t *slot;
  volatile std::uint32_t stage;
  ~ReplyCleanup() noexcept(false) {
    std::uint32_t current = stage;
    if (current == 5) {
      stage = 0;
      release_payload_reference(*slot);
      current = 0;
    }
    if (current == 4) {
      stage = 3;
      delete_no_track_object_00401cf0(reinterpret_cast<void *>(*slot));
      current = 3;
    }
    if (current == 3) {
      stage = 2;
      release_payload_reference(homes[0]);
      current = 2;
    }
    if (current == 2) {
      stage = 0;
      lower_protocol_00658c60(secondary, nullptr);
      current = 0;
    }
    if (current == 1) {
      stage = 0;
      clear_game_view_character_text_0062d470(secondary, nullptr);
      current = 0;
    }
    if (current == 0) {
      stage = 0xffffffffu;
      lower_protocol_00658c60(outer, nullptr);
    }
  }
};
} // namespace

// Main 0066C490..0066C7AF. The first argument later holds an owned reference.
__declspec(noinline) std::uint32_t __fastcall
finish_worker_protocol_reply_0066c490(void *object, void *, std::uint32_t,
                                      std::uint32_t) {
  using U = std::uint32_t;
  const U self = nr::platform::ptr_to_u32(object);
  auto *const homes = static_cast<volatile U *>(_AddressOfReturnAddress()) + 1;
  alignas(4) std::uint8_t outer[28];
  alignas(4) std::uint8_t secondary[28];
  volatile U slot;
  ReplyCleanup cleanup{homes, outer, secondary, &slot, 0xffffffffu};
  const auto width = client_field<std::uint8_t>(object, 0x2170);
  client_field<U>(object, 0x2180) = 0;
  lower_protocol_00658c10(outer, nullptr, width, 1);
  cleanup.stage = 0;
  lower_protocol_00658e80(outer, nullptr, 0xcbu);
  lower_protocol_00658e80(outer, nullptr, 0x35u);
  const U status = homes[0];
  if (status != 0) {
    lower_protocol_00658e70(outer, nullptr, 0xfffffffcu);
    lower_protocol_00658e70(outer, nullptr, 1);
    const U text = lower_protocol_00696800(status);
    const auto flag = *reinterpret_cast<const volatile std::uint8_t *>(homes);
    client_field<std::uint8_t>(secondary, 0) = flag;
    reset_native_string_0062e250(secondary, nullptr, 0);
    U cursor = text;
    U remaining = 0xffffffffu;
    while (remaining != 0) {
      const auto value =
          client_field<std::uint8_t>(reinterpret_cast<void *>(cursor), 0);
      ++cursor;
      --remaining;
      if (value == 0)
        break;
    }
    const U length = ~remaining - 1u;
    assign_native_text_00630d80(secondary, nullptr,
                                reinterpret_cast<const char *>(text), length);
    cleanup.stage = 1;
    lower_protocol_00658ee0(outer, nullptr, nr::platform::ptr_to_u32(secondary), 2);
    cleanup.stage = 0;
    reset_native_string_0062e250(secondary, nullptr, 1);
  } else {
    lower_protocol_00658e70(outer, nullptr, 0);
    lower_protocol_00658c10(secondary, nullptr, 0, 1);
    const U initial_length = client_field<U>(object, 0x1068);
    cleanup.stage = 2;
    lower_protocol_00658e70(secondary, nullptr, initial_length);
    U data = client_field<U>(object, 0x1064);
    const U length = client_field<U>(object, 0x1068);
    if (data == 0)
      data = nr::platform::ptr_to_u32(worker_protocol_view_006fc618);
    lower_protocol_00658db0(secondary, nullptr, data, length);
    const U packet_length = client_field<U>(secondary, 0xc);
    const U packet_data = client_field<U>(secondary, 0x10);
    const U provider = client_field<U>(object, 0x2174);
    lower_protocol_006a0bf0(reinterpret_cast<void *>(provider + 0x20u),
                            reinterpret_cast<void *>(packet_data),
                            nr::platform::ptr_to_u32(homes), packet_data,
                            packet_length);
    const U reference = homes[0];
    cleanup.stage = 3;
    if (reference == 0) {
      cleanup.stage = 0;
      lower_protocol_00658c60(secondary, nullptr);
      cleanup.stage = 0xffffffffu;
      lower_protocol_00658c60(outer, nullptr);
      return 0x186d2u;
    }
    const auto port =
        client_field<std::uint16_t>(reinterpret_cast<void *>(reference), 0xc);
    lower_protocol_00658e70(outer, nullptr, port);
    const U held = homes[0];
    U held_length = 0;
    U held_data = 0;
    if (held != 0) {
      held_length = client_field<U>(reinterpret_cast<void *>(held), 0xc);
      held_data = client_field<U>(reinterpret_cast<void *>(held), 8);
    }
    lower_protocol_00658db0(outer, nullptr, held_data, held_length);
    const U allocation =
        nr::platform::ptr_to_u32(allocate_no_track_object_00401d10(0x10ccu));
    slot = allocation;
    cleanup.stage = 4;
    U constructed = 0;
    if (allocation != 0) {
      const auto flag = client_field<std::uint8_t>(object, 0x2170);
      ProtocolNativePacket10b4 packet;
      lower_protocol_0066a5e0(&packet, nullptr, self + 0x10bcu);
      const U input = client_field<U>(object, 4);
      constructed =
          lower_protocol_00665cb0(reinterpret_cast<void *>(allocation), nullptr,
                                  input, 0, packet, flag);
    }
    const U prior = client_field<U>(object, 0x2178);
    cleanup.stage = 3;
    if (prior != constructed) {
      release_payload_reference(prior);
      if (constructed != 0) {
        PayloadDecrement const volatile increment = InterlockedIncrement;
        increment(reinterpret_cast<volatile LONG *>(constructed + 4u));
      }
      client_field<U>(object, 0x2178) = constructed;
    }
    const U temporary = homes[0];
    cleanup.stage = 2;
    release_payload_reference(temporary);
    cleanup.stage = 0;
    lower_protocol_00658c60(secondary, nullptr);
  }
  const U returned =
      lower_protocol_00659070(outer, nullptr, nr::platform::ptr_to_u32(&slot), 1);
  const U output = homes[1];
  const U result = client_field<U>(reinterpret_cast<void *>(returned), 0);
  cleanup.stage = 5;
  const U prior = client_field<U>(reinterpret_cast<void *>(output), 0);
  if (prior != result) {
    release_payload_reference(prior);
    if (result != 0) {
      PayloadDecrement const volatile increment = InterlockedIncrement;
      increment(reinterpret_cast<volatile LONG *>(result + 4u));
    }
    client_field<U>(reinterpret_cast<void *>(output), 0) = result;
  }
  const U temporary = slot;
  cleanup.stage = 0;
  release_payload_reference(temporary);
  cleanup.stage = 0xffffffffu;
  lower_protocol_00658c60(outer, nullptr);
  return 0;
}

// Main 0065F320..0065F3C1, 162 bytes: unpacks a protocol message via virtual
// parse slot 1 (+0x04) and records unpacked state at +0x18.
std::uint32_t __fastcall lower_protocol_0065f320(void *object, void *) {
  auto *const self = static_cast<std::uint8_t *>(object);
  std::uint8_t result = 0;
  auto *const buf = *reinterpret_cast<std::uint8_t *const *>(self + 8);
  if (buf != nullptr) {
    try {
      alignas(4) std::uint8_t reader[16]{};
      construct_protocol_reader_006514b0(
          reader, nullptr,
          *reinterpret_cast<const void *const *>(buf + 8),
          *reinterpret_cast<const std::uint32_t *>(buf + 0x0c));
      auto *const vtable = *reinterpret_cast<void **const *>(self);
      using ParseFn = std::uint8_t(__thiscall *)(void *, void *);
      const auto parsed = reinterpret_cast<ParseFn>(vtable[1])(self, reader);
      if (parsed != 0) {
        const auto consumed = *reinterpret_cast<const std::uint32_t *>(reader + 0);
        const auto total = *reinterpret_cast<const std::uint32_t *>(reader + 8);
        *reinterpret_cast<std::uint16_t *>(self + 0x0c) =
            static_cast<std::uint16_t>(consumed);
        if (total <= (consumed & 0xffffu)) {
          self[0x18] = 0;
          return 0;
        }
        result = parsed;
      }
    } catch (...) {
      result = 0;
    }
  }
  self[0x18] = result;
  return result;
}

namespace {

// --- Minimal MSVC6 COW byte-string helpers ---
struct RawByteString {
  std::uint8_t allocator;
  std::uint8_t pad[3];
  std::uint8_t *ptr;
  std::uint32_t len;
  std::uint32_t cap;
};
NR_ASSERT_LAYOUT_32((sizeof(RawByteString) == 16), "");

void raw_string_init(RawByteString *s) {
  s->allocator = 0;
  s->ptr = nullptr;
  s->len = 0;
  s->cap = 0;
}

void raw_string_release(RawByteString *s) {
  if (s->ptr != nullptr) {
    auto *ref = s->ptr - 1;
    if (*ref != 0u) {
      --(*ref);
    } else {
      delete_no_track_object_00401cf0(ref);
    }
  }
  s->ptr = nullptr;
  s->len = 0;
  s->cap = 0;
}

void raw_string_freeze_split(RawByteString *s) {
  if (s->ptr != nullptr && s->ptr[-1] != 0u) {
    const auto n = s->len;
    if (n > 0xfffffffdu) {
      throw_native_string_length_006d9d10();
    }
    if (n == 0u) {
      --s->ptr[-1];
      s->ptr = nullptr;
      s->len = 0;
      s->cap = 0;
    } else {
      grow_protocol_key_string_00631160(s, nullptr, n);
    }
  }
  if (s->ptr != nullptr) {
    s->ptr[-1] = 0u;
  }
}

void raw_string_assign_bytes(RawByteString *s, const std::uint8_t *data,
                             std::uint32_t count) {
  if (count > 0xfffffffdu) {
    throw_native_string_length_006d9d10();
  }
  if (prepare_worker_text_buffer_0062e490(s, nullptr, count, 1u) != 0u) {
    if (count > 0u && data != nullptr) {
      std::memmove(s->ptr, data, count);
    }
    s->len = count;
    s->ptr[count] = 0u;
  }
}

void raw_string_resize_zero(RawByteString *s, std::uint32_t count) {
  if (count > 0xfffffffdu) {
    throw_native_string_length_006d9d10();
  }
  if (prepare_worker_text_buffer_0062e490(s, nullptr, count, 1u) != 0u) {
    if (count > 0u) {
      std::memset(s->ptr, 0, count);
    }
    s->len = count;
    s->ptr[count] = 0u;
  }
}

void copy_bytes_overlap(void *dst, const void *src, std::uint32_t count) {
  if (count != 0u) {
    std::memmove(dst, src, count);
  }
}

// --- RFC 1321 MD5 (used by WONAPI PRNG and ElGamal signature verify) ---
struct Md5State {
  std::uint32_t h[4];
  std::uint64_t total_bytes;
  std::uint8_t buf[64];
  std::uint32_t buf_len;
};

inline std::uint32_t rotl32(std::uint32_t x, std::uint32_t n) {
  return (x << n) | (x >> (32u - n));
}

void md5_init(Md5State *s) {
  s->h[0] = 0x67452301u;
  s->h[1] = 0xefcdab89u;
  s->h[2] = 0x98badcfeu;
  s->h[3] = 0x10325476u;
  s->total_bytes = 0;
  s->buf_len = 0;
}

void md5_block(Md5State *s, const std::uint8_t block[64]) {
  static constexpr std::uint32_t k[64] = {
      0xd76aa478u, 0xe8c7b756u, 0x242070dbu, 0xc1bdceeeu, 0xf57c0fafu,
      0x4787c62au, 0xa8304613u, 0xfd469501u, 0x698098d8u, 0x8b44f7afu,
      0xffff5bb1u, 0x895cd7beu, 0x6b901122u, 0xfd987193u, 0xa679438eu,
      0x49b40821u, 0xf61e2562u, 0xc040b340u, 0x265e5a51u, 0xe9b6c7aau,
      0xd62f105du, 0x02441453u, 0xd8a1e681u, 0xe7d3fbc8u, 0x21e1cde6u,
      0xc33707d6u, 0xf4d50d87u, 0x455a14edu, 0xa9e3e905u, 0xfcefa3f8u,
      0x676f02d9u, 0x8d2a4c8au, 0xfffa3942u, 0x8771f681u, 0x6d9d6122u,
      0xfde5380cu, 0xa4beea44u, 0x4bdecfa9u, 0xf6bb4b60u, 0xbebfbc70u,
      0x289b7ec6u, 0xeaa127fau, 0xd4ef3085u, 0x04881d05u, 0xd9d4d039u,
      0xe6db99e5u, 0x1fa27cf8u, 0xc4ac5665u, 0xf4292244u, 0x432aff97u,
      0xab9423a7u, 0xfc93a039u, 0x655b59c3u, 0x8f0ccc92u, 0xffeff47du,
      0x85845dd1u, 0x6fa87e4fu, 0xfe2ce6e0u, 0xa3014314u, 0x4e0811a1u,
      0xf7537e82u, 0xbd3af235u, 0x2ad7d2bbu, 0xeb86d391u};
  static constexpr std::uint8_t r[64] = {
      7,  12, 17, 22, 7,  12, 17, 22, 7,  12, 17, 22, 7,  12, 17, 22,
      5,  9,  14, 20, 5,  9,  14, 20, 5,  9,  14, 20, 5,  9,  14, 20,
      4,  11, 16, 23, 4,  11, 16, 23, 4,  11, 16, 23, 4,  11, 16, 23,
      6,  10, 15, 21, 6,  10, 15, 21, 6,  10, 15, 21, 6,  10, 15, 21};
  std::uint32_t w[16];
  std::memcpy(w, block, 64);
  std::uint32_t a = s->h[0], b = s->h[1], c = s->h[2], d = s->h[3];
  for (std::uint32_t i = 0; i < 64u; ++i) {
    std::uint32_t f, g;
    if (i < 16u) {
      f = (b & c) | ((~b) & d);
      g = i;
    } else if (i < 32u) {
      f = (d & b) | ((~d) & c);
      g = (5u * i + 1u) & 15u;
    } else if (i < 48u) {
      f = b ^ c ^ d;
      g = (3u * i + 5u) & 15u;
    } else {
      f = c ^ (b | (~d));
      g = (7u * i) & 15u;
    }
    const auto temp = d;
    d = c;
    c = b;
    b = b + rotl32(a + f + k[i] + w[g], r[i]);
    a = temp;
  }
  s->h[0] += a;
  s->h[1] += b;
  s->h[2] += c;
  s->h[3] += d;
}

void md5_update(Md5State *s, const void *data, std::uint32_t len) {
  const auto *p = static_cast<const std::uint8_t *>(data);
  s->total_bytes += len;
  while (len > 0u) {
    const auto take = (64u - s->buf_len < len) ? (64u - s->buf_len) : len;
    std::memcpy(s->buf + s->buf_len, p, take);
    s->buf_len += take;
    p += take;
    len -= take;
    if (s->buf_len == 64u) {
      md5_block(s, s->buf);
      s->buf_len = 0u;
    }
  }
}

void md5_final(Md5State *s, std::uint8_t out[16]) {
  const std::uint64_t total_bits = s->total_bytes * 8ull;
  std::uint8_t pad = 0x80u;
  md5_update(s, &pad, 1u);
  pad = 0u;
  while (s->buf_len != 56u) {
    md5_update(s, &pad, 1u);
  }
  md5_update(s, &total_bits, 8u);
  std::memcpy(out, s->h, 16u);
}

void fill_random_bytes(std::uint8_t *out, std::uint32_t len) {
  static std::uint32_t counter = 0;
  std::uint32_t pos = 0;
  while (pos < len) {
    Md5State md5;
    md5_init(&md5);
    const std::uint32_t tick = GetTickCount();
    const std::uint32_t pid = GetCurrentProcessId();
    const std::uint32_t tid = GetCurrentThreadId();
    const std::uint64_t tsc = __rdtsc();
    ++counter;
    md5_update(&md5, &tick, sizeof(tick));
    md5_update(&md5, &pid, sizeof(pid));
    md5_update(&md5, &tid, sizeof(tid));
    md5_update(&md5, &tsc, sizeof(tsc));
    md5_update(&md5, &counter, sizeof(counter));
    std::uint8_t digest[16];
    md5_final(&md5, digest);
    const auto chunk = (len - pos < 16u) ? (len - pos) : 16u;
    std::memcpy(out + pos, digest, chunk);
    pos += chunk;
  }
}

// --- Arbitrary-precision unsigned BigInt matching BigIntegerStorage (0x20 bytes) ---
struct BigInt {
  const void *vtable;
  std::uint32_t inline_limbs[4];
  std::uint32_t *limbs;
  std::uint16_t capacity;
  std::uint16_t used;
  std::uint8_t negative;
  std::uint8_t pad[3];
};
NR_ASSERT_LAYOUT_32((sizeof(BigInt) == 0x20), "");

void bigint_init(BigInt *b) {
  b->vtable = nullptr;
  b->inline_limbs[0] = 0;
  b->inline_limbs[1] = 0;
  b->inline_limbs[2] = 0;
  b->inline_limbs[3] = 0;
  b->limbs = b->inline_limbs;
  b->capacity = 4;
  b->used = 0;
  b->negative = 0;
}

void bigint_destroy(BigInt *b) {
  if (b->limbs != nullptr && b->limbs != b->inline_limbs) {
    delete_no_track_object_00401cf0(b->limbs);
  }
  b->limbs = b->inline_limbs;
  b->capacity = 4;
  b->used = 0;
  b->negative = 0;
}

void bigint_reserve(BigInt *b, std::uint16_t cap) {
  if (cap <= b->capacity) return;
  auto *mem = static_cast<std::uint32_t *>(
      allocate_no_track_object_00401d10(static_cast<std::uint32_t>(cap) * 4u));
  if (b->used > 0u) {
    std::memcpy(mem, b->limbs, static_cast<std::uint32_t>(b->used) * 4u);
  }
  if (b->limbs != b->inline_limbs) {
    delete_no_track_object_00401cf0(b->limbs);
  }
  b->limbs = mem;
  b->capacity = cap;
}

void bigint_trim(BigInt *b) {
  while (b->used > 0u && b->limbs[b->used - 1u] == 0u) {
    --b->used;
  }
}

void bigint_copy(BigInt *dst, const BigInt *src) {
  if (dst == src) return;
  bigint_reserve(dst, src->used);
  if (src->used > 0u) {
    std::memcpy(dst->limbs, src->limbs, static_cast<std::uint32_t>(src->used) * 4u);
  }
  dst->used = src->used;
  dst->negative = src->negative;
}

void bigint_set_u32(BigInt *b, std::uint32_t v) {
  if (v == 0u) {
    b->used = 0;
  } else {
    b->limbs[0] = v;
    b->used = 1;
  }
  b->negative = 0;
}

std::uint32_t bigint_bit_length(const BigInt *b) {
  if (b->used == 0u) return 0u;
  std::uint32_t top = b->limbs[b->used - 1u];
  std::uint32_t bits = static_cast<std::uint32_t>(b->used - 1u) * 32u;
  while (top != 0u) {
    top >>= 1u;
    ++bits;
  }
  return bits;
}

bool bigint_get_bit(const BigInt *b, std::uint32_t bit) {
  const std::uint32_t limb = bit >> 5u;
  if (limb >= b->used) return false;
  return ((b->limbs[limb] >> (bit & 31u)) & 1u) != 0u;
}

void bigint_from_bytes_be(BigInt *b, const std::uint8_t *data, std::uint32_t len) {
  while (len > 0u && *data == 0u) {
    ++data;
    --len;
  }
  if (len == 0u) {
    b->used = 0;
    b->negative = 0;
    return;
  }
  const auto limbs = static_cast<std::uint16_t>((len + 3u) / 4u);
  bigint_reserve(b, limbs);
  std::memset(b->limbs, 0, static_cast<std::uint32_t>(limbs) * 4u);
  for (std::uint32_t i = 0; i < len; ++i) {
    const std::uint32_t byte_idx = len - 1u - i;
    b->limbs[byte_idx >> 2u] |=
        static_cast<std::uint32_t>(data[i]) << ((byte_idx & 3u) * 8u);
  }
  b->used = limbs;
  b->negative = 0;
  bigint_trim(b);
}

void bigint_to_bytes_be(const BigInt *b, std::uint8_t *out, std::uint32_t out_len) {
  std::memset(out, 0, out_len);
  const std::uint32_t total_bytes = (bigint_bit_length(b) + 7u) / 8u;
  const std::uint32_t copy_bytes = (total_bytes < out_len) ? total_bytes : out_len;
  for (std::uint32_t i = 0; i < copy_bytes; ++i) {
    const std::uint32_t limb = b->limbs[i >> 2u];
    out[out_len - 1u - i] = static_cast<std::uint8_t>((limb >> ((i & 3u) * 8u)) & 0xffu);
  }
}

int bigint_cmp(const BigInt *a, const BigInt *b) {
  if (a->used != b->used) return (a->used < b->used) ? -1 : 1;
  for (int i = static_cast<int>(a->used) - 1; i >= 0; --i) {
    if (a->limbs[i] != b->limbs[i]) {
      return (a->limbs[i] < b->limbs[i]) ? -1 : 1;
    }
  }
  return 0;
}

void bigint_add(BigInt *out, const BigInt *a, const BigInt *b) {
  const std::uint16_t n = (a->used > b->used) ? a->used : b->used;
  BigInt res;
  bigint_init(&res);
  bigint_reserve(&res, static_cast<std::uint16_t>(n + 1u));
  std::uint64_t carry = 0;
  for (std::uint16_t i = 0; i < n; ++i) {
    const std::uint64_t av = (i < a->used) ? a->limbs[i] : 0ull;
    const std::uint64_t bv = (i < b->used) ? b->limbs[i] : 0ull;
    const std::uint64_t sum = av + bv + carry;
    res.limbs[i] = static_cast<std::uint32_t>(sum);
    carry = sum >> 32u;
  }
  res.used = n;
  if (carry != 0ull) {
    res.limbs[res.used++] = static_cast<std::uint32_t>(carry);
  }
  bigint_trim(&res);
  bigint_copy(out, &res);
  bigint_destroy(&res);
}

void bigint_sub(BigInt *out, const BigInt *a, const BigInt *b) {
  BigInt res;
  bigint_init(&res);
  bigint_reserve(&res, a->used);
  std::int64_t borrow = 0;
  for (std::uint16_t i = 0; i < a->used; ++i) {
    const std::int64_t av = static_cast<std::int64_t>(a->limbs[i]);
    const std::int64_t bv = (i < b->used) ? static_cast<std::int64_t>(b->limbs[i]) : 0ll;
    std::int64_t diff = av - bv - borrow;
    if (diff < 0) {
      diff += (1ll << 32);
      borrow = 1;
    } else {
      borrow = 0;
    }
    res.limbs[i] = static_cast<std::uint32_t>(diff);
  }
  res.used = a->used;
  bigint_trim(&res);
  bigint_copy(out, &res);
  bigint_destroy(&res);
}

void bigint_mul(BigInt *out, const BigInt *a, const BigInt *b) {
  if (a->used == 0u || b->used == 0u) {
    bigint_set_u32(out, 0u);
    return;
  }
  BigInt res;
  bigint_init(&res);
  const std::uint16_t total = static_cast<std::uint16_t>(a->used + b->used);
  bigint_reserve(&res, total);
  std::memset(res.limbs, 0, static_cast<std::uint32_t>(total) * 4u);
  for (std::uint16_t i = 0; i < a->used; ++i) {
    std::uint64_t carry = 0;
    for (std::uint16_t j = 0; j < b->used; ++j) {
      const std::uint64_t prod =
          static_cast<std::uint64_t>(a->limbs[i]) * b->limbs[j] +
          res.limbs[i + j] + carry;
      res.limbs[i + j] = static_cast<std::uint32_t>(prod);
      carry = prod >> 32u;
    }
    res.limbs[i + b->used] = static_cast<std::uint32_t>(carry);
  }
  res.used = total;
  bigint_trim(&res);
  bigint_copy(out, &res);
  bigint_destroy(&res);
}

void bigint_shl1(BigInt *b) {
  if (b->used == 0u) return;
  bigint_reserve(b, static_cast<std::uint16_t>(b->used + 1u));
  std::uint32_t carry = 0;
  for (std::uint16_t i = 0; i < b->used; ++i) {
    const std::uint32_t next_carry = b->limbs[i] >> 31u;
    b->limbs[i] = (b->limbs[i] << 1u) | carry;
    carry = next_carry;
  }
  if (carry != 0u) {
    b->limbs[b->used++] = carry;
  }
}

void bigint_divmod(BigInt *q_out, BigInt *r_out, const BigInt *a, const BigInt *m) {
  BigInt q, r;
  bigint_init(&q);
  bigint_init(&r);
  if (m->used == 0u || bigint_cmp(a, m) < 0) {
    if (q_out != nullptr) bigint_set_u32(q_out, 0u);
    if (r_out != nullptr) bigint_copy(r_out, a);
    bigint_destroy(&q);
    bigint_destroy(&r);
    return;
  }
  const std::uint32_t bits = bigint_bit_length(a);
  if (q_out != nullptr) {
    bigint_reserve(&q, a->used);
    std::memset(q.limbs, 0, static_cast<std::uint32_t>(a->used) * 4u);
    q.used = a->used;
  }
  for (int i = static_cast<int>(bits) - 1; i >= 0; --i) {
    bigint_shl1(&r);
    if (bigint_get_bit(a, static_cast<std::uint32_t>(i))) {
      if (r.used == 0u) {
        r.limbs[0] = 1u;
        r.used = 1u;
      } else {
        r.limbs[0] |= 1u;
      }
    }
    if (bigint_cmp(&r, m) >= 0) {
      bigint_sub(&r, &r, m);
      if (q_out != nullptr) {
        q.limbs[static_cast<std::uint32_t>(i) >> 5u] |=
            (1u << (static_cast<std::uint32_t>(i) & 31u));
      }
    }
  }
  if (q_out != nullptr) {
    bigint_trim(&q);
    bigint_copy(q_out, &q);
  }
  if (r_out != nullptr) {
    bigint_trim(&r);
    bigint_copy(r_out, &r);
  }
  bigint_destroy(&q);
  bigint_destroy(&r);
}

void bigint_mod(BigInt *out, const BigInt *a, const BigInt *m) {
  bigint_divmod(nullptr, out, a, m);
}

void bigint_mulmod(BigInt *out, const BigInt *a, const BigInt *b, const BigInt *m) {
  BigInt prod;
  bigint_init(&prod);
  bigint_mul(&prod, a, b);
  bigint_mod(out, &prod, m);
  bigint_destroy(&prod);
}

void bigint_powmod(BigInt *out, const BigInt *base_val, const BigInt *exp, const BigInt *m) {
  BigInt result, b;
  bigint_init(&result);
  bigint_init(&b);
  bigint_set_u32(&result, 1u);
  bigint_mod(&b, base_val, m);
  const std::uint32_t bits = bigint_bit_length(exp);
  for (std::uint32_t i = 0; i < bits; ++i) {
    if (bigint_get_bit(exp, i)) {
      bigint_mulmod(&result, &result, &b, m);
    }
    bigint_mulmod(&b, &b, &b, m);
  }
  bigint_copy(out, &result);
  bigint_destroy(&b);
  bigint_destroy(&result);
}

bool bigint_modinv(BigInt *out, const BigInt *a, const BigInt *m) {
  if (a->used == 0u || m->used == 0u) return false;
  BigInt old_r, r, old_t, t, q, next_r, prod, next_t;
  bigint_init(&old_r);
  bigint_init(&r);
  bigint_init(&old_t);
  bigint_init(&t);
  bigint_init(&q);
  bigint_init(&next_r);
  bigint_init(&prod);
  bigint_init(&next_t);
  bigint_copy(&old_r, m);
  bigint_mod(&r, a, m);
  bigint_set_u32(&old_t, 0u);
  bigint_set_u32(&t, 1u);
  bool t_neg = false;
  bool old_t_neg = false;
  while (r.used != 0u) {
    bigint_divmod(&q, &next_r, &old_r, &r);
    bigint_mul(&prod, &q, &t);
    // next_t = old_t - q * t (signed)
    bool next_t_neg = false;
    if (old_t_neg == t_neg) {
      if (bigint_cmp(&old_t, &prod) >= 0) {
        bigint_sub(&next_t, &old_t, &prod);
        next_t_neg = old_t_neg;
      } else {
        bigint_sub(&next_t, &prod, &old_t);
        next_t_neg = !old_t_neg;
      }
    } else {
      bigint_add(&next_t, &old_t, &prod);
      next_t_neg = old_t_neg;
    }
    bigint_copy(&old_r, &r);
    bigint_copy(&r, &next_r);
    bigint_copy(&old_t, &t);
    old_t_neg = t_neg;
    bigint_copy(&t, &next_t);
    t_neg = next_t_neg;
  }
  bool ok = (old_r.used == 1u && old_r.limbs[0] == 1u);
  if (ok) {
    bigint_mod(&old_t, &old_t, m);
    if (old_t_neg && old_t.used != 0u) {
      bigint_sub(out, m, &old_t);
    } else {
      bigint_copy(out, &old_t);
    }
  }
  bigint_destroy(&next_t);
  bigint_destroy(&prod);
  bigint_destroy(&next_r);
  bigint_destroy(&q);
  bigint_destroy(&t);
  bigint_destroy(&old_t);
  bigint_destroy(&r);
  bigint_destroy(&old_r);
  return ok;
}

// --- ASN.1 DER reader (006A2420..006A2A40) ---
struct DerCursor {
  const std::uint8_t *data;
  std::uint32_t len;
  std::uint32_t pos;
};

bool der_read_length(DerCursor *c, std::uint32_t *out_len) {
  if (c->pos >= c->len) return false;
  const std::uint8_t first = c->data[c->pos++];
  if ((first & 0x80u) == 0u) {
    *out_len = first;
    return true;
  }
  const std::uint32_t octets = first & 0x7fu;
  if (octets == 0u || octets > 4u || c->pos + octets > c->len) return false;
  std::uint32_t val = 0;
  for (std::uint32_t i = 0; i < octets; ++i) {
    val = (val << 8u) | c->data[c->pos++];
  }
  *out_len = val;
  return true;
}

bool der_read_integer(DerCursor *c, BigInt *out) {
  if (c->pos >= c->len || c->data[c->pos++] != 0x02u) return false;
  std::uint32_t n = 0;
  if (!der_read_length(c, &n) || c->pos + n > c->len) return false;
  bigint_from_bytes_be(out, c->data + c->pos, n);
  c->pos += n;
  return true;
}

// --- WONAPI ElGamal layout (0x1A8 bytes, embedded at AuthCert + 0x20) ---
inline BigInt *elgamal_p(std::uint8_t *eg) { return reinterpret_cast<BigInt *>(eg + 0xd8); }
inline BigInt *elgamal_q(std::uint8_t *eg) { return reinterpret_cast<BigInt *>(eg + 0xf8); }
inline BigInt *elgamal_g(std::uint8_t *eg) { return reinterpret_cast<BigInt *>(eg + 0x118); }
inline BigInt *elgamal_y(std::uint8_t *eg) { return reinterpret_cast<BigInt *>(eg + 0x138); }
inline BigInt *elgamal_x(std::uint8_t *eg) { return reinterpret_cast<BigInt *>(eg + 0x158); }
inline BigInt *elgamal_mu(std::uint8_t *eg) { return reinterpret_cast<BigInt *>(eg + 0x178); }

// Main 006A04F0: ElGamal default constructor
void elgamal_construct_006a04f0(std::uint8_t *eg) {
  std::memset(eg, 0, 0xd8u);
  bigint_init(elgamal_p(eg));
  bigint_init(elgamal_q(eg));
  bigint_init(elgamal_g(eg));
  bigint_init(elgamal_y(eg));
  bigint_init(elgamal_x(eg));
  bigint_init(elgamal_mu(eg));
  *reinterpret_cast<std::uint32_t *>(eg + 0x198) = 0;
  *reinterpret_cast<std::uint32_t *>(eg + 0x19c) = 0;
  eg[0x1a0] = 0;
  eg[0x1a1] = 0;
}

void elgamal_destroy_fields(std::uint8_t *eg) {
  bigint_destroy(elgamal_mu(eg));
  bigint_destroy(elgamal_x(eg));
  bigint_destroy(elgamal_y(eg));
  bigint_destroy(elgamal_g(eg));
  bigint_destroy(elgamal_q(eg));
  bigint_destroy(elgamal_p(eg));
  raw_string_release(reinterpret_cast<RawByteString *>(eg + 0xb8));
  raw_string_release(reinterpret_cast<RawByteString *>(eg + 0x10));
  raw_string_release(reinterpret_cast<RawByteString *>(eg + 0x00));
}

// Main 006A0A90: ElGamal::SetPublicKey(const void* der_bytes, uint32_t len)
bool elgamal_set_public_key_006a0a90(std::uint8_t *eg, const void *data, std::uint32_t len) {
  eg[0x1a0] = 0;
  eg[0x1a1] = 0;
  if (data == nullptr || len == 0u) return false;
  DerCursor cur{static_cast<const std::uint8_t *>(data), len, 0u};
  if (cur.pos < cur.len && cur.data[cur.pos] == 0x30u) {
    ++cur.pos;
    std::uint32_t seq_len = 0;
    if (!der_read_length(&cur, &seq_len)) return false;
  }
  if (!der_read_integer(&cur, elgamal_p(eg))) return false;
  if (!der_read_integer(&cur, elgamal_q(eg))) return false;
  if (!der_read_integer(&cur, elgamal_g(eg))) return false;
  if (!der_read_integer(&cur, elgamal_y(eg))) return false;
  const std::uint32_t bits = bigint_bit_length(elgamal_p(eg));
  *reinterpret_cast<std::uint32_t *>(eg + 0x19c) = bits / 8u;
  eg[0x1a1] = 1u;
  return true;
}

// Main 006A1C70: ElGamal::EncryptBlock(const BigInt& m, BigInt out[2])
bool elgamal_encrypt_block_006a1c70(std::uint8_t *eg, const BigInt *m, BigInt out[2]) {
  const auto *p = elgamal_p(eg);
  const auto *g = elgamal_g(eg);
  const auto *y = elgamal_y(eg);
  const std::uint32_t p_bits = bigint_bit_length(p);
  if (p_bits < 16u) return false;
  const std::uint32_t k_bytes = (p_bits - 1u) / 8u;
  std::uint8_t k_buf[256];
  if (k_bytes == 0u || k_bytes > sizeof(k_buf)) return false;
  BigInt k, yk;
  bigint_init(&k);
  bigint_init(&yk);
  do {
    fill_random_bytes(k_buf, k_bytes);
    k_buf[0] &= 0x7fu;
    k_buf[k_bytes - 1u] |= 1u;
    bigint_from_bytes_be(&k, k_buf, k_bytes);
  } while (k.used == 0u || bigint_cmp(&k, p) >= 0);
  bigint_powmod(&out[0], g, &k, p);
  bigint_powmod(&yk, y, &k, p);
  bigint_mulmod(&out[1], m, &yk, p);
  bigint_destroy(&yk);
  bigint_destroy(&k);
  return true;
}

// Main 006A1E40: ElGamal::DecryptBlock(const BigInt& a, const BigInt& b, BigInt& out)
bool elgamal_decrypt_block_006a1e40(std::uint8_t *eg, const BigInt *a,
                                    const BigInt *b, BigInt *out) {
  const auto *p = elgamal_p(eg);
  const auto *x = elgamal_x(eg);
  BigInt ax, inv;
  bigint_init(&ax);
  bigint_init(&inv);
  bigint_powmod(&ax, a, x, p);
  const bool ok = bigint_modinv(&inv, &ax, p);
  if (ok) {
    bigint_mulmod(out, b, &inv, p);
  }
  bigint_destroy(&inv);
  bigint_destroy(&ax);
  return ok;
}

// Main 006A15D0 + 006A2270: ElGamal/DSA signature verification over MD5(msg)
bool elgamal_verify_006a15d0(std::uint8_t *eg, const void *msg, std::uint32_t msg_len,
                             const void *sig, std::uint32_t sig_len) {
  if (eg[0x1a1] == 0u || msg == nullptr || sig == nullptr || sig_len == 0u) {
    return false;
  }
  std::uint8_t digest[16];
  Md5State md5;
  md5_init(&md5);
  md5_update(&md5, msg, msg_len);
  md5_final(&md5, digest);

  BigInt h, r, s;
  bigint_init(&h);
  bigint_init(&r);
  bigint_init(&s);
  bigint_from_bytes_be(&h, digest, 16u);

  DerCursor cur{static_cast<const std::uint8_t *>(sig), sig_len, 0u};
  if (cur.pos < cur.len && cur.data[cur.pos] == 0x30u) {
    ++cur.pos;
    std::uint32_t seq_len = 0;
    if (!der_read_length(&cur, &seq_len)) {
      bigint_destroy(&s);
      bigint_destroy(&r);
      bigint_destroy(&h);
      return false;
    }
  }
  bool ok = der_read_integer(&cur, &r) && der_read_integer(&cur, &s);
  if (ok) {
    const auto *p = elgamal_p(eg);
    const auto *q = elgamal_q(eg);
    const auto *g = elgamal_g(eg);
    const auto *y = elgamal_y(eg);
    BigInt w, u1, u2, gu1, yu2, v;
    bigint_init(&w);
    bigint_init(&u1);
    bigint_init(&u2);
    bigint_init(&gu1);
    bigint_init(&yu2);
    bigint_init(&v);
    ok = bigint_modinv(&w, &s, q);
    if (ok) {
      bigint_mulmod(&u1, &h, &w, q);
      bigint_mulmod(&u2, &r, &w, q);
      bigint_powmod(&gu1, g, &u1, p);
      bigint_powmod(&yu2, y, &u2, p);
      bigint_mulmod(&v, &gu1, &yu2, p);
      bigint_mod(&v, &v, q);
      ok = (bigint_cmp(&v, &r) == 0);
    }
    bigint_destroy(&v);
    bigint_destroy(&yu2);
    bigint_destroy(&gu1);
    bigint_destroy(&u2);
    bigint_destroy(&u1);
    bigint_destroy(&w);
  }
  bigint_destroy(&s);
  bigint_destroy(&r);
  bigint_destroy(&h);
  return ok;
}

// --- WONAPI WriteBuffer helpers (00658EA0, 00658F60) ---
void write_protocol_length_00658ea0(void *writer, std::uint32_t value,
                                    std::uint32_t length_field_size) {
  switch (length_field_size & 0xffu) {
  case 1u:
    write_protocol_stream_byte_00658e40(writer, nullptr, static_cast<std::uint8_t>(value));
    break;
  case 2u:
    lower_protocol_00658e70(writer, nullptr, value);
    break;
  case 4u:
    lower_protocol_00658e80(writer, nullptr, value);
    break;
  default:
    break;
  }
}

void write_protocol_buffer_00658f60(void *writer, const void *byte_buffer,
                                    std::uint32_t length_field_size) {
  std::uint32_t size = 0;
  if (byte_buffer != nullptr) {
    size = *reinterpret_cast<const std::uint32_t *>(
        static_cast<const std::uint8_t *>(byte_buffer) + 0x0c);
  }
  write_protocol_length_00658ea0(writer, size, length_field_size);
  if (byte_buffer != nullptr && size > 0u) {
    const auto data = *reinterpret_cast<const std::uint32_t *>(
        static_cast<const std::uint8_t *>(byte_buffer) + 8);
    lower_protocol_00658db0(writer, nullptr, data, size);
  }
}

// --- Main 006A0370: Blowfish::Create(int key_len) ---
bool create_blowfish_key_006a0370(void *blowfish, std::int32_t key_len) {
  if (key_len < 5 || key_len > 0x38) return false;
  std::uint8_t key_bytes[0x38];
  fill_random_bytes(key_bytes, static_cast<std::uint32_t>(key_len));
  return (lower_protocol_0069ee00(blowfish, nullptr,
                                  nr::platform::ptr_to_u32(key_bytes),
                                  static_cast<std::uint32_t>(key_len)) &
          0xffu) != 0u;
}

// --- AuthBase / AuthCertificate / Auth2Certificate / AuthSession vtable methods ---

// Main 0065F1C0: AuthBase::AuthBase(const void* data, uint32_t len)
void auth_base_construct_0065f1c0(std::uint8_t *self, const void *data, std::uint32_t len) {
  *reinterpret_cast<std::uint32_t *>(self + 4) = 0;
  *reinterpret_cast<std::uint32_t *>(self + 8) = 0;
  self[0x18] = 0;
  if (data != nullptr && len != 0u) {
    auto *buf = allocate_no_track_object_00401d10(0x10u);
    std::uint32_t constructed = 0;
    if (buf != nullptr) {
      constructed = construct_protocol_result_0064def0(
          buf, nullptr, nr::platform::ptr_to_u32(data), len, 0u);
    }
    if (constructed != 0u) {
      InterlockedIncrement(reinterpret_cast<volatile LONG *>(constructed + 4u));
    }
    *reinterpret_cast<std::uint32_t *>(self + 8) = constructed;
  }
}

// Main 0065F2B0: AuthBase::~AuthBase()
void auth_base_destroy_0065f2b0(std::uint8_t *self) {
  const auto buf = *reinterpret_cast<std::uint32_t *>(self + 8);
  release_payload_reference(buf);
  *reinterpret_cast<std::uint32_t *>(self + 8) = 0;
}

// Main 0065F460: AuthBase::UnpackHeader(ReadBuffer* reader)
std::uint8_t auth_base_unpack_header_0065f460(std::uint8_t *self, void *reader) {
  *reinterpret_cast<std::uint16_t *>(self + 0x0e) =
      static_cast<std::uint16_t>(read_protocol_word_00651640(reader, nullptr));
  *reinterpret_cast<std::uint32_t *>(self + 0x10) = read_protocol_dword_00651650(reader, nullptr);
  *reinterpret_cast<std::uint32_t *>(self + 0x14) = read_protocol_dword_00651650(reader, nullptr);
  return 1u;
}

// Main 0065F490: AuthCertificate::~AuthCertificate()
void auth_certificate_destroy_0065f490(std::uint8_t *self) {
  elgamal_destroy_fields(self + 0x20);
  auth_base_destroy_0065f2b0(self);
}

// Main 0065F670: AuthCertificate::`scalar deleting destructor'
void *__fastcall auth_certificate_deleting_dtor_0065f670(void *object, void *, std::uint32_t flags) {
  auth_certificate_destroy_0065f490(static_cast<std::uint8_t *>(object));
  if ((flags & 1u) != 0u) {
    delete_no_track_object_00401cf0(object);
  }
  return object;
}

// Main 0065F690: AuthCertificate::UnpackHook(ReadBuffer* reader)
std::uint8_t __fastcall auth_certificate_unpack_0065f690(void *object, void *, void *reader) {
  auto *const self = static_cast<std::uint8_t *>(object);
  if (auth_base_unpack_header_0065f460(self, reader) == 0u) return 0u;
  *reinterpret_cast<std::uint32_t *>(self + 0x1c) = read_protocol_dword_00651650(reader, nullptr);
  *reinterpret_cast<std::uint32_t *>(self + 0x1c8) = read_protocol_dword_00651650(reader, nullptr);
  *reinterpret_cast<std::uint16_t *>(self + 0x1cc) =
      static_cast<std::uint16_t>(read_protocol_word_00651640(reader, nullptr));
  const std::uint32_t key_len = read_protocol_word_00651640(reader, nullptr) & 0xffffu;
  const void *key_bytes = take_protocol_bytes_006514f0(reader, nullptr, key_len);
  return elgamal_set_public_key_006a0a90(self + 0x20, key_bytes, key_len) ? 1u : 0u;
}

// Main 0065F700: AuthCertificate::CheckAccess(userId, communityId, trustLevel)
std::uint8_t __fastcall auth_certificate_check_0065f700(
    void *object, void *, std::uint32_t user_id, std::uint32_t community_id, std::uint16_t trust) {
  const auto *const self = static_cast<const std::uint8_t *>(object);
  if (user_id != 0u && *reinterpret_cast<const std::uint32_t *>(self + 0x1c) != user_id) {
    return 0u;
  }
  if (community_id != 0u &&
      *reinterpret_cast<const std::uint32_t *>(self + 0x1c8) != community_id) {
    return 0u;
  }
  return (*reinterpret_cast<const std::uint16_t *>(self + 0x1cc) >= trust) ? 1u : 0u;
}

// Dinkumware RB-tree helpers for Auth2Certificate (+0x1D8, +0x1EC, +0x200, +0x214)
void destroy_rb_subtree(std::uint8_t *node, std::uint32_t node_bytes, int kind) {
  if (node == nullptr || node[node_bytes - 3u] != 0u) return;
  destroy_rb_subtree(*reinterpret_cast<std::uint8_t **>(node + 0), node_bytes, kind);
  destroy_rb_subtree(*reinterpret_cast<std::uint8_t **>(node + 8), node_bytes, kind);
  if (kind == 1) {
    raw_string_release(reinterpret_cast<RawByteString *>(node + 0x0c));
    raw_string_release(reinterpret_cast<RawByteString *>(node + 0x1c));
  } else if (kind == 2) {
    release_payload_reference(*reinterpret_cast<std::uint32_t *>(node + 0x10));
  }
  delete_no_track_object_00401cf0(node);
}

void destroy_rb_tree(std::uint8_t *tree, std::uint32_t node_bytes, int kind) {
  auto *head = *reinterpret_cast<std::uint8_t **>(tree + 4);
  auto *sentinel = *reinterpret_cast<std::uint8_t **>(tree + 8);
  if (head != nullptr) {
    auto *root = *reinterpret_cast<std::uint8_t **>(head + 4);
    destroy_rb_subtree(root, node_bytes, kind);
    delete_no_track_object_00401cf0(head);
  }
  if (sentinel != nullptr) {
    delete_no_track_object_00401cf0(sentinel);
  }
  *reinterpret_cast<std::uint32_t *>(tree + 4) = 0;
  *reinterpret_cast<std::uint32_t *>(tree + 8) = 0;
  *reinterpret_cast<std::uint32_t *>(tree + 16) = 0;
}

std::uint8_t *rb_find_or_insert_u32(std::uint8_t *tree, std::uint32_t node_bytes,
                                    std::uint32_t key) {
  auto *head = *reinterpret_cast<std::uint8_t **>(tree + 4);
  auto *sentinel = *reinterpret_cast<std::uint8_t **>(tree + 8);
  auto *parent = head;
  auto *cur = *reinterpret_cast<std::uint8_t **>(head + 4);
  bool go_left = true;
  while (cur != nullptr && cur[node_bytes - 3u] == 0u) {
    parent = cur;
    const auto cur_key = *reinterpret_cast<std::uint32_t *>(cur + 0x0c);
    if (key == cur_key) return cur;
    go_left = (key < cur_key);
    cur = *reinterpret_cast<std::uint8_t **>(cur + (go_left ? 0u : 8u));
  }
  auto *node = static_cast<std::uint8_t *>(allocate_no_track_object_00401d10(node_bytes));
  std::memset(node, 0, node_bytes);
  *reinterpret_cast<std::uint8_t **>(node + 0) = sentinel;
  *reinterpret_cast<std::uint8_t **>(node + 4) = parent;
  *reinterpret_cast<std::uint8_t **>(node + 8) = sentinel;
  *reinterpret_cast<std::uint32_t *>(node + 0x0c) = key;
  node[node_bytes - 4u] = 1u;
  node[node_bytes - 3u] = 0u;
  if (parent == head) {
    *reinterpret_cast<std::uint8_t **>(head + 4) = node;
    *reinterpret_cast<std::uint8_t **>(head + 0) = node;
    *reinterpret_cast<std::uint8_t **>(head + 8) = node;
  } else {
    *reinterpret_cast<std::uint8_t **>(parent + (go_left ? 0u : 8u)) = node;
    auto *leftmost = *reinterpret_cast<std::uint8_t **>(head + 0);
    auto *rightmost = *reinterpret_cast<std::uint8_t **>(head + 8);
    if (go_left && parent == leftmost) {
      *reinterpret_cast<std::uint8_t **>(head + 0) = node;
    }
    if (!go_left && parent == rightmost) {
      *reinterpret_cast<std::uint8_t **>(head + 8) = node;
    }
  }
  ++(*reinterpret_cast<std::uint32_t *>(tree + 16));
  return node;
}

std::uint8_t *rb_next_node(std::uint8_t *node, std::uint8_t *head, std::uint32_t node_bytes) {
  auto *right = *reinterpret_cast<std::uint8_t **>(node + 8);
  if (right != nullptr && right[node_bytes - 3u] == 0u) {
    node = right;
    for (;;) {
      auto *left = *reinterpret_cast<std::uint8_t **>(node + 0);
      if (left == nullptr || left[node_bytes - 3u] != 0u) break;
      node = left;
    }
    return node;
  }
  auto *parent = *reinterpret_cast<std::uint8_t **>(node + 4);
  while (parent != head && node == *reinterpret_cast<std::uint8_t **>(parent + 8)) {
    node = parent;
    parent = *reinterpret_cast<std::uint8_t **>(parent + 4);
  }
  return parent;
}

void read_length_prefixed_string(void *reader, RawByteString *out) {
  const std::uint32_t n = read_protocol_word_00651640(reader, nullptr) & 0xffffu;
  const auto *bytes = static_cast<const std::uint8_t *>(take_protocol_bytes_006514f0(reader, nullptr, n));
  raw_string_assign_bytes(out, bytes, n);
}

// Main 0065F740: Auth2Certificate::~Auth2Certificate()
void auth2_certificate_destroy_0065f740(std::uint8_t *self) {
  destroy_rb_tree(self + 0x214, 0x18u, 0);
  destroy_rb_tree(self + 0x200, 0x18u, 2);
  destroy_rb_tree(self + 0x1ec, 0x30u, 1);
  destroy_rb_tree(self + 0x1d8, 0x18u, 0);
  raw_string_release(reinterpret_cast<RawByteString *>(self + 0x1c8));
  auth_certificate_destroy_0065f490(self);
}

// Main 0065FA70: Auth2Certificate::`scalar deleting destructor'
void *__fastcall auth2_certificate_deleting_dtor_0065fa70(void *object, void *, std::uint32_t flags) {
  auth2_certificate_destroy_0065f740(static_cast<std::uint8_t *>(object));
  if ((flags & 1u) != 0u) {
    delete_no_track_object_00401cf0(object);
  }
  return object;
}

// Main 0065FCF0: Auth2Certificate::UnpackHook(ReadBuffer* reader)
std::uint8_t __fastcall auth2_certificate_unpack_0065fcf0(void *object, void *, void *reader) {
  auto *const self = static_cast<std::uint8_t *>(object);
  if (auth_base_unpack_header_0065f460(self, reader) == 0u) return 0u;
  const std::uint32_t num_blocks = read_protocol_word_00651640(reader, nullptr) & 0xffffu;
  for (std::uint32_t i = 0; i < num_blocks; ++i) {
    const std::uint32_t block_type = read_protocol_word_00651640(reader, nullptr) & 0xffffu;
    const std::uint32_t block_len = read_protocol_word_00651640(reader, nullptr) & 0xffffu;
    const std::uint32_t start_pos = *reinterpret_cast<const std::uint32_t *>(reader);
    if (block_type == 0u) {
      *reinterpret_cast<std::uint32_t *>(self + 0x1c) = read_protocol_dword_00651650(reader, nullptr);
      const std::uint32_t key_len = read_protocol_word_00651640(reader, nullptr) & 0xffffu;
      const void *key_bytes = take_protocol_bytes_006514f0(reader, nullptr, key_len);
      if (!elgamal_set_public_key_006a0a90(self + 0x20, key_bytes, key_len)) {
        return 0u;
      }
      read_length_prefixed_string(reader, reinterpret_cast<RawByteString *>(self + 0x1c8));
      const std::uint32_t comm_count = read_protocol_byte_00651630(reader, nullptr) & 0xffu;
      for (std::uint32_t c = 0; c < comm_count; ++c) {
        const std::uint32_t comm_id = read_protocol_dword_00651650(reader, nullptr);
        auto *node = rb_find_or_insert_u32(self + 0x1d8, 0x18u, comm_id);
        *reinterpret_cast<std::uint16_t *>(node + 0x10) =
            static_cast<std::uint16_t>(read_protocol_word_00651640(reader, nullptr));
      }
    } else if (block_type == 1u) {
      const std::uint32_t data_id = read_protocol_dword_00651650(reader, nullptr);
      const std::uint32_t data_len = read_protocol_word_00651640(reader, nullptr) & 0xffffu;
      const void *data_bytes = take_protocol_bytes_006514f0(reader, nullptr, data_len);
      std::uint32_t buf_ref = 0;
      if (auto *raw = allocate_no_track_object_00401d10(0x10u)) {
        buf_ref = construct_protocol_result_0064def0(
            raw, nullptr, nr::platform::ptr_to_u32(data_bytes), data_len, 0u);
      }
      auto *node = rb_find_or_insert_u32(self + 0x200, 0x18u, data_id);
      lower_protocol_006724d0(node + 0x10, nullptr, buf_ref);
    } else if (block_type == 2u) {
      RawByteString k, v;
      raw_string_init(&k);
      raw_string_init(&v);
      read_length_prefixed_string(reader, &k);
      read_length_prefixed_string(reader, &v);
      raw_string_release(&v);
      raw_string_release(&k);
    } else if (block_type == 3u) {
      const std::uint32_t nick_id = read_protocol_dword_00651650(reader, nullptr);
      (void)rb_find_or_insert_u32(self + 0x214, 0x18u, nick_id);
    }
    const std::uint32_t cur_pos = *reinterpret_cast<const std::uint32_t *>(reader);
    if (cur_pos < start_pos + block_len) {
      (void)take_protocol_bytes_006514f0(reader, nullptr, (start_pos + block_len) - cur_pos);
    }
  }
  return 1u;
}

// Main 00660090: Auth2Certificate::CheckAccess(userId, communityId, trustLevel)
std::uint8_t __fastcall auth2_certificate_check_00660090(
    void *object, void *, std::uint32_t user_id, std::uint32_t community_id, std::uint16_t trust) {
  auto *const self = static_cast<std::uint8_t *>(object);
  if (user_id != 0u && *reinterpret_cast<const std::uint32_t *>(self + 0x1c) != user_id) {
    return 0u;
  }
  auto *head = *reinterpret_cast<std::uint8_t **>(self + 0x1dc);
  if (head == nullptr) return 0u;
  if (community_id != 0u) {
    auto *cur = *reinterpret_cast<std::uint8_t **>(head + 4);
    while (cur != nullptr && cur[0x15] == 0u) {
      const auto k = *reinterpret_cast<const std::uint32_t *>(cur + 0x0c);
      if (k == community_id) {
        return (*reinterpret_cast<const std::uint16_t *>(cur + 0x10) >= trust) ? 1u : 0u;
      }
      cur = *reinterpret_cast<std::uint8_t **>(cur + ((community_id < k) ? 0u : 8u));
    }
    return 0u;
  }
  auto *cur = *reinterpret_cast<std::uint8_t **>(head + 0);
  while (cur != head) {
    if (*reinterpret_cast<const std::uint16_t *>(cur + 0x10) >= trust) {
      return 1u;
    }
    cur = rb_next_node(cur, head, 0x18u);
  }
  return 0u;
}

// Main 00665F20 + 00665F40: AuthSession::`scalar deleting destructor'
void *__fastcall auth_session_deleting_dtor_00665f20(void *object, void *, std::uint32_t flags) {
  auto *const self = static_cast<std::uint8_t *>(object);
  raw_string_release(reinterpret_cast<RawByteString *>(self + 0x106c));
  raw_string_release(reinterpret_cast<RawByteString *>(self + 0x105c));
  if ((flags & 1u) != 0u) {
    delete_no_track_object_00401cf0(object);
  }
  return object;
}

} // namespace

// Main 006652B0: AuthCertBase constructor (AuthBase + ElGamal).
std::uint32_t __fastcall lower_protocol_006652b0(void *object, void *,
                                                 std::uint32_t data,
                                                 std::uint32_t length) {
  auto *const self = static_cast<std::uint8_t *>(object);
  auth_base_construct_0065f1c0(self, reinterpret_cast<const void *>(data), length);
  *reinterpret_cast<std::uint32_t *>(self + 0x1c) = 0;
  elgamal_construct_006a04f0(self + 0x20);
  return nr::platform::ptr_to_u32(self);
}

// Main 006657D0 -> 00665C00: AuthContext::VerifyCertificate(AuthCertificate*).
std::uint32_t __fastcall lower_protocol_006657d0(void *object, void *,
                                                 std::uint32_t cert_arg) {
  auto *const context = static_cast<std::uint8_t *>(object);
  auto *const pub_block = *reinterpret_cast<std::uint8_t **>(context + 0x10);
  auto *const cert = reinterpret_cast<std::uint8_t *>(cert_arg);
  if (pub_block == nullptr || pub_block[0x18] == 0u || cert == nullptr || cert[0x18] == 0u) {
    return 0u;
  }
  auto *const list_head = *reinterpret_cast<std::uint8_t **>(pub_block + 0x20);
  if (list_head == nullptr) return 0u;
  auto *const cert_buf = *reinterpret_cast<std::uint8_t **>(cert + 8);
  if (cert_buf == nullptr) return 0u;
  const std::uint32_t body_len = *reinterpret_cast<const std::uint16_t *>(cert + 0x0c);
  const std::uint32_t total_len = *reinterpret_cast<const std::uint32_t *>(cert_buf + 0x0c);
  const auto *raw_data = *reinterpret_cast<const std::uint8_t *const *>(cert_buf + 8);
  if (total_len <= body_len || raw_data == nullptr) return 0u;
  const std::uint32_t sig_len = total_len - body_len;
  const void *sig_data = raw_data + body_len;

  for (auto *node = *reinterpret_cast<std::uint8_t **>(list_head); node != list_head;
       node = *reinterpret_cast<std::uint8_t **>(node)) {
    if (elgamal_verify_006a15d0(node + 8, raw_data, body_len, sig_data, sig_len)) {
      return 1u;
    }
  }
  return 0u;
}

// Main 0066BF70..0066C1CF: AuthPeerData::BuildChallenge2(ByteBufferPtr& out).
std::uint32_t __fastcall lower_protocol_0066bf70(void *object, void *,
                                                 std::uint32_t out_slot_arg) {
  auto *const self = static_cast<std::uint8_t *>(object);
  alignas(4) std::uint8_t outer[0x1c]{};
  lower_protocol_00658c10(outer, nullptr, self[0x2170], 1u);
  lower_protocol_00658e80(outer, nullptr, 0xcbu);
  lower_protocol_00658e80(outer, nullptr, 0x33u);

  (void)create_blowfish_key_006a0370(self + 0x10bc, 8);

  alignas(4) std::uint8_t inner[0x1c]{};
  lower_protocol_00658c10(inner, nullptr, 0u, 1u);
  const auto key_len = *reinterpret_cast<const std::uint32_t *>(self + 0x211c);
  lower_protocol_00658e70(inner, nullptr, key_len);
  auto key_ptr = *reinterpret_cast<const std::uint32_t *>(self + 0x2118);
  if (key_ptr == 0u) {
    key_ptr = nr::platform::ptr_to_u32(worker_protocol_view_006fc618);
  }
  lower_protocol_00658db0(inner, nullptr, key_ptr, key_len);

  auto *const peer_cert = *reinterpret_cast<std::uint8_t **>(self + 0x2174);
  const auto inner_len = *reinterpret_cast<const std::uint32_t *>(inner + 0x0c);
  const auto inner_data = *reinterpret_cast<const std::uint32_t *>(inner + 0x10);
  std::uint32_t encrypted_buf = 0;
  lower_protocol_006a0bf0(peer_cert + 0x20, nullptr,
                          nr::platform::ptr_to_u32(&encrypted_buf),
                          inner_data, inner_len);
  if (encrypted_buf == 0u) {
    lower_protocol_00658c60(inner, nullptr);
    lower_protocol_00658c60(outer, nullptr);
    return 0x186d2u;
  }

  const auto enc_len =
      *reinterpret_cast<const std::uint16_t *>(encrypted_buf + 0x0cu);
  lower_protocol_00658e70(outer, nullptr, enc_len);
  const auto enc_full_len =
      *reinterpret_cast<const std::uint32_t *>(encrypted_buf + 0x0cu);
  const auto enc_data =
      *reinterpret_cast<const std::uint32_t *>(encrypted_buf + 0x08u);
  lower_protocol_00658db0(outer, nullptr, enc_data, enc_full_len);

  auto *const context = *reinterpret_cast<std::uint8_t **>(self);
  auto *const local_cert =
      *reinterpret_cast<std::uint8_t **>(context + ((self[0x217c] != 0u) ? 0x0cu : 0x08u));
  std::uint32_t cert_raw = 0;
  if (local_cert != nullptr) {
    cert_raw = *reinterpret_cast<const std::uint32_t *>(local_cert + 8);
    if (cert_raw != 0u) {
      InterlockedIncrement(reinterpret_cast<volatile LONG *>(cert_raw + 4u));
    }
  }
  write_protocol_buffer_00658f60(outer, reinterpret_cast<const void *>(cert_raw), 2u);
  release_payload_reference(cert_raw);

  std::uint32_t result_buf = 0;
  lower_protocol_00659070(outer, nullptr, nr::platform::ptr_to_u32(&result_buf), 1u);
  lower_protocol_006724d0(reinterpret_cast<void *>(out_slot_arg), nullptr, result_buf);
  release_payload_reference(result_buf);
  release_payload_reference(encrypted_buf);
  lower_protocol_00658c60(inner, nullptr);
  lower_protocol_00658c60(outer, nullptr);
  return 0u;
}

// Main 0066F350..0066F455: basic_string<uint8_t>::erase(pos, count).
std::uint32_t __fastcall lower_protocol_0066f350(void *object, void *,
                                                 std::uint32_t pos,
                                                 std::uint32_t count) {
  auto *const s = static_cast<RawByteString *>(object);
  if (s->len < pos) {
    throw_native_string_position_006d9f3c();
  }
  const std::uint32_t avail = s->len - pos;
  if (avail < count) {
    count = avail;
  }
  if (count > 0u) {
    if (s->ptr != nullptr && s->ptr[-1] != 0u) {
      prepare_worker_text_buffer_0062e490(s, nullptr, s->len, 0u);
    }
    if (s->ptr != nullptr) {
      s->ptr[-1] = 0u;
    }
    const std::uint32_t tail = s->len - pos - count;
    if (tail > 0u) {
      copy_bytes_overlap(s->ptr + pos, s->ptr + pos + count, tail);
    }
    const std::uint32_t new_len = s->len - count;
    if (new_len > 0xfffffffdu) {
      throw_native_string_length_006d9d10();
    }
    if (new_len < s->len) {
      s->len = new_len;
    }
    if (s->ptr != nullptr && s->ptr[-1] != 0u) {
      if (new_len == 0u) {
        --s->ptr[-1];
        s->ptr = nullptr;
        s->len = 0;
        s->cap = 0;
        return nr::platform::ptr_to_u32(s);
      }
      grow_protocol_key_string_00631160(s, nullptr, new_len);
    } else if (new_len == 0u) {
      if (s->ptr != nullptr) {
        write_protocol_text_length_0062e470(s, nullptr, 0u);
      }
      return nr::platform::ptr_to_u32(s);
    } else if (s->cap < new_len) {
      grow_protocol_key_string_00631160(s, nullptr, new_len);
    }
    s->len = new_len;
    s->ptr[new_len] = 0u;
  }
  return nr::platform::ptr_to_u32(s);
}

// Main 00670590..00670791: basic_string<uint8_t>::assign(other, pos, count).
std::uint32_t __fastcall lower_protocol_00670590(void *object, void *,
                                                 std::uint32_t other_arg,
                                                 std::uint32_t pos,
                                                 std::uint32_t count) {
  auto *const s = static_cast<RawByteString *>(object);
  const auto *const other = reinterpret_cast<const RawByteString *>(other_arg);
  if (other->len < pos) {
    throw_native_string_position_006d9f3c();
  }
  std::uint32_t n = other->len - pos;
  if (count < n) {
    n = count;
  }
  if (s == other) {
    lower_protocol_0066f350(s, nullptr, pos + n, 0xffffffffu);
    lower_protocol_0066f350(s, nullptr, 0u, pos);
    return nr::platform::ptr_to_u32(s);
  }
  if (n > 0u && n == other->len) {
    const auto *src_ptr =
        (other->ptr != nullptr) ? other->ptr : worker_protocol_view_006fc618;
    if (src_ptr[-1] != 0xffu) {
      raw_string_release(s);
      s->ptr = const_cast<std::uint8_t *>(src_ptr);
      s->len = other->len;
      s->cap = other->cap;
      ++s->ptr[-1];
      return nr::platform::ptr_to_u32(s);
    }
  }
  if (n > 0xfffffffdu) {
    throw_native_string_length_006d9d10();
  }
  s->len = 0;
  if (n == 0u) {
    reset_protocol_key_string_0062e5b0(s, nullptr, 1u);
    return nr::platform::ptr_to_u32(s);
  }
  if (s->ptr != nullptr && s->ptr[-1] != 0u) {
    grow_protocol_key_string_00631160(s, nullptr, n);
  } else if (s->cap > 0x1fu || s->cap < n) {
    reset_protocol_key_string_0062e5b0(s, nullptr, 1u);
    grow_protocol_key_string_00631160(s, nullptr, n);
  }
  const auto *src_ptr =
      (other->ptr != nullptr) ? other->ptr : worker_protocol_view_006fc618;
  std::memcpy(s->ptr, src_ptr + pos, n);
  s->len = n;
  s->ptr[n] = 0u;
  return nr::platform::ptr_to_u32(s);
}

// Main 006A0BF0..006A1035: ElGamal::Encrypt(ByteBufferPtr& out, const void* data, uint32_t len).
std::uint32_t __fastcall lower_protocol_006a0bf0(void *object, void *,
                                                 std::uint32_t out_slot_arg,
                                                 std::uint32_t data_arg,
                                                 std::uint32_t len) {
  auto *const eg = static_cast<std::uint8_t *>(object);
  auto *const out_slot = reinterpret_cast<std::uint32_t *>(out_slot_arg);
  if (eg[0x1a1] == 0u) {
    *out_slot = 0u;
    return out_slot_arg;
  }
  const std::int32_t key_bytes = *reinterpret_cast<const std::int32_t *>(eg + 0x19c);
  const std::int32_t max_chunk = key_bytes - 3;
  if (max_chunk <= 0) {
    *out_slot = 0u;
    return out_slot_arg;
  }
  const std::int32_t signed_len = static_cast<std::int32_t>(len);
  std::int32_t num_blocks = signed_len / max_chunk;
  if ((signed_len % max_chunk) != 0) {
    ++num_blocks;
  }
  alignas(4) std::uint8_t writer[0x1c]{};
  lower_protocol_00658c10(writer, nullptr, 0u, 1u);
  grow_protocol_stream_00658d10(writer, nullptr, static_cast<std::uint32_t>(key_bytes * num_blocks * 2 + 4));
  lower_protocol_00658e80(writer, nullptr, static_cast<std::uint32_t>(num_blocks));

  const auto *src = reinterpret_cast<const std::uint8_t *>(data_arg);
  std::int32_t offset = 0;
  std::uint8_t block_buf[256];
  std::uint8_t enc_buf[256];
  while (offset < signed_len) {
    const std::int32_t rem = signed_len - offset;
    const std::int32_t chunk = (rem < max_chunk) ? rem : max_chunk;
    const std::int32_t block_len = key_bytes - 1;
    if (block_len <= 0 || block_len > static_cast<std::int32_t>(sizeof(block_buf)) ||
        key_bytes > static_cast<std::int32_t>(sizeof(enc_buf))) {
      *out_slot = 0u;
      lower_protocol_00658c60(writer, nullptr);
      return out_slot_arg;
    }
    std::memset(block_buf, 0, static_cast<std::size_t>(block_len));
    std::memcpy(block_buf + (key_bytes - 2 - chunk), src + offset, static_cast<std::size_t>(chunk));
    block_buf[key_bytes - 2] = static_cast<std::uint8_t>(chunk);

    BigInt plain, pair[2];
    bigint_init(&plain);
    bigint_init(&pair[0]);
    bigint_init(&pair[1]);
    bigint_from_bytes_be(&plain, block_buf, static_cast<std::uint32_t>(block_len));
    const bool ok = elgamal_encrypt_block_006a1c70(eg, &plain, pair);
    bigint_destroy(&plain);
    if (!ok) {
      bigint_destroy(&pair[1]);
      bigint_destroy(&pair[0]);
      *out_slot = 0u;
      lower_protocol_00658c60(writer, nullptr);
      return out_slot_arg;
    }
    for (int part = 0; part < 2; ++part) {
      bigint_to_bytes_be(&pair[part], enc_buf, static_cast<std::uint32_t>(key_bytes));
      lower_protocol_00658db0(writer, nullptr, nr::platform::ptr_to_u32(enc_buf),
                              static_cast<std::uint32_t>(key_bytes));
    }
    bigint_destroy(&pair[1]);
    bigint_destroy(&pair[0]);
    offset += chunk;
  }

  lower_protocol_00659070(writer, nullptr, out_slot_arg, 1u);
  lower_protocol_00658c60(writer, nullptr);
  return out_slot_arg;
}

// Main 006A1040..006A148D: ElGamal::Decrypt(ByteBufferPtr& out, const void* data, uint32_t len).
std::uint32_t __fastcall lower_protocol_006a1040(void *object, void *,
                                                 std::uint32_t out_slot_arg,
                                                 std::uint32_t data_arg,
                                                 std::uint32_t len) {
  auto *const eg = static_cast<std::uint8_t *>(object);
  auto *const out_slot = reinterpret_cast<std::uint32_t *>(out_slot_arg);
  if (eg[0x1a0] == 0u || len < 4u) {
    *out_slot = 0u;
    return out_slot_arg;
  }
  const auto *src = reinterpret_cast<const std::uint8_t *>(data_arg);
  const std::int32_t num_blocks = *reinterpret_cast<const std::int32_t *>(src);
  const std::int32_t key_bytes = *reinterpret_cast<const std::int32_t *>(eg + 0x19c);
  if (num_blocks < 0 || key_bytes < 3 ||
      static_cast<std::uint32_t>(4 + num_blocks * key_bytes * 2) > len) {
    *out_slot = 0u;
    return out_slot_arg;
  }
  alignas(4) std::uint8_t writer[0x1c]{};
  lower_protocol_00658c10(writer, nullptr, 0u, 1u);
  std::uint8_t plain_buf[256];
  std::uint32_t pos = 4u;
  for (std::int32_t b = 0; b < num_blocks; ++b) {
    BigInt c1, c2, m;
    bigint_init(&c1);
    bigint_init(&c2);
    bigint_init(&m);
    bigint_from_bytes_be(&c1, src + pos, static_cast<std::uint32_t>(key_bytes));
    pos += static_cast<std::uint32_t>(key_bytes);
    bigint_from_bytes_be(&c2, src + pos, static_cast<std::uint32_t>(key_bytes));
    pos += static_cast<std::uint32_t>(key_bytes);
    const bool ok = elgamal_decrypt_block_006a1e40(eg, &c1, &c2, &m);
    bigint_destroy(&c2);
    bigint_destroy(&c1);
    if (!ok || key_bytes > static_cast<std::int32_t>(sizeof(plain_buf))) {
      bigint_destroy(&m);
      *out_slot = 0u;
      lower_protocol_00658c60(writer, nullptr);
      return out_slot_arg;
    }
    const std::uint32_t block_len = static_cast<std::uint32_t>(key_bytes - 1);
    bigint_to_bytes_be(&m, plain_buf, block_len);
    bigint_destroy(&m);
    const std::uint32_t chunk = plain_buf[key_bytes - 2];
    if (chunk > static_cast<std::uint32_t>(key_bytes - 2)) {
      *out_slot = 0u;
      lower_protocol_00658c60(writer, nullptr);
      return out_slot_arg;
    }
    lower_protocol_00658db0(
        writer, nullptr,
        nr::platform::ptr_to_u32(plain_buf + (key_bytes - 2 - chunk)),
        chunk);
  }
  lower_protocol_00659070(writer, nullptr, out_slot_arg, 1u);
  lower_protocol_00658c60(writer, nullptr);
  return out_slot_arg;
}

} // namespace nr2003::network

extern "C" {
// Main 006FC618: empty narrow string literal for worker protocol strings.
alignas(4) extern const std::uint8_t worker_protocol_view_006fc618[4]{0, 0, 0, 0};

// Main 006FCC3C: WONAPI::AuthCertificate vtable (0065F670, 0065F690, 0065F700).
extern void *const nr2003_auth_certificate_vtable_006fcc3c[3] = {
    reinterpret_cast<void *>(&nr2003::network::auth_certificate_deleting_dtor_0065f670),
    reinterpret_cast<void *>(&nr2003::network::auth_certificate_unpack_0065f690),
    reinterpret_cast<void *>(&nr2003::network::auth_certificate_check_0065f700),
};
// Main 006FCC4C: WONAPI::Auth2Certificate vtable (0065FA70, 0065FCF0, 00660090).
extern void *const nr2003_auth2_certificate_vtable_006fcc4c[3] = {
    reinterpret_cast<void *>(&nr2003::network::auth2_certificate_deleting_dtor_0065fa70),
    reinterpret_cast<void *>(&nr2003::network::auth2_certificate_unpack_0065fcf0),
    reinterpret_cast<void *>(&nr2003::network::auth2_certificate_check_00660090),
};
// Main 006FCC9C: WONAPI::AuthSession vtable (00665F20).
extern void *const nr2003_auth_session_vtable_006fcc9c[1] = {
    reinterpret_cast<void *>(&nr2003::network::auth_session_deleting_dtor_00665f20),
};
}
#pragma comment(linker, "/alternatename:_worker_protocol_view_006fcc3c=_nr2003_auth_certificate_vtable_006fcc3c")
#pragma comment(linker, "/alternatename:_worker_protocol_view_006fcc4c=_nr2003_auth2_certificate_vtable_006fcc4c")
#pragma comment(linker, "/alternatename:_worker_protocol_view_006fcc9c=_nr2003_auth_session_vtable_006fcc9c")
NR_UNIX_DATA_ALIAS("worker_protocol_view_006fcc3c", "nr2003_auth_certificate_vtable_006fcc3c");
NR_UNIX_DATA_ALIAS("worker_protocol_view_006fcc4c", "nr2003_auth2_certificate_vtable_006fcc4c");
NR_UNIX_DATA_ALIAS("worker_protocol_view_006fcc9c", "nr2003_auth_session_vtable_006fcc9c");
#pragma runtime_checks("", restore)
