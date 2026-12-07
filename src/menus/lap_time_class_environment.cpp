#include "../platform/ptr32.h"
#include "lap_time_class_crt.h"

#include "../core/crt_error_text.h"
#include "../core/crt_multibyte.h"
#include "../core/crt_startup.h"
#include "../core/crt_strings.h"
#include "../core/scope_exit.h"
#include "../core/locale_native.h"
#include <cstdlib>

namespace nr2003::menus {
// Main 006D3990: align the left address with byte/word prefix loads before
// reading dwords.
std::uint32_t __cdecl
lap_crt_compare_environment_names_006d3990(std::uint32_t left,
                                           std::uint32_t right) {
  std::uint8_t a, b;
  const auto stops_at = [&](std::uint32_t chunk, std::uint32_t offset) {
    a = static_cast<std::uint8_t>(chunk >> (8u * offset));
    b = *reinterpret_cast<const volatile std::uint8_t *>(right + offset);
    return a != b || a == 0;
  };
  const auto result = [&] { return a == b ? 0u : a < b ? UINT32_MAX : 1u; };

  if ((left & 1u) != 0u) {
    const auto byte = *reinterpret_cast<const volatile std::uint8_t *>(left);
    if (stops_at(byte, 0))
      return result();
    ++left;
    ++right;
  }
  if ((left & 2u) != 0u) {
    const auto word = *reinterpret_cast<const volatile std::uint16_t *>(left);
    if (stops_at(word, 0) || stops_at(word, 1))
      return result();
    left += 2;
    right += 2;
  }
  for (;;) {
    const auto dword = *reinterpret_cast<const volatile std::uint32_t *>(left);
    if (stops_at(dword, 0) || stops_at(dword, 1) || stops_at(dword, 2) ||
        stops_at(dword, 3))
      return result();
    left += 4;
    right += 4;
  }
}
// Main 006D72FA. Read the ready word and live vector before testing either.
std::uint32_t __cdecl
lap_crt_find_environment_value_006d72fa(std::uint32_t name) {
  const auto ready = static_cast<const volatile std::int32_t &>(
      core::crt_environment_ready_00fafca4);
  char **const volatile &environment = core::crt_environment_vector_00f9f21c;
  char *const volatile *slot = environment;
  if (ready == 0)
    return 0;
  if (!slot) {
    if (*reinterpret_cast<const volatile std::uint32_t *>(
            lap_crt_data_00f9f224) == 0 ||
        lap_crt_initialize_environment_006d8ec6() != 0)
      return 0;
    slot = environment;
    if (!slot)
      return 0;
  }
  if (name == 0)
    return 0;

  const auto length =
      core::crt_strlen_006cbb00(reinterpret_cast<const char *>(name));
  for (;; ++slot) {
    const char *entry = *slot;
    if (!entry)
      return 0;
    if (core::crt_strlen_006cbb00(entry) <= length)
      continue;

    // Reload the slot after strlen and again after a successful comparison.
    const auto candidate = nr::platform::ptr_to_u32(*slot);
    if (*reinterpret_cast<const volatile char *>(candidate + length) != '=')
      continue;
    if (lap_crt_compare_multibyte_prefix_006d8e87(candidate, name, length) == 0)
      return nr::platform::ptr_to_u32(*slot) + length + 1u;
  }
}

// Main 006D8E87.
__declspec(noinline) std::uint32_t __cdecl
lap_crt_compare_multibyte_prefix_006d8e87(std::uint32_t left, std::uint32_t right,
                                        std::uint32_t count) {
  if (count == 0)
    return 0;

  const auto codepage = static_cast<const volatile std::uint32_t &>(
      core::crt_multibyte_codepage_00fae910);
  const auto locale = static_cast<const volatile std::uint32_t &>(
      core::crt_multibyte_lcid_00faeb44);
  const auto result = lap_crt_compare_locale_strings_006d96a6(
      locale, 1u, left, count, right, count, codepage);
  return result == 0 ? 0x7fffffffu : result - 2u;
}
namespace {
std::uint32_t compare_string_api_00f9f598;

bool is_lead_byte(const CPINFO &info, unsigned char byte) {
  if (info.MaxCharSize < 2)
    return false;
  for (auto *pair = info.LeadByte; pair[0] && pair[1]; pair += 2) {
    if (byte >= pair[0] && byte <= pair[1])
      return true;
  }
  return false;
}
} // namespace

// Main 006D96A6. Only the two stack allocations have exception handlers.
std::uint32_t __cdecl lap_crt_compare_locale_strings_006d96a6(
    std::uint32_t locale, std::uint32_t flags, std::uint32_t left,
    std::uint32_t left_length, std::uint32_t right, std::uint32_t right_length,
    std::uint32_t codepage) {
  using namespace core;
  if (compare_string_api_00f9f598 == 0) {
    if (CompareStringW(0, 0, locale_empty_wide_006fffd4, 1,
                       locale_empty_wide_006fffd4, 1)) {
      compare_string_api_00f9f598 = 1;
    } else if (CompareStringA(0, 0, locale_empty_006fffd0, 1,
                              locale_empty_006fffd0, 1)) {
      compare_string_api_00f9f598 = 2;
    } else {
      return 0;
    }
  }
  auto left_count = static_cast<int>(left_length);
  auto right_count = static_cast<int>(right_length);
  if (left_count > 0)
    left_count = static_cast<int>(
        lap_crt_bounded_bytes_length_006d9923(left, left_length));
  if (right_count > 0)
    right_count = static_cast<int>(
        lap_crt_bounded_bytes_length_006d9923(right, right_length));
  const auto *left_bytes = reinterpret_cast<const char *>(left);
  const auto *right_bytes = reinterpret_cast<const char *>(right);
  if (compare_string_api_00f9f598 == 2) {
    return CompareStringA(locale, flags, left_bytes, left_count, right_bytes,
                          right_count);
  }
  if (compare_string_api_00f9f598 != 1)
    return 0;
  if (codepage == 0)
    codepage = locale_codepage_00f9f3b8;
  if (left_count == 0 || right_count == 0) {
    if (left_count == right_count)
      return CSTR_EQUAL;
    if (right_count > 1)
      return CSTR_LESS_THAN;
    if (left_count > 1)
      return CSTR_GREATER_THAN;
    CPINFO info;
    if (!GetCPInfo(codepage, &info))
      return 0;
    if (left_count > 0) {
      return is_lead_byte(info, static_cast<unsigned char>(*left_bytes))
                 ? CSTR_EQUAL
                 : CSTR_GREATER_THAN;
    }
    if (right_count > 0) {
      return is_lead_byte(info, static_cast<unsigned char>(*right_bytes))
                 ? CSTR_EQUAL
                 : CSTR_LESS_THAN;
    }
  }

  const int left_size =
      MultiByteToWideChar(codepage, 9, left_bytes, left_count, nullptr, 0);
  if (left_size == 0)
    return 0;
  wchar_t *left_wide = static_cast<wchar_t *>(
      std::malloc((left_size * sizeof(wchar_t) + 3u) & ~3u));
  if (!left_wide) {
    return 0;
  }
  auto _free_left_wide = ::nr::make_scope_exit([&]() { std::free(left_wide); });
  if (!MultiByteToWideChar(codepage, 1, left_bytes, left_count, left_wide,
                           left_size))
    return 0;

  const int right_size =
      MultiByteToWideChar(codepage, 9, right_bytes, right_count, nullptr, 0);
  if (right_size == 0)
    return 0;
  wchar_t *right_wide = static_cast<wchar_t *>(
      std::malloc((right_size * sizeof(wchar_t) + 3u) & ~3u));
  if (!right_wide) {
    return 0;
  }
  auto _free_right_wide = ::nr::make_scope_exit([&]() { std::free(right_wide); });
  if (!MultiByteToWideChar(codepage, 1, right_bytes, right_count, right_wide,
                           right_size))
    return 0;
  return CompareStringW(locale, flags, left_wide, left_size, right_wide,
                        right_size);
}

// Main 006D9923. The final byte is read even when the count is zero.
std::uint32_t __cdecl
lap_crt_bounded_bytes_length_006d9923(std::uint32_t address,
                                      std::uint32_t count) {
  const auto *const start = reinterpret_cast<const volatile char *>(address);
  const auto *cursor = start;
  for (auto remaining = count; remaining && *cursor; --remaining)
    ++cursor;
  return *cursor ? count : static_cast<std::uint32_t>(cursor - start);
}
// Main 006D8EC6. Convert the wide environment. Read each slot again after
// allocation.
__declspec(noinline) std::uint32_t __cdecl
lap_crt_initialize_environment_006d8ec6() {
  std::uint32_t slot =
      *reinterpret_cast<const volatile std::uint32_t *>(lap_crt_data_00f9f224);
  auto entry = *reinterpret_cast<const volatile std::uint32_t *>(slot);
  if (entry == 0)
    return 0;

#ifdef _WIN32
  using Convert = decltype(&::WideCharToMultiByte);
#else
  using Convert = int (*)(UINT, DWORD, const wchar_t*, int, LPSTR, int, LPCSTR, LPBOOL);
#endif
  const auto convert =
      *reinterpret_cast<const volatile Convert *>(lap_crt_data_006e91dc);
  do {
    const int length =
        convert(1, 0, reinterpret_cast<const wchar_t *>(entry), -1, nullptr, 0,
                nullptr, nullptr);
    if (length == 0)
      return UINT32_MAX;

    auto *const buffer = static_cast<char *>(
        core::crt_allocate_006c683a(static_cast<std::uint32_t>(length)));
    if (!buffer)
      return UINT32_MAX;

    const auto current_entry =
        *reinterpret_cast<const volatile std::uint32_t *>(slot);
    if (convert(1, 0, reinterpret_cast<const wchar_t *>(current_entry), -1,
                buffer, length, nullptr, nullptr) == 0)
      return UINT32_MAX;

    lap_crt_set_environment_entry_006d994e(
        nr::platform::ptr_to_u32(buffer), 0);
    slot += 4u;
    entry = *reinterpret_cast<const volatile std::uint32_t *>(slot);
  } while (entry != 0);
  return 0;
}
// Main 006D994E, 391 bytes.
std::uint32_t __cdecl
lap_crt_set_environment_entry_006d994e(std::uint32_t entry_addr,
                                       std::uint32_t update_os) {
  if (entry_addr == 0)
    return UINT32_MAX;

  const auto equals_addr =
      lap_crt_find_multibyte_character_006d9c4e(entry_addr, '=');
  if (equals_addr == 0 || equals_addr == entry_addr)
    return UINT32_MAX;

  auto &env_vec = *reinterpret_cast<volatile std::uint32_t *>(lap_crt_data_00f9f21c);
  auto &wide_env = *reinterpret_cast<volatile std::uint32_t *>(lap_crt_data_00f9f224);
  const auto initial_env =
      *reinterpret_cast<const volatile std::uint32_t *>(lap_crt_data_00f9f220);

  const bool remove =
      (*reinterpret_cast<const volatile std::uint8_t *>(equals_addr + 1u) == 0);

  std::uint32_t vec = env_vec;
  if (vec == initial_env) {
    vec = lap_crt_copy_environment_006d9b2d(vec);
    env_vec = vec;
  }

  if (vec == 0) {
    if (update_os != 0 && wide_env != 0) {
      if (lap_crt_initialize_environment_006d8ec6() != 0)
        return UINT32_MAX;
    } else {
      if (remove)
        return 0;
      auto *first = static_cast<std::uint32_t *>(core::crt_allocate_006c683a(4u));
      env_vec = nr::platform::ptr_to_u32(first);
      if (!first)
        return UINT32_MAX;
      *first = 0;
      if (wide_env == 0) {
        auto *wide_first =
            static_cast<std::uint32_t *>(core::crt_allocate_006c683a(4u));
        wide_env = nr::platform::ptr_to_u32(wide_first);
        if (!wide_first)
          return UINT32_MAX;
        *wide_first = 0;
      }
    }
  }

  const std::uint32_t name_len = equals_addr - entry_addr;
  auto *table = reinterpret_cast<std::uint32_t *>(env_vec);
  std::int32_t index = static_cast<std::int32_t>(
      lap_crt_find_environment_entry_006d9ad5(entry_addr, name_len));

  using ReallocFn = void *(__cdecl *)(void *, std::uint32_t);
  auto realloc_fn = reinterpret_cast<ReallocFn>(&lap_crt_provider_006cc08f);

  if (index >= 0 && table[0] != 0) {
    if (remove) {
      core::crt_free_006c6751(reinterpret_cast<void *>(table[index]));
      std::int32_t cursor = index;
      while (table[cursor] != 0) {
        table[cursor] = table[cursor + 1];
        ++cursor;
      }
      if (auto *shrunk = static_cast<std::uint32_t *>(
              realloc_fn(table, static_cast<std::uint32_t>(cursor) * 4u))) {
        env_vec = nr::platform::ptr_to_u32(shrunk);
      }
    } else {
      table[index] = entry_addr;
    }
  } else {
    if (remove)
      return 0;
    if (index < 0)
      index = -index;
    auto *grown = static_cast<std::uint32_t *>(
        realloc_fn(table, static_cast<std::uint32_t>(index) * 4u + 8u));
    if (!grown)
      return UINT32_MAX;
    grown[index] = entry_addr;
    grown[index + 1] = 0;
    env_vec = nr::platform::ptr_to_u32(grown);
  }

  if (update_os != 0) {
    const auto *source = reinterpret_cast<const char *>(entry_addr);
    const std::uint32_t alloc_size = core::crt_strlen_006cbb00(source) + 2u;
    auto *copy = static_cast<char *>(core::crt_allocate_006c683a(alloc_size));
    if (copy) {
      core::crt_strcpy_006d3a20(copy, source);
      char *split = copy + (equals_addr - entry_addr);
      *split = '\0';
      const char *value = remove ? nullptr : (split + 1);
      using SetEnvFn = int(__stdcall *)(const char *, const char *);
      auto set_env = *reinterpret_cast<const volatile SetEnvFn *>(lap_crt_data_006e919c);
      set_env(copy, value);
      core::crt_free_006c6751(copy);
    }
  }
  return 0;
}
// Main 006D9AD5. Reload the slot after a matching prefix and the vector on exit.
__declspec(noinline) std::uint32_t __cdecl
lap_crt_find_environment_entry_006d9ad5(std::uint32_t name,
                                       std::uint32_t count) {
  const auto *const live_vector =
      reinterpret_cast<const volatile std::uint32_t *>(lap_crt_data_00f9f21c);
  auto slot = *live_vector;
  for (;;) {
    const auto *const entry_slot =
        reinterpret_cast<const volatile std::uint32_t *>(slot);
    const auto entry = *entry_slot;
    if (entry == 0) {
      const auto index = static_cast<std::int32_t>(slot - *live_vector) >> 2;
      return 0u - static_cast<std::uint32_t>(index);
    }

    if (lap_crt_compare_multibyte_prefix_006d8e87(name, entry, count) == 0) {
      const auto current_entry = *entry_slot;
      const auto suffix =
          *reinterpret_cast<const volatile char *>(current_entry + count);
      if (suffix == '=' || suffix == '\0') {
        return static_cast<std::uint32_t>(
            static_cast<std::int32_t>(slot - *live_vector) >> 2);
      }
    }
    slot += 4u;
  }
}
// Main 006D9B2D. Count later slots including the terminator if nonempty.
__declspec(noinline) std::uint32_t __cdecl
lap_crt_copy_environment_006d9b2d(std::uint32_t source_slot) {
  if (source_slot == 0)
    return 0;

  std::uint32_t count = 0;
  if (*reinterpret_cast<const volatile std::uint32_t *>(source_slot) != 0) {
    auto slot = source_slot + 4u;
    std::uint32_t entry;
    do {
      entry = *reinterpret_cast<const volatile std::uint32_t *>(slot);
      ++count;
      slot += 4u;
    } while (entry != 0);
  }

  const auto base =
      nr::platform::ptr_to_u32(core::crt_allocate_006c683a(4u * count + 4u));
  if (base == 0)
    core::crt_message_exit_006c6708(9);

  auto destination_slot = base;
  auto entry = *reinterpret_cast<const volatile std::uint32_t *>(source_slot);
  while (entry != 0) {
    source_slot += 4u;
    const auto copied_entry = lap_crt_copy_environment_string_006d9ce5(entry);
    *reinterpret_cast<volatile std::uint32_t *>(destination_slot) = copied_entry;
    entry = *reinterpret_cast<const volatile std::uint32_t *>(source_slot);
    destination_slot += 4u;
  }
  *reinterpret_cast<volatile std::uint32_t *>(destination_slot) = 0;
  return base;
}
// Main 006D9CE5. Return the copy routine's result.
__declspec(noinline) std::uint32_t __cdecl
lap_crt_copy_environment_string_006d9ce5(std::uint32_t address) {
  if (address == 0)
    return 0;

  const auto *source = reinterpret_cast<const char *>(address);
  const auto size = core::crt_strlen_006cbb00(source) + 1u;
  auto *destination = static_cast<char *>(core::crt_allocate_006c683a(size));
  if (!destination)
    return 0;

  return nr::platform::ptr_to_u32(
      core::crt_strcpy_006d3a20(destination, source));
}
// Main 006D9C4E, 151 bytes. Keep native public words and cleanup.
std::uint32_t __cdecl
lap_crt_find_multibyte_character_006d9c4e(std::uint32_t address,
                                          std::uint32_t key) {
  if (static_cast<const volatile std::uint32_t &>(
          core::crt_multibyte_active_00fae92c) == 0) {
    return nr::platform::ptr_to_u32(
        core::find_character_006c6190(reinterpret_cast<const char *>(address),
                                      static_cast<std::int32_t>(key)));
  }

  core::crt_lock_006d0236(25);
  const auto *cursor =
      reinterpret_cast<const volatile unsigned char *>(address);
  const volatile std::uint8_t *const byte_types =
      core::crt_multibyte_type_00faea40;
  const volatile unsigned char *match = nullptr;
  for (;;) {
    const std::uint32_t first = *cursor;
    if (first == 0) {
      if (key == 0)
        match = cursor;
      break;
    }
    if ((byte_types[first + 1] & 4) != 0) {
      const std::uint32_t second = cursor[1];
      if (second == 0)
        break;
      if (key == ((first << 8) | second)) {
        match = cursor;
        break;
      }
      cursor += 2;
    } else {
      if (key == first) {
        match = cursor;
        break;
      }
      ++cursor;
    }
  }
  core::crt_unlock_006d0297(25);
  return nr::platform::ptr_to_u32(match);
}
} // namespace nr2003::menus
