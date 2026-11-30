#pragma runtime_checks("", off)
#include "crt_diagnostic_output.h"

namespace nr2003::core {

// NR2003.exe 0x006D2BCF through 0x006D2C5B.
std::int32_t __cdecl crt_begin_temporary_buffer_006d2bcf(CrtStream *stream) {
  if (crt_descriptor_is_tty_006d711b(stream->descriptor) == 0)
    return 0;
  std::uint32_t index;
  if (stream == &crt_static_streams_0075cc90[1])
    index = 0;
  else if (stream == &crt_static_streams_0075cc90[2])
    index = 1;
  else
    return 0;
  ++crt_stream_buffer_requests_00f9f240;
  auto *flags = reinterpret_cast<volatile std::uint16_t *>(&stream->flags);
  if ((*flags & 0x10C) != 0)
    return 0;
  auto *slot = &crt_standard_buffer_cache_00f9f4dc[index];
  auto *capacity = reinterpret_cast<volatile std::uint32_t *>(
      reinterpret_cast<std::uint8_t *>(stream) + 0x18);
  if (*slot == nullptr) {
    auto *allocation =
        static_cast<std::uint8_t *>(crt_allocate_006c683a(0x1000));
    *slot = allocation;
    if (allocation == nullptr) {
      stream->buffer = stream->unknown_14;
      stream->current = stream->unknown_14;
      *capacity = 2;
      stream->remaining = 2;
      *flags |= 0x1102;
      return 1;
    }
  }
  auto *buffer = *slot;
  *capacity = 0x1000;
  stream->buffer = buffer;
  stream->current = buffer;
  stream->remaining = 0x1000;
  *flags |= 0x1102;
  return 1;
}

// Main 006D2C5C..006D2C85. Carry incoming EDX or the flush's EDX to unlock.
__declspec(naked) void __cdecl crt_end_temporary_buffer_006d2c5c(std::int32_t,
                                                                 CrtStream *) {
  __asm {
        cmp dword ptr [esp + 4], 0
        push esi
        je end_buffer_done
        mov esi, [esp + 0Ch]
        test byte ptr [esi + 0Dh], 10h
        je end_buffer_done
        push esi
        call crt_flush_buffer_006d2f4a
        and byte ptr [esi + 0Dh], 0EEh
        and dword ptr [esi + 18h], 0
        and dword ptr [esi], 0
        and dword ptr [esi + 8], 0
        pop ecx
    end_buffer_done:
        pop esi
        ret
  }
}

} // namespace nr2003::core

namespace nr2003::menus {
using namespace nr2003::core;

// Main 006C75A5..006C75E5. Typed variadic int: formatter count in EAX,
// actual indexed unlock residue in EDX.
__declspec(naked) std::int32_t __cdecl
renderer_diagnostic_006c75a5(const char *, ...) {
  __asm {
        push ebx
        push esi
        mov esi, offset crt_static_streams_0075cc90 + 20h
        push edi
        push esi
        push 1
        call crt_lock_stream_index_006c7cbb
        push esi
        call crt_begin_temporary_buffer_006d2bcf
        mov edi, eax
        lea eax, [esp + 20h]
        push eax
        push dword ptr [esp + 20h]
        push esi
        call crt_format_stream_006cc5c4
        push esi
        push edi
        mov ebx, eax
        call crt_end_temporary_buffer_006d2c5c
        push esi
        push 1
        call crt_unlock_stream_index_006c7d0d
        add esp, 28h
        mov eax, ebx
        pop edi
        pop esi
        pop ebx
        ret
  }
}

} // namespace nr2003::menus
