#pragma once

#include <windows.h>

#include <cstdint>

namespace nr2003::core::descriptor_io {

// Main 006D4521 / Server 006D4031. Read the live slot again after calls and
// after writes through the caller's buffer. The caller holds the row lock.
template <auto Errno, auto DosErrno, auto MapError, auto Seek, class Row,
          class Lookahead>
__forceinline std::int32_t
read_locked(Row *volatile *blocks, std::int32_t descriptor, void *output,
            std::uint32_t count, Lookahead lookahead) {
  if (count == 0)
    return 0;

  auto *const slot = reinterpret_cast<Row *volatile *>(
      reinterpret_cast<std::uintptr_t>(blocks) +
      sizeof(*blocks) * static_cast<std::uintptr_t>(descriptor >> 5));
  const auto index = static_cast<std::uint32_t>(descriptor) & 31u;
  const auto row = [slot, index]() -> Row & { return (*slot)[index]; };
  auto &initial = row();
  const auto flags = static_cast<volatile std::uint8_t &>(initial.flags);
  if ((flags & 2u) != 0)
    return 0;

  auto *const buffer = static_cast<std::uint8_t *>(output);
  auto *raw_destination = buffer;
  std::uint32_t prefix = 0;
  if ((flags & 0x48u) != 0) {
    const auto pending = lookahead(initial);
    if (pending != '\n') {
      --count;
      *raw_destination++ = pending;
      prefix = 1;
      lookahead(row()) = '\n';
    }
  }

  DWORD received;
  if (!ReadFile(row().handle, raw_destination, count, &received, nullptr)) {
    const auto error = GetLastError();
    if (error == ERROR_ACCESS_DENIED) {
      *Errno() = 9;
      *DosErrno() = ERROR_ACCESS_DENIED;
    } else if (error == ERROR_BROKEN_PIPE) {
      return 0;
    } else {
      MapError(error);
    }
    return -1;
  }

  const auto raw_count = prefix + received;
  volatile std::uint8_t &text_flags = row().flags;
  const auto mode = text_flags;
  if ((mode & 0x80u) == 0)
    return static_cast<std::int32_t>(raw_count);
  text_flags = static_cast<std::uint8_t>(
      received != 0 && *buffer == '\n' ? mode | 4u : mode & ~4u);

  const auto start = reinterpret_cast<std::uintptr_t>(buffer);
  const auto end = start + raw_count;
  auto *destination = buffer;
  for (auto *input = buffer; reinterpret_cast<std::uintptr_t>(input) < end;) {
    const auto character = *input++;
    if (character == 0x1a) {
      volatile std::uint8_t &eof_flags = row().flags;
      const auto current = eof_flags;
      if ((current & 0x40u) == 0)
        eof_flags = static_cast<std::uint8_t>(current | 2u);
      break;
    }
    if (character != '\r') {
      *destination++ = character;
    } else if (reinterpret_cast<std::uintptr_t>(input - 1) < end - 1u) {
      if (*input == '\n') {
        ++input;
        *destination++ = '\n';
      } else {
        *destination++ = '\r';
      }
    } else {
      // A pipe saves the extra byte. A regular file can seek back instead.
      std::uint8_t next;
      if ((!ReadFile(row().handle, &next, 1, &received, nullptr) &&
           GetLastError() != ERROR_SUCCESS) ||
          received == 0) {
        *destination++ = '\r';
      } else if ((static_cast<volatile std::uint8_t &>(row().flags) & 0x48u) !=
                 0) {
        const auto pending = next;
        if (pending == '\n') {
          *destination++ = '\n';
        } else {
          *destination++ = '\r';
          lookahead(row()) = pending;
        }
      } else if (destination == buffer && next == '\n') {
        *destination++ = '\n';
      } else {
        Seek(descriptor, -1, FILE_CURRENT);
        if (static_cast<volatile std::uint8_t &>(next) != '\n')
          *destination++ = '\r';
      }
    }
  }
  return static_cast<std::int32_t>(
      reinterpret_cast<std::uintptr_t>(destination) - start);
}

} // namespace nr2003::core::descriptor_io
