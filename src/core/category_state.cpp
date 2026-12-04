#include "crt_startup.h"
#include "series_selection.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "session_model_geometry.h"

namespace nr2003::server {

std::int32_t __cdecl register_exit_006c4a50(core::ExitFunction);

extern constexpr CategoryMethods category_table_006f5d8c = {
    &CategoryState::points_00599140,
    &CategoryState::current_points_00599120,
    &CategoryState::value_005990f0,
    &CategoryState::current_value_005990e0,
    &CategoryState::position_points_005991a0,
    &CategoryState::bonus_points_005991c0,
    &CategoryState::flag_points_005991e0,
    &CategoryState::valid_category_00599200,
    &CategoryState::valid_position_00599220,
};

namespace {

CategoryState &live_category_state() {
  return *reinterpret_cast<CategoryState *>(server_zero_state_00760000 +
                                            (0x00d946fcu - 0x00760000u));
}

void __cdecl cleanup_category_state_00599060() {
  live_category_state().reset_table_005990a0();
}

} // namespace

// Server startup row 2977 at 0071CE84.
void __cdecl cpp_initializer_00599030() {
  live_category_state().initialize_00599070(0);
  register_exit_006c4a50(cleanup_category_state_00599060);
}

__declspec(noinline)
CategoryState *__thiscall CategoryState::initialize_00599070(
    std::int32_t value) {
  const auto initial = static_cast<volatile std::int32_t &>(value);
  auto &state = *static_cast<volatile CategoryState *>(this);
  state.methods = &category_table_006f5d8c;
  state.category =
      static_cast<std::uint8_t>(valid_category_00599200(initial)) != 0 ? initial
                                                                       : 0;
  return this;
}

__declspec(noinline) void __thiscall CategoryState::reset_table_005990a0() {
  static_cast<volatile CategoryState *>(this)->methods =
      &category_table_006f5d8c;
}

} // namespace nr2003::server

#else

namespace nr2003 {
namespace core {

// Main 00599520: initialize first, then register the native exit callback.
void __cdecl initialize_category_00599520() {
  initialize_category_state_00599530();
  register_category_cleanup_00599540();
}

// Main 00599530; receiver 00D9568C.
void __cdecl initialize_category_state_00599530() {
  category_state_00d9568c.initialize_00599560(0);
}

// Main 00599540; callback 00599550.
std::int32_t __cdecl register_category_cleanup_00599540() {
  return register_exit_006c4f40(cleanup_category_state_00599550);
}

// Main 00599550: the registered callback only restores the table.
void __cdecl cleanup_category_state_00599550() {
  category_state_00d9568c.reset_table_00599590();
}

// Main 00599560..0059958D; capture the argument before writing the receiver.
CategoryState *__thiscall CategoryState::initialize_00599560(
    std::int32_t value) {
  const auto initial = static_cast<volatile std::int32_t &>(value);
  static_cast<void **volatile &>(table) = category_table_006f6d8c;
  static_cast<volatile std::int32_t &>(category) =
      valid_category_005996f0(initial) != 0 ? initial : 0;
  return this;
}

// Main 00599590..00599596; category remains unchanged.
void __thiscall CategoryState::reset_table_00599590() {
  static_cast<void **volatile &>(table) = category_table_006f6d8c;
}

std::int32_t __thiscall CategoryState::set_category_005995a0(
    std::int32_t value) {
  using Validate = std::uint8_t(__thiscall *)(CategoryState *, std::int32_t);
  if (reinterpret_cast<Validate>(table[0x1C / 4])(this, value) != 0) {
    category = value;
    return 1;
  }
  return 0;
}

std::int32_t __thiscall CategoryState::valid_category_005996f0(
    std::int32_t value) {
  return value >= 0 && value < 4 ? 1 : 0;
}

} // namespace core
} // namespace nr2003

#endif
