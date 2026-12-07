#include "../platform/ptr32.h"
#include "track_fields.h"
#include "core/x87_trig.h"

#pragma STDC FENV_ACCESS ON

namespace nr::physics {

// Main 0051172A / Server 0051123A.
__declspec(noinline) void __cdecl build_track_field_0051172a(const void*, void*) {
    using Word = std::uint32_t;
    auto* home = reinterpret_cast<const volatile Word*>(static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8);
    const Word destination = home[1];
    auto* field = reinterpret_cast<volatile Word*>(destination + 0x578u);
    field[0] = 0;
    field[1] = 0;
    field[2] = 0;
    field[3] = 0xE753C21Cu;
    field[4] = 0;
    field[8] = 0;
    field[7] = 0;
    field[6] = 0;
    field[5] = 0;
}

// Main 0051177A / Server 0051128A. The terminal slot uses wrapped DWORD arithmetic.
__declspec(noinline) void __cdecl build_track_field_0051177a(const void*, void*) {
    using Word = std::uint32_t;
    auto* home = reinterpret_cast<const volatile Word*>(static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8);
    const Word destination = home[1];
    const Word count = *reinterpret_cast<const volatile Word*>(destination + 0x58u);
    auto* field = reinterpret_cast<volatile Word*>(destination + count * 36u + 0x59Cu);
    field[0] = 0;
    field[1] = 0;
    field[2] = 0;
    field[3] = 0x6753C21Cu;
    field[4] = 0;
    field[8] = 0;
    field[7] = 0;
    field[6] = 0;
    field[5] = 0;
}

namespace {
using namespace nr2003::core;
using Word = std::uint32_t;

template<class T> volatile T& field(Word base, Word offset) {
#ifdef _WIN32
    struct [[gnu::packed, gnu::may_alias]] Cell { T value; };
#else
    struct [[gnu::may_alias]] Cell { T value; };
#endif
    return reinterpret_cast<volatile Cell*>(base + offset)->value;
}

float& home_float(Word addr) {
    return *reinterpret_cast<float*>(addr);
}

void set_endpoint(Word segment, Word output, Word homes, bool straight, bool end) {
    const auto& lateral = field<float>(homes, 0);
    const auto& basis_x = field<float>(segment, 0x44);
    if (straight) {
        const auto& basis_y = field<float>(segment, 0x40);
        const auto& length = field<float>(segment, 8);
        auto x = binding_multiply_float(binding_load_float(length), basis_x);
        if (!end) x = binding_multiply_float(x, track_zero_006ea454);
        const auto left_x = binding_multiply_float(binding_load_float(lateral), basis_y);
        binding_store_float(reinterpret_cast<void*>(output),
                            binding_add_float(x + left_x, field<float>(segment, 0x30)));
        auto y = binding_multiply_float(binding_load_float(length), basis_y);
        if (!end) y = binding_multiply_float(y, track_zero_006ea454);
        y = binding_subtract_from_float(y, field<float>(segment, 0x34));
        const auto left_y = binding_multiply_float(binding_load_float(lateral), basis_x);
        binding_store_float(reinterpret_cast<void*>(output + 4), y + left_y);
        return;
    }

    auto turn = binding_load_float(field<float>(segment, 0x50));
    if (!end) turn = binding_multiply_float(turn, track_zero_006ea454);
    binding_store_float(reinterpret_cast<void*>(homes + 8), binding_add_float(turn, field<float>(segment, 0x4c)));
    float cosine;
    binding_sincos(field<float>(homes, 8), cosine, home_float(homes + 4));
    const auto radius = binding_subtract_float(binding_load_float(basis_x), lateral);
    const auto x = binding_load_float(field<float>(homes, 4)) * radius;
    binding_store_float(reinterpret_cast<void*>(output), binding_add_float(x, field<float>(segment, 0x30)));
    const auto y = binding_load_float(cosine) * radius;
    binding_store_float(reinterpret_cast<void*>(output + 4), binding_subtract_from_float(y, field<float>(segment, 0x34)));
}
}

// Main 005117BA / Server 005112CA.
__declspec(noinline) void __cdecl build_track_field_005117ba(
    const void* input_arg, void* segment_arg, std::int32_t index_arg) {
    volatile Word scratch[3]{};
    const auto homes = nr::platform::ptr_to_u32(scratch);
    auto& low_home = field<Word>(homes, 0);
    auto& high_home = field<Word>(homes, 8);
    const Word input = nr::platform::ptr_to_u32(input_arg);
    const Word segment = nr::platform::ptr_to_u32(segment_arg);
    const Word rows = field<Word>(input, 0x52);
    const Word index = static_cast<Word>(index_arg);
    const Word row = field<Word>(rows, index * 4 - 4);
    const Word low = field<Word>(row, 0xc);
    const Word high = field<Word>(row, 0x10);
    const auto material = field<std::int32_t>(row, 0x15);
    const Word range = segment + 0x578 + index * 36;
    low_home = low;
    high_home = high;
    const auto mapped = map_track_material_00579d60(material);
    const auto width = binding_subtract_float(binding_load_float(field<float>(homes, 8)), field<float>(homes, 0));
    const Word current_low = low_home;
    field<Word>(range, 0) = mapped;
    const Word detail = field<Word>(row, 0x19);
    field<Word>(range, 0xc) = current_low;
    field<Word>(range, 4) = detail;
    binding_copy_float(reinterpret_cast<void*>(range + 0x10), width);
    const auto zero_width = binding_multiply_float(width, track_zero_006ea454);
    const bool straight_start = field<Word>(segment, 0) == 1;
    binding_store_float(reinterpret_cast<void*>(homes), binding_add_float(zero_width, field<float>(homes, 0)));
    set_endpoint(segment, range + 0x14, homes, straight_start, false);

    const auto end = binding_add_float(binding_load_float(field<float>(range, 0xc)), field<float>(range, 0x10));
    const bool straight_end = field<Word>(segment, 0) == 1;
    binding_store_float(reinterpret_cast<void*>(homes), end);
    set_endpoint(segment, range + 0x1c, homes, straight_end, true);

    const auto dx = binding_subtract_float(binding_load_float(field<float>(range, 0x1c)), field<float>(range, 0x14));
    binding_store_float(reinterpret_cast<void*>(range + 0x1c), dx);
    const auto dy = binding_subtract_float(binding_load_float(field<float>(range, 0x20)), field<float>(range, 0x18));
    binding_store_float(reinterpret_cast<void*>(range + 0x20), dy);
    field<Word>(range, 8) = field<std::uint8_t>(row, 0x14);
}

}

