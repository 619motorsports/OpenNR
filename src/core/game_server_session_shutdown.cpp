#include "../platform/ptr32.h"
#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_shutdown.h"
#include "protected_integer_lifecycle.h"
#include "protected_integer_pool.h"
#if !defined(NR2003_SERVER_FOREGROUND)

namespace nr2003::core {
namespace {
using U = std::uint32_t;
template <class T = U> volatile T &word(void *p, U offset = 0) {
  return *reinterpret_cast<volatile T *>(reinterpret_cast<std::uintptr_t>(p) + offset);
}
U *load_cell(void *p, U offset = 0) {
#ifndef _WIN32
  return nr::platform::u32_to_ptr<U>(word<U>(p, offset));
#else
  return word<U *>(p, offset);
#endif
}
void *next_key_after_delete(void *record, void *next_record) {
  auto *lock_address = static_cast<std::uint8_t *>(record) + 12;
  network::destroy_protected_lock_005f5880(lock_address);
  return next_record ? static_cast<void *>(load_cell(next_record, 8)) : nullptr;
}
void *release_upper_float(void *record, void *next_record, U *key) {
  auto *pool = &network::protected_pool_00f6eafc;
  network::free_protected_cell_004f69a0(pool, nullptr, key);
  auto *encoded = load_cell(record);
  network::free_protected_cell_004f69a0(pool, nullptr, encoded);
  auto *check = load_cell(record, 4);
  network::free_protected_cell_004f69a0(pool, nullptr, check);
  return next_key_after_delete(record, next_record);
}
void destroy_engine(std::uint8_t *object) {
  auto *integers = &integer_pool_00f6eaf0;
  auto *key = load_cell(object, 0x2c4);
  free_integer_cell_005a5cd0(integers, nullptr, key);
  auto *encoded = load_cell(object, 0x2bc);
  free_integer_cell_005a5cd0(integers, nullptr, encoded);
  auto *check = load_cell(object, 0x2c0);
  free_integer_cell_005a5cd0(integers, nullptr, check);
  key = static_cast<U *>(next_key_after_delete(object + 0x2bc, object + 0x28c));
  key = static_cast<U *>(
      release_upper_float(object + 0x28c, object + 0x260, key));
  key = static_cast<U *>(
      release_upper_float(object + 0x260, object + 0x234, key));
  key = static_cast<U *>(
      release_upper_float(object + 0x234, object + 0x208, key));
  key = static_cast<U *>(
      release_upper_float(object + 0x208, object + 0x1dc, key));
  key = static_cast<U *>(
      release_upper_float(object + 0x1dc, object + 0x1b0, key));
  key = static_cast<U *>(
      release_upper_float(object + 0x1b0, object + 0x184, key));
  release_upper_float(object + 0x184, nullptr, key);
  destroy_session_float_record_0054f880(object + 0x158);
  destroy_integer_record_005a5350(object + 0x128);
  destroy_session_protected_fields_005a4eb0(object);
}
} // namespace

// Main 005A3410, 534 bytes, including the final jump to the six-record base
// cleanup.
void __cdecl destroy_alternate_session_engine_005a3410() {
  destroy_engine(alternate_session_engine_00e0b728);
}
// Main 005A3660, 534 bytes. The second callback has the same complete field
// sequence.
void __cdecl destroy_primary_session_engine_005a3660() {
  destroy_engine(server_session_engine_00e0ba38);
}

// Main 005A3400, 12 bytes. Preserve the entire exit-registration result.
std::int32_t __cdecl register_alternate_session_exit_005a3400() {
  return register_exit_006c4f40(destroy_alternate_session_engine_005a3410);
}
// Main 005A3650, 12 bytes.
std::int32_t __cdecl register_primary_session_exit_005a3650() {
  return register_exit_006c4f40(destroy_primary_session_engine_005a3660);
}
// Main 005A33E0, 10 bytes. Register only after the full constructor returns.
std::int32_t __cdecl start_alternate_session_engine_005a33e0() {
  initialize_alternate_session_engine_005a33f0();
  return register_alternate_session_exit_005a3400();
}
// Main 005A3630, 10 bytes.
std::int32_t __cdecl start_primary_session_engine_005a3630() {
  initialize_primary_session_engine_005a3640();
  return register_primary_session_exit_005a3650();
}
} // namespace nr2003::core
#else
#include "protected_integer_lifecycle_internal.h"
#include <initializer_list>

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(void(__cdecl *)());
std::uint8_t *__fastcall
construct_session_engine_005a33c0(std::uint8_t *, void *, std::uint32_t);
void destroy_float_record_0054f390(std::uint8_t *);
network::ProtectedPool *float_pool();
network::ProtectedPool *integer_pool();

namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;
using core::integer_lifecycle_detail::free_cell;
using core::integer_lifecycle_detail::load_cell;
using core::integer_lifecycle_detail::word;
constexpr auto *alternate_session_engine_00e0a798 =
    server_zero_state_00760000 + 0x6aa798;
constexpr auto *primary_session_engine_00e0aaa8 =
    server_zero_state_00760000 + 0x6aaaa8;

void destroy_record_lock(Byte *record) {
  DeleteCriticalSection(
      reinterpret_cast<CRITICAL_SECTION *>(record + 0xc)); // Server 005F5390.
}

void destroy_pooled_integer(Byte *record, network::ProtectedPool *pool) {
  for (unsigned offset : {8u, 0u, 4u})
    core::free_integer_cell_005a5cd0(pool, nullptr,
                                     load_cell(record, offset));
  destroy_record_lock(record);
}

void destroy_pooled_float(Byte *record, network::ProtectedPool *pool) {
  for (unsigned offset : {8u, 0u, 4u})
    network::free_protected_cell_004f69a0(pool, nullptr,
                                          load_cell(record, offset));
  destroy_record_lock(record);
}

// Server 005A4E60: the +128 record inlines the three integer pool returns.
void destroy_inline_integer(Byte *record, network::ProtectedPool *pool) {
  auto count = word<std::int32_t>(pool, 4);
  auto *cell = load_cell(record, 8);
  free_cell(pool, cell, 0x180, count);
  for (unsigned offset : {0u, 4u}) {
    cell = load_cell(record, offset);
    count = word<std::int32_t>(pool, 4);
    free_cell(pool, cell, 0x180, count);
  }
  destroy_record_lock(record);
}

// Server 005A49C0: the +2c key return is inline; its other two returns are
// calls.
void destroy_base_session_records(Byte *object,
                                  network::ProtectedPool *integers,
                                  network::ProtectedPool *floats) {
  destroy_pooled_float(object + 0xdc, floats);
  destroy_pooled_integer(object + 0xb0, integers);
  destroy_pooled_integer(object + 0x84, integers);
  destroy_pooled_float(object + 0x58, floats);
  const auto count = word<std::int32_t>(floats, 4);
  auto *const key = load_cell(object, 0x34);
  free_cell(floats, key, 0x600, count);
  network::free_protected_cell_004f69a0(floats, nullptr,
                                        load_cell(object, 0x2c));
  network::free_protected_cell_004f69a0(floats, nullptr,
                                        load_cell(object, 0x30));
  destroy_record_lock(object + 0x2c);
  destroy_pooled_float(object, floats);
}

// Server 005A2F20 and 005A3170 unwind identical layouts in reverse order.
void destroy_session_engine(Byte *object) {
  auto *const integers = integer_pool();
  auto *const floats = float_pool();
  destroy_pooled_integer(object + 0x2bc, integers);
  for (unsigned offset = 0x28c; offset >= 0x184; offset -= 0x2c)
    destroy_pooled_float(object + offset, floats);
  destroy_float_record_0054f390(object + 0x158);
  destroy_inline_integer(object + 0x128, integers);
  destroy_base_session_records(object, integers, floats);
}

void __cdecl destroy_alternate_session_engine_005a2f20() {
  destroy_session_engine(alternate_session_engine_00e0a798);
}

void __cdecl destroy_primary_session_engine_005a3170() {
  destroy_session_engine(primary_session_engine_00e0aaa8);
}
} // namespace

// CRT slot 3082 (005A2EF0/005A2F00/005A2F10): register only after 005A33C0
// returns.
void __cdecl cpp_initializer_005a2ef0() {
  construct_session_engine_005a33c0(alternate_session_engine_00e0a798, nullptr,
                                    1);
  register_exit_006c4a50(destroy_alternate_session_engine_005a2f20);
}

// CRT slot 3083: 005A3150 constructs with stream zero, then 005A3160
// registers the primary object's 005A3170 cleanup.
void __cdecl cpp_initializer_005a3140() {
  construct_session_engine_005a33c0(primary_session_engine_00e0aaa8, nullptr,
                                    0);
  register_exit_006c4a50(destroy_primary_session_engine_005a3170);
}
} // namespace nr2003::server
#endif
