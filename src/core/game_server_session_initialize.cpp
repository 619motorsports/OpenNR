#include "../platform/ptr32.h"
#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_initialize.h"
#if !defined(NR2003_SERVER_FOREGROUND)
#include "network/context_protocol.h"
#include "protected_integer_lifecycle.h"
#include "protected_integer_pool.h"
#include <intrin.h>

namespace nr2003::core {
namespace {
using U = std::uint32_t;
template <class T = U> volatile T &word(void *p, U offset = 0) {
  return *reinterpret_cast<volatile T *>(reinterpret_cast<std::uintptr_t>(p) + offset);
}
U *load_cell(void *record, U offset = 0) {
#ifndef _WIN32
  return nr::platform::u32_to_ptr<U>(word<U>(record, offset));
#else
  return word<U *>(record, offset);
#endif
}
void store_cell(void *record, U offset, U *cell) {
#ifndef _WIN32
  word<U>(record, offset) = nr::platform::ptr_to_u32(cell);
#else
  word<U *>(record, offset) = cell;
#endif
}
void initialize_integer(void *record) {
  initialize_integer_storage_005a5880();
  store_cell(record, 8, allocate_integer_cell_005a5c30(&integer_pool_00f6eaf0));
  store_cell(record, 0, allocate_integer_cell_005a5c30(&integer_pool_00f6eaf0));
  store_cell(record, 4, allocate_integer_cell_005a5c30(&integer_pool_00f6eaf0));
  auto *key = load_cell(record, 8);
  refill_integer_key_005a5bf0(key, 4);
  key = load_cell(record, 8);
  auto *encoded = load_cell(record, 0);
  word(encoded) = word(key);
  encoded = load_cell(record, 0);
  auto *check = load_cell(record, 4);
  session_xor_bytes_005a5820(record, nullptr, check, encoded,
                             &integer_mask_00f7211c, 4);
  auto *lock_address = static_cast<std::uint8_t *>(record) + 12;
  network::initialize_protected_lock_005f5870(lock_address, 0x20u);
}
void initialize_float(void *record) {
  network::initialize_protected_storage_004f67d0(record);
  store_cell(record, 8, network::allocate_protected_cell_004f6900(
      &network::protected_pool_00f6eafc));
  store_cell(record, 0, network::allocate_protected_cell_004f6900(
      &network::protected_pool_00f6eafc));
  store_cell(record, 4, network::allocate_protected_cell_004f6900(
      &network::protected_pool_00f6eafc));
  auto *key = load_cell(record, 8);
  network::refill_key_004f68c0(record, nullptr, key, 4);
  key = load_cell(record, 8);
  auto *encoded = load_cell(record, 0);
  word(encoded) = word(key);
  encoded = load_cell(record, 0);
  auto *check = load_cell(record, 4);
  network::xor_bytes_00425e80(record, nullptr, check, encoded,
                              &network::protected_mask_00f72118, 4);
  auto *lock_address = static_cast<std::uint8_t *>(record) + 12;
  network::initialize_protected_lock_005f5870(lock_address, 0x20u);
}
} // namespace

// Main 005A38B0, 745 bytes. Every final setter receives the original public
// word.
__declspec(noinline) void *ServerSessionInitializer::construct_005a38b0(U seed_stream) {
#ifndef _WIN32
  volatile U local_home = seed_stream;
  auto *home = &local_home;
#else
  (void)seed_stream;
  auto *home = static_cast<volatile U *>(_AddressOfReturnAddress()) + 1;
#endif
  auto *object = reinterpret_cast<std::uint8_t *>(this);
  initialize_session_float_record_004f6320(object);
  initialize_session_float_record_004f6320(object + 0x2c);
  initialize_session_float_record_004f6320(object + 0x58);
  initialize_integer_record_005a5110(object + 0x84);
  initialize_integer_record_005a5110(object + 0xb0);
  initialize_session_float_record_004f6320(object + 0xdc);
  initialize_integer(object + 0x128);
  initialize_float(object + 0x158);
  initialize_float(object + 0x184);
  initialize_float(object + 0x1b0);
  initialize_session_float_record_004f6320(object + 0x1dc);
  initialize_session_float_record_004f6320(object + 0x208);
  initialize_session_float_record_004f6320(object + 0x234);
  initialize_session_float_record_004f6320(object + 0x260);
  initialize_session_float_record_004f6320(object + 0x28c);
  word(object, 0x2b8) = *home;
  initialize_integer_record_005a5110(object + 0x2bc);
  word(object, 0x108) = 0x41d55555;
  word(object, 0x10c) = 0x425aaaab;
  word(object, 0x110) = 0;
  word(object, 0x114) = 0;
  *home = 0x3e99999a;
  network::store_protected_float_0051c3f0(
      object, nullptr, reinterpret_cast<const float *>(const_cast<U *>(home)));
  *home = 0x41ef5c29;
  network::store_protected_float_0051c3f0(
      object + 0x2c, nullptr,
      reinterpret_cast<const float *>(const_cast<U *>(home)));
  *home = 0;
  network::store_protected_float_0051c3f0(
      object + 0x58, nullptr,
      reinterpret_cast<const float *>(const_cast<U *>(home)));
  *home = 1;
  reinterpret_cast<SessionEngineInteger *>(object + 0xb0)
      ->store_005a5620(const_cast<const U *>(home));
  *home = 0;
  reinterpret_cast<SessionEngineInteger *>(object + 0x84)
      ->store_005a5620(const_cast<const U *>(home));
  *home = 0;
  reinterpret_cast<SessionEngineInteger *>(object + 0x2bc)
      ->store_005a5620(const_cast<const U *>(home));
  return object;
}

// Main 005A33F0, 13 bytes.
void __cdecl initialize_alternate_session_engine_005a33f0() {
  reinterpret_cast<ServerSessionInitializer *>(
      alternate_session_engine_00e0b728)
      ->construct_005a38b0(1);
}
// Main 005A3640, 13 bytes.
void __cdecl initialize_primary_session_engine_005a3640() {
  reinterpret_cast<ServerSessionInitializer *>(server_session_engine_00e0ba38)
      ->construct_005a38b0(0);
}
} // namespace nr2003::core
#else
#include "network/context_protected_values.h"
#include "protected_integer_lifecycle_internal.h"

namespace nr2003::server {
struct ProtectedRecord {
  std::uint8_t *__thiscall construct_float_record_004f5e30();
  std::uint8_t *__thiscall construct_double_record_004f6070();
  void __thiscall initialize_float_pool_004f62e0();
};

void construct_float_record_with_refill(std::uint8_t *);
void initialize_integer_record_005a4c20(std::uint8_t *);
void initialize_session_integer_record(std::uint8_t *);
std::uint32_t __fastcall store_integer_005a5130(void *, void *,
                                                const std::uint32_t *);

// Server 005A33C0: interleave both pools, then apply defaults through the live
// setters.
std::uint8_t *__fastcall
construct_session_engine_005a33c0(std::uint8_t *object, void *,
                                  std::uint32_t seed_stream) {
  using core::integer_lifecycle_detail::word;
  reinterpret_cast<ProtectedRecord *>(object)->construct_float_record_004f5e30();
  reinterpret_cast<ProtectedRecord *>(object + 0x2c)
      ->construct_float_record_004f5e30();
  reinterpret_cast<ProtectedRecord *>(object + 0x58)
      ->construct_float_record_004f5e30();
  initialize_integer_record_005a4c20(object + 0x84);
  initialize_integer_record_005a4c20(object + 0xb0);
  reinterpret_cast<ProtectedRecord *>(object + 0xdc)
      ->construct_float_record_004f5e30();
  initialize_session_integer_record(object + 0x128);
  for (unsigned offset = 0x158; offset <= 0x1b0; offset += 0x2c)
    construct_float_record_with_refill(object + offset);
  for (unsigned offset = 0x1dc; offset <= 0x28c; offset += 0x2c)
    reinterpret_cast<ProtectedRecord *>(object + offset)
        ->construct_float_record_004f5e30();
  word(object, 0x2b8) = seed_stream;
  initialize_integer_record_005a4c20(object + 0x2bc);

  word(object, 0x108) = 0x41d55555;
  word(object, 0x10c) = 0x425aaaab;
  word(object, 0x110) = 0;
  word(object, 0x114) = 0;
  union {
    float real;
    std::uint32_t integer;
  } input;
  input.real = 0x1.333334p-2f; // 3E99999A
  store_protected_float_0051bf00(object, nullptr, &input.real);
  input.real = 0x1.deb852p+4f; // 41EF5C29
  store_protected_float_0051bf00(object + 0x2c, nullptr, &input.real);
  input.real = 0.0f;
  store_protected_float_0051bf00(object + 0x58, nullptr, &input.real);
  input.integer = 1;
  store_integer_005a5130(object + 0xb0, nullptr, &input.integer);
  input.integer = 0;
  store_integer_005a5130(object + 0x84, nullptr, &input.integer);
  input.integer = 0;
  store_integer_005a5130(object + 0x2bc, nullptr, &input.integer);
  return object;
}
} // namespace nr2003::server
#endif
