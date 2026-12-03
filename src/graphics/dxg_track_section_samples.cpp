#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr::graphics {

void __cdecl pure_call_10085c1c();
void __fastcall default_one_word_10027a10(void*, void*, std::uint32_t);

namespace {

using Byte = std::uint8_t;

const Byte* at(const void* p, std::size_t offset) { return static_cast<const Byte*>(p) + offset; }
Byte* at(void* p, std::size_t offset) { return static_cast<Byte*>(p) + offset; }

template<class T>
T read(const void* p, std::size_t offset) {
    T value;
    std::memcpy(&value, at(p, offset), sizeof(value));
    return value;
}

template<class T>
void put(void* p, std::size_t offset, T value) {
    std::memcpy(at(p, offset), &value, sizeof(value));
}

struct Point2 { float x, y; };
struct Point4 { float x, y, z, w; };
struct Cubic { float a, b, c, d; };
struct Edge { double station, height, slope; };
struct Start { Edge left, right; float left_grade, right_grade; Byte flags; };

template<bool WithCurve = false>
Start read_start(const void* start) {
    const auto slope = [start](std::size_t offset) {
        return WithCurve ? std::tan(double(read<float>(start, offset))) : 0.0;
    };
    return {{read<float>(start, 0xc), read<double>(start, 0x15), slope(0x1d)},
            {read<float>(start, 0x10), read<double>(start, 0x25), slope(0x2d)},
            read<float>(start, 0x21), read<float>(start, 0x31), read<Byte>(start, 0x14)};
}

double lerp(double a, double b, double t) { return (1 - t) * a + t * b; }
Point4 point(Point2 p, double z) { return {p.x, p.y, static_cast<float>(z), 1}; }

double length(double x, double y) { return std::sqrt(x * x + y * y); }

Point2 offset_point(Point2 origin, double distance, float x, float y) {
    const float dy = static_cast<float>(distance * y);
    return {static_cast<float>(origin.x + distance * x), static_cast<float>(double(origin.y) + dy)};
}

Cubic bezier(float p, float a, float b, float q) {
    const double a3 = 3.0 * a;
    const float b3 = static_cast<float>(3.0 * b);
    const float p3 = static_cast<float>(3.0 * p);
    return {static_cast<float>(a3 - p - b3 + q), static_cast<float>(p3 - 6.0 * a + b3),
            static_cast<float>(a3 - p3), p};
}

void sweep(void* sample, std::size_t offset, Cubic first, Cubic last) {
    put(sample, offset, static_cast<float>(double(last.a) - first.a));
    put(sample, offset + 4, static_cast<float>(double(last.b) + first.a - first.b));
    put(sample, offset + 8, static_cast<float>(double(last.c) + first.b - first.c));
    put(sample, offset + 12, static_cast<float>(double(last.d) + first.c - first.d));
    put(sample, offset + 16, first.d);
}

// 10043060–1004378b: curves across the two source headings.
void build_curve(void* sample, const void* source, Edge left, Edge right, Byte flags) {
    const double heading_a = read<double>(source, 0x20);
    const double heading_b = read<double>(source, 0x38);
    const float ax = static_cast<float>(std::cos(heading_a));
    const float ay = static_cast<float>(std::sin(heading_a));
    const float bx = static_cast<float>(std::cos(heading_b));
    const float by = static_cast<float>(std::sin(heading_b));
    const Point2 a{static_cast<float>(read<double>(source, 0x10)), static_cast<float>(read<double>(source, 0x18))};
    const Point2 b{static_cast<float>(read<double>(source, 0x28)), static_cast<float>(read<double>(source, 0x30))};
    const auto p = offset_point(a, left.station, -ay, ax);
    const auto s = offset_point(b, right.station, -by, bx);
    put(sample, 0x40, Point4{0, 0, 0, 0});
    put(sample, 0x50, 1.0f);
    put(sample, 0x178, point(p, left.height));
    if (read<std::uint32_t>(source, 0xc) && !flags) {
        const auto q = offset_point(b, left.station, -by, bx);
        const auto r = offset_point(a, right.station, -ay, ax);
        const double width_left = length(double(q.x) - p.x, double(q.y) - p.y);
        const double width_right = length(double(s.x) - r.x, double(s.y) - r.y);
        double angle = std::abs(heading_b - heading_a);
        if (angle > 3.141592653587892) angle = 6.283185307175784 - angle;
        const double sin_half = std::abs(std::sin(angle * 0.5));
        const double half_sagitta = 1 - std::abs(std::cos(angle * 0.5));
        const double tangent_left = 2 * width_left * half_sagitta / (3 * sin_half * sin_half);
        const double tangent_right = 2 * width_right * half_sagitta / (3 * sin_half * sin_half);
        const auto p1 = offset_point(p, tangent_left, ax, ay);
        const auto p2 = offset_point(q, -tangent_left, bx, by);
        const auto r1 = offset_point(r, tangent_right, ax, ay);
        const auto r2 = offset_point(s, -tangent_right, bx, by);
        sweep(sample, 4, bezier(p.x, p1.x, p2.x, q.x), bezier(r.x, r1.x, r2.x, s.x));
        sweep(sample, 0x18, bezier(p.y, p1.y, p2.y, q.y), bezier(r.y, r1.y, r2.y, s.y));
        put(sample, 0x188, point(p1, left.height + tangent_left * left.slope));
        put(sample, 0x198, point(r2, right.height - tangent_right * right.slope));
        put(sample, 0x1a8, point(s, right.height));
        const double inverse = 1.0 / (sin_half + sin_half);
        left.slope = width_left * inverse * angle * left.slope;
        right.slope = width_right * inverse * angle * right.slope;
    } else {
        put(sample, 4, Cubic{0, 0, 0, static_cast<float>(double(s.x) - p.x)});
        put(sample, 0x14, p.x);
        put(sample, 0x18, Cubic{0, 0, 0, static_cast<float>(double(s.y) - p.y)});
        put(sample, 0x28, p.y);
        put(sample, 0x188, point(p, left.height));
        put(sample, 0x198, point(s, right.height));
        put(sample, 0x1a8, point(s, right.height));
        const double span = length(static_cast<float>(double(a.x) - b.x),
                                   static_cast<float>(double(a.y) - b.y));
        left.slope *= span;
        right.slope *= span;
    }
    put(sample, 0x2c, 0.0f);
    put(sample, 0x30, static_cast<float>(2 * (left.height - right.height) + left.slope + right.slope));
    put(sample, 0x34, static_cast<float>(3 * (right.height - left.height) - 2 * left.slope - right.slope));
    put(sample, 0x38, static_cast<float>(left.slope));
    put(sample, 0x3c, static_cast<float>(left.height));
}

// 10043790–100437ee: material control pairs are blended separately at each edge.
void set_material_pairs(void* sample, const void* recipe_a, const void* recipe_b,
                        double left, double right, bool transition) {
    constexpr std::size_t groups[] = {0x40, 0x40, 0x10, 0x30, 0x50, 0x60};
    std::size_t index = 0x54;
    for (auto group : groups) {
        for (std::size_t lane = 0; lane < 4; ++lane, index += 8) {
            const void* recipe = transition || lane >= 2 ? recipe_a : recipe_b;
            const auto* control = recipe ? read<const void*>(recipe, group + (lane % 2) * 4) : nullptr;
            const double l = transition ? left : double(lane >= 2);
            const double r = transition ? right : double(lane >= 2);
            const double start = control ? lerp(read<double>(control, 0), read<double>(control, 0x18), l) : 0;
            const double end = control ? lerp(read<double>(control, 8), read<double>(control, 0x10), r) : 0;
            put(sample, index, static_cast<float>(start));
            put(sample, index + 4, static_cast<float>(end - start));
        }
    }
}

using Normal = void (__fastcall*)(void*, void*, float*, float);

const void* const* sample_table(const void* sample) { return read<const void* const*>(sample, 0); }

void emit_position(const void* sample, float* output, double t) {
    for (std::size_t axis = 0; axis < 3; ++axis) {
        const std::size_t offset = 4 + 20 * axis;
        double value = read<float>(sample, offset);
        for (std::size_t i = 4; i < 20; i += 4) value = value * t + read<float>(sample, offset + i);
        output[axis] = static_cast<float>(value);
    }
}

void emit_endpoint(const void* sample, float* output, std::size_t offset) {
    for (std::size_t i = 0; i < 3; ++i) output[i] = read<float>(sample, offset + i * 4);
}

// 1004abb0–1004aee5: inherited sample virtual methods.
int __fastcall positions_with_ends(void* sample, void*, int intervals, float step, float* xyz, float* t) {
    emit_endpoint(sample, xyz, 0x178);
    *t++ = 0;
    xyz += 3;
    double position = step;
    for (int i = 1; i < intervals; ++i, xyz += 3, position += step) {
        emit_position(sample, xyz, position);
        *t++ = static_cast<float>(position);
    }
    emit_endpoint(sample, xyz, 0x1a8);
    *t = 1;
    return intervals + 1;
}

int __fastcall positions(void* sample, void*, int count, float start, float step, float* xyz, float* t) {
    double position = start;
    for (int i = 0; i < count; ++i, xyz += 3, position += step) {
        emit_position(sample, xyz, position);
        *t++ = static_cast<float>(position);
    }
    return count;
}

void __fastcall endpoints(void* sample, void*, float* xyz, float* t) {
    emit_endpoint(sample, xyz, 0x178);
    emit_endpoint(sample, xyz + 3, 0x1a8);
    t[0] = 0;
    t[1] = 1;
}

template<std::size_t Slot>
void emit_normal(void* sample, float* xyz, float t) {
    read<Normal>(sample_table(sample), Slot * sizeof(void*))(sample, nullptr, xyz, t);
}

template<std::size_t Slot>
int __fastcall interior_normals(void* sample, void*, int intervals, float step, float* xyz) {
    float t = step;
    for (int i = 1; i < intervals; ++i, t += step) emit_normal<Slot>(sample, xyz + i * 3, t);
    return intervals - 1;
}

template<std::size_t Slot>
int __fastcall normals(void* sample, void*, int count, float start, float step, float* xyz) {
    for (int i = 0; i < count; ++i, xyz += 3, start += step) emit_normal<Slot>(sample, xyz, start);
    return count > 0 ? 0 : count;
}

template<std::size_t Slot>
void __fastcall endpoint_normals(void* sample, void*, float* xyz, int end_index) {
    emit_normal<Slot>(sample, xyz, 0);
    emit_normal<Slot>(sample, xyz + end_index * 3, 1);
}

// 10042ca0–1004305a: evaluate the two grade curves and normalize their normals.
template<std::size_t Lane>
void __fastcall section_normal(void* sample, void*, float* output, float input) {
    const auto field = [sample](std::size_t offset) { return double(read<float>(sample, offset)); };
    const auto lane = [&](std::size_t offset) { return field(offset + 4 * Lane); };
    const double t = input;
    const double delta = lane(0x1e1);
    const double run = lane(0x1d9) + t * delta;
    const double reciprocal = run > 1e-5 ? 1 / run : 100000.0;
    const float grad_x = static_cast<float>(-(((lane(0x201) * t + lane(0x209)) * t + lane(0x219)) * t + lane(0x221)) * reciprocal);
    const double blend = lane(0x1f1) + t * lane(0x1f9);
    const double a = (lane(0x231) * t + lane(0x241)) * t + lane(0x219);
    const double b = (lane(0x229) * t + lane(0x239)) * t + lane(0x211);
    const float grad_y = static_cast<float>(-(a * blend + b + (blend * delta + lane(0x1e9)) * grad_x) /
                                             (field(0x1c0) + t * field(0x1c4)));
    double cosine, sine;
    if (read<Byte>(sample, 0x1d8)) {
        const float angle = static_cast<float>(field(0x1d0) + t * field(0x1d4));
        cosine = static_cast<float>(std::cos(double(angle)));
        sine = static_cast<float>(std::sin(double(angle)));
    } else {
        cosine = field(0x1c8);
        sine = field(0x1cc);
    }
    const float x = static_cast<float>(grad_y * cosine - sine * grad_x);
    const double y = grad_y * sine + cosine * grad_x;
    const float norm2 = static_cast<float>(double(x) * x + y * y + 1);
    double scale = __builtin_bit_cast(float, (0xbe7ffffdu - __builtin_bit_cast(std::uint32_t, norm2)) >> 1);
    for (int i = 0; i < 4; ++i) scale *= 1.5 - 0.5 * norm2 * scale * scale;
    output[0] = static_cast<float>(x * scale);
    output[1] = static_cast<float>(y * scale);
    output[2] = static_cast<float>(scale);
}

#define SAMPLE_BASE_SLOTS \
    reinterpret_cast<const void*>(&positions_with_ends), reinterpret_cast<const void*>(&positions), \
    reinterpret_cast<const void*>(&endpoints), reinterpret_cast<const void*>(&interior_normals<9>), \
    reinterpret_cast<const void*>(&interior_normals<10>), reinterpret_cast<const void*>(&normals<9>), \
    reinterpret_cast<const void*>(&normals<10>), reinterpret_cast<const void*>(&endpoint_normals<9>), \
    reinterpret_cast<const void*>(&endpoint_normals<10>)

const void* const geometry_table[] = {SAMPLE_BASE_SLOTS, reinterpret_cast<const void*>(&pure_call_10085c1c),
    reinterpret_cast<const void*>(&pure_call_10085c1c), reinterpret_cast<const void*>(&pure_call_10085c1c),
    reinterpret_cast<const void*>(&pure_call_10085c1c)};
const void* const section_table[] = {SAMPLE_BASE_SLOTS, reinterpret_cast<const void*>(&section_normal<0>),
    reinterpret_cast<const void*>(&section_normal<1>), reinterpret_cast<const void*>(&default_one_word_10027a10),
    reinterpret_cast<const void*>(&default_one_word_10027a10)};

#undef SAMPLE_BASE_SLOTS

void start_geometry(void* sample, Byte flags, double left, double right) {
    put(sample, 0, geometry_table + 0);
    put(sample, 0x174, flags);
    put(sample, 0x1b8, static_cast<float>(left));
    put(sample, 0x1bc, static_cast<float>(right));
}

double fraction(double current, double first, double last) {
    const double distance = last - first;
    return distance < 1e-15 ? 0 : (current - first) / distance;
}

// 10041ea0–10042486. The end records supply the longitudinal blend fractions.
void initialize_transition(void* sample, Byte flags, const void* current, const void* source,
                           const void* recipe, const void* first_end, const void* last_end) {
    const auto here = read_start<true>(current);
    start_geometry(sample, flags, here.left.station, here.right.station);
    const auto kind = read<std::uint32_t>(last_end, 0x15);
    put(sample, 0x175, Byte(kind == 1 || kind == 2));
    build_curve(sample, source, here.left, here.right, here.flags);
    set_material_pairs(sample, recipe, nullptr,
                       fraction(here.left.station, read<float>(first_end, 0xc), read<float>(last_end, 0xc)),
                       fraction(here.right.station, read<float>(first_end, 0x10), read<float>(last_end, 0x10)), true);
}

void set_orientation(void* sample, const void* recipe, double left, double right) {
    const auto kind = read<std::uint32_t>(recipe, 0);
    const auto value = [&](double station) {
        return kind == 1 ? 1.0 / read<float>(recipe, 0xc)
                         : 1.0 / (1.0 / ((read<float>(recipe, 0x3c) - station) * read<float>(recipe, 0x48)));
    };
    const double start = value(left);
    put(sample, 0, section_table + 0);
    put(sample, 0x1c0, static_cast<float>(start));
    put(sample, 0x1c4, static_cast<float>(value(right) - start));
    put(sample, 0x1d8, Byte(kind == 2));
    if (kind == 2) {
        put(sample, 0x1d0, read<float>(recipe, 0x44));
        put(sample, 0x1d4, read<float>(recipe, 0x48));
    } else {
        put(sample, 0x1c8, read<float>(recipe, 0x3c));
        put(sample, 0x1cc, -read<float>(recipe, 0x38));
    }
}

double grade_a(const Start& start) {
    return 2 * (start.left.height - start.right.height) + (double(start.left_grade) + start.right_grade);
}

double grade_b(const Start& start) {
    return 3 * (start.right.height - start.left.height) - (2 * double(start.left_grade) + start.right_grade);
}

void set_grade(void* sample, std::size_t lane, const Start& first, const Start& last,
               bool clamp, bool round_first, bool round_last, float blend, float blend_delta) {
    const double run = last.left.station - first.left.station;
    const float delta = static_cast<float>((last.right.station - first.right.station) - run);
    const float stored_run = clamp && run < 0.0001f ? 0.0001f : static_cast<float>(run);
    const auto store = [sample, lane](std::size_t offset, double value) {
        put(sample, offset + 4 * lane, static_cast<float>(value));
    };
    store(0x1d9, stored_run);
    store(0x1e1, clamp && double(delta) + stored_run < 0.0001f ? double(0.0001f) - stored_run : delta);
    store(0x1e9, first.right.station - first.left.station);
    store(0x1f1, blend);
    store(0x1f9, blend_delta);
    const double a0 = round_first ? static_cast<float>(grade_a(first)) : grade_a(first);
    const double a1 = round_last ? static_cast<float>(grade_a(last)) : grade_a(last);
    const double b0 = !round_last ? static_cast<float>(grade_b(first)) : grade_b(first);
    const double b1 = static_cast<float>(grade_b(last));
    store(0x201, a1 - a0);
    store(0x209, b1 - b0);
    store(0x211, first.left_grade);
    store(0x219, double(last.left_grade) - first.left_grade);
    store(0x221, (round_last && !round_first ? double(static_cast<float>(last.left.height)) : last.left.height) -
                 (round_first && !round_last ? double(static_cast<float>(first.left.height)) : first.left.height));
    store(0x229, 3 * a0);
    store(0x231, 3 * a1 - 3 * a0);
    store(0x239, 2 * b0);
    store(0x241, 2 * b1 - 2 * b0);
}

} // namespace

const void* const* dxg_track_sample_geometry_vtable_1009a970() { return geometry_table; }

// 10041640–10041e92. The optional mixer adjusts twelve of the control pairs.
void* __fastcall initialize_dxg_track_sample_geometry_10041640(
    void* sample, void*, Byte flags, double left, double right, const void* source,
    void* recipe_a, void* recipe_b, void* start_a, void* start_b,
    double offset_left, double offset_right, Byte correct_for_turn, void* mix) {
    start_geometry(sample, flags, left, right);
    put(sample, 0x175, Byte{0});
    auto a = read_start<true>(start_a);
    auto b = read_start<true>(start_b);
    if ((offset_left != 0 || offset_right != 0) && correct_for_turn) {
        const double left_angle = std::atan2(a.left.height - b.left.height, a.left.station - b.left.station);
        const double right_angle = std::atan2(a.right.height - b.right.height, a.right.station - b.right.station);
        left += std::sin(left_angle) * offset_left;
        right += std::sin(right_angle) * offset_right;
        offset_left *= std::abs(std::cos(left_angle));
        offset_right *= std::abs(std::cos(right_angle));
    }
    const double tl = fraction(left, a.left.station, b.left.station);
    const double tr = fraction(right, a.right.station, b.right.station);
    build_curve(sample, source, {a.left.station, a.left.height + offset_left, a.left.slope},
                {a.right.station, a.right.height + offset_right, a.right.slope}, a.flags);
    const Cubic az = read<Cubic>(sample, 0x30);
    build_curve(sample, source, {b.left.station, b.left.height + offset_left, b.left.slope},
                {b.right.station, b.right.height + offset_right, b.right.slope}, b.flags);
    const Cubic bz = read<Cubic>(sample, 0x30);
    const double la = lerp(az.a, bz.a, tl), ra = lerp(az.a, bz.a, tr);
    const double lb = lerp(az.b, bz.b, tl), rb = lerp(az.b, bz.b, tr);
    const double lc = lerp(az.c, bz.c, tl), rc = lerp(az.c, bz.c, tr);
    const double ld = lerp(az.d, bz.d, tl), rd = lerp(az.d, bz.d, tr);
    build_curve(sample, source,
                {left, lerp(a.left.height, b.left.height, tl) + offset_left, lerp(a.left.slope, b.left.slope, tl)},
                {right, lerp(a.right.height, b.right.height, tr) + offset_right, lerp(a.right.slope, b.right.slope, tr)},
                flags);
    put(sample, 0x2c, static_cast<float>(ra - la));
    put(sample, 0x30, static_cast<float>(rb - lb + la));
    put(sample, 0x34, static_cast<float>(rc - lc + lb));
    put(sample, 0x38, static_cast<float>(rd - ld + lc));
    put(sample, 0x3c, static_cast<float>(ld));
    set_material_pairs(sample, recipe_a, recipe_b, 0, 0, false);
    if (mix) {
        using Mix = void (__fastcall*)(void*, void*, void*, int, int);
        for (int group = 0; group < 6; ++group) {
            for (int lane = 0; lane < 2; ++lane) {
                const auto method = read<Mix>(sample_table(mix), 0);
                method(mix, nullptr, at(sample, 0x54 + group * 32 + lane * 16), group, lane);
            }
        }
    }
    return sample;
}

// 10042490–100427c6.
void* __fastcall construct_dxg_track_transition_sample_10042490(
    void* sample, void*, Byte flags, void* current, const void* source, void* orientation, void* recipe,
    void* previous, void* next, void* preceding_end, void* following_end) {
    initialize_transition(sample, flags, current, source, recipe, preceding_end, following_end);
    const auto here = read_start(current);
    set_orientation(sample, orientation, here.left.station, here.right.station);
    set_grade(sample, 0, here, read_start(next), true, true, true, 0, 0);
    set_grade(sample, 1, read_start(previous), here, true, false, true, 1, 0);
    return sample;
}

// 100427d0–10042c93. The four extra slots carry two packed doubles.
void* __fastcall construct_dxg_track_boundary_sample_100427d0(
    void* sample, void*, Byte flags, double left, double right, const void* source, void* orientation,
    void* recipe_a, void* recipe_b, void* previous, void* next, Byte overlap, void* overlap_start,
    void* offset_left_low, void* offset_left_high, void* offset_right_low, void* offset_right_high,
    std::uint32_t mode, std::uint32_t mixer) {
    const auto unpack_double = [](const void* low, const void* high) {
        const auto bits = std::uint64_t(reinterpret_cast<std::uintptr_t>(low)) |
                          (std::uint64_t(reinterpret_cast<std::uintptr_t>(high)) << 32);
        return __builtin_bit_cast(double, bits);
    };
    initialize_dxg_track_sample_geometry_10041640(sample, nullptr, flags, left, right, source,
        recipe_a, recipe_b, previous, next, unpack_double(offset_left_low, offset_left_high),
        unpack_double(offset_right_low, offset_right_high), static_cast<Byte>(mode),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(mixer)));
    set_orientation(sample, orientation, left, right);
    const auto first = read_start(previous);
    const auto last = read_start(next);
    if (overlap && previous != next) {
        set_grade(sample, 0, first, last, false, true, true, 0, 0);
        set_grade(sample, 1, read_start(overlap_start), first, false, false, true, 1, 0);
    } else {
        const float run = static_cast<float>(last.right.station - first.right.station);
        const bool usable = !(run < 1e-5);
        const double blend = usable ? (left - first.left.station) / run : 1;
        const double delta = usable ? (right - first.right.station) / run - blend : 1;
        for (std::size_t lane = 0; lane < 2; ++lane) {
            set_grade(sample, lane, first, last, false, false, false, static_cast<float>(blend), static_cast<float>(delta));
            put(sample, 0x1d9 + lane * 4, usable ? run : 1.0f);
            put(sample, 0x1e1 + lane * 4, 0.0f);
        }
    }
    return sample;
}

} // namespace nr::graphics
