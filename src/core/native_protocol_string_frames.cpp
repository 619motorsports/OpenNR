#include "../platform/ptr32.h"
#include "network/protocol_buffer_reader.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "menus/audio_backend_two.h"
#include "menus/layout_button_shared.h"
#include "menus/view_object_initialize.h"
#include "core/crt_memory.h"
#include "core/crt_error_text.h"
#include "core/crt_formatted_output.h"
#include "graphics/startup_graphics_options.h"
#include <algorithm>
#include <iterator>
#include <windows.h>
#include <intrin.h>
#pragma intrinsic(_AddressOfReturnAddress, __movsd, __movsb)
#include "core/game_server_view_transfer.h"
#include "network/worker_packet_protocol_dependencies.h"

extern "C" {
extern char main_protocol_status_text_00759300[];
extern const std::int32_t main_protocol_status_run_starts[20];
extern const std::uint16_t main_protocol_status_run_indices[21];
extern const std::uint16_t main_protocol_status_string_offsets[319];
// Main 006FC5F8: empty narrow string literal with valid preceding zero byte.
alignas(4) extern const std::uint8_t protocol_native_view_006fc5f8[4]{0, 0, 0, 0};
}

namespace nr2003::core {
// Main 006FC614: empty wide string literal.
alignas(2) std::uint8_t game_view_empty_wide_text_006fc614[4]{0, 0, 0, 0};
}

using namespace nr2003::core;
using namespace nr2003::network;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::core {
// Main 0062E040, 519 bytes: VC6 basic_string::assign(const string&, pos, count).
void* __fastcall assign_native_substring_0062e040(
    void* object, void*, const void* source, std::uint32_t pos, std::uint32_t count) {
    auto* const self = static_cast<std::uint8_t*>(object);
    const auto* const src = static_cast<const std::uint8_t*>(source);
    auto& data_slot = *reinterpret_cast<char**>(self + 0x04);
    auto& length_slot = *reinterpret_cast<std::uint32_t*>(self + 0x08);
    auto& capacity_slot = *reinterpret_cast<std::uint32_t*>(self + 0x0c);

    const auto src_len = *reinterpret_cast<const std::uint32_t*>(src + 0x08);
    if (src_len < pos)
        throw_native_string_position_006d9f3c();

    std::uint32_t n = src_len - pos;
    if (count < n)
        n = count;

    if (object == source) {
        const std::uint32_t tail_pos = pos + n;
        if (length_slot < tail_pos)
            throw_native_string_position_006d9f3c();
        const std::uint32_t tail_count = length_slot - tail_pos;
        if (tail_count > 0) {
            detach_native_string_006336c0(object, nullptr);
            const std::uint32_t cur_len = length_slot;
            char* const ptr = data_slot;
            crt_move_006c5390(ptr + tail_pos, ptr + tail_pos + tail_count,
                              cur_len - tail_pos - tail_count);
            const std::uint32_t new_len = cur_len - tail_count;
            if (static_cast<std::uint8_t>(reserve_native_string_00630f30(object, nullptr, new_len, 0)) != 0) {
                length_slot = new_len;
                data_slot[new_len] = '\0';
            }
        }
        const std::uint32_t head_count = pos < length_slot ? pos : length_slot;
        if (head_count > 0) {
            detach_native_string_006336c0(object, nullptr);
            const std::uint32_t new_len = length_slot - head_count;
            char* const ptr = data_slot;
            crt_move_006c5390(ptr, ptr + head_count, new_len);
            if (static_cast<std::uint8_t>(reserve_native_string_00630f30(object, nullptr, new_len, 0)) != 0) {
                terminate_native_string_00630f10(object, nullptr, new_len);
            }
        }
        return object;
    }

    if (native_string_limit_006335c0() < n)
        throw_native_string_length_006d9d10();

    length_slot = 0;
    if (data_slot != nullptr && static_cast<std::uint8_t>(data_slot[-1]) != 0) {
        if (n == 0) {
            reset_native_string_0062e250(object, nullptr, 1);
            return object;
        }
        grow_native_string_006335d0(object, nullptr, n);
    } else {
        if (n == 0) {
            reset_native_string_0062e250(object, nullptr, 1);
            return object;
        }
        if (capacity_slot > 0x1fu || capacity_slot < n) {
            reset_native_string_0062e250(object, nullptr, 1);
            grow_native_string_006335d0(object, nullptr, n);
        }
    }

    const char* src_data = *reinterpret_cast<const char* const*>(src + 0x04);
    if (!src_data)
        src_data = reinterpret_cast<const char*>(protocol_native_view_006fc5f8);
    __movsb(reinterpret_cast<unsigned char*>(data_slot),
            reinterpret_cast<const unsigned char*>(src_data + pos), n);
    length_slot = n;
    data_slot[n] = '\0';
    return object;
}

// Main 0062E250, 66 bytes: VC6 basic_string::_Tidy.
void __fastcall reset_native_string_0062e250(void* object, void*, std::uint32_t release) {
    auto* const base = static_cast<std::uint8_t*>(object);
    auto& data_slot = *reinterpret_cast<char**>(base + 0x04);
    auto& length_slot = *reinterpret_cast<std::uint32_t*>(base + 0x08);
    auto& capacity_slot = *reinterpret_cast<std::uint32_t*>(base + 0x0c);
    if (static_cast<std::uint8_t>(release) != 0 && data_slot != nullptr) {
        auto* const header = reinterpret_cast<std::uint8_t*>(data_slot - 1);
        if (*header != 0)
            --(*header);
        else
            delete_no_track_object_00401cf0(header);
    }
    data_slot = nullptr;
    length_slot = 0;
    capacity_slot = 0;
}

// Main 00630D80, 154 bytes: VC6 basic_string::assign(const char*, size_type).
void* __fastcall assign_native_text_00630d80(
    void* object, void*, const char* text, std::uint32_t length) {
    if (length > 0xfffffffdu)
        throw_native_string_length_006d9d10();

    auto* const base = static_cast<std::uint8_t*>(object);
    auto& data_slot = *reinterpret_cast<char**>(base + 0x04);
    auto& length_slot = *reinterpret_cast<std::uint32_t*>(base + 0x08);
    auto& capacity_slot = *reinterpret_cast<std::uint32_t*>(base + 0x0c);

    length_slot = 0;
    if (data_slot != nullptr && static_cast<std::uint8_t>(data_slot[-1]) != 0) {
        if (length == 0) {
            auto* const header = reinterpret_cast<std::uint8_t*>(data_slot - 1);
            --(*header);
            data_slot = nullptr;
            length_slot = 0;
            capacity_slot = 0;
            return object;
        }
        grow_native_string_006335d0(object, nullptr, length);
    } else {
        if (length == 0) {
            reset_native_string_0062e250(object, nullptr, 1);
            return object;
        }
        if (capacity_slot > 0x1fu || capacity_slot < length) {
            reset_native_string_0062e250(object, nullptr, 1);
            grow_native_string_006335d0(object, nullptr, length);
        }
    }

    __movsb(reinterpret_cast<unsigned char*>(data_slot),
            reinterpret_cast<const unsigned char*>(text), length);
    length_slot = length;
    data_slot[length] = '\0';
    return object;
}

// Main 00630F10, 17 bytes: VC6 basic_string::_Eos.
void __fastcall terminate_native_string_00630f10(void* object, void*, std::uint32_t length) {
    auto* const base = static_cast<std::uint8_t*>(object);
    *reinterpret_cast<std::uint32_t*>(base + 0x08) = length;
    (*reinterpret_cast<char**>(base + 0x04))[length] = '\0';
}

// Main 00630F30, 284 bytes: VC6 basic_string::_Grow.
std::uint32_t __fastcall reserve_native_string_00630f30(
    void* object, void*, std::uint32_t requested, std::uint32_t trim) {
    if (requested > 0xfffffffdu)
        throw_native_string_length_006d9d10();

    auto* const base = static_cast<std::uint8_t*>(object);
    auto& data_slot = *reinterpret_cast<char**>(base + 0x04);
    auto& length_slot = *reinterpret_cast<std::uint32_t*>(base + 0x08);
    auto& capacity_slot = *reinterpret_cast<std::uint32_t*>(base + 0x0c);

    const bool trim_flag = static_cast<std::uint8_t>(trim) != 0;
    if (trim_flag)
        length_slot = 0;
    else if (requested < length_slot)
        length_slot = requested;

    if (data_slot != nullptr && static_cast<std::uint8_t>(data_slot[-1]) != 0) {
        if (requested == 0) {
            auto* const header = reinterpret_cast<std::uint8_t*>(data_slot - 1);
            --(*header);
            data_slot = nullptr;
            length_slot = 0;
            capacity_slot = 0;
            return 0;
        }
        grow_native_string_006335d0(object, nullptr, requested);
        return 1;
    }

    if (requested == 0) {
        if (trim_flag) {
            reset_native_string_0062e250(object, nullptr, 1);
        } else if (data_slot != nullptr) {
            data_slot[0] = '\0';
            length_slot = 0;
        }
        return 0;
    }

    if (trim_flag) {
        if (capacity_slot > 0x1fu || capacity_slot < requested) {
            reset_native_string_0062e250(object, nullptr, 1);
            grow_native_string_006335d0(object, nullptr, requested);
        }
    } else if (capacity_slot < requested) {
        grow_native_string_006335d0(object, nullptr, requested);
    }
    return 1;
}

// Main 006335C0, 6 bytes: VC6 basic_string::max_size.
std::uint32_t __cdecl native_string_limit_006335c0() {
    return 0xfffffffdu;
}
// Main 006335D0, 238 bytes; retain published native homes.
// Main 006335D0, 236 bytes: VC6 basic_string::_Copy for narrow strings.
void __fastcall grow_native_string_006335d0(void *object, void *,
                                           std::uint32_t requested) {
  auto *const base = static_cast<std::uint8_t *>(object);
  auto &data_slot = *reinterpret_cast<char **>(base + 0x04);
  const auto length = *reinterpret_cast<const std::uint32_t *>(base + 0x08);
  auto &capacity_slot = *reinterpret_cast<std::uint32_t *>(base + 0x0c);

  std::uint32_t capacity = requested | 0x1fu;
  if (capacity > 0xfffffffdu)
    capacity = requested;

  char *raw = nullptr;
  try {
    const auto alloc_size = static_cast<std::int32_t>(capacity + 2u);
    raw = static_cast<char *>(
        allocate_no_track_object_00401d10(alloc_size >= 0 ? alloc_size : 0));
  } catch (...) {
    capacity = requested;
    const auto alloc_size = static_cast<std::int32_t>(capacity + 2u);
    raw = static_cast<char *>(
        allocate_no_track_object_00401d10(alloc_size >= 0 ? alloc_size : 0));
  }

  if (length > 0) {
    __movsb(reinterpret_cast<unsigned char *>(raw + 1),
            reinterpret_cast<const unsigned char *>(data_slot), length);
  }

  if (data_slot != nullptr) {
    auto *const header = reinterpret_cast<std::uint8_t *>(data_slot - 1);
    if (*header != 0)
      --(*header);
    else
      delete_no_track_object_00401cf0(header);
  }

  capacity_slot = capacity;
  char *const next_data = raw + 1;
  data_slot = next_data;
  next_data[-1] = 0;
  next_data[length] = '\0';
}
// Main 006336C0, 79 bytes: VC6 basic_string::_Split.
void __fastcall detach_native_string_006336c0(void* object, void*) {
    auto* const base = static_cast<std::uint8_t*>(object);
    auto& data_slot = *reinterpret_cast<char**>(base + 0x04);
    auto& length_slot = *reinterpret_cast<std::uint32_t*>(base + 0x08);
    auto& capacity_slot = *reinterpret_cast<std::uint32_t*>(base + 0x0c);
    if (data_slot != nullptr && static_cast<std::uint8_t>(data_slot[-1]) != 0) {
        const auto length = length_slot;
        if (length > 0xfffffffdu)
            throw_native_string_length_006d9d10();
        if (length == 0) {
            auto* const header = reinterpret_cast<std::uint8_t*>(data_slot - 1);
            --(*header);
            data_slot = nullptr;
            length_slot = 0;
            capacity_slot = 0;
        } else {
            grow_native_string_006335d0(object, nullptr, length);
        }
    }
    if (data_slot != nullptr)
        data_slot[-1] = 0;
}

// Main 00630E20,234 bytes. Keep the count home live across the move provider.
__declspec(noinline) void* __fastcall erase_native_character_span_00630e20(
    void* receiver, void*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    auto* const homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    auto word = [](std::uintptr_t address) -> volatile Word& {
        return *reinterpret_cast<volatile Word*>(address);
    };
    auto byte = [](std::uintptr_t address) -> volatile std::uint8_t& {
        return *reinterpret_cast<volatile std::uint8_t*>(address);
    };
    const auto initial_position = homes[1];
    const auto initial_length = word(self + 8u);
    if (initial_length < initial_position) throw_native_string_position_006d9f3c();
    const auto available = initial_length - initial_position;
    auto removed = homes[2];
    if (available < removed) {
        homes[2] = available;
        removed = available;
    }
    if (removed == 0) return receiver;
    const auto initial_data = word(self + 4u);
    if (initial_data != 0 && byte(initial_data - 1u) != 0)
        reserve_native_string_00630f30(receiver, nullptr, initial_length, 0);
    const auto data = word(self + 4u);
    if (data != 0) byte(data - 1u) = 0;
    const auto length = word(self + 8u);
    const auto position = homes[1];
    const auto destination = data + position;
    crt_move_006c5390(reinterpret_cast<void*>(destination),
        reinterpret_cast<void*>(destination + removed), (length - position) - removed);
    const auto current_removed = homes[2];
    const auto remaining = length - current_removed;
    if (remaining > 0xfffffffdu) throw_native_string_length_006d9d10();
    if (remaining < length) word(self + 8u) = remaining;
    if (data != 0) {
        const auto references = byte(data - 1u);
        if (references != 0) {
            if (remaining == 0) {
                word(self + 4u) = 0;
                word(self + 8u) = 0;
                word(self + 12u) = 0;
                byte(data - 1u) = static_cast<std::uint8_t>(references - 1u);
                return receiver;
            }
            grow_native_string_006335d0(receiver, nullptr, remaining);
        } else {
            if (remaining == 0) {
                word(self + 8u) = 0;
                byte(data) = 0;
                return receiver;
            }
            if (word(self + 12u) < remaining)
                grow_native_string_006335d0(receiver, nullptr, remaining);
        }
    } else {
        if (remaining == 0) return receiver;
        if (word(self + 12u) < remaining)
            grow_native_string_006335d0(receiver, nullptr, remaining);
    }
    const auto current_data = word(self + 4u);
    word(self + 8u) = remaining;
    byte(current_data + remaining) = 0;
    return receiver;
}

namespace {
using WideWord = std::uint32_t;
template<class T = WideWord> volatile T& wide_field(std::uintptr_t address, WideWord offset = 0) {
    return *reinterpret_cast<volatile T*>(address + offset);
}
void copy_wide_blocks(std::uintptr_t destination, std::uintptr_t source, WideWord count) {
    for (WideWord words = count >> 1u; words != 0; --words) {
        const auto value = wide_field(source);
        wide_field(destination) = value;
        source += 4u;
        destination += 4u;
    }
    if ((count & 1u) != 0) {
        const auto value = wide_field<std::uint16_t>(source);
        wide_field<std::uint16_t>(destination) = value;
    }
}
struct WideTextScope {
    void* value;
    bool armed = true;
    ~WideTextScope() noexcept(false) {
        if (armed) reinterpret_cast<GameViewWideString*>(value)->destroy_0062d780();
    }
};
}

// Main 00633F80,6 bytes. ECX and the incoming scratch registers are not read.
WideWord __cdecl native_wide_string_limit_00633f80() {
    return 0x7ffffffdu;
}

// Main 0062C860,32 bytes. The copy is forward and returns the original destination.
__declspec(noinline) void* __cdecl copy_native_wide_words_0062c860(void*, const void*, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto destination = homes[1];
    const auto count = homes[3];
    const auto source = homes[2];
    copy_wide_blocks(destination, source, count);
    return reinterpret_cast<void*>(destination);
}

// Main 0062D730,69 bytes. Only an overlapping higher destination copies backward.
__declspec(noinline) void* __cdecl move_native_wide_words_0062d730(void*, const void*, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto destination = homes[1];
    const auto count = homes[3];
    const auto source = homes[2];
    const auto source_end = source + count * 2u;
    if (source < destination && destination < source_end) {
        auto input = source_end;
        auto output = destination + count * 2u;
        for (auto remaining = count; remaining != 0; --remaining) {
            const auto value = wide_field<std::uint16_t>(input - 2u);
            input -= 2u;
            output -= 2u;
            wide_field<std::uint16_t>(output) = value;
        }
    } else {
        copy_wide_blocks(destination, source, count);
    }
    return reinterpret_cast<void*>(destination);
}

// Main 00633F90 CFG spans246 bytes, including catch00633FEE and tail00634018.
// State0 covers the normal shared tail as well as the rounded allocation.
__declspec(noinline) WideWord __fastcall grow_native_wide_string_00633f90(void* receiver, void*, WideWord requested_arg) {
#ifndef _WIN32
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto requested = requested_arg;
    WideWord capacity = requested | 0x1fu;
    if (capacity > 0x7ffffffdu) capacity = requested;
    auto elements = capacity + 2u;
    if (static_cast<std::int32_t>(elements) < 0) elements = 0;
    auto* allocation = static_cast<std::uint8_t*>(allocate_no_track_object_00401d10(elements * 2u));
    auto* const data_ptr = allocation + 2u;
    const auto length = wide_field(self, 8);
    const auto old_token = wide_field(self, 4);
    if (length != 0 && old_token != 0) {
        auto* const old_ptr = nr::platform::u32_to_ptr<std::uint8_t>(old_token);
        std::memcpy(data_ptr, old_ptr, static_cast<std::size_t>(length) * 2u);
    }
    if (old_token != 0) {
        auto* const old_ptr = nr::platform::u32_to_ptr<std::uint8_t>(old_token);
        const auto references = old_ptr[-1];
        if (references == 0) delete_no_track_object_00401cf0(old_ptr - 2u);
        else old_ptr[-1] = static_cast<std::uint8_t>(references - 1u);
    }
    const auto data_token = nr::platform::ptr_to_u32(data_ptr);
    wide_field(self, 12) = capacity;
    wide_field(self, 4) = data_token;
    data_ptr[-1] = 0;
    *reinterpret_cast<std::uint16_t*>(data_ptr + static_cast<std::size_t>(length) * 2u) = 0;
    return data_token;
#else
    (void)requested_arg;
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto requested = homes[1];
    volatile WideWord capacity = requested | 0x1fu;
    if (capacity > 0x7ffffffdu) capacity = requested;
    auto finish = [&]() -> WideWord {
        const auto length = wide_field(self, 8);
        if (length != 0) {
            const auto allocation = homes[1];
            auto source = wide_field(self, 4);
            auto output = allocation + 2u;
            for (auto remaining = length; remaining != 0; --remaining) {
                const auto value = wide_field<std::uint16_t>(source);
                wide_field<std::uint16_t>(output) = value;
                source += 2u;
                output += 2u;
            }
        }
        const auto old = wide_field(self, 4);
        if (old != 0) {
            const auto references = wide_field<std::uint8_t>(old - 1u);
            if (references == 0) delete_no_track_object_00401cf0(reinterpret_cast<void*>(old - 2u));
            else wide_field<std::uint8_t>(old - 1u) = static_cast<std::uint8_t>(references - 1u);
        }
        const auto allocation = homes[1];
        const auto data = allocation + 2u;
        wide_field(self, 12) = capacity;
        wide_field(self, 4) = data;
        wide_field<std::uint8_t>(data - 1u) = 0;
        wide_field<std::uint16_t>(data + length * 2u) = 0;
        return data;
    };
    try {
        auto elements = capacity + 2u;
        if (static_cast<std::int32_t>(elements) < 0) elements = 0;
        homes[1] = nr::platform::ptr_to_u32(allocate_no_track_object_00401d10(elements * 2u));
        return finish();
    } catch (...) {
        capacity = homes[1];
        auto elements = capacity + 2u;
        if (static_cast<std::int32_t>(elements) < 0) elements = 0;
        homes[1] = nr::platform::ptr_to_u32(allocate_no_track_object_00401d10(elements * 2u));
        return finish();
    }
#endif
}

// Main 00631310,294 bytes. AL is the result consumed by every retained caller.
__declspec(noinline) std::uint8_t __fastcall reserve_native_wide_string_00631310(
    void* receiver, void*, WideWord, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto requested = homes[1];
    if (requested > 0x7ffffffdu) throw_native_string_length_006d9d10();
    const auto replace = *reinterpret_cast<volatile std::uint8_t*>(homes + 2);
    if (replace != 0) wide_field(self, 8) = 0;
    else if (requested < wide_field(self, 8)) wide_field(self, 8) = requested;
    const auto data = wide_field(self, 4);
    if (data != 0) {
        const auto references = wide_field<std::uint8_t>(data - 1u);
        if (references != 0) {
            if (requested != 0) {
                grow_native_wide_string_00633f90(receiver, nullptr, requested);
                return 1;
            }
            wide_field(self, 4) = 0;
            wide_field(self, 8) = 0;
            wide_field(self, 12) = 0;
            wide_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
            return 0;
        }
    }
    if (requested == 0) {
        if (replace != 0) {
            if (data != 0) {
                const auto references = wide_field<std::uint8_t>(data - 1u);
                if (references != 0) {
                    wide_field(self, 4) = 0;
                    wide_field(self, 12) = 0;
                    wide_field(self, 8) = 0;
                    wide_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
                    return 0;
                }
                delete_no_track_object_00401cf0(reinterpret_cast<void*>(data - 2u));
            }
            wide_field(self, 4) = 0;
            wide_field(self, 12) = 0;
            wide_field(self, 8) = 0;
            return 0;
        }
        if (data != 0) {
            wide_field<std::uint16_t>(data) = 0;
            wide_field(self, 8) = 0;
        }
        return 0;
    }
    if (replace != 0) {
        const auto capacity = wide_field(self, 12);
        if (capacity <= 0x1fu && capacity >= requested) return 1;
        if (data != 0) {
            const auto references = wide_field<std::uint8_t>(data - 1u);
            if (references != 0) {
                wide_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
                wide_field(self, 4) = 0;
                wide_field(self, 8) = 0;
                wide_field(self, 12) = 0;
                grow_native_wide_string_00633f90(receiver, nullptr, requested);
                return 1;
            }
            delete_no_track_object_00401cf0(reinterpret_cast<void*>(data - 2u));
        }
        wide_field(self, 4) = 0;
        wide_field(self, 8) = 0;
        wide_field(self, 12) = 0;
        grow_native_wide_string_00633f90(receiver, nullptr, requested);
        return 1;
    }
    if (wide_field(self, 12) < requested) grow_native_wide_string_00633f90(receiver, nullptr, requested);
    return 1;
}

// Main 00634090,82 bytes.
void __fastcall detach_native_wide_string_00634090(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto data = wide_field(self, 4);
    if (data != 0 && wide_field<std::uint8_t>(data - 1u) != 0) {
        const auto length = wide_field(self, 8);
        if (length > 0x7ffffffdu) throw_native_string_length_006d9d10();
        if (length == 0) {
            const auto references = wide_field<std::uint8_t>(data - 1u);
            wide_field(self, 4) = 0;
            wide_field(self, 8) = 0;
            wide_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
            wide_field(self, 12) = 0;
        } else {
            grow_native_wide_string_00633f90(receiver, nullptr, length);
        }
    }
    const auto current_data = wide_field(self, 4);
    if (current_data != 0) wide_field<std::uint8_t>(current_data - 1u) = 0;
}

// Main 006312F0,19 bytes.
__declspec(noinline) void __fastcall terminate_native_wide_string_006312f0(void* receiver, void*, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto length = homes[1];
    const auto data = wide_field(self, 4);
    wide_field(self, 8) = length;
    wide_field<std::uint16_t>(data + length * 2u) = 0;
}

// Main 00631250,160 bytes. The text home is loaded only after allocation/reset.
__declspec(noinline) void* __thiscall GameViewWideString::assign_00631250(const void*, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    const auto length = homes[2];
    if (length > 0x7ffffffdu) throw_native_string_length_006d9d10();
    const auto data = wide_field(self, 4);
    wide_field(self, 8) = 0;
    bool grow = true;
    if (data != 0) {
        const auto references = wide_field<std::uint8_t>(data - 1u);
        if (references != 0) {
            if (length == 0) {
                wide_field(self, 4) = 0;
                wide_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
                wide_field(self, 8) = 0;
                wide_field(self, 12) = 0;
                return this;
            }
        } else {
            if (length == 0) {
                network::lower_protocol_0062e820(this, nullptr, 1);
                return this;
            }
            const auto capacity = wide_field(self, 12);
            if (capacity <= 0x1fu && capacity >= length) grow = false;
            else network::lower_protocol_0062e820(this, nullptr, 1);
        }
    } else {
        if (length == 0) {
            network::lower_protocol_0062e820(this, nullptr, 1);
            return this;
        }
        const auto capacity = wide_field(self, 12);
        if (capacity <= 0x1fu && capacity >= length) grow = false;
        else network::lower_protocol_0062e820(this, nullptr, 1);
    }
    if (grow) grow_native_wide_string_00633f90(this, nullptr, length);
    const auto output = wide_field(self, 4);
    if (length != 0) {
        const auto source = homes[1];
        copy_wide_blocks(output, source, length);
    }
    wide_field<std::uint16_t>(output + length * 2u) = 0;
    wide_field(self, 8) = length;
    return this;
}

// Main 0062E600,535 bytes. Self-substrings erase suffix, then prefix.
__declspec(noinline) void* __thiscall GameViewWideString::substring_0062e600(
    const void*, WideWord, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    const auto initial_source = homes[1];
    auto position = homes[2];
    const auto source_length = wide_field(initial_source, 8);
    if (source_length < position) throw_native_string_position_006d9f3c();
    const auto requested = homes[3];
    const auto available = source_length - position;
    const auto selected = requested < available ? requested : available;
    const auto source = homes[1];
    if (self == source) {
        const auto current_position = homes[2];
        const auto length = wide_field(self, 8);
        const auto suffix = selected + current_position;
        if (length < suffix) throw_native_string_position_006d9f3c();
        const auto removed = length - suffix;
        if (removed != 0) {
            detach_native_wide_string_00634090(this, nullptr);
            const auto current_length = wide_field(self, 8);
            const auto data = wide_field(self, 4);
            move_native_wide_words_0062d730(reinterpret_cast<void*>(data + suffix * 2u),
                reinterpret_cast<void*>(data + (suffix + removed) * 2u), (current_length - suffix) - removed);
            const auto remaining = current_length - removed;
            if (reserve_native_wide_string_00631310(this, nullptr, remaining, 0) != 0) {
                const auto current_data = wide_field(self, 4);
                wide_field(self, 8) = remaining;
                wide_field<std::uint16_t>(current_data + remaining * 2u) = 0;
            }
        }
        const auto prefix_request = homes[2];
        const auto current_length = wide_field(self, 8);
        const auto prefix = current_length < prefix_request ? current_length : prefix_request;
        if (prefix == 0) return this;
        detach_native_wide_string_00634090(this, nullptr);
        const auto length_after_detach = wide_field(self, 8);
        const auto data = wide_field(self, 4);
        const auto remaining = length_after_detach - prefix;
        move_native_wide_words_0062d730(reinterpret_cast<void*>(data),
            reinterpret_cast<void*>(data + prefix * 2u), remaining);
        if (reserve_native_wide_string_00631310(this, nullptr, remaining, 0) != 0)
            terminate_native_wide_string_006312f0(this, nullptr, remaining);
        return this;
    }
    if (selected != 0 && selected == source_length) {
        auto data = wide_field(source, 4);
        if (data == 0) data = nr::platform::ptr_to_u32(game_view_empty_wide_text_006fc614);
        (void)wide_field<std::uint8_t>(data - 1u);
        position = homes[2];
    }
    if (native_wide_string_limit_00633f80() < selected) throw_native_string_length_006d9d10();
    const auto data = wide_field(self, 4);
    wide_field(self, 8) = 0;
    bool grow = true;
    if (data != 0 && wide_field<std::uint8_t>(data - 1u) != 0) {
        if (selected == 0) {
            network::lower_protocol_0062e820(this, nullptr, 1);
            return this;
        }
    } else {
        if (selected == 0) {
            network::lower_protocol_0062e820(this, nullptr, 1);
            return this;
        }
        const auto capacity = wide_field(self, 12);
        if (capacity <= 0x1fu && capacity >= selected) grow = false;
        else network::lower_protocol_0062e820(this, nullptr, 1);
    }
    if (grow) grow_native_wide_string_00633f90(this, nullptr, selected);
    const auto current_source = homes[1];
    auto source_data = wide_field(current_source, 4);
    if (source_data == 0) source_data = nr::platform::ptr_to_u32(game_view_empty_wide_text_006fc614);
    source_data += position * 2u;
    const auto output = wide_field(self, 4);
    auto cursor = source_data;
    auto destination = output;
    for (auto remaining = selected; remaining != 0; --remaining) {
        const auto value = wide_field<std::uint16_t>(cursor);
        wide_field<std::uint16_t>(destination) = value;
        cursor += 2u;
        destination += 2u;
    }
    wide_field(self, 8) = selected;
    wide_field<std::uint16_t>(output + selected * 2u) = 0;
    return this;
}

// Main 00634A20,288 bytes. The temporary stays armed through its final free.
__declspec(noinline) void* __cdecl concatenate_game_view_strings_00634a20(void*, const void*, const void*) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto left = homes[2];
    alignas(4) std::uint8_t local[16];
    const auto self = reinterpret_cast<std::uintptr_t>(local);
    wide_field<std::uint8_t>(self) = wide_field<std::uint8_t>(left);
    wide_field(self, 4) = 0;
    wide_field(self, 8) = 0;
    wide_field(self, 12) = 0;
    reinterpret_cast<GameViewWideString*>(local)->substring_0062e600(
        reinterpret_cast<void*>(left), 0, 0xffffffffu);
    const auto right = homes[3];
    WideTextScope cleanup{local};
    const auto count = wide_field(right, 8);
    const auto length = wide_field(self, 8);
    if (~length <= count) throw_native_string_length_006d9d10();
    if (count != 0) {
        const auto current_length = wide_field(self, 8);
        const auto total = current_length + count;
        if (reserve_native_wide_string_00631310(local, nullptr, total, 0) != 0) {
            const auto current_right = homes[3];
            auto source_data = wide_field(current_right, 4);
            if (source_data == 0) source_data = nr::platform::ptr_to_u32(game_view_empty_wide_text_006fc614);
            const auto current_length_after_reserve = wide_field(self, 8);
            const auto data = wide_field(self, 4);
            copy_native_wide_words_0062c860(reinterpret_cast<void*>(data + current_length_after_reserve * 2u),
                reinterpret_cast<void*>(source_data), count);
            const auto current_data = wide_field(self, 4);
            wide_field(self, 8) = total;
            wide_field<std::uint16_t>(current_data + total * 2u) = 0;
        }
    }
    const auto output = homes[1];
    const auto allocator = wide_field<std::uint8_t>(self);
    wide_field<std::uint8_t>(output) = allocator;
    wide_field(output, 4) = 0;
    wide_field(output, 8) = 0;
    wide_field(output, 12) = 0;
    reinterpret_cast<GameViewWideString*>(output)->substring_0062e600(local, 0, 0xffffffffu);
    const auto data = wide_field(self, 4);
    if (data != 0) {
        const auto references = wide_field<std::uint8_t>(data - 1u);
        if (references == 0) delete_no_track_object_00401cf0(reinterpret_cast<void*>(data - 2u));
        else wide_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
    }
    cleanup.armed = false;
    return reinterpret_cast<void*>(output);
}

// Main 00634D20,364 bytes. Its only native unwind action calls the proven RET
// at00634D10; it does not own or release a partially constructed string.
__declspec(noinline) void __cdecl construct_native_character_copy_00634d20(void*, const void*) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto output = homes[1];
    if (output == 0) return;
    const auto source = homes[2];
    wide_field(output, 4) = 0;
    wide_field(output, 8) = 0;
    wide_field(output, 12) = 0;
    wide_field<std::uint8_t>(output) = wide_field<std::uint8_t>(source);
    const auto length = wide_field(source, 8);
    if (output == source) {
        if (length != 0) throw_native_string_position_006d9f3c();
        const auto removed = 0u - length;
        if (removed == 0) return;
        detach_native_string_006336c0(reinterpret_cast<void*>(output), nullptr);
        const auto current_length = wide_field(output, 8);
        const auto data = wide_field(output, 4);
        crt_move_006c5390(reinterpret_cast<void*>(data + length),
            reinterpret_cast<void*>(data + length + removed), (current_length - removed) - length);
        const auto remaining = current_length - removed;
        if ((reserve_native_string_00630f30(reinterpret_cast<void*>(output), nullptr, remaining, 0) & 0xffu) != 0)
            terminate_native_string_00630f10(reinterpret_cast<void*>(output), nullptr, remaining);
        return;
    }
    if (length != 0) {
        auto data = wide_field(source, 4);
        if (data == 0) data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
        (void)wide_field<std::uint8_t>(data - 1u);
    }
    if ((reserve_native_string_00630f30(reinterpret_cast<void*>(output), nullptr, length, 1) & 0xffu) != 0) {
        auto input = wide_field(source, 4);
        if (input == 0) input = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
        const auto data = wide_field(output, 4);
        auto destination = data;
        for (WideWord count = length >> 2u; count != 0; --count) {
            const auto value = wide_field(input);
            wide_field(destination) = value;
            input += 4u;
            destination += 4u;
        }
        for (WideWord count = length & 3u; count != 0; --count) {
            const auto value = wide_field<std::uint8_t>(input++);
            wide_field<std::uint8_t>(destination++) = value;
        }
        wide_field(output, 8) = length;
        wide_field<std::uint8_t>(data + length) = 0;
    }
}

// Main 00640680,411 bytes. The allocator byte is the captured position's low byte.
__declspec(noinline) void* __fastcall construct_native_character_substring_00640680(
    const void* receiver, void*, void*, WideWord, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto output = homes[1];
    const auto allocator = static_cast<std::uint8_t>(homes[2]);
    const auto position = homes[2];
    wide_field<std::uint8_t>(output) = allocator;
    wide_field(output, 4) = 0;
    wide_field(output, 8) = 0;
    wide_field(output, 12) = 0;
    if (wide_field(self, 8) < position) throw_native_string_position_006d9f3c();
    const auto source_length = wide_field(self, 8);
    const auto requested = homes[3];
    const auto available = source_length - position;
    const auto count = requested < available ? requested : available;
    if (output == self) {
        const auto end = count + position;
        if (wide_field(output, 8) < end) throw_native_string_position_006d9f3c();
        const auto removed = wide_field(output, 8) - end;
        if (removed != 0) {
            detach_native_string_006336c0(reinterpret_cast<void*>(output), nullptr);
            const auto data = wide_field(output, 4);
            const auto length = wide_field(output, 8);
            crt_move_006c5390(reinterpret_cast<void*>(data + end),
                reinterpret_cast<void*>(data + end + removed), (length - end) - removed);
            const auto remaining = wide_field(output, 8) - removed;
            if ((reserve_native_string_00630f30(reinterpret_cast<void*>(output), nullptr, remaining, 0) & 0xffu) != 0)
                terminate_native_string_00630f10(reinterpret_cast<void*>(output), nullptr, remaining);
        }
        const auto length = wide_field(output, 8);
        const auto prefix = length < position ? length : position;
        if (prefix != 0) {
            detach_native_string_006336c0(reinterpret_cast<void*>(output), nullptr);
            const auto data = wide_field(output, 4);
            const auto current_length = wide_field(output, 8);
            crt_move_006c5390(reinterpret_cast<void*>(data), reinterpret_cast<void*>(data + prefix),
                current_length - prefix);
            const auto remaining = wide_field(output, 8) - prefix;
            if ((reserve_native_string_00630f30(reinterpret_cast<void*>(output), nullptr, remaining, 0) & 0xffu) != 0)
                terminate_native_string_00630f10(reinterpret_cast<void*>(output), nullptr, remaining);
        }
        return reinterpret_cast<void*>(output);
    }
    if (count != 0 && count == source_length) {
        auto data = wide_field(self, 4);
        if (data == 0) data = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
        (void)wide_field<std::uint8_t>(data - 1u);
    }
    if ((reserve_native_string_00630f30(reinterpret_cast<void*>(output), nullptr, count, 1) & 0xffu) != 0) {
        auto input = wide_field(self, 4);
        if (input == 0) input = nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
        const auto current_position = homes[2];
        const auto data = wide_field(output, 4);
        input += current_position;
        auto destination = data;
        for (WideWord remaining = count >> 2u; remaining != 0; --remaining) {
            const auto value = wide_field(input);
            wide_field(destination) = value;
            input += 4u;
            destination += 4u;
        }
        for (WideWord remaining = count & 3u; remaining != 0; --remaining) {
            const auto value = wide_field<std::uint8_t>(input++);
            wide_field<std::uint8_t>(destination++) = value;
        }
        const auto current_data = wide_field(output, 4);
        wide_field(output, 8) = count;
        wide_field<std::uint8_t>(current_data + count) = 0;
    }
    return reinterpret_cast<void*>(output);
}
}

namespace nr2003::network {
// Main 00630D50, 37 bytes. Copy forward in four-byte groups, then copy the remaining bytes.
__declspec(noinline) void* __cdecl lower_protocol_00630d50(void*, const void*, std::uint32_t) {
    const auto* const homes = static_cast<const volatile std::uintptr_t*>(_AddressOfReturnAddress()) + 1;
    const auto count = homes[2];
    const auto destination = homes[0];
    if (count != 0) {
        const auto source = homes[1];
        const auto words = count >> 2u;
        __movsd(reinterpret_cast<unsigned long*>(destination),
            reinterpret_cast<const unsigned long*>(source), words);
        const auto bytes = words << 2u;
        __movsb(reinterpret_cast<unsigned char*>(destination + bytes),
            reinterpret_cast<const unsigned char*>(source + bytes), count & 3u);
    }
    return reinterpret_cast<void*>(destination);
}

extern std::uint8_t protocol_status_scratch_00f9d1a0[];

// Main 00696800 returns pointers into writable [00759300,0075B872).
// Misses at 00697250 format through 006C4F81 using 00759300 or 0071E860 into 00F9D1A0.
std::uint32_t __cdecl lower_protocol_00696800(std::uint32_t bits) {
    const auto status = static_cast<std::int32_t>(bits);
    const auto first = std::begin(main_protocol_status_run_starts);
    const auto upper = std::upper_bound(first, std::end(main_protocol_status_run_starts), status);
    if (upper != first) {
        const auto run = upper - first - 1;
        const auto delta = bits - static_cast<std::uint32_t>(first[run]);
        const std::uint32_t start = main_protocol_status_run_indices[run];
        const std::uint32_t end = main_protocol_status_run_indices[run + 1];
        if (delta < end - start) {
            return nr::platform::ptr_to_u32(
                main_protocol_status_text_00759300 + main_protocol_status_string_offsets[start + delta]);
        }
    }

    auto* const scratch = reinterpret_cast<char*>(protocol_status_scratch_00f9d1a0);
    core::format_006c4f81(scratch, status >= -2999 && status <= -2900
        ? main_protocol_status_text_00759300 : graphics::bool_format_0071e860, status);
    return nr::platform::ptr_to_u32(scratch);
}
}

#pragma runtime_checks("", restore)
