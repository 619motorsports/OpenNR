#include "lap_time_class_crt.h"

#include "../core/crt_error_text.h"
#include "../core/crt_multibyte.h"
#include "../core/crt_startup.h"
#include "../core/crt_strings.h"
#include "../core/locale_native.h"
#include <malloc.h>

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
    const auto candidate = reinterpret_cast<std::uint32_t>(*slot);
    if (*reinterpret_cast<const volatile char *>(candidate + length) != '=')
      continue;
    if (lap_crt_compare_multibyte_prefix_006d8e87(candidate, name, length) == 0)
      return reinterpret_cast<std::uint32_t>(*slot) + length + 1u;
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
  wchar_t *left_wide;
  __try {
    left_wide = static_cast<wchar_t *>(
        _alloca((left_size * sizeof(wchar_t) + 3u) & ~3u));
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return 0;
  }
  if (!MultiByteToWideChar(codepage, 1, left_bytes, left_count, left_wide,
                           left_size))
    return 0;

  const int right_size =
      MultiByteToWideChar(codepage, 9, right_bytes, right_count, nullptr, 0);
  if (right_size == 0)
    return 0;
  wchar_t *right_wide;
  __try {
    right_wide = static_cast<wchar_t *>(
        _alloca((right_size * sizeof(wchar_t) + 3u) & ~3u));
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return 0;
  }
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

  using Convert = decltype(&::WideCharToMultiByte);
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
        reinterpret_cast<std::uint32_t>(buffer), 0);
    slot += 4u;
    entry = *reinterpret_cast<const volatile std::uint32_t *>(slot);
  } while (entry != 0);
  return 0;
}
// Main 006D994E, 391 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl
lap_crt_set_environment_entry_006d994e(std::uint32_t, std::uint32_t) {
  __asm {
        push ebp
        mov ebp, esp
        push ecx
        push ecx
        push ebx
        push esi
        push edi
        xor edi, edi
        cmp dword ptr [ebp + 08h], edi
        je lap_crt_label_006d99b2
        push 03dh
        push dword ptr [ebp + 08h]
        call lap_crt_find_multibyte_character_006d9c4e
        mov esi, eax
        pop ecx
        cmp esi, edi
        pop ecx
        mov dword ptr [ebp - 08h], esi
        je lap_crt_label_006d99b2
        cmp dword ptr [ebp + 08h], esi
        je lap_crt_label_006d99b2
        mov eax, dword ptr [lap_crt_data_00f9f21c]
        xor ebx, ebx
        cmp byte ptr [esi + 01h], bl
        sete bl
        cmp eax, dword ptr [lap_crt_data_00f9f220]
        jne lap_crt_label_006d9998
        push eax
        call lap_crt_copy_environment_006d9b2d
        pop ecx
        mov dword ptr [lap_crt_data_00f9f21c], eax
    lap_crt_label_006d9998:
        cmp eax, edi
        jne lap_crt_label_006d99f0
        cmp dword ptr [ebp + 0ch], edi
        je lap_crt_label_006d99ba
        cmp dword ptr [lap_crt_data_00f9f224], edi
        je lap_crt_label_006d99ba
        call lap_crt_initialize_environment_006d8ec6
        test eax, eax
        je lap_crt_label_006d99f0
    lap_crt_label_006d99b2:
        or eax, -01h
    lap_crt_label_006d99b5:
        pop edi
        pop esi
        pop ebx
        leave
        _emit 0xc3
    lap_crt_label_006d99ba:
        cmp ebx, edi
        jne lap_crt_label_006d9ace
        push 04h
        call lap_crt_provider_006c683a
        cmp eax, edi
        pop ecx
        mov dword ptr [lap_crt_data_00f9f21c], eax
        je lap_crt_label_006d99b2
        mov dword ptr [eax], edi
        cmp dword ptr [lap_crt_data_00f9f224], edi
        jne lap_crt_label_006d99f0
        push 04h
        call lap_crt_provider_006c683a
        cmp eax, edi
        pop ecx
        mov dword ptr [lap_crt_data_00f9f224], eax
        je lap_crt_label_006d99b2
        mov dword ptr [eax], edi
    lap_crt_label_006d99f0:
        sub esi, dword ptr [ebp + 08h]
        mov edi, dword ptr [lap_crt_data_00f9f21c]
        mov dword ptr [ebp - 04h], edi
        push esi
        push dword ptr [ebp + 08h]
        call lap_crt_find_environment_entry_006d9ad5
        mov esi, eax
        pop ecx
        test esi, esi
        pop ecx
        jl lap_crt_label_006d9a50
        cmp dword ptr [edi], 00h
        je lap_crt_label_006d9a50
        test ebx, ebx
        je lap_crt_label_006d9a48
        push dword ptr [edi + 4*esi]
        lea edi, [edi + 4*esi]
        call lap_crt_provider_006c6751
        pop ecx
    lap_crt_label_006d9a22:
        cmp dword ptr [edi], 00h
        je lap_crt_label_006d9a32
        mov eax, dword ptr [edi + 04h]
        inc esi
        mov dword ptr [edi], eax
        add edi, 04h
        jmp lap_crt_label_006d9a22
    lap_crt_label_006d9a32:
        mov eax, esi
        shl eax, 02h
        push eax
        push dword ptr [ebp - 04h]
        call lap_crt_provider_006cc08f
        pop ecx
        test eax, eax
        pop ecx
        je lap_crt_label_006d9a82
        jmp lap_crt_label_006d9a7d
    lap_crt_label_006d9a48:
        mov eax, dword ptr [ebp + 08h]
        mov dword ptr [edi + 4*esi], eax
        jmp lap_crt_label_006d9a82
    lap_crt_label_006d9a50:
        test ebx, ebx
        jne lap_crt_label_006d9ace
        test esi, esi
        jge lap_crt_label_006d9a5a
        neg esi
    lap_crt_label_006d9a5a:
        lea eax, [4*esi + 08h]
        push eax
        push edi
        call lap_crt_provider_006cc08f
        pop ecx
        test eax, eax
        pop ecx
        je lap_crt_label_006d99b2
        mov ecx, dword ptr [ebp + 08h]
        mov dword ptr [eax + 4*esi], ecx
        and dword ptr [eax + 4*esi + 04h], 00h
    lap_crt_label_006d9a7d:
        mov dword ptr [lap_crt_data_00f9f21c], eax
    lap_crt_label_006d9a82:
        cmp dword ptr [ebp + 0ch], 00h
        je lap_crt_label_006d9ace
        push dword ptr [ebp + 08h]
        call lap_crt_provider_006cbb00
        inc eax
        inc eax
        push eax
        call lap_crt_provider_006c683a
        mov esi, eax
        pop ecx
        test esi, esi
        pop ecx
        je lap_crt_label_006d9ace
        push dword ptr [ebp + 08h]
        push esi
        call lap_crt_provider_006d3a20
        mov eax, esi
        pop ecx
        sub eax, dword ptr [ebp + 08h]
        pop ecx
        add eax, dword ptr [ebp - 08h]
        and byte ptr [eax], 00h
        inc eax
        neg ebx
        sbb ebx, ebx
        not ebx
        and ebx, eax
        push ebx
        push esi
        call dword ptr [lap_crt_data_006e919c]
        push esi
        call lap_crt_provider_006c6751
        pop ecx
    lap_crt_label_006d9ace:
        xor eax, eax
        jmp lap_crt_label_006d99b5
  }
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
      reinterpret_cast<std::uint32_t>(core::crt_allocate_006c683a(4u * count + 4u));
  if (base == 0)
    core::crt_message_exit_006c6708(9);

  // The error callback can return, so keep destination accesses in asm.
  auto destination_slot = base;
  auto entry = *reinterpret_cast<const volatile std::uint32_t *>(source_slot);
  while (entry != 0) {
    source_slot += 4u;
    const auto copied_entry = lap_crt_copy_environment_string_006d9ce5(entry);
    __asm {
      mov ecx, destination_slot
      mov eax, copied_entry
      mov dword ptr [ecx], eax
    }
    entry = *reinterpret_cast<const volatile std::uint32_t *>(source_slot);
    destination_slot += 4u;
  }
  __asm {
    mov ecx, destination_slot
    and dword ptr [ecx], 0
  }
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

  return reinterpret_cast<std::uint32_t>(
      core::crt_strcpy_006d3a20(destination, source));
}
// Main 006D9C4E, 151 bytes. Keep native public words and cleanup.
std::uint32_t __cdecl
lap_crt_find_multibyte_character_006d9c4e(std::uint32_t address,
                                          std::uint32_t key) {
  if (static_cast<const volatile std::uint32_t &>(
          core::crt_multibyte_active_00fae92c) == 0) {
    return reinterpret_cast<std::uint32_t>(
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
  return reinterpret_cast<std::uint32_t>(match);
}
} // namespace nr2003::menus
