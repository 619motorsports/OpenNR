#pragma once
#include "../platform/msvc_alias.h"

namespace nr::graphics {

struct FloatPixel { float red, green, blue, alpha; };
NR_ASSERT_LAYOUT_32((sizeof(FloatPixel) == 16), "");

struct LinearTap {
    unsigned first;
    float first_weight;
    unsigned second;
    float second_weight;
};
NR_ASSERT_LAYOUT_32((sizeof(LinearTap) == 16), "");

void fill_linear_axis(LinearTap*, unsigned source, unsigned destination, bool wrap);

void write_box_row(FloatPixel* out, unsigned width, unsigned right, const FloatPixel* a, const FloatPixel* b);
void write_box_row(FloatPixel* out, unsigned width, unsigned right, const FloatPixel* a, const FloatPixel* b,
                   const FloatPixel* c, const FloatPixel* d);
void write_linear_row(FloatPixel* out, unsigned width, const LinearTap* x, const LinearTap& y,
                      const FloatPixel* first, const FloatPixel* second);
void write_linear_row(FloatPixel* out, unsigned width, const LinearTap* x, const LinearTap& y, const LinearTap& z,
                      const FloatPixel* first_a, const FloatPixel* second_a,
                      const FloatPixel* first_b, const FloatPixel* second_b);

struct AreaTap {
    unsigned index;
    float weight;
};

// The axis stores one variable-length span per source coordinate.
struct AreaSpan {
    unsigned bytes;

    const AreaSpan* next() const {
        return reinterpret_cast<const AreaSpan*>(reinterpret_cast<const unsigned char*>(this) + bytes);
    }
    const AreaTap* begin() const { return reinterpret_cast<const AreaTap*>(this + 1); }
    const AreaTap* end() const { return reinterpret_cast<const AreaTap*>(next()); }
};

struct AreaAxis {
    unsigned bytes;

    const AreaSpan* first() const { return reinterpret_cast<const AreaSpan*>(this + 1); }
    const AreaSpan* end() const {
        return reinterpret_cast<const AreaSpan*>(reinterpret_cast<const unsigned char*>(this) + bytes);
    }
};
NR_ASSERT_LAYOUT_32((sizeof(AreaTap) == 8 && sizeof(AreaSpan) == 4 && sizeof(AreaAxis) == 4), "");

struct AreaTarget {
    FloatPixel* pixels;
    AreaTarget* next_free;
    unsigned remaining;
};

AreaAxis* make_area_axis(unsigned source, unsigned destination, bool wrap, void* (*allocate)(unsigned));
void add_area_row(const AreaTarget* rows, const FloatPixel* in, const AreaAxis& x, const AreaSpan& y);
void add_area_row(const AreaTarget* slices, const FloatPixel* in, const AreaAxis& x, const AreaSpan& y,
                  const AreaSpan& z, unsigned width);

// Each block contains 16 floating-point pixels in row order.
int decode_dxt1_1007889b(FloatPixel*, const void*);
int decode_dxt2_10079116(FloatPixel*, const void*);
int decode_dxt3_100789d9(FloatPixel*, const void*);
int decode_dxt4_10079139(FloatPixel*, const void*);
int decode_dxt5_10078a5c(FloatPixel*, const void*);
int encode_dxt1_10078b98(void*, FloatPixel*);
int encode_dxt2_1007915c(void*, FloatPixel*);
int encode_dxt3_10078bb0(void*, FloatPixel*);
int encode_dxt4_10079190(void*, FloatPixel*);
int encode_dxt5_10078cc4(void*, FloatPixel*);

}
