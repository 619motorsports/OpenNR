#include "crt_diagnostic_output.h"

#include <cstdarg>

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

// NR2003.exe 0x006D2C5C through 0x006D2C85.
void __cdecl crt_end_temporary_buffer_006d2c5c(std::int32_t active,
                                               CrtStream *stream) {
  if (active == 0)
    return;
  if ((stream->flags & 0x1000U) == 0U)
    return;
  crt_flush_buffer_006d2f4a(stream);
  stream->flags &= ~0x1100U;
  auto *capacity = reinterpret_cast<std::uint32_t *>(
      reinterpret_cast<std::uint8_t *>(stream) + 0x18);
  *capacity = 0;
  stream->current = nullptr;
  stream->buffer = nullptr;
}

} // namespace nr2003::core

namespace nr2003::menus {
using namespace nr2003::core;

// NR2003.exe 0x006C75A5 through 0x006C75E5 (printf to stdout).
std::int32_t __cdecl renderer_diagnostic_006c75a5(const char *format, ...) {
  auto *const stream = &crt_static_streams_0075cc90[1];
  crt_lock_stream_index_006c7cbb(1, stream);
  const std::int32_t temp = crt_begin_temporary_buffer_006d2bcf(stream);
  std::va_list args;
  va_start(args, format);
  const std::int32_t count = crt_format_stream_006cc5c4(stream, format, args);
  va_end(args);
  crt_end_temporary_buffer_006d2c5c(temp, stream);
  crt_unlock_stream_index_006c7d0d(1, stream);
  return count;
}

} // namespace nr2003::menus
