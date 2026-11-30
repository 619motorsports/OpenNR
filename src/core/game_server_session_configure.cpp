#if !defined(NR2003_SERVER_FOREGROUND)
#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_configure.h"
#include "game_main.h"
#include "graphics/main_model_render_particles.h"
#include "network/context_protected_values.h"
#include "protected_integer_lifecycle.h"
#include "protected_integer_pool.h"
#include "random.h"
#include "task_clock_math.h"

namespace nr2003::core {

// Main 006F6F80, direct binary32 heading operand. The unbound indexed
// native view at 006F6F64 also reaches these bytes at index 7.
alignas(4) const std::uint8_t session_configuration_heading_scale_006f6f80[4] = {
    0xd0, 0x0f, 0x49, 0x3f,
};

namespace {
using U = std::uint32_t;
template <class T = U> volatile T &word(void *p, U offset = 0) {
  return *reinterpret_cast<volatile T *>(reinterpret_cast<U>(p) + offset);
}
void write_integer(void *record, void *check, volatile U *scratch,
                   const volatile U *input) {
  session_xor_bytes_005a5820(record, nullptr, const_cast<U *>(scratch), check,
                             &integer_mask_00f7211c, 4);
  auto *encoded = word<void *>(record);
  const auto decoded = *scratch;
  const auto actual = word(encoded);
  if (decoded != actual) {
    U fault;
    do {
      fault = static_cast<U>(rdtsc_005cfcfc());
      network::protected_fault_00f7212c = fault;
    } while (fault == 0);
  }
  if ((static_cast<U>(rdtsc_005cfcfc()) & 0x3fu) == 0) {
    auto *key = word<void *>(record, 8);
    refill_integer_key_005a5bf0(key, 4);
  }
  auto *key = word<void *>(record, 8);
  encoded = word<void *>(record);
  session_xor_bytes_005a5820(record, nullptr, encoded,
                             const_cast<const U *>(input), key, 4);
  encoded = word<void *>(record);
  check = word<void *>(record, 4);
  session_xor_bytes_005a5820(record, nullptr, check, &integer_mask_00f7211c,
                             encoded, 4);
  if ((static_cast<U>(rdtsc_005cfcfc()) & 0x3ffu) == 0) {
    auto *old = word<void *>(record, 8);
    word<void *>(record, 8) =
        relocate_integer_cell_005a5970(record, nullptr, old);
  }
  if ((static_cast<U>(rdtsc_005cfcfc()) & 0x1ffu) == 0) {
    auto *old = word<void *>(record);
    word<void *>(record) = relocate_integer_cell_005a5970(record, nullptr, old);
  }
  if ((static_cast<U>(rdtsc_005cfcfc()) & 0x7ffu) == 0) {
    auto *old = word<void *>(record, 4);
    word<void *>(record, 4) =
        relocate_integer_cell_005a5970(record, nullptr, old);
  }
}
void __cdecl configure_packet(void *object, volatile U *incoming,
                              volatile U *packet) {
  auto *profile = reinterpret_cast<void *>(*incoming);
  packet[1] = word(profile, 0x54);
  auto *record = reinterpret_cast<std::uint8_t *>(object) + 0x128;
  void *lock_address = static_cast<std::uint8_t *>(record) + 12;
  __asm {push lock_address
        call network::lock_protected_005f5890}
  auto *check = word<void *>(record, 4);
  __asm { add esp, 4 }
  write_integer(record, check, packet, packet + 1);
  __asm {push lock_address
        call network::unlock_protected_005f58a0}
  packet[0] = (word(profile, 0x48) >> 1) & 1;
  auto *variant = reinterpret_cast<std::uint8_t *>(object) + 0x2bc;
  lock_address = variant + 12;
  __asm {push lock_address
        call network::lock_protected_005f5890}
  check = word<void *>(variant, 4);
  __asm { add esp, 8 }
  write_integer(variant, check, packet + 1, packet);
  __asm {push lock_address
        call network::unlock_protected_005f58a0}
  packet[0] = word(profile, 0x58);
  record = reinterpret_cast<std::uint8_t *>(object) + 0xb0;
  lock_address = static_cast<std::uint8_t *>(record) + 12;
  __asm {push lock_address
        call network::lock_protected_005f5890}
  check = word<void *>(record, 4);
  __asm { add esp, 8 }
  write_integer(record, check, packet + 1, packet);
  __asm {push lock_address
        call network::unlock_protected_005f58a0
        push lock_address
        call network::lock_protected_005f5890
  }
  auto *key = word<void *>(record, 8);
  auto *encoded = word<void *>(record);
  __asm { add esp, 8 }
  session_xor_bytes_005a5820(record, nullptr, const_cast<U *>(packet + 1),
                             encoded, key, 4);
  __asm {push lock_address
        call network::unlock_protected_005f58a0}
  const auto mode = packet[1];
  __asm { add esp, 4 }
  auto *destination = reinterpret_cast<std::uint8_t *>(object) + 0xdc;
  const auto *value = session_engine_values_006f6f64 + mode * 4u;
  __asm {push value
        mov ecx,destination
        call network::store_protected_float_0051c3f0
        fstp st(0)}
  profile = reinterpret_cast<void *>(*incoming);
  *incoming = word<std::uint8_t>(profile, 0x5c);
  __asm {
        mov ebx,incoming
        mov esi,object
        fild dword ptr [ebx]
        mov eax,lock_address
        push eax
        fsub dword ptr [network::particle_merge_offset_006efe7c]
        fmul dword ptr [session_configuration_level_scale_006f53b8]
        fstp dword ptr [esi+108h]
        call network::lock_protected_005f5890
  }
  key = word<void *>(record, 8);
  encoded = word<void *>(record);
  __asm { add esp, 4 }
  session_xor_bytes_005a5820(record, nullptr, const_cast<U *>(incoming),
                             encoded, key, 4);
  __asm {push lock_address
        call network::unlock_protected_005f58a0}
  const auto current_mode = *incoming;
  __asm { add esp, 4 }
  const bool biased = static_cast<std::int32_t>(current_mode) < 2 &&
                      load_integer_record_005a57f0(variant) == 0;
  __asm {mov esi,object
        fld dword ptr [esi+108h]}
  if (biased) {
    __asm fadd dword ptr[session_engine_level_bias_006f6f84]
  }
  __asm { fstp dword ptr [esi+10Ch] }
  const auto heading = word(profile, 0x4c);
  packet[2] = 0;
  packet[1] = (heading >> 26) & 7;
  destination = reinterpret_cast<std::uint8_t *>(object) + 0x260;
  __asm {mov ebx,packet
        mov eax,incoming
        fild qword ptr [ebx+4]
        push eax
        mov ecx,destination
        fmul dword ptr [session_configuration_heading_scale_006f6f80]
        fstp dword ptr [eax]
        call network::store_protected_float_0051c3f0
        fstp st(0)}
  *incoming = word<std::uint8_t>(profile, 0x5d);
  __asm {mov ebx,incoming
        mov esi,object
        mov ecx,destination
        fild dword ptr [ebx]
        fmul qword ptr [session_configuration_speed_scale_006ef7b0]
        fstp dword ptr [esi+114h]
        call load_session_float_0054fb50
        fst dword ptr [esi+110h]
        fld dword ptr [session_engine_track_value_00bdbcf8]
        fsub st(0),st(1)
        mov edx,[esi+2B8h]
        push edx
        fcos
        fmul dword ptr [esi+114h]
        fchs
        fstp dword ptr [esi+118h]
        fld dword ptr [session_engine_track_value_00bdbcf8]
        fsub st(0),st(1)
        fsin
        fmul dword ptr [esi+114h]
        fchs
        fstp dword ptr [esi+11Ch]}
  word(object, 0x154) = word(profile, 0x40);
  __asm { fstp st(0) }
  const auto selected = load_integer_record_005a57f0(record);
  const auto sequence = word(profile, 0x40);
  packet[2] = 0;
  packet[1] = selected + sequence;
  destination = reinterpret_cast<std::uint8_t *>(object) + 0xdc;
  __asm {mov ebx,packet
        mov eax,incoming
        mov ecx,destination
        fild qword ptr [ebx+4]
        fstp dword ptr [eax]
        call load_session_float_0054fb50
        mov ebx,incoming
        mov esi,object
        fadd dword ptr [ebx]
        fadd dword ptr [esi+110h]
        fadd dword ptr [esi+10Ch]
        fadd dword ptr [esi+108h]
        fadd dword ptr [esi+114h]
        call _ftol
        push eax
        call seed_random_005f5650
        mov esi,object
        push dword ptr [esi+2B8h]
        call random_uniform_005f56b0
        fmul qword ptr [random_five_006ed050]
        add esp,0Ch
        call _ftol
        mov ebx,incoming
        mov [ebx],eax
        push ebx
        mov ecx,object
        add ecx,84h
        call SessionEngineInteger::store_005a5620
        mov ecx,object
        call load_session_float_0054fb50
        push ecx
        mov ecx,object
        add ecx,2Ch
        fstp dword ptr [esp]
        call load_session_float_0054fb50
        fmul dword ptr [session_engine_response_input_006f6f7c]
        push ecx
        fstp dword ptr [esp]
        mov esi,object
        push dword ptr [esi+10Ch]
        call session_engine_response_005a3ba0
        mov esi,object
        fstp dword ptr [esi+124h]
        add esp,0Ch}
}
} // namespace

// Main 005A3C00, 1,275 bytes. Retain the twelve-byte scratch and actual public
// word.
__declspec(naked) void
ServerSessionConfiguration::apply_005a3c00(const void *) {
  __asm {
        sub esp,0Ch
        lea eax,[esp+10h]
        mov edx,esp
        push edx
        push eax
        push ecx
        call configure_packet
        add esp,0Ch
        add esp,0Ch
        ret 4
  }
}
} // namespace nr2003::core
#else
#include "game_main.h"
#include "game_server_session_configure.h"
#include "network/context_protected_values.h"
#include "protected_integer_lifecycle_internal.h"
#include "random.h"
#include "x87_integer.h"
#include "x87_trig.h"

namespace nr2003::server {
namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;
using core::binding_add_float;
using core::binding_load_float;
using core::binding_store_float;
using core::binding_subtract_float;
using core::integer_lifecycle_detail::word;

// Server .rdata: polynomial, mode table, then response and conversion scales.
constexpr float engine_parameters_006f5f50[]{
    611.0f,          0x1.b7a9fcp+4f,
    0x1.8c32cap+1f,  -0x1.a5119cp-6f,
    0x1.d7dbf4p-11f, 0.0f,
    0x1.99999ap-4f,  0.5f,
    0x1.ccccccp-1f,  0x1.593e60p-10f,
    0x1.c8a7a4p-9f,  0x1.a750f6p+11f,
    0x1.921fap-1f,   28.0f,
};
constexpr auto &response_drag_006f5f74 = engine_parameters_006f5f50[9];
constexpr auto &response_scale_006f5f78 = engine_parameters_006f5f50[10];
constexpr auto &response_input_006f5f7c = engine_parameters_006f5f50[11];
constexpr auto &heading_scale_006f5f80 = engine_parameters_006f5f50[12];
constexpr auto &level_bias_006f5f84 = engine_parameters_006f5f50[13];
constexpr float level_offset_006eee7c = 32.0f;
constexpr float level_scale_006f43b8 = 0x1.1c71c8p-1f;
constexpr float response_bias_006ed350 = 0x1.112666p+8f;
constexpr double speed_scale_006ee7b0 = 0x1.c9ba5e353f7cfp-2;
constexpr double random_five_006ec050 = 5.0;

constexpr Byte *server_cell(Word address) {
  return server_zero_state_00760000 + (address - 0x00760000u);
}

constexpr auto *integer_storage = server_cell(0x00f6db78);
constexpr auto *integer_ready = server_cell(0x00f71199);
constexpr auto *integer_mask = server_cell(0x00f7118c);
constexpr auto *track_misc_info_1 = server_cell(0x00bdad68);
} // namespace

network::ProtectedPool *integer_pool() {
  return reinterpret_cast<network::ProtectedPool *>(server_cell(0x00f6db60));
}

static Word timestamp_low() { return static_cast<Word>(rdtsc_005cf80c()); }

static void report_integer_fault() {
  Word fault;
  do {
    fault = timestamp_low();
    *protected_values::fault() = fault;
  } while (!fault);
}

// Server 005A5390, 005A5480 and 004F62E0 write width, backing, then count
// on the inline cold path instead of clearing the descriptor first.
void initialize_inline_protected_pool(network::ProtectedPool *descriptor,
                                      Byte *storage,
                                      std::int32_t payload_size) {
  auto *pool = static_cast<volatile network::ProtectedPool *>(descriptor);
  pool->cell_width = 4;
  pool->buckets = reinterpret_cast<network::ProtectedPoolBucket *>(storage);
  pool->bucket_count = 5;
  Word index = 0;
  do {
    const Word offset = index * 12u;
    word(pool->buckets, offset) = 0xffffffffu;
    word(pool->buckets, offset + 8u) = 0;
    word(pool->buckets, offset + 4u) = 0;
    ++index;
  } while (static_cast<std::int32_t>(index) < pool->bucket_count);
  const auto width = pool->cell_width;
  Word cursor = reinterpret_cast<Word>(storage) + 0x3cu;
  const Word end = cursor + static_cast<Word>((payload_size / width) * width);
  index = 0;
  while (cursor < end) {
    const Word offset = index * 12u;
    const Word next = word(pool->buckets, offset + 8u);
    word(reinterpret_cast<void *>(cursor)) = next;
    word(pool->buckets, offset + 8u) = cursor;
    const Word count = word(pool->buckets, offset + 4u);
    word(pool->buckets, offset + 4u) = count + 1u;
    const auto step = pool->cell_width;
    const auto buckets = static_cast<Word>(pool->bucket_count);
    cursor += static_cast<Word>(step);
    if (++index == buckets)
      index = 0;
  }
}

// Server 005A4C20: leaf pool initialization, inline allocation, direct
// timestamp.
void initialize_integer_record_005a4c20(Byte *record) {
  auto *const pool = integer_pool();
  if (!word<Byte>(integer_ready)) {
    core::initialize_integer_pool_005a5db0(pool, nullptr, integer_storage,
                                           0x600, 5);
    word<Byte>(integer_ready) = 1;
    word(integer_mask) = timestamp_low();
  }
  using core::integer_lifecycle_detail::allocate_cell;
  word<Word *>(record, 8) = allocate_cell(pool, word<std::int32_t>(pool, 4));
  word<Word *>(record) = allocate_cell(pool, word<std::int32_t>(pool, 4));
  auto *check = allocate_cell(pool, word<std::int32_t>(pool, 4));
  auto *const key = word<Word *>(record, 8);
  word<Word *>(record, 4) = check;
  word(key) = timestamp_low();
  auto *const seeded_key = word<Word *>(record, 8);
  auto *encoded = word<Word *>(record);
  word(encoded) = word(seeded_key);
  encoded = word<Word *>(record);
  const Word mask = word(integer_mask);
  check = word<Word *>(record, 4);
  word(check) = word(encoded) ^ mask;
  InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION *>(record + 0xc));
}

// Server 005A3400: +128 uses 005A5390 and the out-of-line allocation/refill
// leaves.
void initialize_session_integer_record(Byte *record) {
  auto *const pool = integer_pool();
  if (!word<Byte>(integer_ready)) {
    initialize_inline_protected_pool(pool, integer_storage, 0x5c4);
    word<Byte>(integer_ready) = 1;
    word(integer_mask) = timestamp_low();
  }
  word<Word *>(record, 8) = core::allocate_integer_cell_005a5c30(pool);
  word<Word *>(record) = core::allocate_integer_cell_005a5c30(pool);
  word<Word *>(record, 4) = core::allocate_integer_cell_005a5c30(pool);
  refill_key_004f63d0(record, nullptr, word<Word *>(record, 8),
                      4); // Same body as 005A5700.
  auto *const key = word<Word *>(record, 8);
  auto *encoded = word<Word *>(record);
  word(encoded) = word(key);
  encoded = word<Word *>(record);
  auto *const check = word<Word *>(record, 4);
  const Word mask = word(integer_mask); // 005A5330, one DWORD.
  word(check) = mask ^ word(encoded);
  InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION *>(record + 0xc));
}

namespace {

__declspec(noinline) Word *__fastcall
relocate_integer_cell_005a5480(void *receiver, void *edx, Word *cell) {
  // Keep the stack operand in the ABI even though the body reads it by address.
  __asm__ volatile("" : : "g"(edx), "g"(cell));
  auto *home = reinterpret_cast<volatile Word *>(
      static_cast<Byte *>(__builtin_frame_address(0)) + 8);
  auto *pool = integer_pool();
  if (word<Byte>(integer_ready) == 0) {
    initialize_inline_protected_pool(pool, integer_storage, 0x5c4);
    word<Byte>(integer_ready) = 1;
    refill_key_004f63d0(receiver, nullptr, integer_mask, 4);
  }
  auto *old = reinterpret_cast<Word *>(*home);
  const Word saved = word(old);
  auto *replacement = core::integer_lifecycle_detail::allocate_cell(
      pool, word<std::int32_t>(pool, 4), home);
  core::integer_lifecycle_detail::free_cell(pool, old, 0x180,
                                            word<std::int32_t>(pool, 4), home);
  word(replacement) = saved;
  return replacement;
}

void relocate_stored_integer(void *record, Word offset) {
  const auto ready = word<Byte>(integer_ready);
  auto *old = word<Word *>(record, offset);
  auto *pool = integer_pool();
  if (!ready) {
    core::initialize_integer_pool_005a5db0(pool, nullptr, integer_storage,
                                           0x600, 5);
    word<Byte>(integer_ready) = 1;
    if (offset == 4)
      word(integer_mask) = timestamp_low();
    else
      refill_key_004f63d0(record, nullptr, integer_mask, 4);
  }
  const Word saved = word(old);
  auto *replacement = core::allocate_integer_cell_005a5c30(pool);
  core::free_integer_cell_005a5cd0(pool, nullptr, old);
  word(replacement) = saved;
  word<Word *>(record, offset) = replacement;
}
} // namespace

// 005A5130 reloads the public input pointer after unlocking.
__declspec(noinline) Word __fastcall
store_integer_005a5130(void *record, void *edx, const Word *source) {
  __asm__ volatile("" : : "g"(edx), "g"(source));
  auto *home = reinterpret_cast<volatile Word *>(
      static_cast<Byte *>(__builtin_frame_address(0)) + 8);
  auto *lock = static_cast<Byte *>(record) + 12;
  lock_protected_005f53a0(lock);
  auto *check = word<Word *>(record, 4);
  const Word mask = word(integer_mask);
  auto *encoded = word<Word *>(record);
  volatile Word decoded = word(check) ^ mask;
  if (decoded != word(encoded))
    report_integer_fault();
  if ((timestamp_low() & 0x3fu) == 0) {
    auto *key = word<Word *>(record, 8);
    word(key) = timestamp_low();
  }
  auto *key = word<Word *>(record, 8);
  encoded = word<Word *>(record);
  const Word key_value = word(key);
  const auto *input = reinterpret_cast<const volatile Word *>(*home);
  word(encoded) = key_value ^ *input;
  encoded = word<Word *>(record);
  const Word current_mask = word(integer_mask);
  check = word<Word *>(record, 4);
  word(check) = word(encoded) ^ current_mask;
  if ((timestamp_low() & 0x3ffu) == 0)
    relocate_stored_integer(record, 8);
  if ((timestamp_low() & 0x1ffu) == 0)
    relocate_stored_integer(record, 0);
  if ((timestamp_low() & 0x7ffu) == 0)
    relocate_stored_integer(record, 4);
  unlock_protected_005f53b0(lock);
  return *reinterpret_cast<const volatile Word *>(*home);
}

namespace {

__declspec(noinline) Word __fastcall load_integer_005a5300(void *record) {
  auto *lock = static_cast<Byte *>(record) + 12;
  lock_protected_005f53a0(lock);
  auto *key = word<Word *>(record, 8);
  auto *encoded = word<Word *>(record);
  const Word value = word(encoded);
  const Word decoded = value ^ word(key);
  unlock_protected_005f53b0(lock);
  return decoded;
}

// 005A5330 is the byte-identical, state-free XOR primitive.
void xor_word(void *record, void *output, const void *left, const void *right) {
  core::session_xor_bytes_005a5820(record, nullptr, output, left, right, 4);
}

void write_inlined_integer(void *record, volatile Word &scratch,
                           const volatile Word &input) {
  auto *lock = static_cast<Byte *>(record) + 12;
  lock_protected_005f53a0(lock);
  auto *check = word<Word *>(record, 4);
  xor_word(record, const_cast<Word *>(&scratch), check, integer_mask);
  auto *encoded = word<Word *>(record);
  const Word decoded = scratch;
  if (decoded != word(encoded))
    report_integer_fault();
  if ((timestamp_low() & 0x3fu) == 0) {
    refill_key_004f63d0(record, nullptr, word<Word *>(record, 8), 4);
  }
  auto *key = word<Word *>(record, 8);
  encoded = word<Word *>(record);
  xor_word(record, encoded, const_cast<const Word *>(&input), key);
  encoded = word<Word *>(record);
  check = word<Word *>(record, 4);
  xor_word(record, check, integer_mask, encoded);
  if ((timestamp_low() & 0x3ffu) == 0)
    word<Word *>(record, 8) = relocate_integer_cell_005a5480(
        record, nullptr, word<Word *>(record, 8));
  if ((timestamp_low() & 0x1ffu) == 0)
    word<Word *>(record) =
        relocate_integer_cell_005a5480(record, nullptr, word<Word *>(record));
  if ((timestamp_low() & 0x7ffu) == 0)
    word<Word *>(record, 4) = relocate_integer_cell_005a5480(
        record, nullptr, word<Word *>(record, 4));
  unlock_protected_005f53b0(lock);
}

void decode_integer_into(void *record, volatile Word &output) {
  auto *lock = static_cast<Byte *>(record) + 12;
  lock_protected_005f53a0(lock);
  auto *key = word<Word *>(record, 8);
  auto *encoded = word<Word *>(record);
  xor_word(record, const_cast<Word *>(&output), encoded, key);
  unlock_protected_005f53b0(lock);
}

#pragma pack(push, 1)
struct ProfileWord {
  Word value;
};
#pragma pack(pop)

Word profile_word(const volatile Byte *profile, Word offset) {
  return reinterpret_cast<const volatile ProfileWord *>(profile + offset)
      ->value;
}

struct IntegerPair {
  Word low, high;
};
struct ConfigurationScratch {
  Word first;
  IntegerPair second;
};
static_assert(sizeof(ConfigurationScratch) == 12);

__attribute__((always_inline)) inline long double
load_signed_word(const volatile Word &source) {
  long double value;
  __asm__ volatile("fildl %1" : "=t"(value) : "m"(source));
  return value;
}

__attribute__((always_inline)) inline long double
load_signed_pair(const volatile IntegerPair &source) {
  long double value;
  __asm__ volatile("fildll %1" : "=t"(value) : "m"(source));
  return value;
}

__attribute__((always_inline)) inline long double
multiply_float(long double value, const volatile float &factor) {
  __asm__ volatile("fmuls %1" : "+t"(value) : "m"(factor));
  return value;
}

__attribute__((always_inline)) inline long double
multiply_double(long double value, const volatile double &factor) {
  __asm__ volatile("fmull %1" : "+t"(value) : "m"(factor));
  return value;
}

__declspec(noinline) long double __cdecl
session_engine_polynomial_005a36f0(volatile float level) {
  auto value = binding_load_float(engine_parameters_006f5f50[4]);
  for (int i = 3; i >= 0; --i) {
    value = multiply_float(value, level);
    value = binding_add_float(value, engine_parameters_006f5f50[i]);
  }
  return value;
}

__declspec(noinline) long double __cdecl
session_engine_response_005a36b0(volatile float level, volatile float pressure,
                                 volatile float amplitude) {
  binding_store_float(
      const_cast<float *>(&pressure),
      multiply_float(binding_load_float(pressure), response_scale_006f5f78));
  auto value =
      multiply_float(session_engine_polynomial_005a36f0(level), amplitude);
  value = multiply_float(value, response_drag_006f5f74);
  __asm__ volatile("fsubrs %1" : "+t"(value) : "m"(pressure));
  const auto divisor =
      binding_add_float(binding_load_float(level), response_bias_006ed350);
  return value / divisor;
}

void write_sampled_weather(Byte *record, long double sample) {
  float value;
  binding_store_float(&value, sample);
  auto *const lock = record + 0xc;
  auto *const mask = protected_values::mask();
  lock_protected_005f53a0(lock);
  Word check;
  xor_word(record, &check, word<void *>(record, 4), mask);
  if (check != word(word<void *>(record))) {
    Word stamp;
    do {
      stamp = timestamp_low();
      *protected_values::fault() = stamp;
    } while (stamp == 0);
  }
  if ((timestamp_low() & 0x3fu) == 0)
    refill_key_004f63d0(record, nullptr, word<void *>(record, 8), 4);
  auto *const key = word<void *>(record, 8);
  xor_word(record, word<void *>(record), &value, key);
  auto *const encoded = word<void *>(record);
  xor_word(record, word<void *>(record, 4), mask, encoded);
  if ((timestamp_low() & 0x3ffu) == 0)
    word<void *>(record, 8) =
        relocate_protected_0051c0e0(record, nullptr, word<void *>(record, 8));
  if ((timestamp_low() & 0x1ffu) == 0)
    word<void *>(record) =
        relocate_protected_0051c0e0(record, nullptr, word<void *>(record));
  if ((timestamp_low() & 0x7ffu) == 0)
    word<void *>(record, 4) =
        relocate_protected_0051c0e0(record, nullptr, word<void *>(record, 4));
  unlock_protected_005f53b0(lock);
}

void store_weather(Byte *record, long double value) {
  float rounded;
  binding_store_float(&rounded, value);
  store_protected_float_0051bf00(record, nullptr, &rounded);
}

long double normal_weather_005a4180(float mean, float spread, Word source) {
  auto sample = core::server_random_normal_005f51f0(source);
  return binding_add_float(multiply_float(sample, spread), mean);
}
} // namespace

// Server 005A3C10. The session/key words are added as integers before seeding.
void __fastcall phase_four_provider_005a3c10(void *receiver, void *,
                                             Word session, Word key,
                                             void *environment) {
  auto *const engine = static_cast<Byte *>(receiver);
  volatile Word fixed_conditions;
  decode_integer_into(engine + 0x128, fixed_conditions);
  if (fixed_conditions == 1)
    return;

  const auto stream = [&] { return word<Word>(engine, 0x2b8); };
  core::seed_server_random_005f5160(
      static_cast<std::int32_t>((session & ~1u) + key), stream());
  const auto sample = [&](Word mean_offset, Word spread_offset) {
    const auto source = stream();
    const auto spread = word<float>(environment, spread_offset);
    const auto mean = word<float>(environment, mean_offset);
    return normal_weather_005a4180(mean, spread, source);
  };
  write_sampled_weather(engine + 0x158, sample(0, 4));
  const auto first_temperature = load_session_float_0054f660(engine + 0x158);
  const auto second_source = stream();
  const auto second_spread = word<float>(environment, 4);
  const auto second_offset =
      normal_weather_005a4180(0.0f, second_spread, second_source);
  write_sampled_weather(engine + 0x184,
                        first_temperature - __builtin_fabsl(second_offset));
  write_sampled_weather(engine + 0x28c, __builtin_fabsl(sample(0xc, 0x10)));

  const auto reference = load_session_float_0054f660(engine + 0x260);
  store_weather(engine + 0x1b0,
                binding_load_float(word<float>(track_misc_info_1)) - reference);
  static constexpr double wind_turn = 0x1.921fb53c8d4f1p+2;
  static constexpr double wind_speed = 6.0;
  static constexpr float wind_factor = 0.3f;
  static constexpr float wind_base = 3.0f;
  store_weather(engine + 0x1dc,
                multiply_double(core::server_random_uniform_005f51c0(stream()),
                                wind_turn));
  store_weather(engine + 0x208,
                multiply_double(core::server_random_uniform_005f51c0(stream()),
                                wind_speed));
  const long double wind_draw = core::server_random_uniform_005f51c0(stream());
  const auto wind_scale = binding_add_float(
      multiply_float(binding_load_float(word<float>(environment, 0xc)),
                     wind_factor),
      wind_base);
  store_weather(engine + 0x234, wind_scale * wind_draw);

  auto *const mode = engine + 0xb0;
  const auto choose_mode = [&] {
    const auto draw = core::server_random_uniform_005f51c0(stream());
    return word<float>(environment, 0x18) < draw ? 2u : 0u;
  };
  const auto initial_mode = choose_mode();
  store_integer_005a5130(mode, nullptr, &initial_mode);
  if ((session & 1u) &&
      core::server_random_uniform_005f51c0(stream()) < 0x1.99999ap-2) {
    const auto alternate_mode = choose_mode();
    store_integer_005a5130(mode, nullptr, &alternate_mode);
  }
  volatile Word selected_mode;
  decode_integer_into(mode, selected_mode);
  store_protected_float_0051bf00(
      engine + 0xdc, nullptr, engine_parameters_006f5f50 + 5 + selected_mode);
}

// Server 005A3710, 1,275 bytes. The public pointer word becomes scratch.
__declspec(noinline) void
ServerSessionConfiguration::apply_005a3710(const void *) {
  auto *const incoming = reinterpret_cast<volatile Word *>(
      static_cast<Byte *>(__builtin_frame_address(0)) + 8);
  auto *const object = reinterpret_cast<Byte *>(this);
  auto *profile = reinterpret_cast<const volatile Byte *>(*incoming);
  volatile ConfigurationScratch scratch;

  scratch.second.low = profile_word(profile, 0x54);
  write_inlined_integer(object + 0x128, scratch.first, scratch.second.low);
  scratch.first = (profile_word(profile, 0x48) >> 1) & 1u;
  auto *const variant = object + 0x2bc;
  write_inlined_integer(variant, scratch.second.low, scratch.first);
  scratch.first = profile_word(profile, 0x58);
  auto *const mode_record = object + 0xb0;
  write_inlined_integer(mode_record, scratch.second.low, scratch.first);

  decode_integer_into(mode_record, scratch.second.low);
  const Word mode = scratch.second.low;
  auto *const mode_float = object + 0xdc;
  const Word table = reinterpret_cast<Word>(engine_parameters_006f5f50 + 5);
  store_protected_float_0051bf00(
      mode_float, nullptr, reinterpret_cast<const float *>(table + 4u * mode));

  profile = reinterpret_cast<const volatile Byte *>(*incoming);
  *incoming = profile[0x5c];
  auto level = binding_subtract_float(load_signed_word(*incoming),
                                      level_offset_006eee7c);
  binding_store_float(object + 0x108,
                      multiply_float(level, level_scale_006f43b8));
  decode_integer_into(mode_record, *incoming);
  const bool biased = static_cast<std::int32_t>(*incoming) < 2 &&
                      load_integer_005a5300(variant) == 0;
  level = binding_load_float(word<float>(object, 0x108));
  if (biased)
    level = binding_add_float(level, level_bias_006f5f84);
  binding_store_float(object + 0x10c, level);

  const Word heading_flags = profile_word(profile, 0x4c);
  scratch.second.high = 0;
  scratch.second.low = (heading_flags >> 26) & 7u;
  auto *const heading_record = object + 0x260;
  auto *const incoming_float =
      reinterpret_cast<float *>(const_cast<Word *>(incoming));
  binding_store_float(
      incoming_float,
      multiply_float(load_signed_pair(scratch.second), heading_scale_006f5f80));
  store_protected_float_0051bf00(heading_record, nullptr, incoming_float);

  *incoming = profile[0x5d];
  binding_store_float(
      object + 0x114,
      multiply_double(load_signed_word(*incoming), speed_scale_006ee7b0));
  const long double heading = load_session_float_0054f660(heading_record);
  binding_store_float(object + 0x110, heading);
  const auto angle_cos =
      binding_load_float(word<float>(track_misc_info_1)) - heading;
  const auto seed_stream = word(object, 0x2b8);
  binding_store_float(object + 0x118,
                      -multiply_float(core::binding_cos(angle_cos),
                                      word<float>(object, 0x114)));
  const auto angle_sin =
      binding_load_float(word<float>(track_misc_info_1)) - heading;
  binding_store_float(object + 0x11c,
                      -multiply_float(core::binding_sin(angle_sin),
                                      word<float>(object, 0x114)));
  word(object, 0x154) = profile_word(profile, 0x40);

  const Word selected = load_integer_005a5300(mode_record);
  const Word sequence = profile_word(profile, 0x40);
  scratch.second.high = 0;
  scratch.second.low = selected + sequence;
  binding_store_float(incoming_float, load_signed_pair(scratch.second));
  long double seed = load_session_float_0054f660(mode_float);
  seed =
      binding_add_float(seed, *static_cast<volatile float *>(incoming_float));
  seed = binding_add_float(seed, word<float>(object, 0x110));
  seed = binding_add_float(seed, word<float>(object, 0x10c));
  seed = binding_add_float(seed, word<float>(object, 0x108));
  seed = binding_add_float(seed, word<float>(object, 0x114));
  core::seed_server_random_005f5160(
      static_cast<std::int32_t>(core::binding_truncate_integer(seed)),
      seed_stream);
  const auto sample = core::server_random_uniform_005f51c0(word(object, 0x2b8));
  *incoming = static_cast<Word>(core::binding_truncate_integer(
      multiply_double(sample, random_five_006ec050)));
  store_integer_005a5130(object + 0x84, nullptr,
                         const_cast<const Word *>(incoming));

  float response_amplitude;
  binding_store_float(&response_amplitude, load_session_float_0054f660(object));
  const long double response_input = load_session_float_0054f660(object + 0x2c);
  float response_pressure;
  binding_store_float(&response_pressure,
                      multiply_float(response_input, response_input_006f5f7c));
  const auto response_level = word<float>(object, 0x10c);
  const auto response = session_engine_response_005a36b0(
      response_level, response_pressure, response_amplitude);
  binding_store_float(object + 0x124, response);
}
} // namespace nr2003::server
#endif
