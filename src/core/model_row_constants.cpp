#include "model_row_condition.h"

#pragma section(".rdata$model_row", read)
#pragma section(".rdata$model_row_prefix", read)

namespace nr2003::core {
namespace {
constexpr std::uint8_t byte_at(std::uint64_t bits, unsigned index) {
    return static_cast<std::uint8_t>(bits >> (8 * index));
}
}

#define MODEL_WORD(bits, start) \
    byte_at(bits, start), byte_at(bits, start + 1), byte_at(bits, start + 2), byte_at(bits, start + 3)
#define MODEL_FLOAT(address, bits) \
    alignas(4) __declspec(allocate(".rdata$model_row")) std::uint8_t model_row_view_##address[] = {MODEL_WORD(bits, 0)}
#define MODEL_DOUBLE(address, bits) \
    alignas(8) __declspec(allocate(".rdata$model_row")) std::uint8_t model_row_view_##address[] = { \
        MODEL_WORD(bits, 0), MODEL_WORD(bits, 4)}

// Main .rdata. Keep the exact bits and the existing byte-view symbols.
// This separate scalar leaves the paired doubles aligned in the row block.
alignas(4) __declspec(allocate(".rdata$model_row_prefix")) std::uint8_t model_row_view_006ea48c[] = {
    MODEL_WORD(0x3ca3d70au, 0)};

MODEL_FLOAT(006ea680, 0x3e3851ecu);
MODEL_FLOAT(006ed67c, 0x41700000u);
MODEL_FLOAT(006ef740, 0x3f28f5c3u);
MODEL_FLOAT(006f4a50, 0x3de38e39u);
MODEL_FLOAT(006f588c, 0x3cd013a9u);
MODEL_FLOAT(006f5894, 0x3e6631f9u);
MODEL_FLOAT(006f58c8, 0x42b40000u);
MODEL_FLOAT(006f58cc, 0x43520000u);
MODEL_FLOAT(006f58d0, 0x43aa0000u);
MODEL_FLOAT(006f58d4, 0x3eae147bu);
MODEL_FLOAT(006f58d8, 0x40000000u);
MODEL_FLOAT(006f58dc, 0x41c80000u);
MODEL_FLOAT(006f58e4, 0x3f9ae148u);
MODEL_FLOAT(006f5908, 0xbc800000u);
MODEL_FLOAT(006f5910, 0x3b83126fu);
MODEL_FLOAT(006f5914, 0x428c0000u);
MODEL_FLOAT(006f5918, 0x4092ad59u);
MODEL_FLOAT(006f591c, 0xbe5f66f9u);
MODEL_FLOAT(006f5920, 0x3fb33333u);
MODEL_FLOAT(006f5924, 0x3e5f66f9u);
MODEL_FLOAT(006f5928, 0x3c23d70bu);
MODEL_FLOAT(006f592c, 0x462be000u);
MODEL_FLOAT(006f5930, 0x3e124925u);
MODEL_FLOAT(006f5934, 0x3974aa50u);
MODEL_FLOAT(006f5938, 0x3eaaaa3bu);
MODEL_FLOAT(006f593c, 0x3eae147au);
MODEL_DOUBLE(006f5940, 0x3fc9999999999998ull);
MODEL_DOUBLE(006f5948, 0x3f7eb851eb851eb8ull);

#undef MODEL_DOUBLE
#undef MODEL_FLOAT
#undef MODEL_WORD
}
