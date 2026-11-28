#include "dxg_renderer_dispatch.h"
#include "core/x87_trig.h"
#include "runtime/rts_startup.h"

#include <array>
#include <cstring>
#include <intrin.h>
#include <new>
#include <utility>
#include <windows.h>
#include <xmmintrin.h>

#pragma STDC FENV_ACCESS ON
static_assert(sizeof(void*) == 4 && __LDBL_MANT_DIG__ == 64);

class RBNodeBase {
public:
    __declspec(dllimport) void __thiscall Remove(RBNodeBase*);
};

namespace nr::graphics {

void __fastcall retain_basic_adapter_10006210(void*);
void __fastcall retain_adapter(void*);
std::uint8_t __fastcall release_adapter(void*);
void* __fastcall delete_base_adapter(void*, void*, std::uint32_t);
extern const DxgRendererDispatch<2> adapterBaseTable; // 100953C0
std::uint8_t __fastcall release_basic_adapter_10006220(void*);
void* __fastcall delete_basic_adapter_100061e0(void*, void*, std::uint32_t);
void __fastcall retain_basic_adapter_primary_1005da00(void*);
std::uint8_t __fastcall release_basic_adapter_primary_1005da10(void*);
void __cdecl pure_call_10085c1c();
void __cdecl dxg_empty_exit_callback_10027a00();
void __fastcall default_one_word_10027a10(void*, void*, std::uint32_t);
void __fastcall default_two_words_10033440(void*, void*, std::uint32_t, std::uint32_t);
void __fastcall default_three_words_1001d570(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint8_t __fastcall default_false_10005eb0(void*);
std::uint8_t __fastcall default_true_10005ef0(void*);
void __cdecl dxg_scene_rotation_matrix_100609c0(float*, float, float, float);
void __cdecl dxg_quaternion_matrix_100608e0(float*, const float*);
long double __cdecl dxg_acos_10085f30(long double);
std::int64_t __cdecl truncate_10085ce4(long double);
extern void* volatile dxg_scene_scope_100c58a4;
extern volatile std::uint32_t dxg_directional_light_100c56f0[26];
extern volatile float dxg_surface_rate_100aac98;
extern volatile std::uint32_t dxg_aux_vertex_shader_100b6aec;
void __stdcall dxg_traversal_multiply_matrix_10062724(float*, const float*, const float*);
std::int32_t __fastcall set_dxg_transform_1000bcba(DxgRenderer*, void*, std::uint32_t, const float*);
std::int32_t __fastcall multiply_dxg_transform_1000bd55(DxgRenderer*, void*, std::uint32_t, const float*);
std::int32_t __fastcall get_dxg_transform_1000bc40(DxgRenderer*, void*, std::uint32_t, float*);

namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;
using Table = const DxgRendererSlot*;
using Vec = float[3];
using Matrix = float[16];

struct ViewEdges { Word left, top, right, bottom; };
struct Viewport { Word x, y, width, height, min_depth, max_depth; };
static_assert(sizeof(Viewport) == 0x18);

Byte* at(void* object, unsigned offset = 0) { return static_cast<Byte*>(object) + offset; }
const Byte* at(const void* object, unsigned offset = 0) { return static_cast<const Byte*>(object) + offset; }

template<class T>
T load(const void* object, unsigned offset = 0) {
    T value;
    std::memcpy(&value, at(object, offset), sizeof(value));
    return value;
}

template<class T>
void store(void* object, unsigned offset, T value) {
    std::memcpy(at(object, offset), &value, sizeof(value));
}

template<class R, class... Args>
R method(void* self, unsigned slot, Args... args) {
    using Call = R (__thiscall*)(void*, Args...);
    return reinterpret_cast<Call>(load<Table>(self)[slot / 4])(self, args...);
}

template<class R, class... Args>
R device_call(DxgRenderer* renderer, unsigned slot, Args... args) {
    using Call = R (__stdcall*)(void*, Args...);
    const auto* context = load<const DxgRenderContext*>(renderer, 0x96a4);
    auto* device = context ? load<void*>(context, 0x32) : nullptr;
    return reinterpret_cast<Call>(load<Table>(device)[slot / 4])(device, args...);
}

unsigned transform_cache_offset(Word state) {
    switch (state) {
    case 2: return 0x9cb6;
    case 3: return 0x9cf6;
    case 0x100: return 0x9d36;
    default: return 0;
    }
}

constexpr unsigned bounds_valid = 0x18;
constexpr unsigned x87_less = 0x0100, x87_unordered = 0x0400, x87_equal = 0x4000;

using nr2003::core::binding_store_float;

long double load_bounds_float(const void* address) {
    struct FloatBytes { Byte data[4]; };
    long double value;
    __asm__ volatile("flds %1" : "=t"(value) : "m"(*static_cast<const FloatBytes*>(address)));
    return value;
}

long double load_bounds_endpoint(const void* address) {
    struct DoubleBytes { Byte data[8]; };
    long double value;
    __asm__ volatile("fldl %1" : "=t"(value) : "m"(*static_cast<const DoubleBytes*>(address)));
    return value;
}

template<class T>
unsigned compare_bounds(long double left, const T& right) {
    unsigned short status;
    if constexpr (sizeof(T) == sizeof(float)) {
        __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status) : "t"(left), "m"(right) : "st");
    } else {
        __asm__ volatile("fcompl %2; fnstsw %%ax" : "=a"(status) : "t"(left), "m"(right) : "st");
    }
    return status;
}

template<class T>
void copy_x87_float(float& output, const T& input) {
    __asm__ volatile("flds %1; fstps %0" : "=m"(output) : "m"(input) : "st");
}

long double surface_product(const void* first, const void* second) {
    return load_bounds_float(first) * load_bounds_float(second);
}

} // namespace

// 10060860, nonaliasing path: the first lane has a different addition order.
void dxg_transform_vector_10060860(float* output, const Byte* basis, const Byte* input) {
    const auto z = surface_product(basis + 24, input + 8);
    const auto y = surface_product(basis + 12, input + 4);
    const auto x = surface_product(basis, input);
    binding_store_float(output, (z + y) + x);
    for (unsigned lane = 4; lane <= 8; lane += 4) {
        const auto a = surface_product(basis + lane, input);
        const auto b = surface_product(basis + lane + 24, input + 8);
        const auto c = surface_product(basis + lane + 12, input + 4);
        binding_store_float(at(output, lane), (a + b) + c);
    }
}

namespace {

// 10053A70 subtracts the inverse basis's origin before transforming the point.
void transform_surface_origin(float* output, const void* scope, const Byte* point) {
    const auto* basis = load<const Byte*>(scope, 0x2032) + 0x30;
    Vec delta;
    for (unsigned lane = 0; lane < 12; lane += 4)
        binding_store_float(at(delta, lane),
                            load_bounds_float(point + lane) - load_bounds_float(basis + 0x24 + lane));
    dxg_transform_vector_10060860(output, basis, at(delta));
}

} // namespace

// 10060730 reads columns from both inputs. A shared receiver needs a scratch result.
void dxg_transform_basis_10060730(float* output, const Byte* first, const Byte* second) {
    float scratch[9];
    const bool alias = at(output) == first || at(output) == second;
    auto* const destination = alias ? scratch : output;
    for (unsigned row = 0; row != 3; ++row, first += 4) {
        const auto x = load_bounds_float(first);
        const auto y = load_bounds_float(first + 12);
        const auto z = load_bounds_float(first + 24);
        binding_store_float(destination + 3 * row,
            (load_bounds_float(second + 12) * y + x * load_bounds_float(second)) + load_bounds_float(second + 24) * z);
        for (unsigned lane = 4; lane <= 8; lane += 4) {
            const auto a = x * load_bounds_float(second + lane);
            const auto b = z * load_bounds_float(second + lane + 24);
            const auto c = y * load_bounds_float(second + lane + 12);
            binding_store_float(at(destination + 3 * row, lane), (a + b) + c);
        }
    }
    if (alias) std::memcpy(output, destination, sizeof scratch);
}

namespace {

void transform_surface_basis(float* output, const void* scope, const Byte* matrix) {
    dxg_transform_basis_10060730(output, load<const Byte*>(scope, 0x2032) + 0x30, matrix);
}

void transpose_projection_3dnow(float* output, const float* input) {
    struct Pair { Word low, high; };
    const auto a = load<Pair>(input), b = load<Pair>(input, 0x10);
    const auto c = load<Pair>(input, 0x28), d = load<Pair>(input, 0x38);
    store(output, 0, Pair{a.low, b.low});
    store(output, 0x10, Pair{a.high, b.high});
    const auto e = load<Pair>(input, 8), f = load<Pair>(input, 0x18);
    const auto g = load<Pair>(input, 0x20);
    store(output, 0x28, Pair{c.low, d.low});
    store(output, 0x38, Pair{c.high, d.high});
    const auto h = load<Pair>(input, 0x30);
    store(output, 0x20, Pair{e.low, f.low});
    store(output, 0x30, Pair{e.high, f.high});
    store(output, 0x18, Pair{g.high, h.high});
    store(output, 8, Pair{g.low, h.low});
    __asm__ volatile("femms" ::: "memory");
}

// 10062973 stores one pair at a time. Some lanes pass through x87.
void transpose_projection(float* output, const float* input, DxgMathFamily family) {
    if (family == DxgMathFamily::amd_3dnow) return transpose_projection_3dnow(output, input);
    for (unsigned row = 0; row != 4; ++row) {
        for (unsigned col = row + 1; col != 4; ++col) {
            const auto first = load_bounds_float(input + 4 * row + col);
            if (row == 0 && col == 1) {
                const auto second = load_bounds_float(input + 4 * col + row);
                binding_store_float(output + 4 * row + col, second);
            } else {
                store(output + 4 * row + col, 0, load<Word>(input + 4 * col + row));
            }
            binding_store_float(output + 4 * col + row, first);
        }
    }
    if (output != input)
        for (unsigned offset = 0; offset < 16; offset += 5)
            store(output + offset, 0, load<Word>(input + offset));
}

// 10074C03 accumulates X, then Y, Z, and W without a binary32 spill.
void transform_projection_x87(float* result, const float* direction, const Matrix& matrix) {
    for (unsigned col = 0; col != 4; ++col) {
        const auto x = static_cast<long double>(direction[0]) * matrix[col];
        const auto y = static_cast<long double>(direction[1]) * matrix[4 + col];
        const auto z = static_cast<long double>(direction[2]) * matrix[8 + col];
        const auto w = static_cast<long double>(direction[3]) * matrix[12 + col];
        binding_store_float(result + col, ((x + y) + z) + w);
    }
}

// 1007A710 rounds each product to binary32 before adding the two pairs.
__attribute__((target("sse")))
void transform_projection_sse(float* result, const float* direction, const Matrix& matrix) {
    const auto v = _mm_loadu_ps(direction);
    const auto x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), _mm_load_ps(matrix));
    const auto y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), _mm_load_ps(matrix + 4));
    const auto z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), _mm_load_ps(matrix + 8));
    const auto w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), _mm_load_ps(matrix + 12));
    _mm_storeu_ps(result, _mm_add_ps(_mm_add_ps(x, y), _mm_add_ps(z, w)));
}

// 10081539 uses AMD packed single-precision operations, including their zero rules.
__attribute__((target("mmx")))
void transform_projection_3dnow(float* result, const float* direction, const Matrix& matrix) {
    for (unsigned col = 0; col != 4; col += 2) {
        __asm__ volatile(
            "femms\n\t"
            "movd (%[v]), %%mm0; punpckldq %%mm0, %%mm0; pfmul (%[m]), %%mm0\n\t"
            "movd 4(%[v]), %%mm1; punpckldq %%mm1, %%mm1; pfmul 16(%[m]), %%mm1\n\t"
            "movd 8(%[v]), %%mm2; punpckldq %%mm2, %%mm2; pfmul 32(%[m]), %%mm2\n\t"
            "movd 12(%[v]), %%mm3; punpckldq %%mm3, %%mm3; pfmul 48(%[m]), %%mm3\n\t"
            "pfadd %%mm1, %%mm0; pfadd %%mm3, %%mm2; pfadd %%mm2, %%mm0\n\t"
            "movq %%mm0, (%[out]); femms"
            : : [v] "r"(direction), [m] "r"(matrix + col), [out] "r"(result + col)
            : "memory", "mm0", "mm1", "mm2", "mm3");
    }
}

void transform_projection(float* output, const float* direction, const Matrix& matrix, DxgMathFamily family) {
    switch (family) {
    case DxgMathFamily::baseline: {
        // 100625A1 uses a private result and adds W and Y first.
        float result[4];
        for (unsigned col = 0; col != 4; ++col) {
            const auto w = static_cast<long double>(matrix[12 + col]) * direction[3];
            const auto y = static_cast<long double>(matrix[4 + col]) * direction[1];
            const auto first = w + y;
            if (col == 0) {
                const auto z = static_cast<long double>(matrix[8]) * direction[2];
                const auto x = static_cast<long double>(direction[0]) * matrix[0];
                binding_store_float(result, (first + z) + x);
            } else {
                const auto x = static_cast<long double>(matrix[col]) * direction[0];
                const auto z = static_cast<long double>(matrix[8 + col]) * direction[2];
                binding_store_float(result + col, (first + x) + z);
            }
        }
        std::memcpy(output, result, sizeof result);
        break;
    }
    case DxgMathFamily::psgp: transform_projection_x87(output, direction, matrix); break;
    case DxgMathFamily::sse: transform_projection_sse(output, direction, matrix); break;
    case DxgMathFamily::amd_3dnow: transform_projection_3dnow(output, direction, matrix); break;
    }
}

bool bounds_less(unsigned status) { return (status & (x87_less | x87_unordered)) == x87_less; }
bool bounds_greater(unsigned status) { return !(status & (x87_less | x87_equal)); }

double extend_projected_endpoint(const void* input, unsigned offset, const float& displaced, bool upper) {
    const auto endpoint = load_bounds_float(at(input, offset));
    const auto order = compare_bounds(endpoint, displaced);
    const auto use_displaced = upper ? bounds_less(order) : bounds_greater(order);
    return static_cast<double>(use_displaced ? static_cast<long double>(displaced) : endpoint);
}

// 10005BF0. This slot receives the secondary interface at object +4.
Word __fastcall apply_view_10005bf0(void* view) {
    const auto left = load<float>(view, 0x64);
    const auto bottom = load<float>(view, 0x6c);
    const auto right = load<float>(view, 0x68);
    const auto top = load<float>(view, 0x70);
    const auto far_depth = method<float>(dxg_active_renderer_100b5aa0, 0x20c);
    const auto width = static_cast<float>(static_cast<long double>(right) - left);
    const auto height = static_cast<float>(static_cast<long double>(top) - bottom);
    constexpr float near_depth = 0x1.a36e2ep-14f;
    // 10063605 rounds scaleZ to float for the matrix but keeps the full value for offsetZ.
    const auto scale_z = 1.0L / (static_cast<long double>(far_depth) - near_depth);
    const Matrix projection{static_cast<float>(2.0L / width), 0, 0, 0,
        0, static_cast<float>(2.0L / height), 0, 0, 0, 0, static_cast<float>(scale_z), 0,
        0, 0, static_cast<float>(-(scale_z * near_depth)), 1};
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 3, projection);
    const Matrix axes{0, 0, 1, 0, -1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1};
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 2, axes);
    Matrix rotation;
    for (unsigned row = 0; row < 3; ++row) {
        for (unsigned column = 0; column < 3; ++column)
            rotation[row * 4 + column] = load<float>(view, 0x38 + (row * 3 + column) * 4);
        rotation[row * 4 + 3] = 0;
    }
    rotation[12] = rotation[13] = rotation[14] = 0;
    rotation[15] = 1;
    multiply_dxg_transform_1000bd55(dxg_active_renderer_100b5aa0, nullptr, 2, rotation);
    const Matrix translation{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0,
        -load<float>(view, 0x2c), -load<float>(view, 0x30), -load<float>(view, 0x34), 1};
    multiply_dxg_transform_1000bd55(dxg_active_renderer_100b5aa0, nullptr, 2, translation);
    const auto right_edge = load<Word>(view, 0x7c);
    const auto x = load<Word>(view, 0x74);
    const auto y = load<Word>(view, 0x78);
    const Viewport viewport{x, y, right_edge - x, load<Word>(view, 0x80) - y, 0, 0x3f800000};
    auto* renderer = dxg_active_renderer_100b5aa0;
    if (device_call<Int>(renderer, 0xa0, &viewport) == 0) store(renderer, 0x9d76, viewport);
    return 1;
}

// 10054530 and 10060510. Keep the single-precision spills of u.x, u.z, v.z and the cross product.
void plane_from_points(void* plane, const Vec& a, const Vec& b, const Vec& c) {
    const auto ux = static_cast<float>(static_cast<long double>(a[0]) - b[0]);
    const auto uy = static_cast<long double>(a[1]) - b[1];
    const auto uz = static_cast<float>(static_cast<long double>(a[2]) - b[2]);
    const auto vx = static_cast<long double>(c[0]) - b[0];
    const auto vy = static_cast<long double>(c[1]) - b[1];
    const auto vz = static_cast<float>(static_cast<long double>(c[2]) - b[2]);
    Vec normal{static_cast<float>(uz * vy - uy * vz),
               static_cast<float>(ux * static_cast<long double>(vz) - uz * vx),
               static_cast<float>(uy * vx - ux * vy)};
    const auto x = static_cast<long double>(normal[0]);
    const auto y = static_cast<long double>(normal[1]);
    const auto z = static_cast<long double>(normal[2]);
    const auto length = __builtin_sqrtl((x * x + y * y) + z * z);
    if (length < 1.0e-20f) {
        normal[0] = 1;
        normal[1] = normal[2] = 0;
    } else {
        const auto reciprocal = 1.0L / length;
        for (float& lane : normal) lane = static_cast<float>(reciprocal * lane);
    }
    std::memcpy(at(plane, 4), normal, sizeof(normal));
    const auto distance = (static_cast<long double>(normal[2]) * a[2] +
        static_cast<long double>(normal[1]) * a[1]) + static_cast<long double>(normal[0]) * a[0];
    store(plane, 0x10, static_cast<float>(-distance));
}

// 10054210. The scene scope owns both plane sets.
void prepare_view_planes(const void* origin_words, const void* basis, const float (&planes)[6], bool perspective) {
    auto* scope = dxg_scene_scope_100c58a4;
    store(scope, 0x2e, Word{0});
    store(scope, 0x2c, std::uint16_t{0});
    const auto [near_x, far_x, left, right, bottom, top] = planes;
    const auto ratio = perspective ? static_cast<long double>(far_x) / near_x : 1.0L;
    float far_left, far_right, far_top, far_bottom;
    binding_store_float(&far_right, ratio * right);
    binding_store_float(&far_left, ratio * left);
    binding_store_float(&far_top, ratio * top);
    binding_store_float(&far_bottom, -(ratio * bottom));
    const Vec points[]{{near_x, -right, -top}, {near_x, -right, -bottom},
        {far_x, -far_right, far_bottom}, {far_x, -far_left, -far_top},
        {far_x, -far_left, far_bottom}, {near_x, -left, -top}, {far_x, -far_right, -far_top}};
    constexpr unsigned triples[][3]{{0, 1, 2}, {5, 3, 4}, {0, 6, 3}, {4, 2, 1}, {1, 0, 5}, {3, 6, 2}};
    for (unsigned i = 0; i < 6; ++i)
        plane_from_points(at(scope, 0x2036 + i * 0x14), points[triples[i][0]],
            points[triples[i][1]], points[triples[i][2]]);
    store(scope, 0x20ae, std::uint16_t{0});
    auto* transform = at(scope, 0x32);
    // 10060580 and 100607C0. Transpose the basis and move the negated origin through it.
    for (unsigned row = 0; row < 3; ++row)
        for (unsigned column = 0; column < 3; ++column)
            store(transform, (row * 3 + column) * 4, load<Word>(basis, (column * 3 + row) * 4));
    const Vec origin{-load<float>(origin_words), -load<float>(origin_words, 4), -load<float>(origin_words, 8)};
    const auto product = [&](unsigned row, unsigned column) {
        return static_cast<long double>(load<float>(transform, (row * 3 + column) * 4)) * origin[column];
    };
    store(transform, 0x24, static_cast<float>((product(0, 1) + product(0, 2)) + product(0, 0)));
    for (unsigned row = 1; row < 3; ++row)
        store(transform, 0x24 + row * 4, static_cast<float>((product(row, 1) + product(row, 0)) + product(row, 2)));
    store(scope, 0x2032, transform);
    const float identity[12]{1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0};
    std::memcpy(at(transform, 0x30), identity, sizeof(identity));
    constexpr unsigned plane_order[]{2, 4, 1, 0, 3, 5};
    for (unsigned i = 0; i < 6; ++i)
        method<void>(at(transform, 0x60 + i * 0x14), 0,
            at(scope, 0x2036 + plane_order[i] * 0x14), transform);
}

void __fastcall prepare_view_planes_10005e10(void* view) {
    float planes[6];
    std::memcpy(planes, at(view, 0x5c), sizeof(planes));
    prepare_view_planes(at(view, 0x2c), at(view, 0x38), planes, false);
}

Word __fastcall set_view_origin_10006130(void* view, void*, volatile Word x, volatile Word y, volatile Word z) {
    const auto first = x;
    const auto second = y;
    store(view, 0x30, first);
    const auto third = z;
    store(view, 0x34, second);
    store(view, 0x38, third);
    return third;
}
Word __fastcall set_view_origin_adjusted_10006240(void* view, void*, Word x, Word y, Word z) {
    return set_view_origin_10006130(at(view) - 4, nullptr, x, y, z);
}
void __fastcall set_view_basis_10005e30(void* view, void*, const void* basis) {
    if (basis) {
        for (unsigned i = 0; i < 9; ++i) store(view, 0x3c + i * 4, load<Word>(basis, i * 4));
    }
}
Word __fastcall set_view_planes_10005e50(void* view, void*, volatile Word near_x, volatile Word far_x,
                                       volatile Word left, volatile Word right, volatile Word top,
                                       volatile Word bottom) {
    const auto near_value = near_x;
    const auto far_value = far_x;
    store(view, 0x60, near_value);
    const auto left_value = left;
    store(view, 0x64, far_value);
    const auto right_value = right;
    store(view, 0x68, left_value);
    const auto bottom_value = bottom;
    store(view, 0x6c, right_value);
    const auto top_value = top;
    store(view, 0x70, bottom_value);
    store(view, 0x74, top_value);
    return bottom_value;
}
Word __fastcall set_view_planes_adjusted_100062a0(void* view, void*, Word near_x, Word far_x,
                                                 Word left, Word right, Word top, Word bottom) {
    return set_view_planes_10005e50(at(view) - 4, nullptr, near_x, far_x, left, right, top, bottom);
}
Word __fastcall set_view_rect_10005e80(void* view, void*, volatile Word x, volatile Word y,
                                      volatile Word width, volatile Word height) {
    const auto left = x;
    const auto top = y;
    const auto dx = width;
    store(view, 0x78, left);
    store(view, 0x80, left + dx);
    const auto dy = height;
    store(view, 0x7c, top);
    store(view, 0x84, top + dy);
    return dy;
}
Word __fastcall set_view_rect_adjusted_100062b0(void* view, void*, Word x, Word y, Word width, Word height) {
    return set_view_rect_10005e80(at(view) - 4, nullptr, x, y, width, height);
}

void* __fastcall get_view_origin_10006180(void* view) { return at(view, 0x2c); }
void* __fastcall get_view_basis_10006190(void* view) { return at(view, 0x38); }
float __fastcall get_view_range_100061a0(void*) { return 100.0f; }
float __fastcall get_view_far_100061b0(void* view) { return load<float>(view, 0x60); }
void* __fastcall get_view_planes_100061c0(void* view) { return at(view, 0x5c); }
float __fastcall get_view_scale_100061d0(void*) { return 0x1.0b851ep+1f; }
Word __fastcall view_zero_10006060(void*) { return 0; }
Word __fastcall view_kind_100060f0(void*) { return 2; }
Word __fastcall view_accept_10006170(void*, void*, Word, Word) { return 1; }
Word __fastcall view_reject_10006100(void*, void*, Word, Word, Word, Word, Word, Word, Word, Word) { return 0; }
void __fastcall view_ignore_10006150(void*, void*, Word, Word, Word, Word) {}
void __fastcall view_ignore_10006160(void*, void*, Word, Word, Word, Word, Word, Word, Word, Word) {}

// Primary methods receive the allocation. Secondary methods receive allocation +4.
Word __fastcall set_orthographic_origin_10006030(void* view, void*, Word x, Word y, Word z) {
    store(view, 0x58, x);
    store(view, 0x5c, y);
    store(view, 0x60, z);
    return z;
}

float* __fastcall set_orthographic_angles_10005960(void* view, void*, Word x, Word y, Word z) {
    constexpr float degrees = 0x1.ca5dc2p+5f;
    store(view, 0x64, Word{1});
    binding_store_float(at(view, 0x8c), load_bounds_float(&x) * degrees);
    binding_store_float(at(view, 0x90), load_bounds_float(&y) * degrees);
    binding_store_float(at(view, 0x94), load_bounds_float(&z) * degrees);
    auto* basis = reinterpret_cast<float*>(at(view, 0x68));
    dxg_scene_rotation_matrix_100609c0(basis, __builtin_bit_cast(float, x),
        __builtin_bit_cast(float, y), __builtin_bit_cast(float, z));
    return basis;
}

// 10060510 leaves the length in extended precision through normalization.
void normalize_orthographic_axis(void* axis) {
    const auto x = load_bounds_float(axis);
    const auto y = load_bounds_float(at(axis, 4));
    const auto z = load_bounds_float(at(axis, 8));
    const auto length = __builtin_elementwise_sqrt((x * x + y * y) + z * z);
    constexpr float threshold = 0x1.79ca10p-67f;
    if (bounds_less(compare_bounds(length, threshold))) {
        store(axis, 0, 1.0f);
        store(axis, 4, Word{0});
        store(axis, 8, Word{0});
    } else {
        const auto reciprocal = 1.0L / length;
        binding_store_float(axis, reciprocal * x);
        binding_store_float(at(axis, 4), reciprocal * y);
        binding_store_float(at(axis, 8), reciprocal * z);
    }
}

float* __fastcall set_orthographic_quaternion_100059b0(void* view, void*, Word scalar, Word x, Word y, Word z) {
    constexpr float degrees = 0x1.ca5dc2p+5f;
    auto* quaternion = at(view, 0xa8);
    store(quaternion, 12, scalar);
    store(quaternion, 4, y);
    store(quaternion, 8, z);
    store(quaternion, 0, x);
    const auto angle = dxg_acos_10085f30(load_bounds_float(&scalar));
    auto* axis = at(view, 0x9c);
    store(axis, 4, y);
    store(axis, 0, x);
    store(axis, 8, z);
    binding_store_float(at(view, 0x98), (angle + angle) * degrees);
    normalize_orthographic_axis(axis);
    store(view, 0x64, Word{0});
    auto* basis = reinterpret_cast<float*>(at(view, 0x68));
    dxg_quaternion_matrix_100608e0(basis, reinterpret_cast<const float*>(quaternion));
    return basis;
}

Byte __fastcall set_orthographic_flip_10006050(void* view, void*, Byte flip) {
    store(view, 0x18, flip);
    return flip;
}

Word __fastcall set_orthographic_rect_10005a40(void* view, void*, Word x, Word y, Word width, Word height) {
    store(view, 0x1c, x);
    store(view, 0x24, x + width);
    store(view, 0x20, y);
    store(view, 0x28, y + height);
    return height;
}

Word __fastcall set_orthographic_planes_10005a70(void* view, void*, Word near_x, Word far_x,
                                                Word left, Word right, Word bottom, Word top) {
    store(view, 0xb8, near_x);
    store(view, 0xbc, far_x);
    store(view, 0xc0, left);
    store(view, 0xc4, right);
    store(view, 0x19, Byte{0});
    store(view, 0xc8, bottom);
    store(view, 0xcc, top);
    return bottom;
}

Word __fastcall set_orthographic_window_10005ac0(void* view, void*, Word left_low, Word left_high,
    Word bottom_low, Word bottom_high, Word right_low, Word right_high, Word top_low, Word top_high) {
    store(view, 0x34, left_low);
    store(view, 0x3c, bottom_low);
    store(view, 0x38, left_high);
    store(view, 0x44, right_low);
    store(view, 0x40, bottom_high);
    store(view, 0x4c, top_low);
    store(view, 0x48, right_high);
    store(view, 0x1c, Word{0});
    store(view, 0x20, Word{0});
    store(view, 0x19, Byte{1});
    store(view, 0x50, top_high);
    store(view, 0x24, Word{64});
    store(view, 0x28, Word{64});
    return 64;
}

Word __fastcall set_orthographic_origin_adjusted_100062c0(void* ref, void* edx, Word x, Word y, Word z) {
    [[clang::musttail]] return set_orthographic_origin_10006030(at(ref) - 4, edx, x, y, z);
}
Word __fastcall set_orthographic_planes_adjusted_100062d0(void* ref, void* edx, Word near_x, Word far_x,
                                                         Word left, Word right, Word bottom, Word top) {
    [[clang::musttail]] return set_orthographic_planes_10005a70(at(ref) - 4, edx, near_x, far_x, left, right, bottom, top);
}
Word __fastcall set_orthographic_rect_adjusted_100062e0(void* ref, void* edx, Word x, Word y, Word width, Word height) {
    [[clang::musttail]] return set_orthographic_rect_10005a40(at(ref) - 4, edx, x, y, width, height);
}

void* __fastcall get_orthographic_origin_10006070(void* ref) { return at(ref, 0x54); }
void* __fastcall get_orthographic_basis_10006080(void* ref) { return at(ref, 0x64); }
float __fastcall get_orthographic_zoom_10006090(void* ref) { return load<float>(ref, 0x0c); }
float __fastcall get_orthographic_raw_zoom_100060a0(void* ref) { return load<float>(ref, 0x10); }
float __fastcall get_orthographic_far_100060b0(void* ref) { return load<float>(ref, 0xb8); }
void* __fastcall get_orthographic_planes_100060c0(void* ref) { return at(ref, 0xb4); }
void* __fastcall get_orthographic_rect_100060d0(void* ref) { return at(ref, 0x18); }
Byte __fastcall get_orthographic_flip_100060e0(void* ref) { return load<Byte>(ref, 0x14); }
Word __fastcall set_orthographic_depth_range_10006110(void* ref, void*, Word min_depth, Word max_depth) {
    store(ref, 0x28, min_depth);
    store(ref, 0x2c, max_depth);
    return 1;
}
void __fastcall orthographic_ignore_clip_10005940(void*, void*, Word, Word) {}
void __fastcall orthographic_ignore_planes_10005950(void*) {}

// 100051A0 stores the unscaled quotient before multiplying the live value.
long double orthographic_zoom(void* owner, bool unscaled) {
    const auto width = static_cast<Int>(load<Word>(owner, 0x24) - load<Word>(owner, 0x1c));
    const auto quotient = 640.0L / width;
    binding_store_float(at(owner, 0x0c), quotient);
    return unscaled ? quotient : quotient * load<float>(dxg_active_renderer_100b5aa0, 0x9694);
}

const DxgRenderContext* orthographic_context() {
    return method<const DxgRenderContext*>(dxg_active_renderer_100b5aa0, 0x210);
}

bool submit_orthographic_viewport(Viewport& viewport, const DxgRenderContext* context) {
    if (device_call<Int>(dxg_active_renderer_100b5aa0, 0xa0, &viewport) == 0) return true;
    if (!context) context = orthographic_context();
    const auto right = load<Word>(context, 0x26);
    const auto bottom = load<Word>(context, 0x2a);
    if (static_cast<Int>(viewport.x + viewport.width) > static_cast<Int>(right))
        viewport.width = right - viewport.x;
    if (static_cast<Int>(viewport.y + viewport.height) > static_cast<Int>(bottom))
        viewport.height = bottom - viewport.y;
    return device_call<Int>(dxg_active_renderer_100b5aa0, 0xa0, &viewport) == 0;
}

// 100053D0. The override uses an orthographic projection. The normal path uses the six planes.
Word __fastcall apply_orthographic_view_100053d0(void* ref) {
    const bool override_window = load<Byte>(ref, 0x15) != 0;
    auto* owner = at(ref) - 4;
    binding_store_float(at(ref, 0x0c), orthographic_zoom(owner, false));
    binding_store_float(at(ref, 0x10), orthographic_zoom(owner, true));
    static constexpr Matrix identity{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};

    if (override_window) {
        const auto height = static_cast<float>(load_bounds_endpoint(at(ref, 0x48)) -
                                               load_bounds_endpoint(at(ref, 0x38)));
        const auto width = static_cast<float>(load_bounds_endpoint(at(ref, 0x40)) -
                                              load_bounds_endpoint(at(ref, 0x30)));
        const Matrix projection{static_cast<float>(2.0L / width), 0, 0, 0,
            0, static_cast<float>(2.0L / height), 0, 0, 0, 0, 1, 0, 0, 0, -0.0f, 1};
        set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 3, projection);
        set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 0x100, identity);
        set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 2, identity);
        const auto* context = orthographic_context();
        const auto x = load<Word>(context, 0x1e);
        const auto y = load<Word>(context, 0x22);
        Viewport viewport{x, y, load<Word>(context, 0x26) - x, load<Word>(context, 0x2a) - y,
            load<Word>(ref, 0x28), load<Word>(ref, 0x2c)};
        return submit_orthographic_viewport(viewport, context);
    }

    const auto edges = load<ViewEdges>(ref, 0x18);
    Viewport viewport{edges.left, edges.top, edges.right - edges.left + 1, edges.bottom - edges.top + 1,
        load<Word>(ref, 0x28), load<Word>(ref, 0x2c)};
    if (!submit_orthographic_viewport(viewport, nullptr)) return 0;

    const auto depth_span = load_bounds_float(at(ref, 0xb8)) - load_bounds_float(at(ref, 0xb4));
    const auto depth = load_bounds_float(at(ref, 0xb8)) / depth_span;
    const auto near_twice = 2.0L * load_bounds_float(at(ref, 0xb4));
    const auto width = load_bounds_float(at(ref, 0xc0)) - load_bounds_float(at(ref, 0xbc));
    const auto rounded_width = static_cast<float>(width);
    const auto scale_x = static_cast<float>(near_twice / width);
    const auto height = static_cast<float>(load_bounds_float(at(ref, 0xc8)) - load_bounds_float(at(ref, 0xc4)));
    const auto scale_y = static_cast<float>(near_twice / height);
    const auto scale_z = static_cast<float>(depth);
    const auto offset_z = static_cast<float>(-(depth * load_bounds_float(at(ref, 0xb4))));
    const auto offset_x = static_cast<float>((load_bounds_float(at(ref, 0xbc)) +
        load_bounds_float(at(ref, 0xc0))) / rounded_width);
    const auto offset_y = static_cast<float>((load_bounds_float(at(ref, 0xc4)) +
        load_bounds_float(at(ref, 0xc8))) / height);
    const Matrix projection{scale_x, 0, 0, 0, 0, scale_y, 0, 0,
        offset_x, offset_y, scale_z, 1, 0, 0, offset_z, 0};
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 3, projection);
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 0x100, identity);

    const bool flip = load<Byte>(ref, 0x14) != 0;
    const Matrix axes{0, 0, 1, 0, flip ? 1.0f : -1.0f, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1};
    store(ref, 0x50, flip ? Word{3} : Word{2});
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 2, axes);
    Matrix rotation;
    for (unsigned row = 0; row != 3; ++row) {
        std::memcpy(rotation + row * 4, at(ref, 0x64 + row * 12), sizeof(Vec));
        rotation[row * 4 + 3] = 0;
    }
    rotation[12] = rotation[13] = rotation[14] = 0;
    rotation[15] = 1;
    multiply_dxg_transform_1000bd55(dxg_active_renderer_100b5aa0, nullptr, 2, rotation);
    const auto z = static_cast<float>(-load_bounds_float(at(ref, 0x5c)));
    const auto x = static_cast<float>(-load_bounds_float(at(ref, 0x54)));
    const auto y = static_cast<float>(-load_bounds_float(at(ref, 0x58)));
    const Matrix translation{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, x, y, z, 1};
    multiply_dxg_transform_1000bd55(dxg_active_renderer_100b5aa0, nullptr, 2, translation);
    return 1;
}

float round_view_float(long double value) {
    float rounded;
    binding_store_float(&rounded, value);
    return rounded;
}

float* __fastcall set_perspective_angles_10004d50(void* owner, void*, Word x, Word y, Word z) {
    constexpr float degrees = 0x1.ca5dc2p+5f;
    store(owner, 0x3c, Word{1});
    binding_store_float(at(owner, 0x64), load_bounds_float(&x) * degrees);
    binding_store_float(at(owner, 0x68), load_bounds_float(&y) * degrees);
    binding_store_float(at(owner, 0x6c), load_bounds_float(&z) * degrees);
    auto* basis = reinterpret_cast<float*>(at(owner, 0x40));
    dxg_scene_rotation_matrix_100609c0(basis, __builtin_bit_cast(float, x),
        __builtin_bit_cast(float, y), __builtin_bit_cast(float, z));
    return basis;
}

float* __fastcall set_perspective_quaternion_10004da0(void* owner, void*, Word scalar, Word x, Word y, Word z) {
    constexpr float degrees = 0x1.ca5dc2p+5f;
    auto* quaternion = at(owner, 0x80);
    store(quaternion, 12, scalar);
    store(quaternion, 4, y);
    store(quaternion, 8, z);
    store(quaternion, 0, x);
    const auto angle = dxg_acos_10085f30(load_bounds_float(&scalar));
    auto* axis = at(owner, 0x74);
    store(axis, 4, y);
    store(axis, 0, x);
    store(axis, 8, z);
    binding_store_float(at(owner, 0x70), (angle + angle) * degrees);
    normalize_orthographic_axis(axis);
    store(owner, 0x3c, Word{0});
    auto* basis = reinterpret_cast<float*>(at(owner, 0x40));
    dxg_quaternion_matrix_100608e0(basis, reinterpret_cast<const float*>(quaternion));
    return basis;
}

Byte __fastcall set_perspective_flip_10005ec0(void* owner, void*, Byte flip) {
    store(owner, 0x28, flip);
    return flip;
}

Word __fastcall set_perspective_rect_10004e20(void* owner, void*, Word x, Word y, Word width, Word height) {
    store(owner, 0x10, x);
    store(owner, 0x14, y);
    store(owner, 0x18, x + width - 1);
    store(owner, 0x1c, y + height - 1);
    return height;
}

Word __fastcall set_perspective_fov_10005120(void* owner, void*, Word fov) {
    store(owner, 0x90, Byte{0});
    store(owner, 0xf9, fov);
    return fov;
}

Word __fastcall set_perspective_aspect_100051e0(void* owner, void*, Word aspect) {
    store(owner, 0x90, Byte{0});
    store(owner, 0xfd, aspect);
    return aspect;
}

Word __fastcall set_perspective_range_10005200(void* owner, void*, Word near_x, Word far_x) {
    store(owner, 0x90, Byte{0});
    store(owner, 0x101, near_x);
    store(owner, 0x105, far_x);
    return near_x;
}

Word __fastcall set_perspective_offsets_10005ed0(void* owner, void*, Word x, Word y) {
    store(owner, 0xa9, x);
    store(owner, 0xad, y);
    store(owner, 0x90, Byte{0});
    return x;
}

Word __fastcall set_perspective_planes_10005220(void* owner, void*, Word near_x, Word far_x,
                                               Word left, Word right, Word bottom, Word top) {
    const auto width = load_bounds_float(&left) - load_bounds_float(&right);
    store(owner, 0x91, near_x);
    store(owner, 0x95, far_x);
    store(owner, 0x99, left);
    const auto width_bits = __builtin_bit_cast(Word, round_view_float(width)) & 0x7fffffffu;
    store(owner, 0x9d, right);
    store(owner, 0xa1, bottom);
    store(owner, 0xa5, top);
    const auto tangent = load_bounds_float(&width_bits) / load_bounds_float(&near_x);
    store(owner, 0x90, Byte{1});
    const auto half = nr2003::core::binding_atan(tangent, 1.0L);
    binding_store_float(at(owner, 0xf9), half + half);
    return width_bits;
}

Byte __fastcall set_perspective_range_flag_100052a0(void* owner, void*, Byte flag) {
    store(owner, 0x1e5, flag);
    return flag;
}

Byte __fastcall get_perspective_range_flag_100052b0(void* owner) { return load<Byte>(owner, 0x1e5); }
void* __fastcall get_perspective_basis_10005f10(void* owner) { return at(owner, 0x40); }
void* __fastcall get_perspective_origin_10005f20(void* owner) { return at(owner, 0x30); }
void* __fastcall get_perspective_basis_adjusted_10006230(void* ref) { return get_perspective_basis_10005f10(at(ref) - 4); }
void* __fastcall get_perspective_origin_adjusted_10006250(void* ref) { return get_perspective_origin_10005f20(at(ref) - 4); }
void* __fastcall get_perspective_matrix_10005f00(void* ref) { return at(ref, 0xb5); }
float __fastcall get_perspective_zoom_10005f30(void* ref) { return load<float>(ref, 0xad); }
float __fastcall get_perspective_raw_zoom_10005f40(void* ref) { return load<float>(ref, 0xb1); }
float __fastcall get_perspective_far_10005f50(void* ref) { return load<float>(ref, 0x91); }
void* __fastcall get_perspective_planes_10005f60(void* ref) { return at(ref, 0x8d); }
float __fastcall get_perspective_fov_10005f70(void* ref) { return load<float>(ref, 0xf5); }
void* __fastcall get_perspective_rect_10005f80(void* ref) { return at(ref, 0x0c); }
Byte __fastcall get_perspective_flip_10005fb0(void* ref) { return load<Byte>(ref, 0x24); }
Word __fastcall get_perspective_cull_10005fc0(void* ref) { return load<Word>(ref, 0x28); }
Word __fastcall set_perspective_depth_10005f90(void* ref, void*, Word min_depth, Word max_depth) {
    store(ref, 0x1c, min_depth);
    store(ref, 0x20, max_depth);
    return 1;
}

Word __fastcall set_perspective_planes_adjusted_10006260(void* ref, void* edx, Word near_x, Word far_x,
                                                        Word left, Word right, Word bottom, Word top) {
    [[clang::musttail]] return set_perspective_planes_10005220(at(ref) - 4, edx, near_x, far_x, left, right, bottom, top);
}
Word __fastcall set_perspective_rect_adjusted_10006270(void* ref, void* edx, Word x, Word y, Word width, Word height) {
    [[clang::musttail]] return set_perspective_rect_10004e20(at(ref) - 4, edx, x, y, width, height);
}
Byte __fastcall set_perspective_range_flag_adjusted_10006280(void* ref, void* edx, Byte flag) {
    [[clang::musttail]] return set_perspective_range_flag_100052a0(at(ref) - 4, edx, flag);
}
Byte __fastcall get_perspective_range_flag_adjusted_10006290(void* ref) {
    [[clang::musttail]] return get_perspective_range_flag_100052b0(at(ref) - 4);
}

// 100043E0. The vertical shift spills to binary32; the horizontal shift stays live.
void rebuild_perspective_planes(void* owner) {
    const auto edges = load<ViewEdges>(owner, 0x10);
    const auto width = static_cast<Int>(edges.right - edges.left + 1);
    const auto height = static_cast<Int>(edges.bottom - edges.top + 1);
    const auto ratio = width && height ? static_cast<long double>(width) / height : 1.0L;
    const auto aspect = round_view_float(ratio * load_bounds_float(at(owner, 0xfd)));
    const auto near_x = load<Word>(owner, 0x101);
    store(owner, 0x91, near_x);
    store(owner, 0x95, load<Word>(owner, 0x105));
    const auto x = nr2003::core::binding_tan(load_bounds_float(at(owner, 0xf9)) * 0.5L) * load_bounds_float(&near_x);
    const auto y = x / aspect;
    const auto shift_x = ((x - (-x)) * load_bounds_float(at(owner, 0xa9))) * 0.5L;
    const auto shift_y = round_view_float(((y - (-y)) * load_bounds_float(at(owner, 0xad))) * 0.5L);
    binding_store_float(at(owner, 0x99), -x - shift_x);
    binding_store_float(at(owner, 0x9d), x - shift_x);
    binding_store_float(at(owner, 0xa1), -y - shift_y);
    binding_store_float(at(owner, 0xa5), y - shift_y);
    store(owner, 0x90, Byte{1});
}

// 10005140 uses right-left, not the inclusive viewport width.
long double perspective_zoom(void* owner, bool unscaled) {
    constexpr float radians = __builtin_bit_cast(float, 0x3c8efa39u);
    const auto angle = nr2003::core::binding_tan(load_bounds_float(at(owner, 0xf9)) * 0.5L);
    const auto reference = nr2003::core::binding_tan((static_cast<long double>(radians) * 90.0L) * 0.5L);
    const auto width = static_cast<Int>(load<Word>(owner, 0x18) - load<Word>(owner, 0x10));
    const auto zoom = (angle / reference) * (640.0L / width);
    binding_store_float(at(owner, 0x0c), zoom);
    return unscaled ? zoom : zoom * load_bounds_float(at(dxg_active_renderer_100b5aa0, 0x9694));
}

void __fastcall publish_perspective_planes_10004cc0(void* ref) {
    constexpr float minimum = __builtin_bit_cast(float, 0x3c23d70au);
    const auto near_x = load_bounds_float(at(ref, 0x8d));
    const auto clipped = bounds_greater(compare_bounds(near_x, minimum)) ? static_cast<long double>(minimum) : near_x;
    const auto reciprocal = 1.0L / near_x;
    float planes[6];
    binding_store_float(planes, clipped);
    store(planes, 4, load<Word>(ref, 0x91));
    for (unsigned i = 2; i != 6; ++i)
        binding_store_float(planes + i, (reciprocal * load_bounds_float(at(ref, 0x8d + i * 4))) * clipped);
    prepare_view_planes(at(ref, 0x2c), at(ref, 0x3c), planes, true);
}

// 10004E50 uses exclusive clip bounds but leaves inclusive edges in the owner.
Word __fastcall intersect_perspective_rect_10004e50(void* ref, void*, Word x, Word y, Word width, Word height,
                                                   Word left, Word top, Word right, Word bottom) {
    const auto slt = [](Word a, Word b) { return static_cast<Int>(a) < static_cast<Int>(b); };
    const Word end_x = x + width, end_y = y + height;
    if (!slt(x, right) || !slt(y, bottom) || !slt(left, end_x) || !slt(top, end_y) ||
        slt(width, 1) || slt(height, 1)) return 0;
    auto* owner = at(ref) - 4;
    method<Word>(owner, 0x18, x, y, width, height);
    if (!slt(x, left) && !slt(y, top) && slt(end_x, right) && slt(end_y, bottom)) return 1;

    rebuild_perspective_planes(owner);
    const auto l = load_bounds_float(at(ref, 0x95));
    const auto r = load_bounds_float(at(ref, 0x99));
    const auto b = load_bounds_float(at(ref, 0x9d));
    const auto t = load_bounds_float(at(ref, 0xa1));
    const bool flip = load<Byte>(ref, 0x24) != 0;
    auto clipped_x = x, clipped_y = y, clipped_width = width, clipped_height = height;
    auto new_r = r;
    auto new_l = load<Word>(ref, 0x95);
    auto new_b = load<Word>(ref, 0x9d), new_t = load<Word>(ref, 0xa1);
    if (slt(x, left)) {
        clipped_x = left;
        const auto fraction = round_view_float(static_cast<long double>(static_cast<Int>(left - x)) /
                                               static_cast<Int>(width));
        if (flip) new_r = r - (r - l) * fraction;
        else new_l = __builtin_bit_cast(Word, round_view_float((r - l) * fraction + l));
    }
    if (slt(right, end_x)) {
        clipped_width = right - x;
        const auto fraction = round_view_float(static_cast<long double>(static_cast<Int>(clipped_width)) /
                                               static_cast<Int>(width));
        if (flip) new_l = __builtin_bit_cast(Word, round_view_float((r - l) * (1.0L - fraction) + l));
        else new_r = (r - l) * fraction + l;
    }
    if (slt(y, top)) {
        clipped_y = top;
        const auto fraction = static_cast<long double>(static_cast<Int>(top - y)) / static_cast<Int>(height);
        new_b = __builtin_bit_cast(Word, round_view_float(fraction * (t - b) + b));
    }
    if (slt(bottom, end_y)) {
        clipped_height = bottom - y;
        const auto fraction = static_cast<long double>(static_cast<Int>(clipped_height)) / static_cast<Int>(height);
        new_t = __builtin_bit_cast(Word, round_view_float(fraction * (t - b) + b));
    }
    binding_store_float(at(ref, 0x99), new_r);
    store(ref, 0x95, new_l);
    store(ref, 0x9d, new_b);
    store(ref, 0xa1, new_t);
    method<Word>(owner, 0x18, clipped_x, clipped_y, clipped_width, clipped_height);
    return 1;
}

// 10004470 / 10004BE0. Width is live for scale X but rounded for the X offset.
void make_perspective_projection(Matrix& matrix, long double n, long double f,
                                  long double left, long double right, float bottom, float top) {
    const auto depth = f / (f - n);
    const auto width = right - left;
    const auto rounded_width = round_view_float(width);
    const auto twice_near = n + n;
    binding_store_float(matrix, twice_near / width);
    const auto height = round_view_float(static_cast<long double>(top) - bottom);
    binding_store_float(matrix + 5, twice_near / height);
    binding_store_float(matrix + 10, depth);
    binding_store_float(matrix + 14, -(depth * n));
    binding_store_float(matrix + 8, (left + right) / rounded_width);
    binding_store_float(matrix + 9, (static_cast<long double>(top) + bottom) / height);
    matrix[11] = 1.0f;
}

Int __fastcall set_perspective_clip_10004be0(void* ref, void*, Word near_bits, Word far_bits) {
    const auto near_x = load_bounds_float(&near_bits);
    const auto far_x = load_bounds_float(&far_bits);
    const auto scale = 1.0L / load_bounds_float(at(ref, 0x8d));
    const auto left = (scale * load_bounds_float(at(ref, 0x95))) * near_x;
    const auto right = (scale * load_bounds_float(at(ref, 0x99))) * near_x;
    const auto bottom = round_view_float((scale * load_bounds_float(at(ref, 0x9d))) * near_x);
    const auto top = round_view_float((scale * load_bounds_float(at(ref, 0xa1))) * near_x);
    Matrix projection{};
    make_perspective_projection(projection, near_x, far_x, left, right, bottom, top);
    return set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 3, projection);
}

void read_perspective_cache(Matrix& output, Word state, bool transpose) {
    Matrix source;
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, state, source);
    for (unsigned col = 0; col != 4; ++col)
        for (unsigned row = 0; row != 4; ++row)
            copy_x87_float(output[transpose ? col * 4 + row : row * 4 + col], source[row * 4 + col]);
}

// 10061887. Keep each product sum live until its binary32 store.
void multiply_perspective_cache(Matrix& output, const void* first, const Matrix& second) {
    for (unsigned row = 0; row != 4; ++row) {
        for (unsigned col = 0; col != 4; ++col) {
            const auto product = [&](unsigned i) {
                return load_bounds_float(at(first, (row * 4 + i) * 4)) * second[i * 4 + col];
            };
            binding_store_float(output + row * 4 + col, ((product(0) + product(1)) + product(2)) + product(3));
        }
    }
}

// 10061220 / 10061410 transfer through x87 after the nonaliasing product.
void copy_perspective_product(void* output, const Matrix& product) {
    for (unsigned i = 0; i != 16; ++i)
        binding_store_float(at(output, i * 4), load_bounds_float(product + i));
}

void* __fastcall capture_perspective_world_10004a10(void* ref, void*, void* output) {
    Matrix world, product;
    read_perspective_cache(world, 0x100, true);
    multiply_perspective_cache(product, at(ref, 0xb5), world);
    copy_perspective_product(output, product);
    return output;
}

Int set_perspective_viewport(const void* viewport) {
    auto* renderer = dxg_active_renderer_100b5aa0;
    const auto result = device_call<Int>(renderer, 0xa0, viewport);
    if (result == 0) store(renderer, 0x9d76, load<Viewport>(viewport));
    return result;
}

Int __fastcall save_perspective_state_10004b00(void* ref) {
    const auto save = [&](unsigned offset, Word state) {
        get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, state,
                                 reinterpret_cast<float*>(at(ref, offset)));
    };
    save(0x11d, 3);
    save(0x15d, 0x100);
    save(0x19d, 2);
    store(ref, 0x105, load<Viewport>(dxg_active_renderer_100b5aa0, 0x9d76));
    store(ref, 0x1dd, load<Word>(dxg_active_renderer_100b5aa0, 0x9d8e));
    return 0;
}

Int __fastcall restore_perspective_state_10004b70(void* ref) {
    const auto restore = [&](unsigned offset, Word state) {
        set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, state,
                                 reinterpret_cast<const float*>(at(ref, offset)));
    };
    restore(0x11d, 3);
    restore(0x15d, 0x100);
    restore(0x19d, 2);
    set_perspective_viewport(at(ref, 0x105));
    return set_dxg_cull_mode_1000c278(dxg_active_renderer_100b5aa0, nullptr, load<Word>(ref, 0x1dd));
}

Word __fastcall apply_perspective_view_10004470(void* ref) {
    auto* owner = at(ref) - 4;
    if (!load<Byte>(ref, 0x8c)) rebuild_perspective_planes(owner);
    binding_store_float(at(ref, 0xad), perspective_zoom(owner, false));
    binding_store_float(at(ref, 0xb1), perspective_zoom(owner, true));

    const auto edges = load<ViewEdges>(ref, 0x0c);
    Viewport viewport{edges.left, edges.top, edges.right - edges.left + 1, edges.bottom - edges.top + 1,
                      load<Word>(ref, 0x1c), load<Word>(ref, 0x20)};
    // The HRESULT tests here are signed, even though the cache only changes on zero.
    if (set_perspective_viewport(&viewport) < 0) {
        const auto* context = method<const DxgRenderContext*>(dxg_active_renderer_100b5aa0, 0x210);
        const auto right = load<Word>(context, 0x26), bottom = load<Word>(context, 0x2a);
        if (static_cast<Int>(viewport.x + viewport.width) > static_cast<Int>(right))
            viewport.width = right - viewport.x;
        if (static_cast<Int>(viewport.y + viewport.height) > static_cast<Int>(bottom))
            viewport.height = bottom - viewport.y;
        if (set_perspective_viewport(&viewport) < 0) return 0;
    }

    Matrix projection{};
    make_perspective_projection(projection, load_bounds_float(at(ref, 0x8d)), load_bounds_float(at(ref, 0x91)),
        load_bounds_float(at(ref, 0x95)), load_bounds_float(at(ref, 0x99)),
        load<float>(ref, 0x9d), load<float>(ref, 0xa1));
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 3, projection);
    static constexpr Matrix identity{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 0x100, identity);
    const bool flip = load<Byte>(ref, 0x24) != 0;
    const Matrix axes{0, 0, 1, 0, flip ? 1.0f : -1.0f, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1};
    store(ref, 0x28, flip ? Word{3} : Word{2});
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 2, axes);
    Matrix rotation{};
    for (unsigned row = 0; row != 3; ++row)
        std::memcpy(rotation + row * 4, at(ref, 0x3c + row * 12), sizeof(Vec));
    rotation[15] = 1.0f;
    multiply_dxg_transform_1000bd55(dxg_active_renderer_100b5aa0, nullptr, 2, rotation);
    const auto z = round_view_float(-load_bounds_float(at(ref, 0x34)));
    const auto x = round_view_float(-load_bounds_float(at(ref, 0x2c)));
    const auto y = round_view_float(-load_bounds_float(at(ref, 0x30)));
    const Matrix translation{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, x, y, z, 1};
    multiply_dxg_transform_1000bd55(dxg_active_renderer_100b5aa0, nullptr, 2, translation);

    Matrix cached_projection, cached_view, product;
    read_perspective_cache(cached_projection, 3, false);
    read_perspective_cache(cached_view, 2, false);
    auto* matrix = at(ref, 0xb5);
    multiply_perspective_cache(product, cached_view, cached_projection);
    copy_perspective_product(matrix, product);
    constexpr unsigned off_diagonal[][2]{{1, 4}, {2, 8}, {6, 9}, {3, 12}, {7, 13}, {11, 14}};
    for (const auto& pair : off_diagonal) {
        const auto first = load_bounds_float(at(matrix, pair[0] * 4));
        const auto second = load_bounds_float(at(matrix, pair[1] * 4));
        binding_store_float(at(matrix, pair[0] * 4), second);
        binding_store_float(at(matrix, pair[1] * 4), first);
    }
    const auto mode = method<Word>(ref, 0x30);
    set_dxg_cull_mode_1000c278(dxg_active_renderer_100b5aa0, nullptr, mode);
    return 1;
}

void* __fastcall delete_perspective_view_10005fd0(void* ref, void*, Word flags);

#define SLOT(fn) reinterpret_cast<DxgRendererSlot>(fn)
#define PURE SLOT(pure_call_10085c1c)
const DxgRendererSlot view_base_10095310[]{
    SLOT(retain_adapter), SLOT(release_adapter), SLOT(delete_base_adapter),
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    SLOT(default_one_word_10027a10), SLOT(default_false_10005eb0),
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
};
static_assert(sizeof(view_base_10095310) == 0xb0);
#undef PURE

const DxgRendererSlot perspective_secondary_10095260[]{
    SLOT(retain_basic_adapter_10006210), SLOT(release_basic_adapter_10006220), SLOT(delete_perspective_view_10005fd0),
    SLOT(apply_perspective_view_10004470), SLOT(get_perspective_basis_adjusted_10006230), SLOT(get_perspective_matrix_10005f00),
    SLOT(capture_perspective_world_10004a10), SLOT(set_view_origin_adjusted_10006240), SLOT(get_perspective_origin_adjusted_10006250),
    SLOT(get_perspective_zoom_10005f30), SLOT(get_perspective_raw_zoom_10005f40), SLOT(get_perspective_far_10005f50),
    SLOT(get_perspective_cull_10005fc0), SLOT(get_perspective_planes_10005f60), SLOT(set_perspective_planes_adjusted_10006260),
    SLOT(publish_perspective_planes_10004cc0), SLOT(get_perspective_rect_10005f80), SLOT(get_perspective_fov_10005f70),
    SLOT(set_perspective_clip_10004be0), SLOT(default_true_10005ef0), SLOT(get_perspective_flip_10005fb0),
    SLOT(set_perspective_rect_adjusted_10006270), SLOT(intersect_perspective_rect_10004e50), SLOT(set_perspective_depth_10005f90),
    SLOT(save_perspective_state_10004b00), SLOT(restore_perspective_state_10004b70),
    SLOT(set_perspective_range_flag_adjusted_10006280), SLOT(get_perspective_range_flag_adjusted_10006290),
};
static_assert(sizeof(perspective_secondary_10095260) == 0x70);

const DxgRendererSlot perspective_primary_100952d0[]{
    SLOT(retain_basic_adapter_primary_1005da00), SLOT(release_basic_adapter_primary_1005da10),
    SLOT(set_view_origin_10006130), SLOT(set_perspective_angles_10004d50),
    SLOT(set_perspective_quaternion_10004da0), SLOT(set_perspective_flip_10005ec0),
    SLOT(set_perspective_rect_10004e20), SLOT(set_perspective_fov_10005120), SLOT(set_perspective_aspect_100051e0),
    SLOT(set_perspective_range_10005200), SLOT(set_perspective_offsets_10005ed0), SLOT(set_perspective_planes_10005220),
    SLOT(get_perspective_basis_10005f10), SLOT(get_perspective_origin_10005f20),
    SLOT(set_perspective_range_flag_100052a0), SLOT(get_perspective_range_flag_100052b0),
};
static_assert(sizeof(perspective_primary_100952d0) == 0x40);

// 10005FD0 -> 10004450 -> 10007050. Only bit zero requests freeing the owner.
void* __fastcall delete_perspective_view_10005fd0(void* ref, void*, Word flags) {
    auto* owner = at(ref) - 4;
    auto& primary = *reinterpret_cast<Table volatile*>(owner);
    auto& secondary = *reinterpret_cast<Table volatile*>(ref);
    primary = perspective_primary_100952d0;
    secondary = perspective_secondary_10095260;
    delete_base_adapter(ref, nullptr, 0); // 10007050: install the shared base secondary table.
    if ((flags & 1) && owner) ::_memFree(owner);
    return owner;
}

const DxgRendererSlot view_secondary_10095480[]{
    SLOT(retain_basic_adapter_10006210), SLOT(release_basic_adapter_10006220), SLOT(delete_basic_adapter_100061e0),
    SLOT(apply_view_10005bf0), SLOT(get_view_basis_10006190), SLOT(view_zero_10006060),
    SLOT(default_one_word_10027a10), SLOT(set_view_origin_adjusted_10006240), SLOT(get_view_origin_10006180),
    SLOT(get_view_range_100061a0), SLOT(get_view_range_100061a0), SLOT(get_view_far_100061b0),
    SLOT(view_kind_100060f0), SLOT(get_view_planes_100061c0), SLOT(set_view_planes_adjusted_100062a0),
    SLOT(prepare_view_planes_10005e10), SLOT(view_zero_10006060), SLOT(get_view_scale_100061d0),
    SLOT(default_two_words_10033440), SLOT(default_false_10005eb0), SLOT(default_false_10005eb0),
    SLOT(set_view_rect_adjusted_100062b0), SLOT(view_reject_10006100), SLOT(view_accept_10006170),
    SLOT(dxg_empty_exit_callback_10027a00), SLOT(dxg_empty_exit_callback_10027a00),
    SLOT(default_one_word_10027a10), SLOT(default_false_10005eb0),
};
static_assert(sizeof(view_secondary_10095480) == 0x70);

const DxgRendererSlot view_primary_100954f0[]{
    SLOT(retain_basic_adapter_primary_1005da00), SLOT(release_basic_adapter_primary_1005da10),
    SLOT(set_view_origin_10006130), SLOT(default_three_words_1001d570), SLOT(view_ignore_10006150),
    SLOT(set_view_basis_10005e30), SLOT(default_one_word_10027a10), SLOT(set_view_rect_10005e80),
    SLOT(set_view_planes_10005e50), SLOT(view_ignore_10006160),
};
static_assert(sizeof(view_primary_100954f0) == 0x28);

const DxgRendererSlot orthographic_secondary_100953e8[]{
    SLOT(retain_basic_adapter_10006210), SLOT(release_basic_adapter_10006220), SLOT(delete_basic_adapter_100061e0),
    SLOT(apply_orthographic_view_100053d0), SLOT(get_orthographic_basis_10006080), SLOT(view_zero_10006060),
    SLOT(default_one_word_10027a10), SLOT(set_orthographic_origin_adjusted_100062c0), SLOT(get_orthographic_origin_10006070),
    SLOT(get_orthographic_zoom_10006090), SLOT(get_orthographic_raw_zoom_100060a0), SLOT(get_orthographic_far_100060b0),
    SLOT(view_kind_100060f0), SLOT(get_orthographic_planes_100060c0), SLOT(set_orthographic_planes_adjusted_100062d0),
    SLOT(orthographic_ignore_planes_10005950), SLOT(get_orthographic_rect_100060d0), SLOT(get_view_scale_100061d0),
    SLOT(orthographic_ignore_clip_10005940), SLOT(default_false_10005eb0), SLOT(get_orthographic_flip_100060e0),
    SLOT(set_orthographic_rect_adjusted_100062e0), SLOT(view_reject_10006100), SLOT(set_orthographic_depth_range_10006110),
    SLOT(dxg_empty_exit_callback_10027a00), SLOT(dxg_empty_exit_callback_10027a00),
    SLOT(default_one_word_10027a10), SLOT(default_false_10005eb0),
};
static_assert(sizeof(orthographic_secondary_100953e8) == 0x70);

const DxgRendererSlot orthographic_primary_10095458[]{
    SLOT(retain_basic_adapter_primary_1005da00), SLOT(release_basic_adapter_primary_1005da10),
    SLOT(set_orthographic_origin_10006030), SLOT(set_orthographic_angles_10005960),
    SLOT(set_orthographic_quaternion_100059b0), SLOT(set_orthographic_flip_10006050),
    SLOT(set_orthographic_rect_10005a40), SLOT(set_orthographic_planes_10005a70),
    SLOT(set_orthographic_window_10005ac0),
};
static_assert(sizeof(orthographic_primary_10095458) == 0x24); // 1009547C is a float.
#undef SLOT

} // namespace

void __cdecl project_dxg_plain_vertex_surface_1002e770(
    const void* projection, Byte* vertex, Word stride, Int lane, Word count) {
    Vec origin;
    float basis[9];
    transform_surface_origin(origin, dxg_scene_scope_100c58a4, at(projection, 0x28));
    transform_surface_basis(basis, dxg_scene_scope_100c58a4, at(projection, 0x34));

    const auto* renderer = dxg_active_renderer_100b5aa0;
    const auto width = load<Word>(renderer, 0x9dab);
    const auto height = load<Word>(renderer, 0x9daf);
    float scale_x, scale_y, end_x, end_y, reciprocal_x, reciprocal_y;
    binding_store_float(&scale_x, static_cast<long double>(load<Word>(projection, 4)) / width);
    binding_store_float(&scale_y, static_cast<long double>(load<Word>(projection, 8)) / height);
    binding_store_float(&end_x, static_cast<long double>(load<Word>(projection, 0xc) - 1) / width);
    binding_store_float(&end_y, static_cast<long double>(load<Word>(projection, 0x10) - 1) / height);
    binding_store_float(&reciprocal_x, 1.0L / load_bounds_float(at(projection, 0x14)));
    binding_store_float(&reciprocal_y, 1.0L / load_bounds_float(at(projection, 0x18)));

    const auto lane_offset = 0x1cu + 8 * static_cast<Word>(lane);
    for (; count; --count, vertex += stride) {
        Vec delta, position, normal;
        for (unsigned axis = 0; axis < 3; ++axis)
            binding_store_float(delta + axis, load_bounds_float(vertex + axis * 4) - origin[axis]);
        dxg_transform_vector_10060860(position, at(basis), at(delta));
        binding_store_float(vertex + lane_offset,
                            (0.5L - position[1] * static_cast<long double>(reciprocal_x)) * end_x + scale_x);
        binding_store_float(vertex + lane_offset + 4,
                            (0.5L - position[2] * static_cast<long double>(reciprocal_y)) * end_y + scale_y);

        dxg_transform_vector_10060860(normal, at(basis), vertex + 0xc);
        // Native tests the raw signs, including -0 and unordered inputs.
        float threshold_delta;
        binding_store_float(&threshold_delta, static_cast<long double>(normal[0]) - 0.1f);
        const auto mask = (load<Word>(&threshold_delta) >> 31) * 255;
        const auto level = static_cast<Word>(truncate_10085ce4(
            (1.0L - static_cast<long double>(normal[0]) * 10.0L) * mask));
        const auto negative = 0u - (load<Word>(normal) >> 31);
        const auto packed = ((((level | 0xffffff00u) << 8) | level) << 8) | negative | level;
        store(vertex, 0x18, packed);
    }
}

Int __fastcall get_dxg_transform_1000bc40(DxgRenderer* renderer, void*, Word state, float* output) {
    const auto offset = transform_cache_offset(state);
    if (!offset) return -0x7789f794; // 0x8876086C
    std::memcpy(output, at(renderer, offset), sizeof(Matrix));
    return 0;
}

void __fastcall transform_dxg_shape_point_10053a70(void* scope, void*, float* output, const void* input) {
    transform_surface_origin(output, scope, at(input));
}

void __fastcall transform_dxg_shape_basis_10053ac0(void* scope, void*, float* output, const void* input) {
    transform_surface_basis(output, scope, at(input));
}

void __stdcall transpose_dxg_projection_1006296d(float* output, const float* input) {
    transpose_projection(output, input, dxg_math_family());
}

void __cdecl setup_dxg_projected_shape_shader_100296f0() {
    auto* const renderer = dxg_active_renderer_100b5aa0;
    const auto* const context = load<const Byte*>(renderer, 0x96a4);
    auto* const device = context ? load<void*>(context, 0x32) : nullptr;
    if (!device || !dxg_aux_vertex_shader_100b6aec) return;

    store(renderer, 0x35, Word{0});
    Matrix projection, world, view, world_view, world_view_projection;
    get_dxg_transform_1000bc40(renderer, nullptr, 3, projection);
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 0x100, world);
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 2, view);
    dxg_traversal_multiply_matrix_10062724(world_view, world, view);
    dxg_traversal_multiply_matrix_10062724(world_view_projection, world_view, projection);
    const auto set_constants = [device](Word start, const float* values, Word count) {
        using SetConstants = Int (__stdcall*)(void*, Word, const float*, Word);
        reinterpret_cast<SetConstants>(load<Table>(device)[0x13c / 4])(device, start, values, count);
    };
    alignas(16) Matrix transposed;
    transpose_dxg_projection_1006296d(transposed, world_view_projection);
    set_constants(0, transposed, 4);

    float direction[4];
    for (unsigned axis = 0; axis != 3; ++axis) {
        const auto bits = dxg_directional_light_100c56f0[16 + axis];
        binding_store_float(direction + axis, -static_cast<long double>(__builtin_bit_cast(float, bits)));
    }
    direction[3] = 1.0f;
    world[12] = world[13] = world[14] = 0.0f;
    transpose_dxg_projection_1006296d(transposed, world);
    float light[4];
    transform_projection(light, direction, transposed, dxg_math_family());
    set_constants(4, light, 1);

    float surface[4];
    copy_x87_float(surface[0], dxg_surface_rate_100aac98);
    surface[1] = 0.0f;
    surface[2] = 1.0f;
    surface[3] = 0.5f;
    set_constants(0x3c, surface, 1);
    using SetShader = Int (__stdcall*)(void*, Word);
    const auto shader = dxg_aux_vertex_shader_100b6aec;
    reinterpret_cast<SetShader>(load<Table>(device)[0x130 / 4])(device, shader);
}

void __fastcall copy_dxg_descriptor_bounds_10026c40(void* output, void*, const void* coordinates) {
    store(output, bounds_valid, Byte{0});
    constexpr double zero = 0;
    unsigned first_nonzero = 0;
    for (; first_nonzero != 6; ++first_nonzero) {
        const auto endpoint = load_bounds_endpoint(at(coordinates, 8 * first_nonzero));
        if ((compare_bounds(endpoint, zero) & (x87_equal | x87_unordered)) != x87_equal) break;
    }
    if (first_nonzero == 6) return;

    store(output, bounds_valid, Byte{1});
    for (unsigned axis = 0; axis != 3; ++axis) {
        const auto first = load_bounds_endpoint(at(coordinates, 8 * axis));
        binding_store_float(at(output, 4 * axis), first);
        const auto second = load_bounds_endpoint(at(coordinates, 8 * (axis + 3)));
        float rounded_second;
        binding_store_float(&rounded_second, second);
        const auto order = compare_bounds(first, rounded_second);
        const auto second_bits = load<Word>(&rounded_second);
        store(output, 4 * (axis + 3), second_bits);
        // Only the second endpoint is rounded for the comparison.
        if (bounds_greater(order)) {
            binding_store_float(at(output, 4 * (axis + 3)), first);
            store(output, 4 * axis, second_bits);
        }
    }
}

void __fastcall merge_dxg_bounds_10026970(void* output, void*, const void* input) {
    const auto source_valid = load<Byte>(input, bounds_valid);
    if (!load<Byte>(output, bounds_valid)) {
        store(output, bounds_valid, source_valid);
        if (source_valid) std::memcpy(output, input, bounds_valid);
        return;
    }
    if (!source_valid) return;
    for (unsigned offset = 0; offset != bounds_valid; offset += sizeof(float)) {
        const auto current = load<Word>(output, offset);
        const auto candidate = load<Word>(input, offset);
        const auto order = compare_bounds(load_bounds_float(at(input, offset)), current);
        if (offset < 0x0c ? bounds_less(order) : bounds_greater(order))
            store(output, offset, candidate);
    }
}

void __cdecl project_dxg_group_bounds_100298a0(void* output, const void* input) {
    if (!load<Byte>(input, bounds_valid)) {
        store(output, bounds_valid, Byte{0});
        return;
    }

    float direction[4];
    copy_x87_float(direction[0], dxg_directional_light_100c56f0[16]);
    copy_x87_float(direction[1], dxg_directional_light_100c56f0[17]);
    copy_x87_float(direction[2], dxg_directional_light_100c56f0[18]);
    direction[3] = 1.0f;
    Matrix world;
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 0x100, world);
    world[12] = world[13] = world[14] = 0.0f;

    alignas(16) Matrix transposed;
    transpose_dxg_projection_1006296d(transposed, world);
    float transformed[4];
    transform_projection(transformed, direction, transposed, dxg_math_family());

    float displaced[6], delta_z;
    const auto delta_x = static_cast<long double>(dxg_surface_rate_100aac98) * transformed[0];
    binding_store_float(displaced + 3, load_bounds_float(at(input, 0x0c)) + delta_x);
    const auto delta_y = static_cast<long double>(dxg_surface_rate_100aac98) * transformed[1];
    binding_store_float(displaced + 4, load_bounds_float(at(input, 0x10)) + delta_y);
    // X and Y keep their extended products. Z rounds once before both additions.
    binding_store_float(&delta_z, static_cast<long double>(dxg_surface_rate_100aac98) * transformed[2]);
    binding_store_float(displaced + 5, load_bounds_float(at(input, 0x14)) + delta_z);
    binding_store_float(displaced, load_bounds_float(input) + delta_x);
    binding_store_float(displaced + 1, load_bounds_float(at(input, 0x04)) + delta_y);
    binding_store_float(displaced + 2, load_bounds_float(at(input, 0x08)) + delta_z);

    double coordinates[6];
    for (unsigned axis = 0; axis != 3; ++axis) {
        coordinates[axis] = extend_projected_endpoint(input, 4 * axis, displaced[axis], false);
        coordinates[axis + 3] = extend_projected_endpoint(input, 4 * (axis + 3), displaced[axis + 3], true);
    }
    copy_dxg_descriptor_bounds_10026c40(output, nullptr, coordinates);
}

Int __fastcall set_dxg_transform_1000bcba(DxgRenderer* renderer, void*, Word state, const float* matrix) {
    const auto result = device_call<Int>(renderer, 0x94, state, matrix);
    if (result == 0) {
        if (const auto offset = transform_cache_offset(state))
            std::memcpy(at(renderer, offset), matrix, sizeof(Matrix));
    }
    return result;
}

Int __fastcall multiply_dxg_transform_1000bd55(DxgRenderer* renderer, void*, Word state, const float* left) {
    const auto offset = transform_cache_offset(state);
    if (!offset) return device_call<Int>(renderer, 0x9c, state, left);

    Matrix result;
    // The input is on the left. Store each column in row order.
    for (unsigned column = 0; column != 4; ++column) {
        for (unsigned row = 0; row != 16; row += 4) {
            const auto product = [&](unsigned inner) {
                return static_cast<long double>(load<float>(renderer, offset + 4 * (4 * inner + column))) *
                       left[row + inner];
            };
            const auto a = product(0);
            const auto b = product(1);
            const auto ab = a + b;
            const auto abc = ab + product(2);
            result[row + column] = static_cast<float>(abc + product(3));
        }
    }
    return set_dxg_transform_1000bcba(renderer, nullptr, state, result);
}

// 10005B20. RTS allocates the 0x88-byte record, including the untouched bytes at +0x0C..+0x2F.
Word __fastcall create_dxg_resource_view_10005b20(DxgRenderer* renderer, void*, void** output) {
    void* view = renderer;
    if (::_memAlloc(&view, 0x88) == 0 || !view) {
        *output = nullptr;
        return 0;
    }
    store(view, 0, &adapterBaseTable.slots[0]);
    store(view, 8, Word{1});
    store(view, 4, view_base_10095310 + 0);
    store(view, 0x84, Word{0});
    for (unsigned i = 0x78; i <= 0x80; i += 4) store(view, i, Word{0});
    store(view, 0, view_primary_100954f0 + 0);
    store(view, 4, view_secondary_10095480 + 0);
    set_view_origin_10006130(view, nullptr, 0, 0, 0);
    set_view_planes_10005e50(view, nullptr, 0x3e800000, 0x47c35000, 0xc3480000,
        0x43480000, 0xc3480000, 0x43480000);
    dxg_scene_rotation_matrix_100609c0(reinterpret_cast<float*>(at(view, 0x3c)), 0, 0, 0);
    *output = view;
    return 1;
}

// 100052C0. The allocation includes untouched bytes. Do not clear the record.
Word __fastcall create_dxg_orthographic_view_100052c0(DxgRenderer* renderer, void*, void** output) {
    void* view = renderer;
    if (::_memAlloc(&view, 0xd0) == 0 || !view) {
        *output = nullptr;
        return 0;
    }
    auto& primary = *reinterpret_cast<Table volatile*>(at(view));
    auto& secondary = *reinterpret_cast<Table volatile*>(at(view, 4));
    primary = adapterBaseTable.slots;
    store(view, 8, Word{1});
    secondary = view_base_10095310;
    store(view, 0x10, 1.0f);
    store(view, 0x18, Byte{0});
    store(view, 0x19, Byte{0});
    store(view, 0x28, Word{0});
    store(view, 0x1c, Word{0});
    store(view, 0x20, Word{0});
    store(view, 0x24, Word{0});
    store(view, 0x98, Word{0});
    primary = orthographic_primary_10095458;
    secondary = orthographic_secondary_100953e8;
    store(view, 0x9c, 1.0f);
    store(view, 0xa0, 1.0f);
    store(view, 0xa4, 1.0f);
    store(view, 0x58, Word{0});
    store(view, 0x5c, Word{0});
    store(view, 0x60, Word{0});
    set_orthographic_angles_10005960(view, nullptr, 0, 0, 0);
    set_orthographic_rect_10005a40(view, nullptr, 0, 0, 10, 10);
    store(view, 0x2c, Word{0});
    store(view, 0x30, 1.0f);
    set_orthographic_planes_10005a70(view, nullptr, 0x3e800000, 0x47c35000, 0xc3480000,
        0x43480000, 0xc3480000, 0x43480000);
    dxg_scene_rotation_matrix_100609c0(reinterpret_cast<float*>(at(view, 0x68)), 0, 0, 0);
    *output = view;
    return 1;
}

// 10004240. The final flag ends the unaligned 0x1E6-byte RTS allocation.
Word __fastcall create_dxg_perspective_view_10004240(DxgRenderer*, void*, void** output) {
    void* view;
    if (::_memAlloc(&view, 0x1e6) == 0 || !view) {
        *output = nullptr;
        return 0;
    }
    auto& primary = *reinterpret_cast<Table volatile*>(view);
    auto& secondary = *reinterpret_cast<Table volatile*>(at(view, 4));
    primary = adapterBaseTable.slots;
    primary = view_base_10095310 + 0x1c; // 10095380: sixteen pure slots in the same read-only range.
    store(view, 8, Word{1});
    secondary = view_base_10095310;
    store(view, 0x14, Word{0});
    store(view, 0x1c, Word{0});
    store(view, 0x10, Word{0});
    store(view, 0x18, Word{0});
    store(view, 0x28, Byte{0});
    store(view, 0x2c, Word{2});
    store(view, 0x70, Word{0});
    store(view, 0x90, Byte{0});
    store(view, 0xa9, Word{0});
    store(view, 0xad, Word{0});
    store(view, 0xb1, 1.0f);
    static constexpr Matrix identity{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    std::memcpy(at(view, 0xb9), identity, sizeof(identity));
    store(view, 0xf9, Word{0x3fc90fdb});
    store(view, 0xfd, 1.0f);
    store(view, 0x101, 0.25f);
    store(view, 0x105, 10000.0f);
    store(view, 0x1e5, Byte{0});
    primary = perspective_primary_100952d0;
    secondary = perspective_secondary_10095260;
    dxg_scene_rotation_matrix_100609c0(reinterpret_cast<float*>(at(view, 0x40)), 0, 0, 0);
    store(view, 0x74, 1.0f);
    store(view, 0x78, 1.0f);
    store(view, 0x7c, 1.0f);
    set_view_origin_10006130(view, nullptr, 0, 0, 0);
    set_perspective_angles_10004d50(view, nullptr, 0, 0, 0);
    set_perspective_rect_10004e20(view, nullptr, 0, 0, 64, 64);
    store(view, 0x20, Word{0});
    store(view, 0x24, 1.0f);
    rebuild_perspective_planes(view);
    *output = view;
    return 1;
}

void* __cdecl dxg_named_resource_tree_100b6c28();
void __cdecl check_dxg_named_resource_pool_exit_10038140();
struct TextureConfig;
struct DeviceConfig;
extern volatile TextureConfig dxg_texture_config_100b5c14;
extern volatile DeviceConfig dxg_device_config_100b6138;
char* __cdecl copy_bounded_10086000(char*, const volatile char*, Word);
Word __fastcall dxg_texture_scale_1003d450(void*, void*, Word, Int, Int, void*, void*);
Word __cdecl dxg_d3d_texture_format_10008580(Word);

// The packed pixel converter and draw lanes have separate native bodies.
Word __fastcall upload_dxg_named_pixels_100351a0(
    void*, void*, const void*, Int, Int, Int, Int, Int, Int, Word, Int, Byte*, Byte);
void __fastcall draw_dxg_compact_resource_10036070(
    void*, void*, Word, float, float, Word, float, float, Word, Word, Byte, Word, Word);
void __fastcall draw_dxg_split_resource_10036880(
    void*, void*, Word, float, float, Word, float, float, Word, Word, Byte, Word, Word);
void __fastcall draw_dxg_atlas_resource_10037670(
    void*, void*, Word, float, float, Word, float, float, Word, Word, Byte, Word, Word);

namespace {

constexpr unsigned resource_name_size = 0x100;
using ResourceName = char[resource_name_size];

void copy_resource_name(char* out, const char* name) {
    copy_bounded_10086000(out, name, resource_name_size);
}

// 10018F60/100282C0: bounded, case-sensitive lower bound, then the reverse comparison.
void* find_named_resource(void* tree, const char* name) {
    auto* const end = at(tree, 4);
    if (!load<Word>(tree)) return end;
    void* match = nullptr;
    for (auto* node = load<void*>(end, 8); node;) {
        auto* const key = reinterpret_cast<const char*>(at(node, 0x10));
        if (key == name || std::strncmp(key, name, resource_name_size) < 0) {
            node = load<void*>(node, 0x0c);
        } else {
            match = node;
            node = load<void*>(node, 8);
        }
    }
    if (match) {
        auto* const key = reinterpret_cast<const char*>(at(match, 0x10));
        if (key != name && std::strncmp(name, key, resource_name_size) >= 0) return match;
    }
    return end;
}

void rotate_named_node(void* node, unsigned toward) {
    const auto opposite = 0x14 - toward;
    auto* const child = load<void*>(node, toward);
    auto* const moved = load<void*>(child, opposite);
    store(node, toward, moved);
    if (moved) store(moved, 4, node);
    auto* const parent = load<void*>(node, 4);
    store(child, 4, parent);
    store(parent, load<void*>(parent, 8) == node ? 8 : 0x0c, child);
    store(child, opposite, node);
    store(node, 4, child);
}

// 10037E40: the pool accessor guards a CRT exit callback; its node allocator is RTS _memAlloc.
void* insert_named_resource(void* tree, const char* name, void* object) {
    auto* const end = at(tree, 4);
    check_dxg_named_resource_pool_exit_10038140();
    void* node;
    if (::_memAlloc(&node, 0x114) == 0 || !node) return end;
    std::memset(node, 0, 0x10);
    copy_resource_name(reinterpret_cast<char*>(at(node, 0x10)), name);
    store(node, 0x110, object);

    void* parent = end;
    unsigned side = 8;
    for (auto* next = load<void*>(end, 8); next; next = load<void*>(parent, side)) {
        parent = next;
        auto* const key = reinterpret_cast<const char*>(at(parent, 0x10));
        side = name == key || std::strncmp(name, key, resource_name_size) < 0 ? 8 : 0x0c;
    }
    store(node, 4, parent);
    store(parent, side, node);
    store(node, 0, Word{1});
    auto* current = node;
    while ((parent = load<void*>(current, 4)) != end && load<Word>(parent) == 1) {
        auto* grand = load<void*>(parent, 4);
        side = parent == load<void*>(grand, 8) ? 8 : 0x0c;
        const auto opposite = 0x14 - side;
        auto* const uncle = load<void*>(grand, opposite);
        if (uncle && load<Word>(uncle) == 1) {
            store(parent, 0, Word{0});
            store(uncle, 0, Word{0});
            store(grand, 0, Word{1});
            current = grand;
        } else {
            if (current == load<void*>(parent, opposite)) {
                current = parent;
                rotate_named_node(current, opposite);
                parent = load<void*>(current, 4);
                grand = load<void*>(parent, 4);
            }
            store(parent, 0, Word{0});
            store(grand, 0, Word{1});
            rotate_named_node(grand, side);
        }
    }
    store(load<void*>(end, 8), 0, Word{0});
    store(tree, 0, load<Word>(tree) + 1);
    return node;
}

} // namespace

// 10001690 scans for transparent pixels and distinguishes binary from fractional alpha.
void __fastcall scan_dxg_image_alpha_10001690(const void* image, void*, Byte* present, Byte* binary) {
    *present = 0;
    *binary = 0;
    const auto format = load<Word>(image);
    if (format == 11) {
        *present = 1;
        return;
    }
    if (format != 4 && format != 5 && format != 7 && format != 10) return;
    const auto width = load<Int>(image, 4);
    const auto height = load<Int>(image, 8);
    if (width <= 0 || height <= 0) return;
    const auto* pixels = load<const Byte*>(image, 0x10);
    if (format == 10) {
        for (Int y = 0; y < height; y += 4) {
            for (Int x = 0; x < width; x += 4, pixels += 8) {
                if (load<std::uint16_t>(pixels) <= load<std::uint16_t>(pixels, 2)) {
                    *present = *binary = 1;
                    return;
                }
            }
        }
        return;
    }
    const auto pitch = load<Word>(image, 0x0c);
    bool fractional = false;
    for (Int y = 0; y < height; ++y) {
        const auto* row = pixels + static_cast<Int>(pitch * static_cast<Word>(y));
        for (Int x = 0; x < width; ++x) {
            const auto alpha = format == 7 ? row[static_cast<Word>(x) * 4 + 3]
                : format == 4 ? ((row[static_cast<Word>(x) * 2 + 1] & 0x80) ? 255 : 0)
                : 17 * (row[static_cast<Word>(x) * 2 + 1] >> 4);
            if (alpha < 255) {
                *present = 1;
                fractional |= alpha != 0;
            }
        }
    }
    if (*present && !fractional) *binary = 1;
}

namespace {

struct ResourceAlpha { Byte present, binary; };

ResourceAlpha named_resource_alpha(const void* image, Word format) {
    if (format == 4) return {1, 1};
    if (format == 5) return {1, 0};
    ResourceAlpha result;
    scan_dxg_image_alpha_10001690(image, nullptr, &result.present, &result.binary);
    return result;
}

// 10034FF0 reads active-renderer caps before rejecting unsupported source formats.
Word select_named_format(Word source, ResourceAlpha alpha, Word& format) {
    const auto* caps = method<const void*>(dxg_active_renderer_100b5aa0, 0x210);
    if (!caps) return 0;
    if (source == 9) format = load<Word>(caps, 0x14);
    else if (source >= 3 && source <= 7) format = load<Word>(caps, alpha.binary ? 0x0c : alpha.present ? 8 : 4);
    else return 0;
    return 1;
}

// 10017770's table holds ceil(log2(size)) for 0..4096, followed by seven zero bytes.
constexpr auto resource_size_exponents() {
    std::array<Byte, 0x1008> exponents{};
    Byte exponent = 1;
    for (unsigned size = 2; size <= 4096; ++size) {
        if (size > (1u << exponent)) ++exponent;
        exponents[size] = exponent;
    }
    return exponents;
}
constexpr auto resource_size_exponents_100a7dd8 = resource_size_exponents();

Int named_power_of_two(Int size) { return 1 << resource_size_exponents_100a7dd8[size]; }

// 10034F70 checks the rounded dimensions against the limit only before the first probe.
Word probe_named_shape(Int width, Int height, Word format, Int& columns, Int& rows) {
    const auto x = named_power_of_two(width);
    const auto y = named_power_of_two(height);
    const auto* config = reinterpret_cast<const volatile Byte*>(&dxg_texture_config_100b5c14);
    const auto limit = *reinterpret_cast<const volatile Int*>(config + 4);
    if (x > limit || y > limit) return 0;
    Word scale_x, scale_y;
    if (dxg_texture_scale_1003d450(nullptr, nullptr, format, x, y, &scale_y, &scale_x) != 1) return 0;
    rows = static_cast<Int>(static_cast<Word>(y) * scale_y);
    columns = static_cast<Int>(static_cast<Word>(x) * scale_x);
    return 1;
}

template<class R, class... Args>
R texture_method(void* self, unsigned slot, Args... args) {
    using Call = R (__stdcall*)(void*, Args...);
    return reinterpret_cast<Call>(load<Table>(self)[slot / 4])(self, args...);
}

struct ResourceLock { Int pitch; Byte* pixels; };
static_assert(sizeof(ResourceLock) == 8 && offsetof(ResourceLock, pixels) == 4);

// 10035070: probe, create in managed pool, lock level 0 and pass the actual lock pitch.
Word build_named_texture(void* object, const void* image, Int x, Int y, Int width, Int height, Word format,
                         Int& columns, Int& rows, void** texture, Byte border) {
    columns = 0;
    rows = 0;
    *texture = nullptr;
    Int actual_columns, actual_rows;
    const auto pad = border ? 2u : 0u;
    if (probe_named_shape(static_cast<Int>(static_cast<Word>(width) + pad),
                          static_cast<Int>(static_cast<Word>(height) + pad),
                          format, actual_columns, actual_rows) != 1)
        return 0;
    const auto native_format = dxg_d3d_texture_format_10008580(format);
    if (device_call<Int>(dxg_active_renderer_100b5aa0, 0x50, actual_columns, actual_rows, 1u, 0u,
                         native_format, 1u, texture) < 0)
        return 0;
    ResourceLock lock{};
    if (texture_method<Int>(*texture, 0x40, 0u, &lock, static_cast<const void*>(nullptr), 0u) < 0) return 0;
    const auto result = upload_dxg_named_pixels_100351a0(object, nullptr, image, x, y, width, height,
        actual_columns, actual_rows, format, lock.pitch, lock.pixels, border);
    texture_method<Int>(*texture, 0x44, 0u);
    if (result != 1) return 0;
    columns = actual_columns;
    rows = actual_rows;
    return 1;
}

// Raw resource objects have a primary draw interface and a distinct reference subobject at +4.
enum class NamedShape { compact, atlas, split };
extern const DxgRendererSlot named_compact_1009a630[8], named_compact_refs_1009a624[3];
extern const DxgRendererSlot named_atlas_1009a678[8], named_atlas_refs_1009a66c[3];
extern const DxgRendererSlot named_split_1009a6a4[8], named_split_refs_1009a698[3];
extern const DxgRendererSlot named_cache_base_1009a6d0[8], named_cache_base_refs_1009a6c4[3];

void set_resource_tables(void* object, Table primary, Table reference) {
    *reinterpret_cast<Table volatile*>(object) = primary;
    *reinterpret_cast<Table volatile*>(at(object, 4)) = reference;
}

void* alloc_named_resource(unsigned long bytes) {
    void* storage;
    return ::_memAlloc(&storage, bytes) != 0 ? storage : nullptr;
}

void* create_named_storage(NamedShape shape, const char* name, Byte mode, bool unused = false) {
    const auto size = shape == NamedShape::compact ? 0x121ul : shape == NamedShape::atlas ? 0x11cul : 0x119ul;
    auto* const object = alloc_named_resource(size);
    if (!object) return nullptr;
    static const DxgRendererSlot named_abstract_1009a650[7]{
        pure_call_10085c1c, pure_call_10085c1c, pure_call_10085c1c, pure_call_10085c1c,
        pure_call_10085c1c, pure_call_10085c1c, pure_call_10085c1c};
    auto& primary = *reinterpret_cast<Table volatile*>(object);
    if (shape != NamedShape::compact || unused) primary = adapterBaseTable.slots;
    primary = named_abstract_1009a650;
    store(object, 8, Word{1});
    delete_base_adapter(at(object, 4), nullptr, 0); // Shared reference table 10096F50.
    copy_resource_name(reinterpret_cast<char*>(at(object, 0x0c)), name);

    if (shape == NamedShape::compact) {
        store(object, 0x10c, Word{0});
        if (unused) {
            store(object, 0x110, Word{0});
            store(object, 0x114, Word{0});
        } else {
            set_resource_tables(object, named_cache_base_1009a6d0, named_cache_base_refs_1009a6c4);
        }
        store(object, 0x118, Byte{0});
        store(object, 0x119, Word{0});
        store(object, 0x11d, Word{0xffffffff});
        set_resource_tables(object, named_compact_1009a630, named_compact_refs_1009a624);
        if (unused) return object;
    } else {
        if (shape == NamedShape::atlas) {
            store(object, 0x118, Word{0});
            set_resource_tables(object, named_atlas_1009a678, named_atlas_refs_1009a66c);
        } else {
            primary = named_split_1009a6a4;
            store(object, 0x118, mode);
            *reinterpret_cast<Table volatile*>(at(object, 4)) = named_split_refs_1009a698;
        }
        store(object, 0x10c, Word{0});
    }
    store(object, 0x110, Word{0});
    store(object, 0x114, Word{0});
    return object;
}

void destroy_named_cache_base(void* object) {
    auto* const tree = dxg_named_resource_tree_100b6c28();
    const auto count = load<Word>(tree);
    set_resource_tables(object, named_cache_base_1009a6d0, named_cache_base_refs_1009a6c4);
    if (count) {
        auto* const node = find_named_resource(tree, reinterpret_cast<const char*>(at(object, 0x0c)));
        auto* const end = at(tree, 4);
        Word current_count;
        if (node != end && (current_count = load<Word>(tree)) != 0) {
            store(tree, 0, current_count - 1);
            reinterpret_cast<RBNodeBase*>(end)->Remove(reinterpret_cast<RBNodeBase*>(node));
            store(node, 8, Word{0});
            store(node, 0x0c, Word{0});
            store(node, 4, Word{0});
            check_dxg_named_resource_pool_exit_10038140();
            check_dxg_named_resource_pool_exit_10038140();
            ::_memFree(node);
        }
    }
    store(object, 0x10c, Word{0});
    if (object) delete_base_adapter(at(object, 4), nullptr, 0);
}

void release_named_texture(void* texture) {
    if (texture) texture_method<Word>(texture, 8);
}

void free_named_storage(void* storage) {
    if (storage) ::_memFree(storage);
}

constexpr unsigned named_atlas_region_size = 0x1c;
constexpr unsigned named_atlas_region_head = 0x18;
constexpr unsigned named_atlas_tile_size = 0x28;
constexpr unsigned named_atlas_tile_texture = 0x20;
constexpr unsigned named_atlas_tile_next = 0x24;

void free_named_atlas_chain(void* item) {
    if (auto* next = load<void*>(item, named_atlas_tile_next)) free_named_atlas_chain(next);
    ::_memFree(item);
}

template<NamedShape Shape>
void* __fastcall delete_named_resource(void* reference, void*, Word flags) {
    auto* const object = at(reference) - 4;
    if constexpr (Shape == NamedShape::compact) {
        set_resource_tables(object, named_compact_1009a630, named_compact_refs_1009a624);
        release_named_texture(load<void*>(object, 0x114));
        store(object, 0x114, Word{0});
        free_named_storage(load<void*>(object, 0x110));
        store(object, 0x110, Word{0});
    } else if constexpr (Shape == NamedShape::split) {
        set_resource_tables(object, named_split_1009a6a4, named_split_refs_1009a698);
        if (load<void*>(object, 0x114)) {
            for (Int i = 0; i < load<Int>(object, 0x10c); ++i)
                release_named_texture(load<void*>(load<void*>(object, 0x114), static_cast<Word>(i) * 4));
            free_named_storage(load<void*>(object, 0x114));
            store(object, 0x114, Word{0});
        }
        free_named_storage(load<void*>(object, 0x110));
        store(object, 0x110, Word{0});
    } else {
        set_resource_tables(object, named_atlas_1009a678, named_atlas_refs_1009a66c);
        for (Int i = 0; i < load<Int>(object, 0x114); ++i)
            release_named_texture(load<void*>(load<void*>(object, 0x118), static_cast<Word>(i) * 4));
        free_named_storage(load<void*>(object, 0x118));
        store(object, 0x118, Word{0});
        if (auto* regions = load<Byte*>(object, 0x110)) {
            // 10037B90 visits the heads at +0x18 in reverse region order.
            auto* const allocation = regions - 4;
            for (auto count = load<Int>(allocation); count > 0; --count)
                if (auto* item = load<void*>(regions,
                        (static_cast<Word>(count) - 1) * named_atlas_region_size + named_atlas_region_head))
                    free_named_atlas_chain(item);
            free_named_storage(allocation);
        }
        store(object, 0x110, Word{0});
        store(object, 0x114, Word{0});
    }
    destroy_named_cache_base(object);
    if (flags & 1) free_named_storage(object);
    return object;
}

void* __fastcall delete_named_cache_base_10037d30(void* reference, void*, Word flags) {
    auto* const object = at(reference) - 4;
    destroy_named_cache_base(object);
    if (flags & 1) free_named_storage(object);
    return object;
}

Word __fastcall named_region_count_10034f60(void* self) { return load<Word>(self, 0x10c); }
Word __fastcall immutable_named_resource_10037cd0(void*, void*, Int, Int, Int, Int, Int, const Byte*) { return 0; }

template<unsigned Lane> std::int64_t __fastcall named_compact_dimension(void* self, void*, Word region) {
    return truncate_10085ce4(load_bounds_float(at(load<void*>(self, 0x110), region * 0x20 + Lane)));
}
template<unsigned Lane> Word __fastcall named_atlas_dimension(void* self, void*, Word region) {
    return load<Word>(load<void*>(self, 0x110), region * named_atlas_region_size + Lane);
}

void** named_texture_cell(void* object) { return reinterpret_cast<void**>(at(object, 0x114)); }

long double resource_alignment(unsigned axis) {
    const auto* config = reinterpret_cast<const volatile float*>(
        reinterpret_cast<const volatile Byte*>(&dxg_device_config_100b6138) + 0x10 + axis * 4);
    return *config;
}

float reciprocal_resource_extent(Int extent) {
    float reciprocal;
    binding_store_float(&reciprocal, 1.0L / extent);
    return reciprocal;
}

void align_named_region(void* region, unsigned axis, long double bias) {
    auto* const start = at(region, axis * 8);
    binding_store_float(start, load_bounds_float(start) + bias);
    binding_store_float(start + 4, load_bounds_float(start + 4) + bias);
}

// 10035EC0: creation is gated by the texture pointer, not the upload helper's return.
// The compact and split packet populators use the same nonnull-output test.
Word initialize_dxg_unused_resource_10035ec0(void* object, Int width, Int height, Word format) {
    store(object, 0x11d, format);
    store(object, 0x10c, Word{1});
    auto** const texture = named_texture_cell(object);
    Int columns, rows;
    build_named_texture(object, nullptr, 0, 0, width, height, format, columns, rows, texture, 0);
    if (!*texture) return 0;
    auto* const region = alloc_named_resource(load<Word>(object, 0x10c) * 0x20);
    store(object, 0x110, region);
    if (!region) return 0;
    store(region, 0, Word{0});
    store(region, 8, Word{0});
    store(object, 0x118, Byte{1});
    const auto u = reciprocal_resource_extent(columns);
    const auto v = reciprocal_resource_extent(rows);
    binding_store_float(at(region, 4), static_cast<long double>(width) * u);
    binding_store_float(at(region, 0x0c), static_cast<long double>(height) * v);
    align_named_region(region, 0, resource_alignment(0) * u);
    align_named_region(region, 1, resource_alignment(1) * v);
    store(region, 0x10, Word{0});
    store(region, 0x14, Word{0});
    binding_store_float(at(region, 0x18), width);
    binding_store_float(at(region, 0x1c), height);
    return 1;
}

Word __fastcall populate_dxg_compact_resource_10035d20(void* object, void*, const void* packet, Word format) {
    store(object, 0x10c, load<Word>(packet, 0x14));
    const auto* image = load<const void*>(packet, 0x0c);
    store(object, 0x11d, format);
    auto** const texture = named_texture_cell(object);
    Int columns, rows;
    build_named_texture(object, image, 0, 0, load<Int>(image, 4), load<Int>(image, 8),
                        format, columns, rows, texture, 0);
    if (!*texture) return 0;
    auto* region = static_cast<Byte*>(alloc_named_resource(load<Word>(object, 0x10c) * 0x20));
    store(object, 0x110, region);
    if (!region) return 0;

    const auto count = load<Int>(object, 0x10c);
    const auto u = reciprocal_resource_extent(columns);
    const auto v = reciprocal_resource_extent(rows);
    if (count > 0) {
        const auto bias_x = resource_alignment(0) * u;
        const auto bias_y = resource_alignment(1) * v;
        auto* input = load<const Byte*>(packet, 8);
        for (Int i = 0; i < count; ++i, input += 0x0c, region += 0x20) {
            const auto x = load<std::int16_t>(input, 0);
            const auto y = load<std::int16_t>(input, 2);
            const auto w = load<std::int16_t>(input, 4);
            const auto h = load<std::int16_t>(input, 6);
            binding_store_float(region, static_cast<long double>(x) * u);
            binding_store_float(region + 8, static_cast<long double>(y) * v);
            binding_store_float(region + 4, static_cast<long double>(x + w) * u);
            binding_store_float(region + 0x0c, static_cast<long double>(y + h) * v);
            align_named_region(region, 0, bias_x);
            align_named_region(region, 1, bias_y);
            binding_store_float(region + 0x10, load<std::int16_t>(input, 8));
            binding_store_float(region + 0x14, load<std::int16_t>(input, 0x0a));
            binding_store_float(region + 0x18, w);
            binding_store_float(region + 0x1c, h);
        }
    }
    return 1;
}

Word __fastcall populate_dxg_split_resource_10036640(void* object, void*, const void* packet, Word format) {
    const auto count = load<Word>(packet, 0x14);
    const auto* image = load<const void*>(packet, 0x0c);
    store(object, 0x10c, count);
    auto** textures = static_cast<void**>(alloc_named_resource(count * 4));
    store(object, 0x114, textures);
    if (!textures) return 0;
    std::memset(textures, 0, load<Word>(object, 0x10c) * 4);
    auto* regions = alloc_named_resource(load<Word>(object, 0x10c) * 0x20);
    store(object, 0x110, regions);
    if (!regions) {
        ::_memFree(load<void*>(object, 0x114));
        return 0;
    }
    for (Int i = 0; i < load<Int>(object, 0x10c); ++i) {
        const auto index = static_cast<Word>(i);
        const auto* input = at(load<const void*>(packet, 8), index * 0x0c);
        const auto x = load<std::int16_t>(input);
        const auto y = load<std::int16_t>(input, 2);
        const auto w = load<std::int16_t>(input, 4);
        const auto h = load<std::int16_t>(input, 6);
        Int columns, rows;
        textures = load<void**>(object, 0x114);
        build_named_texture(object, image, x, y, w, h, format, columns, rows, textures + i, load<Byte>(object, 0x118));
        if (!load<void**>(object, 0x114)[i]) return 0;

        const auto pad = load<Byte>(object, 0x118) ? 2 : 0;
        auto* const region = at(load<void*>(object, 0x110), index * 0x20);
        store(region, 0, Word{0});
        store(region, 8, Word{0});
        const auto u = reciprocal_resource_extent(columns);
        const auto v = reciprocal_resource_extent(rows);
        binding_store_float(at(region, 4), static_cast<long double>(w + pad) * u);
        binding_store_float(at(region, 0x0c), static_cast<long double>(h + pad) * v);
        align_named_region(region, 0, resource_alignment(0) * u);
        align_named_region(region, 1, resource_alignment(1) * v);
        const auto bias = static_cast<long double>(pad) * 0.5L;
        binding_store_float(at(region, 0x10), load<std::int16_t>(input, 8) + bias);
        binding_store_float(at(region, 0x14), load<std::int16_t>(input, 0x0a) + bias);
        binding_store_float(at(region, 0x18), w + pad);
        binding_store_float(at(region, 0x1c), h + pad);
    }
    return 1;
}

constexpr unsigned named_atlas_capacity = 0x80;
struct NamedAtlasBox { Int origin[2], extent[2]; };
static_assert(sizeof(NamedAtlasBox) == 0x10);

Int atlas_add(Int a, Int b) { return static_cast<Int>(static_cast<Word>(a) + static_cast<Word>(b)); }
Int atlas_subtract(Int a, Int b) { return static_cast<Int>(static_cast<Word>(a) - static_cast<Word>(b)); }

Byte* allocate_atlas_tile() {
    auto* const tile = static_cast<Byte*>(alloc_named_resource(named_atlas_tile_size));
    if (tile) std::memset(tile, 0, named_atlas_tile_size);
    return tile;
}

// 10037210: a texture is accepted by its output pointer, even when upload fails.
Word build_named_atlas_page(void* object, const void* image, const NamedAtlasBox& page, Word format) {
    Int columns = 0, rows = 0;
    if (probe_named_shape(page.extent[0], page.extent[1], format, columns, rows) != 1) return 0;
    void* texture;
    build_named_texture(object, image, page.origin[0], page.origin[1], page.extent[0], page.extent[1],
                        format, columns, rows, &texture, 0);
    if (!texture) return 0;
    const auto texture_count = load<Int>(object, 0x114);
    // The native guard returns before taking ownership of the newly created texture.
    if (texture_count >= static_cast<Int>(named_atlas_capacity)) return 0;
    load<void**>(object, 0x118)[texture_count] = texture;
    store(object, 0x114, atlas_add(texture_count, 1));

    const auto count = load<Int>(object, 0x10c);
    auto* const regions = load<Byte*>(object, 0x110);
    const auto right = atlas_add(page.origin[0], page.extent[0]);
    const auto bottom = atlas_add(page.origin[1], page.extent[1]);
    for (Int i = 0; i < count; ++i) {
        const auto head = i * named_atlas_region_size + named_atlas_region_head;
        for (auto* tile = load<Byte*>(regions, head); tile; tile = load<Byte*>(tile, named_atlas_tile_next)) {
            const auto x = load<Int>(tile, 0);
            if (x < page.origin[0]) continue;
            const auto y = load<Int>(tile, 4);
            if (y < page.origin[1]) continue;
            const auto x_end = atlas_add(x, load<Int>(tile, 8));
            if (x_end > right) continue;
            const auto y_end = atlas_add(y, load<Int>(tile, 0x0c));
            if (y_end > bottom) continue;

            store(tile, named_atlas_tile_texture, texture);
            const auto u = 1.0L / columns;
            const auto v = 1.0L / rows;
            const auto u_bias = resource_alignment(0) * u;
            binding_store_float(tile + 0x10, atlas_subtract(x, page.origin[0]) * u + u_bias);
            binding_store_float(tile + 0x14, atlas_subtract(x_end, page.origin[0]) * u + u_bias);
            const auto v_bias = resource_alignment(1) * v;
            binding_store_float(tile + 0x18, atlas_subtract(y, page.origin[1]) * v + v_bias);
            binding_store_float(tile + 0x1c, atlas_subtract(y_end, page.origin[1]) * v + v_bias);
        }
    }
    return 1;
}

// 10037410: success requires a texture on every stored tile, not just every page.
Word validate_named_atlas(void* object) {
    auto* const regions = load<const Byte*>(object, 0x110);
    const auto count = load<Int>(object, 0x10c);
    for (Int i = 0; i < count; ++i)
        for (auto* tile = load<const Byte*>(regions, i * named_atlas_region_size + named_atlas_region_head);
             tile; tile = load<const Byte*>(tile, named_atlas_tile_next))
            if (!load<void*>(tile, named_atlas_tile_texture)) return 0;
    return 1;
}

// 10037450 (X) and 10037560 (Y): insert the far half after its unassigned near half.
template<unsigned Axis>
Word split_named_atlas_tiles(void* object, Int cut) {
    constexpr auto origin = Axis * sizeof(Int);
    constexpr auto other_origin = (1 - Axis) * sizeof(Int);
    constexpr auto extent = 8 + origin;
    constexpr auto other_extent = 8 + other_origin;
    for (Int i = 0; i < load<Int>(object, 0x10c); ++i) {
        auto* const regions = load<Byte*>(object, 0x110);
        const auto head = i * named_atlas_region_size + named_atlas_region_head;
        for (auto* tile = load<Byte*>(regions, head); tile; tile = load<Byte*>(tile, named_atlas_tile_next)) {
            if (load<void*>(tile, named_atlas_tile_texture)) continue;
            const auto start = load<Int>(tile, origin);
            if (start >= cut || atlas_add(start, load<Int>(tile, extent)) <= cut) continue;

            auto* const far_tile = allocate_atlas_tile();
            if (!far_tile) return 0;
            const auto size = load<Int>(tile, extent);
            const auto far_size = atlas_add(atlas_subtract(load<Int>(tile, origin), cut), size);
            store(far_tile, origin, cut);
            store(far_tile, other_origin, load<Int>(tile, other_origin));
            store(far_tile, extent, far_size);
            store(far_tile, other_extent, load<Int>(tile, other_extent));
            store(tile, extent, atlas_subtract(size, far_size));
            store(far_tile, named_atlas_tile_next, load<Byte*>(tile, named_atlas_tile_next));
            store(tile, named_atlas_tile_next, far_tile);
            tile = far_tile;
        }
    }
    return 1;
}

} // namespace

// 10036E00: try the full image, then bisect rejected pages on the longer axis.
Word __fastcall populate_dxg_named_atlas_10036e00(void* object, void*, const void* packet, Word format) {
    const auto* const image = load<const void*>(packet, 0x0c);
    const auto count = load<Int>(packet, 0x14);
    store(object, 0x10c, count);
    auto* const allocation = static_cast<Byte*>(alloc_named_resource(
        4 + static_cast<Word>(count) * named_atlas_region_size));
    auto* regions = allocation ? allocation + 4 : nullptr;
    if (allocation) {
        store(allocation, 0, count);
        for (Int i = 0; i < count; ++i) {
            auto* const region = regions + i * named_atlas_region_size;
            store(region, 0, Word{0});
            store(region, 4, Word{0});
            store(region, 8, Word{0});
            store(region, 0x0c, Word{0});
            store(region, named_atlas_region_head, static_cast<Byte*>(nullptr));
        }
    }
    store(object, 0x110, regions);
    auto** const scratch = static_cast<void**>(alloc_named_resource(named_atlas_capacity * sizeof(void*)));
    store(object, 0x118, scratch);
    if (!load<void*>(object, 0x110) || !scratch) return 0;

    for (Int i = 0; i < load<Int>(object, 0x10c); ++i) {
        const auto* const input = at(load<const void*>(packet, 8), i * 0x0cu);
        const auto offset = i * named_atlas_region_size;
        auto* const region = at(load<void*>(object, 0x110), offset);
        const NamedAtlasBox box{{load<std::int16_t>(input, 0), load<std::int16_t>(input, 2)},
                                {load<std::int16_t>(input, 4), load<std::int16_t>(input, 6)}};
        binding_store_float(region, load<std::int16_t>(input, 8));
        binding_store_float(region + 4, load<std::int16_t>(input, 0x0a));
        binding_store_float(region + 8, box.origin[0]);
        binding_store_float(region + 0x0c, box.origin[1]);
        store(region, 0x10, box.extent[0]);
        store(region, 0x14, box.extent[1]);
        auto* const tile = allocate_atlas_tile();
        store(load<void*>(object, 0x110), offset + named_atlas_region_head, tile);
        if (!tile) return 0;
        store(tile, 0, box);
    }

    NamedAtlasBox pending[named_atlas_capacity];
    pending[0] = {{0, 0}, {load<Int>(image, 4), load<Int>(image, 8)}};
    unsigned queued = 1;
    while (queued) {
        auto& page = pending[--queued];
        if (build_named_atlas_page(object, image, page, format) == 1) continue;
        if (page.extent[0] < 2 && page.extent[1] < 2) return 0;

        const unsigned axis = page.extent[1] > page.extent[0];
        const auto exponent = resource_size_exponents_100a7dd8[page.extent[axis]];
        const auto step = static_cast<Int>(Word{1} << ((exponent - 1u) & 31));
        const auto cut = atlas_add(page.origin[axis], step);
        const auto split = axis ? split_named_atlas_tiles<1>(object, cut)
                                : split_named_atlas_tiles<0>(object, cut);
        if (split != 1 || queued + 2 > named_atlas_capacity) return 0;
        auto& far_page = pending[queued + 1];
        far_page = page;
        far_page.origin[axis] = cut;
        far_page.extent[axis] = atlas_subtract(page.extent[axis], step);
        page.extent[axis] = step;
        queued += 2;
    }

    // Transfer the references to a tight table. A failed allocation leaves the scratch table owned.
    const auto texture_bytes = load<Word>(object, 0x114) * sizeof(void*);
    auto* const textures = alloc_named_resource(texture_bytes);
    if (!textures) return 0;
    auto* const previous = load<void*>(object, 0x118);
    std::memcpy(textures, previous, load<Word>(object, 0x114) * sizeof(void*));
    free_named_storage(previous);
    store(object, 0x118, textures);
    return validate_named_atlas(object);
}

namespace {

template<unsigned Format> Word pack_resource_pixel(const Byte* pixel) {
    const auto value = load<Word>(pixel);
    if constexpr (Format == 0)
        return ((value >> 8) & 0xf800) | ((value >> 5) & 0x07e0) | ((value >> 3) & 0x1f);
    if constexpr (Format == 1 || Format == 3) {
        const auto rgb = ((value >> 9) & 0x7c00) | ((value >> 6) & 0x03e0) | ((value >> 3) & 0x1f);
        return Format == 1 ? rgb : rgb | ((value >> 16) & 0x8000);
    }
    if constexpr (Format == 2 || Format == 4) {
        const auto rgb = ((value >> 12) & 0x0f00) | ((value >> 8) & 0x00f0) | ((value >> 4) & 0x0f);
        return Format == 2 ? rgb : rgb | ((value >> 16) & 0xf000);
    }
    if constexpr (Format == 5) return value & 0x00ffffff;
    if constexpr (Format == 9) return (value >> 16) & 0xffff;
    return value;
}

using ResourcePack = Word (*)(const Byte*);
template<class Pixel>
void refill_resource_rows(ResourceLock lock, Int x, Int y, Int width, Int height, Int pitch,
                          const Byte* source, ResourcePack pack) {
    auto* destination = lock.pixels + static_cast<Int>(static_cast<Word>(y) * lock.pitch +
                                                      static_cast<Word>(x) * sizeof(Pixel));
    for (Int row = 0; row < height; ++row, source += pitch, destination += lock.pitch) {
        auto* out = destination;
        const auto* in = source;
        for (Int col = 0; col < width; ++col, out += sizeof(Pixel), in += 4)
            store(out, 0, static_cast<Pixel>(pack(in)));
    }
}

// 10035FE0/10035AB0: the source is packed BGRA, regardless of the locked texture's actual pitch.
Word __fastcall refill_dxg_compact_resource_10035fe0(
    void* object, void*, Int x, Int y, Int width, Int height, Int pitch, const Byte* source) {
    if (!load<Byte>(object, 0x118)) return 0;
    ResourceLock lock{};
    if (texture_method<Int>(*named_texture_cell(object), 0x40, 0u, &lock, static_cast<const void*>(nullptr), 0u) < 0)
        return 0;
    static constexpr struct { unsigned bytes; ResourcePack pack; } formats[]{
        {2, pack_resource_pixel<0>}, {2, pack_resource_pixel<1>}, {2, pack_resource_pixel<2>},
        {2, pack_resource_pixel<3>}, {2, pack_resource_pixel<4>}, {4, pack_resource_pixel<5>},
        {4, pack_resource_pixel<5>}, {4, pack_resource_pixel<7>}, {1, nullptr}, {2, pack_resource_pixel<9>},
        {1, nullptr}, {0, nullptr}, {1, nullptr}, {2, nullptr}, {2, nullptr},
        {4, nullptr}, {4, nullptr}, {4, nullptr}, {4, nullptr},
    };
    const auto& format = formats[load<Word>(object, 0x11d)];
    if (format.bytes == 2)
        refill_resource_rows<std::uint16_t>(lock, x, y, width, height, pitch, source, format.pack);
    else if (format.bytes == 4)
        refill_resource_rows<Word>(lock, x, y, width, height, pitch, source, format.pack);
    texture_method<Int>(*named_texture_cell(object), 0x44, 0u);
    return 1;
}

#define RESOURCE_SLOT(fn) reinterpret_cast<DxgRendererSlot>(fn)
#define RESOURCE_PURE RESOURCE_SLOT(pure_call_10085c1c)
#define RESOURCE_REF_SLOTS RESOURCE_SLOT(retain_basic_adapter_10006210), RESOURCE_SLOT(release_basic_adapter_10006220)
#define RESOURCE_PRIMARY_SLOTS RESOURCE_SLOT(retain_basic_adapter_primary_1005da00), RESOURCE_SLOT(release_basic_adapter_primary_1005da10)
const DxgRendererSlot named_compact_refs_1009a624[]{
    RESOURCE_REF_SLOTS, RESOURCE_SLOT(delete_named_resource<NamedShape::compact>)};
const DxgRendererSlot named_compact_1009a630[]{
    RESOURCE_PRIMARY_SLOTS, RESOURCE_SLOT(draw_dxg_compact_resource_10036070),
    RESOURCE_SLOT(named_compact_dimension<0x18>), RESOURCE_SLOT(named_compact_dimension<0x1c>),
    RESOURCE_SLOT(named_region_count_10034f60), RESOURCE_SLOT(refill_dxg_compact_resource_10035fe0),
    RESOURCE_SLOT(populate_dxg_compact_resource_10035d20)};
const DxgRendererSlot named_atlas_refs_1009a66c[]{
    RESOURCE_REF_SLOTS, RESOURCE_SLOT(delete_named_resource<NamedShape::atlas>)};
const DxgRendererSlot named_atlas_1009a678[]{
    RESOURCE_PRIMARY_SLOTS, RESOURCE_SLOT(draw_dxg_atlas_resource_10037670),
    RESOURCE_SLOT(named_atlas_dimension<0x10>), RESOURCE_SLOT(named_atlas_dimension<0x14>),
    RESOURCE_SLOT(named_region_count_10034f60), RESOURCE_SLOT(immutable_named_resource_10037cd0),
    RESOURCE_SLOT(populate_dxg_named_atlas_10036e00)};
const DxgRendererSlot named_split_refs_1009a698[]{
    RESOURCE_REF_SLOTS, RESOURCE_SLOT(delete_named_resource<NamedShape::split>)};
const DxgRendererSlot named_split_1009a6a4[]{
    RESOURCE_PRIMARY_SLOTS, RESOURCE_SLOT(draw_dxg_split_resource_10036880),
    RESOURCE_SLOT(named_compact_dimension<0x18>), RESOURCE_SLOT(named_compact_dimension<0x1c>),
    RESOURCE_SLOT(named_region_count_10034f60), RESOURCE_SLOT(immutable_named_resource_10037cd0),
    RESOURCE_SLOT(populate_dxg_split_resource_10036640)};
const DxgRendererSlot named_cache_base_refs_1009a6c4[]{
    RESOURCE_REF_SLOTS, RESOURCE_SLOT(delete_named_cache_base_10037d30)};
const DxgRendererSlot named_cache_base_1009a6d0[]{
    RESOURCE_PRIMARY_SLOTS, RESOURCE_PURE, RESOURCE_PURE, RESOURCE_PURE,
    RESOURCE_SLOT(named_region_count_10034f60), RESOURCE_SLOT(immutable_named_resource_10037cd0), RESOURCE_PURE};
#undef RESOURCE_PRIMARY_SLOTS
#undef RESOURCE_REF_SLOTS
#undef RESOURCE_PURE
#undef RESOURCE_SLOT

// 10034B80: only acquire may select the compact class on a cache miss.
void* acquire_named_resource(const void* packet, Byte mode) {
    ResourceName name;
    copy_resource_name(name, load<const char*>(packet, 0x10));
    auto* const tree = dxg_named_resource_tree_100b6c28();
    auto* const end = at(tree, 4);
    if (auto* node = find_named_resource(tree, name); node != end) {
        auto* const object = load<void*>(node, 0x110);
        method<void>(object, 0);
        return object;
    }

    const auto* image = load<const void*>(packet, 0x0c);
    const auto count = load<Int>(packet, 0x14);
    const auto source = load<Word>(image);
    Word format = 0xffffffff;
    if (select_named_format(source, named_resource_alpha(image, source), format) != 1) return nullptr;

    Int cols, rows;
    auto shape = NamedShape::split;
    if (!mode && probe_named_shape(load<Int>(image, 4), load<Int>(image, 8), format, cols, rows) == 1) {
        const auto area = static_cast<Int>(static_cast<Word>(cols) * static_cast<Word>(rows));
        const auto source_area = static_cast<Int>(load<Word>(image, 4) * load<Word>(image, 8));
        if ((area >> 1) < source_area || area <= 0x100) shape = NamedShape::compact;
    }
    if (shape == NamedShape::split) {
        const auto pad = mode ? 2 : 0;
        for (Int i = 0; i < count; ++i) {
            const auto* region = at(load<const void*>(packet, 8), static_cast<Word>(i) * 0x0c);
            const auto w = load<std::int16_t>(region, 4) + pad;
            const auto h = load<std::int16_t>(region, 6) + pad;
            if (probe_named_shape(w, h, format, cols, rows) != 1) {
                shape = NamedShape::atlas;
                break;
            }
        }
    }
    auto* const object = create_named_storage(shape, name, mode);
    if (!object) return nullptr;
    if (method<Word>(object, 0x1c, packet, format) == 1 && insert_named_resource(tree, name, object) != end)
        return object;
    method<Byte>(object, 4);
    return nullptr;
}

Word publish_named_resource(DxgRenderer* renderer, void** output, const void* packet, Byte mode) {
    *output = acquire_named_resource(packet, mode);
    reset_dxg_renderer_states_10009a30(renderer);
    return *output != nullptr;
}

} // namespace

// 100349D0 -> 100349F0. Unlike the named factories, this object is not inserted in the cache.
Word __fastcall create_dxg_unused_resource_interface_100349d0(
    DxgRenderer*, void*, Word width, Word height, void** output, Byte flag) {
    *output = nullptr;
    Word format = 0xffffffff;
    if (select_named_format(flag ? 7 : 6, {flag, 0}, format) != 1) return 0;
    Int cols, rows;
    if (probe_named_shape(static_cast<Int>(width), static_cast<Int>(height), format, cols, rows) != 1) return 0;
    auto* const object = create_named_storage(NamedShape::compact, "**unused**", 0, true);
    if (!object) return 0;
    if (initialize_dxg_unused_resource_10035ec0(object, static_cast<Int>(width), static_cast<Int>(height), format) != 1) {
        method<Byte>(object, 4);
        return 0;
    }
    *output = object;
    return 1;
}

// 100349A0 and 10034B50 publish the helper result before resetting the receiver's state.
Word __fastcall acquire_dxg_resource_interface_100349a0(DxgRenderer* renderer, void*, void** output, const void* packet) {
    return publish_named_resource(renderer, output, packet, 0);
}

Word __fastcall load_dxg_named_resource_10034b50(DxgRenderer* renderer, void*, void** output, const void* packet) {
    return publish_named_resource(renderer, output, packet, 1);
}

extern void* volatile dxg_context_device_observers_100b6be8;
extern const void* const dxg_compiled_root_table_10097670[2];
extern Byte* dxg_device_cache_head_100c56ac;
extern Byte* dxg_device_cache_head_100c4e88;
extern Byte* dxg_device_cache_head_100c4ea0;
extern Word dxg_device_cache_count_100c56b0;
extern Word dxg_batch_start_index_100c3258;
extern Word dxg_batch_index_count_100c56a8;
extern Word dxg_batch_vertex_count_100c3270;
extern Word dxg_batch_base_vertex_100c4e98;
extern Byte dxg_batch_vertex_locked_100c326c;
extern Byte dxg_batch_index_locked_100c4e94;
void __fastcall retain_node_archive_1004a690(Byte*);
Byte __fastcall release_node_archive_1004a6a0(Byte*);
Byte __cdecl release_node_100073d0(void*);
void* __cdecl acquire_dxg_resource_reader_10007060(void*, Word, Word);
void* __cdecl acquire_dxg_alternate_reader_10007180(void*, Word);
std::uint16_t* __cdecl copy_dxg_primitive_indices_10031c60(Word, const void*);
void __cdecl get_dxg_primitive_index_range_10031fb0(const std::uint16_t*, Int, volatile Word*, volatile Word*);
Byte __cdecl create_dxg_batch_index_buffer_10053850(Byte*);

namespace {

using TriangleTable = const void* const*;

struct TriangleObserver {
    TriangleTable volatile methods;
    void* next;
    void* previous;
};

struct TriangleIndexCapture {
    std::int16_t first;
    std::int16_t count;
    Byte* row;
};

struct CompiledTriangle {
    TriangleTable volatile methods;
    Word references;
    TriangleTable volatile archive;
    Word flags;
    Word bounds[6];
    Byte bounds_valid;
    TriangleObserver observer;
    void* child;
    Int count;
    std::uint16_t* indices;
    TriangleIndexCapture capture;
    Word first_index;
    Word index_range;
};
static_assert(sizeof(CompiledTriangle) == 0x54 && offsetof(CompiledTriangle, bounds_valid) == 0x28 &&
              offsetof(CompiledTriangle, observer) == 0x2c && offsetof(CompiledTriangle, child) == 0x38 &&
              offsetof(CompiledTriangle, capture) == 0x44 && offsetof(CompiledTriangle, first_index) == 0x4c);

template<class... Args>
Int triangle_buffer_call(void* buffer, unsigned slot, Args... args) {
    using Call = Int (__stdcall*)(void*, Args...);
    return reinterpret_cast<Call>(load<Table>(buffer)[slot / 4])(buffer, args...);
}

// 10032010 selects the static index cache, not the dynamic index cursor.
Int __cdecl upload_triangle_indices_10032010(TriangleIndexCapture& capture, const std::uint16_t* indices, Int count) {
    auto* row = dxg_device_cache_head_100c4ea0;
    constexpr Int index_capacity = 0x8000, reserved_indices = 0x1800;
    if (load<void*>(row) && load<Int>(row, 4) >= index_capacity - reserved_indices) {
        row += 8;
        dxg_device_cache_head_100c4ea0 = row;
        if (!load<void*>(row)) {
            ++dxg_device_cache_count_100c56b0;
            create_dxg_batch_index_buffer_10053850(row);
        }
    } else if (!load<void*>(row)) {
        create_dxg_batch_index_buffer_10053850(row);
    }

    row = dxg_device_cache_head_100c4ea0;
    dxg_batch_index_count_100c56a8 = 0;
    dxg_batch_start_index_100c3258 = load<Word>(row, 4);
    const auto bytes = static_cast<Word>(count) * 2u;
    auto* buffer = load<void*>(row);
    std::uint16_t* destination;
    if (triangle_buffer_call(buffer, 0x2c, dxg_batch_start_index_100c3258 * 2u, bytes, &destination, 0u) < 0)
        return 0;
    if (indices) {
        if (bytes) std::memcpy(destination, indices, bytes);
    } else {
        for (Int i = 0; i < count; ++i) destination[i] = static_cast<std::uint16_t>(i);
    }
    row = dxg_device_cache_head_100c4ea0;
    if (triangle_buffer_call(load<void*>(row), 0x30) < 0) return 0;
    row = dxg_device_cache_head_100c4ea0;
    store(row, 4, load<Word>(row, 4) + static_cast<Word>(count));
    dxg_batch_index_count_100c56a8 += static_cast<Word>(count);
    capture.first = static_cast<std::int16_t>(dxg_batch_start_index_100c3258);
    capture.count = static_cast<std::int16_t>(dxg_batch_index_count_100c56a8);
    capture.row = dxg_device_cache_head_100c4ea0;
    return 1;
}

enum class TriangleTopology : Word { list = 4, strip = 5, fan = 6 };

// 100534C0. The two unlocks clear their flags only on success.
Byte draw_triangle_indices_100534c0(TriangleTopology topology, const TriangleIndexCapture& capture) {
    const Int count = capture.count;
    const auto primitives = topology == TriangleTopology::list ? count / 3 : count - 2;
    if (dxg_batch_vertex_locked_100c326c) {
        if (triangle_buffer_call(load<void*>(dxg_device_cache_head_100c56ac, 8), 0x30) < 0) return 0;
        dxg_batch_vertex_locked_100c326c = 0;
    }
    if (dxg_batch_index_locked_100c4e94) {
        if (triangle_buffer_call(load<void*>(dxg_device_cache_head_100c4e88), 0x30) < 0) return 0;
        dxg_batch_index_locked_100c4e94 = 0;
    }
    if (device_call<Int>(dxg_active_renderer_100b5aa0, 0x154, load<void*>(capture.row),
                         dxg_batch_base_vertex_100c4e98) < 0)
        return 0;
    return device_call<Int>(dxg_active_renderer_100b5aa0, 0x11c, static_cast<Word>(topology), 0u,
                            dxg_batch_vertex_count_100c3270, static_cast<Int>(capture.first), primitives) >= 0;
}

template<TriangleTopology Topology>
void __fastcall draw_triangle_10032260(CompiledTriangle* triangle) {
    draw_triangle_indices_100534c0(Topology, triangle->capture);
    if (triangle->child) method<void>(triangle->child, 0x48);
}

// 10032C30/10032C50/10032C70: call the observer's loss slot before re-upload.
template<TriangleTopology Topology>
Int __fastcall restore_triangle_indices_10032c30(TriangleObserver* observer) {
    method<void>(observer, 0);
    auto* triangle = reinterpret_cast<CompiledTriangle*>(at(observer) - offsetof(CompiledTriangle, observer));
    return upload_triangle_indices_10032010(triangle->capture, triangle->indices, triangle->count);
}

template<TriangleTopology Topology>
const char* __fastcall triangle_name_10033610(void*) {
    if constexpr (Topology == TriangleTopology::list) return "CompiledTriList";
    if constexpr (Topology == TriangleTopology::strip) return "CompiledTriStrip";
    return "CompiledTriFan";
}

// 10019F80/10019F90/10019FA0 return the incoming root unchanged.
template<TriangleTopology Topology>
void* __fastcall finish_triangle_10019f80(void* root) { return root; }

// One loss slot for each topology. Its primary and shadow tables share the slot.
template<TriangleTopology Topology>
void __fastcall lose_triangle_indices_10032c00(TriangleObserver*) {}

#define TRIANGLE_SLOT(fn) reinterpret_cast<const void*>(fn)
const void* const triangle_observer_base_10097948[]{
    TRIANGLE_SLOT(pure_call_10085c1c), TRIANGLE_SLOT(pure_call_10085c1c),
};
template<TriangleTopology Topology>
const void* const triangle_archive_1009a2f4[]{
    TRIANGLE_SLOT(retain_node_archive_1004a690), TRIANGLE_SLOT(release_node_archive_1004a6a0), nullptr,
};

template<TriangleTopology Topology>
extern const void* const triangle_observer_1009a2ec[2];
template<TriangleTopology Topology>
extern const void* const triangle_root_1009a300[19];

// 10032570 / 10032870 / 10032B70 restore the primary tables before releasing the child.
template<TriangleTopology Topology>
CompiledTriangle* __fastcall delete_triangle_10033620(CompiledTriangle* triangle, void*, Word flags) {
    auto* const child = triangle->child;
    auto& observer = triangle->observer;
    triangle->methods = triangle_root_1009a300<Topology>;
    triangle->archive = triangle_archive_1009a2f4<Topology>;
    observer.methods = triangle_observer_1009a2ec<Topology>;
    if (child) release_node_100073d0(child);
    auto* const indices = triangle->indices;
    triangle->child = nullptr;
    if (indices) ::_memFree(indices);
    triangle->indices = nullptr;
    triangle->count = 0;

    auto* const next = observer.next;
    observer.methods = triangle_observer_base_10097948;
    if (next) store(next, 8, observer.previous);
    auto* const previous = observer.previous;
    observer.next = nullptr;
    observer.previous = nullptr;
    triangle->methods = dxg_compiled_root_table_10097670;
    if (previous) store(previous, 4, next);
    else dxg_context_device_observers_100b6be8 = next;
    if (flags & 1u) ::_memFree(triangle);
    return triangle;
}

template<TriangleTopology Topology>
const void* const triangle_observer_1009a2ec[2]{
    TRIANGLE_SLOT(lose_triangle_indices_10032c00<Topology>), TRIANGLE_SLOT(restore_triangle_indices_10032c30<Topology>),
};
template<TriangleTopology Topology>
const void* const triangle_root_1009a300[19]{
    TRIANGLE_SLOT(triangle_name_10033610<Topology>), TRIANGLE_SLOT(delete_triangle_10033620<Topology>),
    TRIANGLE_SLOT(finish_triangle_10019f80<Topology>), TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00),
    TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00), TRIANGLE_SLOT(default_false_10005eb0),
    TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00), TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00),
    TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00), TRIANGLE_SLOT(default_one_word_10027a10),
    TRIANGLE_SLOT(default_true_10005ef0), TRIANGLE_SLOT(default_three_words_1001d570),
    TRIANGLE_SLOT(default_three_words_1001d570), TRIANGLE_SLOT(default_two_words_10033440),
    TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00), TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00),
    TRIANGLE_SLOT(default_true_10005ef0), TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00),
    TRIANGLE_SLOT(draw_triangle_10032260<Topology>),
};
#undef TRIANGLE_SLOT

void initialize_triangle_base_100280f0(CompiledTriangle& triangle) {
    triangle.references = 1;
    triangle.flags = 0;
    // 100280F0 leaves the padding following the validity byte untouched.
    for (auto& field : triangle.bounds) field = 0;
    triangle.bounds_valid = 0;
}

template<TriangleTopology Topology>
void* build_indexed_triangle(void* source, Word first, Word second) {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(CompiledTriangle)) || !storage) return nullptr;
    auto* triangle = ::new (storage) CompiledTriangle;
    initialize_triangle_base_100280f0(*triangle);
    triangle->methods = triangle_root_1009a300<Topology>;
    triangle->archive = triangle_archive_1009a2f4<Topology>;
    auto& observer = triangle->observer;
    observer.methods = triangle_observer_1009a2ec<Topology>;
    observer.next = dxg_context_device_observers_100b6be8;
    observer.previous = nullptr;
    if (observer.next) store(observer.next, 8, static_cast<void*>(&observer));
    triangle->child = nullptr;
    triangle->count = load<Int>(source, 0x10);
    const auto* indices = load<const void*>(source, 0x14);
    triangle->capture = {};
    triangle->first_index = 0;
    triangle->index_range = 0;
    dxg_context_device_observers_100b6be8 = &observer;
    triangle->indices = copy_dxg_primitive_indices_10031c60(static_cast<Word>(triangle->count), indices);
    if (triangle->indices) {
        get_dxg_primitive_index_range_10031fb0(triangle->indices, triangle->count,
                                               &triangle->first_index, &triangle->index_range);
        // Stock does not make a failed initial upload a factory failure.
        method<Int>(&observer, 4);
        auto* descriptor = load<void*>(source, 0x0c);
        if (!descriptor) return triangle;
        triangle->child = acquire_dxg_resource_reader_10007060(descriptor, first, second);
        if (triangle->child) return triangle;
    }
    release_node_100073d0(triangle);
    return nullptr;
}

struct ShadowTriangleSegment {
    Int count;
    std::uint16_t indices[6];
};
struct ShadowTriangleRecord {
    ShadowTriangleSegment segments[5];
};
struct ShadowTriangle {
    CompiledTriangle root;
    TriangleTable shadow_methods;
    ShadowTriangleRecord* records;
    Int record_count;
};
static_assert(sizeof(ShadowTriangleRecord) == 0x50 && sizeof(ShadowTriangle) == 0x60 &&
              offsetof(ShadowTriangle, shadow_methods) == 0x54);

// 10031CB0. The context supplies edge data and records edge use, even for a
// cap with no boundary quads. All three lookups run before checking success.
bool build_shadow_record_10031cb0(const Word (&vertices)[3], ShadowTriangleRecord& record, void* context) {
    record = {};
    const Word a = vertices[0], b = vertices[1], c = vertices[2];
    const Word from[]{a, c, b}, to[]{c, b, a};
    Word near_edge[3], far_edge[3];
    bool missing = false;
    for (unsigned edge = 0; edge < 3; ++edge) {
        if (!method<Byte>(context, 0x18, from[edge], to[edge], &near_edge[edge], &far_edge[edge]))
            missing = true;
    }
    if (missing) return false;
    constexpr unsigned segment_index[]{2, 1, 3};
    for (unsigned edge = 0; edge < 3; ++edge) {
        const auto inner = near_edge[edge], outer = far_edge[edge];
        if (!method<Byte>(context, 0x2c, outer, inner)) {
            record.segments[segment_index[edge]] = {
                4, {static_cast<std::uint16_t>(from[edge]), static_cast<std::uint16_t>(inner),
                    static_cast<std::uint16_t>(outer), static_cast<std::uint16_t>(to[edge])},
            };
            method<void>(context, 0x30, outer, inner);
        }
    }
    record.segments[0] = {3, {static_cast<std::uint16_t>(a), static_cast<std::uint16_t>(c),
                              static_cast<std::uint16_t>(b)}};
    for (unsigned edge = 0; edge < 3; ++edge)
        method<void>(context, 0x30, from[edge], to[edge]);
    return true;
}

// 10032540/10032840/10032B40: the secondary receiver is root +0x54.
std::uint16_t* __fastcall allocate_shadow_indices_10032540(Byte* shadow, void*, Word count) {
    void* storage;
    const auto allocated = ::_memAlloc(&storage, count * 2u);
    auto* root = reinterpret_cast<CompiledTriangle*>(shadow - offsetof(ShadowTriangle, shadow_methods));
    root->count = static_cast<Int>(count);
    root->indices = allocated ? static_cast<std::uint16_t*>(storage) : nullptr;
    return root->indices;
}

void flatten_shadow_records_10032130(ShadowTriangle& triangle) {
    Word count = 0;
    for (Int i = 0; i < triangle.record_count; ++i) {
        for (const auto& segment : triangle.records[i].segments)
            if (segment.count > 2) count += static_cast<Word>(segment.count) - 2u;
    }
    auto* destination = method<std::uint16_t*>(&triangle.shadow_methods, 4, count * 3u);
    for (Int i = 0; i < triangle.record_count; ++i) {
        for (const auto& segment : triangle.records[i].segments) {
            for (Int j = 2; j < segment.count; ++j) {
                *destination++ = segment.indices[0];
                *destination++ = segment.indices[j - 1];
                *destination++ = segment.indices[j];
            }
        }
    }
    ::_memFree(triangle.records);
    triangle.records = nullptr;
    triangle.record_count = 0;
}

TriangleIndexCapture* __fastcall shadow_capture_100336c0(Byte* shadow) {
    return reinterpret_cast<TriangleIndexCapture*>(shadow - 0x10);
}

template<TriangleTopology Topology>
void __fastcall draw_shadow_10032520(ShadowTriangle* triangle) {
    auto* shadow = &triangle->shadow_methods;
    if (method<TriangleIndexCapture*>(shadow, 8)->count > 0)
        draw_triangle_indices_100534c0(TriangleTopology::list, *method<TriangleIndexCapture*>(shadow, 8));
    if constexpr (Topology == TriangleTopology::list) {
        if (triangle->root.child) method<void>(triangle->root.child, 0x48);
    }
}

template<TriangleTopology Topology>
const char* __fastcall shadow_name_100336b0(void*) {
    if constexpr (Topology == TriangleTopology::list) return "CompiledTriListShadowVolume";
    if constexpr (Topology == TriangleTopology::strip) return "CompiledTriStripShadowVolume";
    return "CompiledTriFanShadowVolume";
}

extern const void* const shadow_base_1009a2e0[3];

void destroy_shadow_records_100320a0(void* shadow) {
    auto* records = load<ShadowTriangleRecord*>(shadow, 4);
    store<TriangleTable>(shadow, 0, shadow_base_1009a2e0);
    if (records) {
        ::_memFree(records);
        store<ShadowTriangleRecord*>(shadow, 4, nullptr);
    }
}

void* __fastcall delete_shadow_base_100335c0(void* shadow, void*, Word flags) {
    destroy_shadow_records_100320a0(shadow);
    if (flags & 1u) ::_memFree(shadow);
    return shadow;
}

template<TriangleTopology Topology>
ShadowTriangle* __fastcall delete_shadow_100336d0(ShadowTriangle* triangle, void*, Word flags) {
    destroy_shadow_records_100320a0(&triangle->shadow_methods);
    delete_triangle_10033620<Topology>(&triangle->root, nullptr, flags);
    return triangle;
}

template<TriangleTopology Topology>
ShadowTriangle* __fastcall delete_shadow_view_10033c20(Byte* shadow, void*, Word flags) {
    return delete_shadow_100336d0<Topology>(
        reinterpret_cast<ShadowTriangle*>(shadow - offsetof(ShadowTriangle, shadow_methods)), nullptr, flags);
}

#define TRIANGLE_SLOT(fn) reinterpret_cast<const void*>(fn)
const void* const shadow_base_1009a2e0[3]{
    TRIANGLE_SLOT(delete_shadow_base_100335c0), TRIANGLE_SLOT(pure_call_10085c1c), TRIANGLE_SLOT(pure_call_10085c1c),
};
template<TriangleTopology Topology>
const void* const shadow_archive_1009a3b8[]{
    TRIANGLE_SLOT(retain_node_archive_1004a690), TRIANGLE_SLOT(release_node_archive_1004a6a0),
};
template<TriangleTopology Topology>
const void* const shadow_observer_1009a3b0[]{
    TRIANGLE_SLOT(lose_triangle_indices_10032c00<Topology>), TRIANGLE_SLOT(restore_triangle_indices_10032c30<Topology>),
};
template<TriangleTopology Topology>
const void* const shadow_view_1009a3a4[]{
    TRIANGLE_SLOT(delete_shadow_view_10033c20<Topology>), TRIANGLE_SLOT(allocate_shadow_indices_10032540),
    TRIANGLE_SLOT(shadow_capture_100336c0),
};
template<TriangleTopology Topology>
const void* const shadow_root_1009a3c0[]{
    TRIANGLE_SLOT(shadow_name_100336b0<Topology>), TRIANGLE_SLOT(delete_shadow_100336d0<Topology>),
    TRIANGLE_SLOT(finish_triangle_10019f80<Topology>), TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00),
    TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00), TRIANGLE_SLOT(default_false_10005eb0),
    TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00), TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00),
    TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00), TRIANGLE_SLOT(default_one_word_10027a10),
    TRIANGLE_SLOT(default_true_10005ef0), TRIANGLE_SLOT(default_three_words_1001d570),
    TRIANGLE_SLOT(default_three_words_1001d570), TRIANGLE_SLOT(default_two_words_10033440),
    TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00), TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00),
    TRIANGLE_SLOT(default_true_10005ef0), TRIANGLE_SLOT(dxg_empty_exit_callback_10027a00),
    TRIANGLE_SLOT(draw_shadow_10032520<Topology>),
};
#undef TRIANGLE_SLOT

template<TriangleTopology Topology>
void* build_shadow_triangle(void* source, Word context) {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(ShadowTriangle)) || !storage) return nullptr;
    auto* triangle = ::new (storage) ShadowTriangle;
    auto& root = triangle->root;
    root.methods = shadow_root_1009a3c0<Topology>;
    initialize_triangle_base_100280f0(root);
    root.archive = shadow_archive_1009a3b8<Topology>;
    auto& observer = root.observer;
    observer.methods = shadow_observer_1009a3b0<Topology>;
    observer.next = dxg_context_device_observers_100b6be8;
    observer.previous = nullptr;
    if (observer.next) store(observer.next, 8, static_cast<void*>(&observer));
    dxg_context_device_observers_100b6be8 = &observer;
    root.child = nullptr;
    root.count = 0;
    root.indices = nullptr;
    root.capture = {};
    root.first_index = 0;
    root.index_range = 0;
    triangle->shadow_methods = shadow_view_1009a3a4<Topology>;
    triangle->records = nullptr;
    triangle->record_count = 0;

    const auto count = load<Int>(source, 0x10);
    // The list-only zero path skips record allocation and returns the root
    // even when an optional alternate child fails.
    const bool empty_list = Topology == TriangleTopology::list && count == 0;
    if (!empty_list) {
        const Int capacity = Topology == TriangleTopology::list
            ? count / 3 : static_cast<Int>(static_cast<Word>(count) - 2u);
        const Word bytes = static_cast<Word>(capacity) * sizeof(ShadowTriangleRecord);
        void* records;
        triangle->records = ::_memAlloc(&records, bytes) ? static_cast<ShadowTriangleRecord*>(records) : nullptr;
        if (bytes) std::memset(triangle->records, 0, bytes); // 100320D0 clears even before its caller tests the result.
        triangle->record_count = capacity;
        if (!triangle->records) {
            release_node_100073d0(&root);
            return nullptr;
        }

        auto* input = load<const Byte*>(source, 0x14);
        auto* builder = reinterpret_cast<void*>(context);
        Int accepted = 0;
        auto add = [&](Word a, Word b, Word c) {
            if (build_shadow_record_10031cb0({a, b, c}, triangle->records[accepted], builder)) ++accepted;
        };
        if constexpr (Topology == TriangleTopology::list) {
            for (Int i = 0; i < capacity; ++i, input += 12)
                add(load<Word>(input), load<Word>(input, 4), load<Word>(input, 8));
        } else if constexpr (Topology == TriangleTopology::strip) {
            unsigned middle = 4, last = 8;
            Int remaining = capacity;
            do {
                add(load<Word>(input), load<Word>(input, middle), load<Word>(input, last));
                input += 4;
                std::swap(middle, last);
            } while (remaining > 1 && --remaining);
        } else {
            const auto anchor = load<Word>(input);
            input += 4;
            Int remaining = capacity;
            do {
                add(anchor, load<Word>(input), load<Word>(input, 4));
                input += 4;
            } while (remaining > 1 && --remaining);
        }
        triangle->record_count = accepted;
        if (accepted) {
            flatten_shadow_records_10032130(*triangle);
            method<Int>(&root.observer, 4);
        }
    }
    if (auto* child = load<void*>(source, 0x0c)) {
        root.child = acquire_dxg_alternate_reader_10007180(child, context);
        if (!root.child && !empty_list) {
            release_node_100073d0(&root);
            return nullptr;
        }
    }
    return &root;
}

} // namespace

void* __cdecl build_dxg_descriptor_10032280(void* source, Word first, Word second) {
    return build_indexed_triangle<TriangleTopology::list>(source, first, second);
}

void* __cdecl build_dxg_descriptor_10032600(void* source, Word first, Word second) {
    return build_indexed_triangle<TriangleTopology::strip>(source, first, second);
}

void* __cdecl build_dxg_descriptor_10032900(void* source, Word first, Word second) {
    return build_indexed_triangle<TriangleTopology::fan>(source, first, second);
}

void* __cdecl build_dxg_alternate_100323a0(void* source, Word context) {
    return build_shadow_triangle<TriangleTopology::list>(source, context);
}

void* __cdecl build_dxg_alternate_10032720(void* source, Word context) {
    return build_shadow_triangle<TriangleTopology::strip>(source, context);
}

void* __cdecl build_dxg_alternate_10032a20(void* source, Word context) {
    return build_shadow_triangle<TriangleTopology::fan>(source, context);
}

} // namespace nr::graphics
