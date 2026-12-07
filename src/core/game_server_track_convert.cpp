#include "../platform/msvc_alias.h"
#include "game_server_track_convert.h"

#include "x87_trig.h"

#if defined(NR2003_SERVER_TRACK_CONVERT)
namespace nr2003::server {
extern std::int32_t track_segment_count_00bac990;
extern std::uint8_t* track_segments_00bce7a4;
long double __cdecl track_position_wrap_00516b1a(std::uint32_t);
void __cdecl select_linked_track_surface_00513c4a(
    void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*,
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl search_track_position_0051400a(
    void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*,
    void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
#else
namespace nr2003::core {
#endif

namespace track_convert_abi {
using Word = std::uint32_t;
#if defined(NR2003_SERVER_TRACK_CONVERT)
const volatile auto& segment_count = track_segment_count_00bac990;
auto* volatile& segment_base = track_segments_00bce7a4;
constexpr auto select_link = select_linked_track_surface_00513c4a;
constexpr auto wrap_position = track_position_wrap_00516b1a;
constexpr auto search = search_track_position_0051400a;
const float zero = 0, one = 1;
Word __fastcall boundary(void*, Word, Word, Word, Word, Word)
    NR_MSVC_ALIAS("?track_boundary_nonnegative_005190e0@server@nr2003@@YIIPAUTrackBoundary@physics@nr@@MMMM@Z");
void __cdecl adjust(void*, Word, Word, Word, Word, float*, float*)
    NR_MSVC_ALIAS("?adjust_track_surface_005139ba@server@nr2003@@YAXPAXIMMMPAM1@Z");
#else
const volatile auto& segment_count = nr::physics::track_segment_count_00bad920;
auto* volatile& segment_base = nr::physics::track_segments_00bcf734;
constexpr auto select_link = select_linked_track_surface_0051413a;
constexpr auto search = search_track_position_005144fa;
const float& zero = nr::physics::track_zero_006ea454;
const float& one = nr::physics::track_one_006e97d8;
long double __cdecl wrap_position(Word) NR_MSVC_ALIAS("?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");
Word __fastcall boundary(void*, Word, Word, Word, Word, Word)
    NR_MSVC_ALIAS("?track_boundary_nonnegative_005195d0@physics@nr@@YIIPAUTrackBoundary@12@MMMM@Z");
void __cdecl adjust(void*, Word, Word, Word, Word, float*, float*)
    NR_MSVC_ALIAS("?adjust_track_surface_00513eaa@physics@nr@@YAXPAXIMMMPAM1@Z");
#endif
}

namespace {
using namespace track_convert_abi;
using nr2003::core::binding_atan;
using nr2003::core::binding_load_float;
using nr2003::core::binding_store_float;

const volatile float& real(const volatile Word& storage) {
    return reinterpret_cast<const volatile float&>(storage);
}

const volatile float& field(const void* record, unsigned offset = 0) {
    return *reinterpret_cast<const volatile float*>(static_cast<const unsigned char*>(record) + offset);
}

Word word(const void* record, unsigned offset = 0) {
    return *reinterpret_cast<const volatile Word*>(static_cast<const unsigned char*>(record) + offset);
}

unsigned compare(long double value, const volatile float& limit) {
    const long double rhs = static_cast<long double>(limit);
    if (value < rhs) return 0x0100u;
    if (value > rhs) return 0x0000u;
    if (value == rhs) return 0x4000u;
    return 0x4500u;
}

Word rounded(long double value) {
    Word bits;
    binding_store_float(&bits, value);
    return bits;
}

long double polynomial(const void* strip, unsigned base, const volatile float& x) {
    long double value = binding_load_float(x) * field(strip, base);
    value = (value + field(strip, base + 4)) * x;
    value = (value + field(strip, base + 8)) * x;
    return value + field(strip, base + 12);
}

template<bool Projection>
long double inverse_radius(Word squared_bits, long double squared) {
    const auto seed_bits = (0xbe7ffffdu - squared_bits) >> 1;
    const auto seed = binding_load_float(real(seed_bits));
    const auto half = 0.5L * squared;
    auto result = (1.5L - (seed * seed) * half) * seed;
    for (unsigned pass = 0; pass != 3; ++pass) {
        const auto square = Projection ? (result * result) * half : (half * result) * result;
        result *= 1.5L - square;
    }
    return result;
}
}

// Main 0051370A / Server 0051321A keep the strip, X, and Y in caller slots.
__declspec(noinline) Word __cdecl
#if defined(NR2003_SERVER_TRACK_CONVERT)
convert_track_position_0051321a(
#else
convert_track_position_0051370a(
#endif
    void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*,
    volatile Word*, volatile Word*, Word x_input, Word y_input, Word, Word hint) {
    auto* const homes = reinterpret_cast<volatile Word*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto out = [homes](unsigned index) { return reinterpret_cast<void*>(homes[index]); };
    auto& strip_index = static_cast<volatile Word&>(hint);
    auto& world_x = static_cast<volatile Word&>(x_input);
    auto& world_y = static_cast<volatile Word&>(y_input);
    const auto cache = strip_index;
    Word segment_index = cache & 0x7fff;
    Word boundary_index = cache >> 24;
    strip_index = (cache >> 16) & 0xff;
    if (static_cast<std::int32_t>(segment_index) >= segment_count) {
        segment_index = 0;
        strip_index = 0;
        boundary_index = 0;
    }

    auto* row = segment_base + segment_index * 0x1550;
    const auto dx = binding_load_float(real(world_x)) - field(row, 0x30);
    const auto dy = binding_load_float(real(world_y)) - field(row, 0x34);
    Word along, lateral, direction_x, direction_y;
    if (word(row) == 1) {
        const auto along_y = dy * field(row, 0x3c);
        along = rounded(along_y + dx * field(row, 0x38));
        const auto lateral_y = dy * field(row, 0x44);
        lateral = rounded(lateral_y + dx * field(row, 0x40));
        direction_x = word(row, 0x44);
        direction_y = rounded(-binding_load_float(field(row, 0x40)));
    } else {
        const auto squared = (dy * dy) + (dx * dx);
        const auto inverse = inverse_radius<true>(rounded(squared), squared);
        const auto cross = (dy * field(row, 0x38)) - (dx * field(row, 0x3c));
        const auto dot = (dy * field(row, 0x3c)) + (dx * field(row, 0x38));
        along = rounded(binding_atan(cross, dot) * field(row, 0x48));
        lateral = rounded((field(row, 0x40) - squared * inverse) * field(row, 0x10));
        const auto scale = rounded(inverse * field(row, 0x10));
        direction_x = rounded(-(dy * real(scale)));
        direction_y = rounded(dx * real(scale));
    }

    const auto next = [&](Word direction, Word cost, Word raw_x, Word raw_y) {
        return search(out(0), out(1), out(2), out(3), out(4), out(5), out(6), out(7),
            out(8), out(9), out(10), out(11), out(12), raw_x, raw_y, homes[15],
            segment_index, direction, cost, segment_index, boundary_index, strip_index);
    };
    const auto absolute = lateral & 0x7fffffffu;
    if ((compare(binding_load_float(real(along)), zero) & 0x100) != 0) {
        const auto cost = binding_load_float(real(absolute)) - (real(along) * field(row, 8));
        return next(0xffffffffu, rounded(cost), world_x, world_y);
    }
    const auto side = compare(binding_load_float(real(along)), field(row, 0x14)) & 0x4100;
    if (side != 0x100 && side != 0x4000) {
        const auto cost = (binding_load_float(real(along)) - one) * field(row, 8) + real(absolute);
        return next(1, rounded(cost), world_x, world_y);
    }

    const auto boundary_limit = static_cast<std::int32_t>(word(row, 0x58));
    if (static_cast<std::int32_t>(boundary_index) >= boundary_limit) boundary_index = boundary_limit;
    auto* edge_record = row + 0x578 + boundary_index * 0x24;
    while (!boundary(edge_record, 0, along, lateral, world_x, world_y)) {
        ++boundary_index;
        edge_record += 0x24;
    }
    auto saved_x = world_x;
    auto saved_y = world_y;
    do {
        --boundary_index;
        edge_record -= 0x24;
        if (!boundary(edge_record, 0, along, lateral, saved_x, saved_y)) break;
        saved_x = world_x;
        saved_y = world_y;
    } while (true);
    if (static_cast<std::int32_t>(boundary_index) <= 0 ||
        static_cast<std::int32_t>(boundary_index) >= static_cast<std::int32_t>(word(row, 0x58))) {
        world_y = lateral;
        world_x = world_y & 0x7fffffffu;
        return next(1, rounded(binding_load_float(real(world_x))), saved_x, saved_y);
    }

    const auto limit = word(row, 0x54);
    if (static_cast<std::int32_t>(strip_index) >= static_cast<std::int32_t>(limit)) strip_index = limit;
    auto* strip = row + 0x68 + strip_index * 0x48;
    const auto edge = [&] {
        return binding_load_float(real(along)) * field(strip, 4) + field(strip);
    };
    while ((compare(edge(), real(lateral)) & 0x500) == 0x100) {
        strip += 0x48;
        ++strip_index;
    }
    do {
        strip -= 0x48;
        --strip_index;
    } while ((compare(edge(), real(lateral)) & 0x4100) == 0);

    auto inverse_width = rounded(one / (binding_load_float(real(along)) * field(strip, 0xc) + field(strip, 8)));
    auto fraction = rounded((real(lateral) - edge()) * real(inverse_width));
    auto* const surface_out = static_cast<float*>(out(5));
    binding_store_float(out(2), binding_load_float(real(world_x)));
    binding_store_float(out(3), binding_load_float(real(world_y)));
    const auto delta_height = polynomial(strip, 0x30, real(along)) * real(fraction);
    const auto height = delta_height + polynomial(strip, 0x18, real(along));
    auto* const height_out = out(4);
    binding_store_float(height_out, height);
    binding_store_float(surface_out, height);

    if (word(row, 0x1c)) {
        select_link(&row, &segment_index, &along, &fraction, &inverse_width, &lateral,
            &direction_x, &direction_y, &strip, &hint, &edge_record, &boundary_index,
            height_out, surface_out, saved_x, saved_y, homes[15]);
    }

    const auto transverse = -(polynomial(strip, 0x30, real(along)) * real(inverse_width));
    const auto metric = word(row) == 1 ? binding_load_float(field(row, 0xc))
        : one / ((binding_load_float(field(row, 0x44)) - real(lateral)) * field(row, 0x50));
    const auto second = ((binding_load_float(real(along)) * field(strip, 0x40) + field(strip, 0x44))
        * real(along) + field(strip, 0x38)) * real(fraction);
    const auto first = (binding_load_float(real(along)) * field(strip, 0x28) + field(strip, 0x2c))
        * real(along) + field(strip, 0x20);
    const auto edge_gradient = binding_load_float(real(fraction)) * field(strip, 0xc) + field(strip, 4);
    const auto tangent = rounded(-((first + second + edge_gradient * transverse) * metric));
    auto* const nx = out(6);
    auto* const ny = out(7);
    binding_store_float(nx, binding_load_float(real(tangent)) * real(direction_x) - transverse * real(direction_y));
    const auto normal_y = transverse * real(direction_x) + binding_load_float(real(tangent)) * real(direction_y);
    binding_store_float(ny, normal_y);
    const auto normal_x = binding_load_float(field(nx));
    binding_store_float(&x_input, (normal_y * normal_y + normal_x * normal_x) + one);
    const auto normal_squared = world_x;
    binding_store_float(&y_input, inverse_radius<false>(normal_squared, binding_load_float(real(normal_squared))));
    binding_store_float(&x_input, binding_load_float(real(along)) * field(row, 8) + field(row, 4));
    const auto position = world_x;
    float ignored;
    adjust(row, word(edge_record), position, lateral, along, surface_out, &ignored);

    binding_store_float(nx, binding_load_float(real(world_y)) * field(nx));
    binding_store_float(ny, binding_load_float(real(world_y)) * field(ny));
    binding_store_float(out(8), binding_load_float(real(world_y)));
    binding_store_float(out(11), static_cast<std::int32_t>(word(edge_record)));
    binding_store_float(out(12), static_cast<std::int32_t>(word(edge_record, 4)));
    binding_store_float(out(9), binding_load_float(real(direction_x)));
    binding_store_float(out(10), binding_load_float(real(direction_y)));
    const auto wrapped = wrap_position(position);
    const auto final_strip = strip_index;
    binding_store_float(out(0), wrapped);
    binding_store_float(out(1), binding_load_float(real(lateral)));
    return (((boundary_index << 8) | final_strip) << 16) | segment_index | 0x8000u;
}
}
