#include "crt_binary_dispatch.h"

#include <cstddef>

namespace {
using DispatchTarget = void (__cdecl*)();

struct BinaryDescriptor {
    unsigned char header[16];
    DispatchTarget targets[16];
};

static_assert(offsetof(BinaryDescriptor, targets) == 16);
static_assert(sizeof(BinaryDescriptor) == 80);
}
extern "C" {

// Main 0075CBC0. The interior entry skips the FXCH at 006CDB8D.
using nr2003::core::crt_binary_indefinite_006cdbf6;
using nr2003::core::crt_binary_nan_pair_006cdbb7;
using nr2003::core::crt_binary_nan_swap_006cdb8d;
using nr2003::core::crt_binary_remainder_006c5234;
using nr2003::core::crt_binary_zero_006cdb54;

BinaryDescriptor crt_binary_fmod_descriptor_0075cbc0{
    {4, 'f', 'm', 'o', 'd', 0, 0, 0, 0, 0, 0, 0, 0, 2, 0x16, 0},
    {
        crt_binary_remainder_006c5234,
        crt_binary_indefinite_006cdbf6,
        reinterpret_cast<DispatchTarget>(reinterpret_cast<const unsigned char*>(crt_binary_nan_swap_006cdb8d) + 2),
        crt_binary_indefinite_006cdbf6,
        crt_binary_zero_006cdb54,
        crt_binary_indefinite_006cdbf6,
        reinterpret_cast<DispatchTarget>(reinterpret_cast<const unsigned char*>(crt_binary_nan_swap_006cdb8d) + 2),
        crt_binary_indefinite_006cdbf6,
        crt_binary_nan_swap_006cdb8d,
        crt_binary_nan_swap_006cdb8d,
        crt_binary_nan_pair_006cdbb7,
        crt_binary_nan_swap_006cdb8d,
        crt_binary_indefinite_006cdbf6,
        crt_binary_indefinite_006cdbf6,
        reinterpret_cast<DispatchTarget>(reinterpret_cast<const unsigned char*>(crt_binary_nan_swap_006cdb8d) + 2),
        crt_binary_indefinite_006cdbf6,
    },
};

alignas(4) unsigned char crt_binary_type_map_0075d5bc[16] = {
    0x08, 0x04, 0x08, 0x08, 0x08, 0x04, 0x08, 0x08,
    0x00, 0x04, 0x0c, 0x08, 0x00, 0x04, 0x0c, 0x08,
};

alignas(4) unsigned char crt_binary_pentium_mask_0075d5ec[16] = {
    0x00, 0x01, 0x00, 0x00, 0x04, 0x00, 0x00, 0x07,
    0x00, 0x00, 0x0a, 0x00, 0x00, 0x0d, 0x00, 0x00,
};

alignas(8) unsigned char crt_binary_one_0075d5b4[8] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x3f,
};

alignas(8) unsigned char crt_binary_pentium_scale_0075d604[8] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x43,
};

alignas(8) unsigned char crt_binary_pentium_scale_0075d60c[8] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x3b,
};

alignas(8) unsigned char crt_binary_pentium_scale_0075d61c[8] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0x3f,
};

alignas(2) unsigned char crt_binary_pentium_extended_0075d624[10] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xfe, 0x7f,
};

alignas(8) extern const unsigned char crt_binary_post_scale_006fff40[8] = {
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xef, 0x7f,
};

alignas(8) extern const unsigned char crt_binary_post_scale_006fff48[8] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00,
};

alignas(8) extern const unsigned char crt_binary_post_scale_006fff50[8] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x98, 0xc0,
};

alignas(8) extern const unsigned char crt_binary_post_scale_006fff58[8] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x98, 0x40,
};

alignas(8) extern const unsigned char crt_binary_post_scale_006fff60[8] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x7f,
};

alignas(8) extern const unsigned char crt_binary_post_scale_006fff68[8] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

}
