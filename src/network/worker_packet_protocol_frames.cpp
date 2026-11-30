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
// Main 0066C210, 638 bytes; retain native public and exception frames.
__declspec(naked) std::uint32_t __fastcall
accept_worker_greeting_0066c210(void *, void *, std::uint32_t, std::uint32_t) {
  __asm {
    loc_0066c210:
        push -01h
    loc_0066c212:
        push offset worker_protocol_handler_006e13ac
    loc_0066c217:
        mov eax, dword ptr fs:[00h]
    loc_0066c21d:
        push eax
    loc_0066c21e:
        mov dword ptr fs:[00h], esp
    loc_0066c225:
        sub esp, 0ch
    loc_0066c228:
        push ebx
    loc_0066c229:
        push ebp
    loc_0066c22a:
        mov ebp, dword ptr [esp + 024h]
    loc_0066c22e:
        mov ebx, ecx
    loc_0066c230:
        push edi
    loc_0066c231:
        mov ecx, ebp
    loc_0066c233:
        call read_protocol_byte_00651630
    loc_0066c238:
        mov ecx, ebp
    loc_0066c23a:
        mov byte ptr [esp + 028h], al
    loc_0066c23e:
        call read_protocol_byte_00651630
    loc_0066c243:
        mov ecx, ebp
    loc_0066c245:
        mov byte ptr [esp + 0fh], al
    loc_0066c249:
        call read_protocol_word_00651640
    loc_0066c24e:
        cmp byte ptr [esp + 028h], 01h
    loc_0066c253:
        je loc_0066c26e
    loc_0066c255:
        pop edi
    loc_0066c256:
        pop ebp
    loc_0066c257:
        mov eax, 0186cdh
    loc_0066c25c:
        pop ebx
    loc_0066c25d:
        mov ecx, dword ptr [esp + 0ch]
    loc_0066c261:
        mov dword ptr fs:[00h], ecx
    loc_0066c268:
        add esp, 018h
    loc_0066c26b:
        ret 08h
    loc_0066c26e:
        mov al, byte ptr [esp + 0fh]
    loc_0066c272:
        test al, al
    loc_0066c274:
        je loc_0066c293
    loc_0066c276:
        cmp al, 01h
    loc_0066c278:
        je loc_0066c293
    loc_0066c27a:
        pop edi
    loc_0066c27b:
        pop ebp
    loc_0066c27c:
        mov eax, 0186ceh
    loc_0066c281:
        pop ebx
    loc_0066c282:
        mov ecx, dword ptr [esp + 0ch]
    loc_0066c286:
        mov dword ptr fs:[00h], ecx
    loc_0066c28d:
        add esp, 018h
    loc_0066c290:
        ret 08h
    loc_0066c293:
        cmp al, 01h
    loc_0066c295:
        push esi
    loc_0066c296:
        sete al
    loc_0066c299:
        neg al
    loc_0066c29b:
        sbb eax, eax
    loc_0066c29d:
        mov ecx, ebp
    loc_0066c29f:
        add eax, 03h
    loc_0066c2a2:
        mov dword ptr [ebx + 04h], eax
    loc_0066c2a5:
        call read_protocol_word_00651640
    loc_0066c2aa:
        mov edi, eax
    loc_0066c2ac:
        mov al, byte ptr [ebx + 0217ch]
    loc_0066c2b2:
        test al, al
    loc_0066c2b4:
        je loc_0066c388
    loc_0066c2ba:
        push 0228h
    loc_0066c2bf:
        call allocate_no_track_object_00401d10
    loc_0066c2c4:
        mov esi, eax
    loc_0066c2c6:
        add esp, 04h
    loc_0066c2c9:
        mov dword ptr [esp + 02ch], esi
    loc_0066c2cd:
        test esi, esi
    loc_0066c2cf:
        mov dword ptr [esp + 024h], 00h
    loc_0066c2d7:
        je loc_0066c3e1
    loc_0066c2dd:
        and edi, 0ffffh
    loc_0066c2e3:
        mov ecx, ebp
    loc_0066c2e5:
        push edi
    loc_0066c2e6:
        call take_protocol_bytes_006514f0
    loc_0066c2eb:
        push edi
    loc_0066c2ec:
        push eax
    loc_0066c2ed:
        mov ecx, esi
    loc_0066c2ef:
        call lower_protocol_006652b0
    loc_0066c2f4:
        mov al, byte ptr [esp + 02ch]
    loc_0066c2f8:
        lea ecx, [esi + 01c8h]
    loc_0066c2fe:
        push 00h
    loc_0066c300:
        mov byte ptr [esp + 028h], 01h
    loc_0066c305:
        mov byte ptr [ecx], al
    loc_0066c307:
        call lower_protocol_0062e820
    loc_0066c30c:
        lea ecx, [esp + 014h]
    loc_0066c310:
        lea edx, [esp + 015h]
    loc_0066c314:
        push ecx
    loc_0066c315:
        push edx
    loc_0066c316:
        lea ecx, [esi + 01d8h]
    loc_0066c31c:
        mov byte ptr [esp + 02ch], 02h
    loc_0066c321:
        call lower_protocol_0066f490
    loc_0066c326:
        lea eax, [esp + 016h]
    loc_0066c32a:
        lea ecx, [esp + 017h]
    loc_0066c32e:
        push eax
    loc_0066c32f:
        push ecx
    loc_0066c330:
        lea ecx, [esi + 01ech]
    loc_0066c336:
        mov byte ptr [esp + 02ch], 03h
    loc_0066c33b:
        call lower_protocol_0066f500
    loc_0066c340:
        lea edx, [esp + 018h]
    loc_0066c344:
        lea eax, [esp + 019h]
    loc_0066c348:
        push edx
    loc_0066c349:
        push eax
    loc_0066c34a:
        lea ecx, [esi + 0200h]
    loc_0066c350:
        mov byte ptr [esp + 02ch], 04h
    loc_0066c355:
        call lower_protocol_0066f630
    loc_0066c35a:
        lea ecx, [esp + 01ah]
    loc_0066c35e:
        lea edx, [esp + 01bh]
    loc_0066c362:
        push ecx
    loc_0066c363:
        push edx
    loc_0066c364:
        lea ecx, [esi + 0214h]
    loc_0066c36a:
        mov byte ptr [esp + 02ch], 05h
    loc_0066c36f:
        call lower_protocol_0066f6a0
    loc_0066c374:
        mov ecx, esi
    loc_0066c376:
        mov byte ptr [esp + 024h], 06h
    loc_0066c37b:
        mov dword ptr [esi], offset worker_protocol_view_006fcc4c
    loc_0066c381:
        call lower_protocol_0065f320
    loc_0066c386:
        jmp loc_0066c3e3
    loc_0066c388:
        push 01d0h
    loc_0066c38d:
        call allocate_no_track_object_00401d10
    loc_0066c392:
        mov esi, eax
    loc_0066c394:
        add esp, 04h
    loc_0066c397:
        mov dword ptr [esp + 02ch], esi
    loc_0066c39b:
        test esi, esi
    loc_0066c39d:
        mov dword ptr [esp + 024h], 07h
    loc_0066c3a5:
        je loc_0066c3e1
    loc_0066c3a7:
        and edi, 0ffffh
    loc_0066c3ad:
        mov ecx, ebp
    loc_0066c3af:
        push edi
    loc_0066c3b0:
        call take_protocol_bytes_006514f0
    loc_0066c3b5:
        push edi
    loc_0066c3b6:
        push eax
    loc_0066c3b7:
        mov ecx, esi
    loc_0066c3b9:
        call lower_protocol_006652b0
    loc_0066c3be:
        xor eax, eax
    loc_0066c3c0:
        mov ecx, esi
    loc_0066c3c2:
        mov byte ptr [esp + 024h], 08h
    loc_0066c3c7:
        mov dword ptr [esi + 01c8h], eax
    loc_0066c3cd:
        mov word ptr [esi + 01cch], ax
    loc_0066c3d4:
        mov dword ptr [esi], offset worker_protocol_view_006fcc3c
    loc_0066c3da:
        call lower_protocol_0065f320
    loc_0066c3df:
        jmp loc_0066c3e3
    loc_0066c3e1:
        xor esi, esi
    loc_0066c3e3:
        lea edi, [ebx + 02174h]
    loc_0066c3e9:
        push esi
    loc_0066c3ea:
        mov ecx, edi
    loc_0066c3ec:
        mov dword ptr [esp + 028h], 0ffffffffh
    loc_0066c3f4:
        call lower_protocol_006724d0
    loc_0066c3f9:
        mov ecx, dword ptr [edi]
    loc_0066c3fb:
        pop esi
    loc_0066c3fc:
        mov al, byte ptr [ecx + 018h]
    loc_0066c3ff:
        test al, al
    loc_0066c401:
        jne loc_0066c41c
    loc_0066c403:
        pop edi
    loc_0066c404:
        pop ebp
    loc_0066c405:
        mov eax, 0186cfh
    loc_0066c40a:
        pop ebx
    loc_0066c40b:
        mov ecx, dword ptr [esp + 0ch]
    loc_0066c40f:
        mov dword ptr fs:[00h], ecx
    loc_0066c416:
        add esp, 018h
    loc_0066c419:
        ret 08h
    loc_0066c41c:
        mov eax, dword ptr [ebx]
    loc_0066c41e:
        mov eax, dword ptr [eax + 01c0h]
    loc_0066c424:
        push eax
    loc_0066c425:
        call lower_protocol_0065f430
    loc_0066c42a:
        test al, al
    loc_0066c42c:
        je loc_0066c447
    loc_0066c42e:
        pop edi
    loc_0066c42f:
        pop ebp
    loc_0066c430:
        mov eax, 0186d0h
    loc_0066c435:
        pop ebx
    loc_0066c436:
        mov ecx, dword ptr [esp + 0ch]
    loc_0066c43a:
        mov dword ptr fs:[00h], ecx
    loc_0066c441:
        add esp, 018h
    loc_0066c444:
        ret 08h
    loc_0066c447:
        mov edi, dword ptr [edi]
    loc_0066c449:
        mov ecx, dword ptr [ebx]
    loc_0066c44b:
        push edi
    loc_0066c44c:
        call lower_protocol_006657d0
    loc_0066c451:
        test al, al
    loc_0066c453:
        jne loc_0066c46e
    loc_0066c455:
        pop edi
    loc_0066c456:
        pop ebp
    loc_0066c457:
        mov eax, 0186d1h
    loc_0066c45c:
        pop ebx
    loc_0066c45d:
        mov ecx, dword ptr [esp + 0ch]
    loc_0066c461:
        mov dword ptr fs:[00h], ecx
    loc_0066c468:
        add esp, 018h
    loc_0066c46b:
        ret 08h
    loc_0066c46e:
        mov ecx, dword ptr [esp + 02ch]
    loc_0066c472:
        push ecx
    loc_0066c473:
        mov ecx, ebx
    loc_0066c475:
        call lower_protocol_0066bf70
    loc_0066c47a:
        mov ecx, dword ptr [esp + 018h]
    loc_0066c47e:
        pop edi
    loc_0066c47f:
        pop ebp
    loc_0066c480:
        pop ebx
    loc_0066c481:
        mov dword ptr fs:[00h], ecx
    loc_0066c488:
        add esp, 018h
    loc_0066c48b:
        ret 08h
  }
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

// Main 0066C7B0..0066C93C. The original reader home becomes the output slot.
__declspec(noinline) std::uint32_t __fastcall
accept_worker_payload_0066c7b0(void *object, void *, std::uint32_t,
                               std::uint32_t) {
  using U = PayloadWord;
  const U self = reinterpret_cast<U>(object);
  auto *home = static_cast<volatile U *>(_AddressOfReturnAddress()) + 1;
  const U reader = home[0];
  const U first_word =
      read_protocol_word_00651640(reinterpret_cast<void *>(reader), nullptr);
  const U model = client_field<U>(object, 0);
  const U length = first_word & 0xffffu;
  const U input = reinterpret_cast<U>(take_protocol_bytes_006514f0(
      reinterpret_cast<void *>(reader), nullptr, length));
  lower_protocol_006a1040(reinterpret_cast<void *>(model + 0x18u), nullptr,
                          reinterpret_cast<U>(home), input, length);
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
    U expected = reinterpret_cast<U>(worker_protocol_view_006fc618);
    const U configured = client_field<U>(object, 0x2118);
    if (configured != 0)
      expected = configured;
    const U actual = reinterpret_cast<U>(take_protocol_bytes_006514f0(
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
      reinterpret_cast<U>(allocate_no_track_object_00401d10(node_bytes));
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
      reinterpret_cast<U>(allocate_no_track_object_00401d10(node_bytes));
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
  return construct_worker_tree(reinterpret_cast<std::uint32_t>(object), first,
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
  return construct_worker_tree(reinterpret_cast<std::uint32_t>(object), first,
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
  return construct_worker_tree(reinterpret_cast<std::uint32_t>(object), first,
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
  return construct_worker_tree(reinterpret_cast<std::uint32_t>(object), first,
                               second, 0x18u);
}

// Main 0062E820..0062E864, 69 bytes. The native temporaries define no return
// lane.
__declspec(noinline) void __fastcall
lower_protocol_0062e820(void *object, void *, std::uint32_t) {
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

// Genuine binary dependencies. Their implementations remain unrecovered.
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
  const U self = reinterpret_cast<U>(object);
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
        bytes = reinterpret_cast<U>(worker_protocol_view_006fc618);
      const U references =
          client_field<std::uint8_t>(reinterpret_cast<void *>(bytes - 1u), 0);
      // Native zero extension makes this sharing branch unreachable.
      if (static_cast<std::int32_t>(references) < -1) {
        reset_protocol_key_string_0062e5b0(first_text, nullptr, 1);
        bytes = client_field<U>(reinterpret_cast<void *>(source + 0x104cu), 0);
        if (bytes == 0)
          bytes = reinterpret_cast<U>(worker_protocol_view_006fc618);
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
        bytes = reinterpret_cast<U>(worker_protocol_view_006fc618);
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
          reinterpret_cast<U>(protocol_stream_view_006fc674);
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
  const U self = reinterpret_cast<U>(object);
  auto *const homes = static_cast<volatile U *>(_AddressOfReturnAddress()) + 1;
  const U argument = reinterpret_cast<U>(homes) + 8u;
  auto *const final_home =
      reinterpret_cast<volatile U *>(reinterpret_cast<U>(homes) + 0x10bcu);
  const U payload = self + 0x14u;
  PacketConsumerGuard cleanup{self, final_home, argument, 0xffffffffu};
  client_field<U>(object, 0) =
      reinterpret_cast<U>(protocol_stream_view_006fc674);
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
      reinterpret_cast<U>(worker_protocol_view_006fcc9c);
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
  const U self = reinterpret_cast<U>(object);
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
    lower_protocol_00658ee0(outer, nullptr, reinterpret_cast<U>(secondary), 2);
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
      data = reinterpret_cast<U>(worker_protocol_view_006fc618);
    lower_protocol_00658db0(secondary, nullptr, data, length);
    const U packet_length = client_field<U>(secondary, 0xc);
    const U packet_data = client_field<U>(secondary, 0x10);
    const U provider = client_field<U>(object, 0x2174);
    lower_protocol_006a0bf0(reinterpret_cast<void *>(provider + 0x20u),
                            reinterpret_cast<void *>(packet_data),
                            reinterpret_cast<U>(homes), packet_data,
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
        reinterpret_cast<U>(allocate_no_track_object_00401d10(0x10ccu));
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
      lower_protocol_00659070(outer, nullptr, reinterpret_cast<U>(&slot), 1);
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

} // namespace nr2003::network
#pragma runtime_checks("", restore)
