#include "../platform/msvc_alias.h"
#ifndef _WIN32
#include "../platform/ptr32.h"
#endif
#include <cstdint>
#include <type_traits>

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
#define BLACK_BOX_IMAGE(main, server) server
namespace nr2003::server {
extern unsigned char server_zero_state_00760000[0x84f000];
#else
#include "vehicle_state_startup.h"
#define BLACK_BOX_IMAGE(main, server) main
namespace nr2003::core {
extern unsigned char main_zero_state_00761000[0x84f000];
#endif

namespace {
constexpr auto &zero_state =
    BLACK_BOX_IMAGE(main_zero_state_00761000, server_zero_state_00760000);
constexpr auto zero_base = BLACK_BOX_IMAGE(0x00761000u, 0x00760000u);
constexpr auto setup_address = BLACK_BOX_IMAGE(0x008b2188u, 0x008b1ba8u);
NR_ASSERT_LAYOUT_32((sizeof(void *) == 4 && sizeof(float) == 4), "");

template <std::uint32_t Address> unsigned char *startup_zero_storage() {
    NR_ASSERT_LAYOUT_32((Address >= zero_base &&
                  Address - zero_base + 4 <= sizeof(zero_state)), "");
    return zero_state + (Address - zero_base);
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
template <class T> struct [[gnu::packed, gnu::may_alias]] PackedField {
    T value;
};

// The getter ignores ECX. It reads the pointer at +2 of a six-byte
// descriptor entry, then returns the packed field without converting it.
template <class T, std::uint32_t Offset>
T read_parameter_field(std::uint32_t index) {
    const auto *const entry = startup_zero_storage<0x00c041c0u>() + index * 6;
#ifndef _WIN32
    const auto token =
        reinterpret_cast<const volatile PackedField<std::uint32_t> *>(
            entry + 2)->value;
    const auto *const descriptor =
        nr::platform::u32_to_ptr<const unsigned char>(token);
#else
    const auto *const descriptor =
        reinterpret_cast<const volatile PackedField<const unsigned char *> *>(
            entry + 2)->value;
#endif
    return reinterpret_cast<const volatile PackedField<T> *>(
        descriptor + Offset)->value;
}
#endif
} // namespace

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
struct BlackBoxSetupParameters {
    __declspec(noinline) float __thiscall minimum_00557890(std::uint32_t index) {
        return read_parameter_field<float, 2>(index);
    }
    __declspec(noinline) std::int32_t __thiscall minimum_word_005578b0(std::uint32_t index) {
        return read_parameter_field<std::int32_t, 2>(index);
    }
    __declspec(noinline) float __thiscall maximum_005578d0(std::uint32_t index) {
        return read_parameter_field<float, 6>(index);
    }
    __declspec(noinline) std::int32_t __thiscall maximum_word_005578f0(std::uint32_t index) {
        return read_parameter_field<std::int32_t, 6>(index);
    }
    __declspec(noinline) float __thiscall step_float_00557910(std::uint32_t index) {
        return read_parameter_field<float, 0xa>(index);
    }
    __declspec(noinline) std::int32_t __thiscall step_word_00557930(std::uint32_t index) {
        return read_parameter_field<std::int32_t, 0xa>(index);
    }
};
#else
using BlackBoxSetupParameters = VehicleAuxiliaryParameters;
#endif

namespace {
using Setup = BlackBoxSetupParameters;
constexpr auto minimum_float =
    &Setup::BLACK_BOX_IMAGE(minimum_00557d80, minimum_00557890);
constexpr auto maximum_float =
    &Setup::BLACK_BOX_IMAGE(maximum_00557dc0, maximum_005578d0);
constexpr auto step_float =
    &Setup::BLACK_BOX_IMAGE(step_float_00557e00, step_float_00557910);
constexpr auto minimum_word =
    &Setup::BLACK_BOX_IMAGE(minimum_word_00557da0, minimum_word_005578b0);
constexpr auto maximum_word =
    &Setup::BLACK_BOX_IMAGE(maximum_word_00557de0, maximum_word_005578f0);
constexpr auto step_word =
    &Setup::BLACK_BOX_IMAGE(step_word_00557e20, step_word_00557930);

template <auto Read, std::uint32_t Index, std::uint32_t Output>
void publish_parameter() {
    static_assert(Output % 4 == 0);
    auto *const setup = reinterpret_cast<Setup *>(startup_zero_storage<setup_address>());
    auto result = (setup->*Read)(Index);
    auto &output = *reinterpret_cast<volatile decltype(result) *>(startup_zero_storage<Output>());
    output = result;
}
} // namespace

void __cdecl cpp_initializer_0045fd40() {
    publish_parameter<minimum_float, 0, BLACK_BOX_IMAGE(0x008b33b4u, 0x008b2dd4u)>();
}
void __cdecl cpp_initializer_0045fd70() {
    publish_parameter<maximum_float, 0, BLACK_BOX_IMAGE(0x008b33d4u, 0x008b2df4u)>();
}
void __cdecl cpp_initializer_0045fda0() {
    publish_parameter<step_float, 0, BLACK_BOX_IMAGE(0x008b2140u, 0x008b11b0u)>();
}
void __cdecl cpp_initializer_00460ad0() {
    publish_parameter<minimum_word, 0x40, BLACK_BOX_IMAGE(0x008b33b0u, 0x008b2dd0u)>();
}
void __cdecl cpp_initializer_00460b00() {
    publish_parameter<maximum_word, 0x40, BLACK_BOX_IMAGE(0x008b33d0u, 0x008b2df0u)>();
}
void __cdecl cpp_initializer_00460b30() {
    publish_parameter<step_word, 0x40, BLACK_BOX_IMAGE(0x008b2180u, 0x008b1ba4u)>();
}
void __cdecl cpp_initializer_00460f80() {
    publish_parameter<minimum_float, 0x2e, BLACK_BOX_IMAGE(0x008b33b8u, 0x008b2dd8u)>();
}
void __cdecl cpp_initializer_00460fb0() {
    publish_parameter<maximum_float, 0x2e, BLACK_BOX_IMAGE(0x008b33c4u, 0x008b2de4u)>();
}
void __cdecl cpp_initializer_00460fe0() {
    publish_parameter<step_float, 0x2e, BLACK_BOX_IMAGE(0x008b3d98u, 0x008b2e04u)>();
}
void __cdecl cpp_initializer_004612e0() {
    publish_parameter<minimum_word, 0x3b, BLACK_BOX_IMAGE(0x008b33dcu, 0x008b2dfcu)>();
}
void __cdecl cpp_initializer_00461310() {
    publish_parameter<maximum_word, 0x3b, BLACK_BOX_IMAGE(0x008b4b74u, 0x008b3be4u)>();
}
void __cdecl cpp_initializer_00461340() {
    publish_parameter<step_word, 0x3b, BLACK_BOX_IMAGE(0x008b441cu, 0x008b348cu)>();
}

} // namespace nr2003::core / nr2003::server
#undef BLACK_BOX_IMAGE
