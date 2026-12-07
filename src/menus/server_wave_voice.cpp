#include "../platform/ptr32.h"
#include "core/session_model_geometry.h"
#include "runtime/rts_startup.h"
#include "sound_dispatch_voice.h"
#include "view_manager_pump.h"
#include "wave_input.h"
#include "wave_voice_fields.h"
#include "wave_voice_mono_22050.h"
#include "wave_voice_mono_22050_16.h"
#include "wave_voice_mono_5500.h"
#include "wave_voice_stereo_22050_16.h"

#include <cmath>
#include <cstring>

#include <intrin.h>

// Use the RTS code thunk at stock 005CF7DC, not the import address cell.
extern "C" void __cdecl server_pcm_rts_mem_free(void *);
#pragma comment(linker, "/alternatename:_server_pcm_rts_mem_free=?_memFree@@YAXPAX@Z")

namespace nr2003::server {
using namespace menus;

extern WaveVoicePool *wave_voice_pool_00a564a0;
extern void *const wave_voice_table_006f2938[11];
extern void *const pcm_voice_table_006f29f4[13];
extern void *const callback_voice_table_006f2c0c[13];
void __cdecl pure_call_006c45d0();

// Server 004F2D00 and 004F2D20 use the published voice pool.
static WaveVoice *allocate_callback_voice_004f2d00() {
  return pop_wave_pool_item<WaveVoice>(
      *static_cast<WaveVoicePool *volatile &>(wave_voice_pool_00a564a0));
}

static void free_callback_voice_004f2d20(WaveVoice *voice) {
  return_wave_pool_item(
      *static_cast<WaveVoicePool *volatile &>(wave_voice_pool_00a564a0), voice);
}

namespace {
extern const WaveWord voice_root_multiplier_006f29ec;

template <class T>
volatile T &voice_field_at(void *base, std::size_t offset) {
  return *reinterpret_cast<volatile T *>(
      static_cast<std::uint8_t *>(base) + offset);
}

float float_from_word(const void *raw) {
  float value = 0.0f;
  std::memcpy(&value, raw, sizeof(value));
  return value;
}
}

// Server 004EC9F0.
static float __fastcall voice_unit_004ec9f0(WaveVoice *) {
  return float_from_word(&session_one_006e87d8);
}

// Server 004ECAD0: clamp [0, 1] preserving NaN, store scale and sqrt(scale)*10.
static void __fastcall set_voice_scale_004ecad0(WaveVoice *voice, void *,
                                                WaveWord raw) {
  const float zero = float_from_word(&session_zero_006e9454);
  const float one = float_from_word(&session_one_006e87d8);
  const float value = float_from_word(&raw);
  float clamped = value;
  if (value < zero) {
    clamped = zero;
  } else if (value > one) {
    clamped = one;
  }
  voice_field_at<float>(voice, 8) = clamped;
  const float multiplier = float_from_word(&voice_root_multiplier_006f29ec);
  voice_field_at<float>(voice, 0x0c) = static_cast<float>(
      std::sqrt(static_cast<double>(clamped)) * static_cast<double>(multiplier));
}

namespace {
const WaveWord voice_root_multiplier_006f29ec = 0x41200000u;
}

// Server 004ECAA0.
WaveVoice *__fastcall initialize_voice_base_004ecaa0(WaveVoice *voice, void *,
                                                     WaveWord scale,
                                                     WaveWord flag) {
  voice_field_at<WaveWord>(voice, 4) = flag;
  voice->table = const_cast<void **>(wave_voice_table_006f2938);
  set_voice_scale_004ecad0(voice, nullptr, scale);
  return voice;
}

// Server 004ED680.
static WaveVoice *__fastcall initialize_pcm_voice_004ed680(WaveVoice *voice,
                                                           void *,
                                                           WaveWord scale,
                                                           WaveBuffer buffer,
                                                           WaveWord argument) {
  initialize_voice_base_004ecaa0(voice, nullptr, scale, 0);
  auto *block = buffer.block;
  voice->input.block = block;
  if (block != nullptr) {
    ++voice_field_at<std::uint32_t>(block, 0);
  }
  auto *cursor = reinterpret_cast<std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(block) + 8u);
  voice->data = cursor;
  voice_field_at<std::uint32_t>(voice, 0x20) = 0;
  voice_field_at<std::uint32_t>(voice, 0x24) = 0;
  voice_field_at<std::uint8_t>(voice, 0x28) = 0;
  voice_field_at<std::uint16_t>(voice, 0x29) = 0;
  voice_field_at<std::uint16_t>(voice, 0x2b) = 0;
  voice_field_at<std::uint8_t>(voice, 0x2d) = static_cast<std::uint8_t>(argument & 0xffu);
  voice->table = const_cast<void **>(pcm_voice_table_006f29f4);
  voice_field_at<std::uint8_t *>(voice, 0x18) = cursor;
  if (block != nullptr) {
    if (--voice_field_at<std::uint32_t>(block, 0) == 0) {
      server_pcm_rts_mem_free(block);
    }
  }
  return voice;
}

#pragma runtime_checks("", off)
__declspec(noinline) static WaveVoice *__fastcall
initialize_callback_voice_004f2b80(WaveVoice *voice, void *, WaveWord, WaveWord,
                                   void *) {
  const auto *const homes =
      static_cast<const volatile WaveWord *>(_AddressOfReturnAddress()) + 1;
  const auto argument = homes[1];
  const auto scale = homes[0];
  initialize_pcm_voice_004ed680(voice, nullptr, scale, WaveBuffer{nullptr},
                                argument);
  initialize_callback_fields(voice,
                             const_cast<void **>(callback_voice_table_006f2c0c),
                             reinterpret_cast<void *>(homes[2]));
  return voice;
}
#pragma runtime_checks("", restore)

// Server 004ED650, called by the streaming source startup.
void *__cdecl create_callback_voice_004ed650(WaveWord scale, WaveWord argument,
                                             void *source, WaveWord) {
  auto *const voice = allocate_callback_voice_004f2d00();
  return voice ? initialize_callback_voice_004f2b80(voice, nullptr, scale,
                                                    argument, source)
               : nullptr;
}

static void __fastcall dispose_pcm_voice_004ed6e0(WaveVoice *voice) {
  dispose_pcm_fields<::_memFree, free_compressed_state_004f08b0>(
      voice, const_cast<void **>(wave_voice_table_006f2938),
      const_cast<void **>(pcm_voice_table_006f29f4));
}

static void __fastcall dispose_callback_voice_004f2bc0(WaveVoice *voice) {
  dispose_callback_fields(voice,
                          const_cast<void **>(callback_voice_table_006f2c0c));
  dispose_pcm_voice_004ed6e0(voice);
}

#pragma runtime_checks("", off)
__declspec(noinline) static WaveVoice *__fastcall
destroy_voice_base_004eca20(WaveVoice *voice, void *, std::uint8_t) {
  const auto *const flag = reinterpret_cast<const volatile std::uint8_t *>(
                               _AddressOfReturnAddress()) +
                           4;
  const auto captured = *flag;
  static_cast<volatile WaveVoice *>(voice)->table =
      const_cast<void **>(wave_voice_table_006f2938);
  if (captured & 1)
    ::_memFree(voice);
  return voice;
}

__declspec(noinline) static WaveVoice *__fastcall
destroy_pcm_voice_004edc70(WaveVoice *voice, void *, std::uint8_t) {
  dispose_pcm_voice_004ed6e0(voice);
  const auto *const flag = reinterpret_cast<const volatile std::uint8_t *>(
                               _AddressOfReturnAddress()) +
                           4;
  if ((*flag & 1) && voice)
    ::_memFree(voice);
  return voice;
}

__declspec(noinline) static WaveVoice *__fastcall
destroy_callback_voice_004f2db0(WaveVoice *voice, void *, std::uint8_t) {
  dispose_callback_voice_004f2bc0(voice);
  const auto *const flag = reinterpret_cast<const volatile std::uint8_t *>(
                               _AddressOfReturnAddress()) +
                           4;
  if (*flag & 1)
    free_callback_voice_004f2d20(voice);
  return voice;
}
#pragma runtime_checks("", restore)

static WaveVoice *__fastcall
clone_callback_voice_004f2bf0(WaveVoice *original) {
  auto *const copy = allocate_callback_voice_004f2d00();
  if (copy)
    copy_callback_fields(copy, original,
                         const_cast<void **>(wave_voice_table_006f2938),
                         const_cast<void **>(callback_voice_table_006f2c0c));
  // The native code calls the source clone even when the pool is empty.
  copy_callback_source_field(
      copy, reinterpret_cast<void *>(
                static_cast<volatile WaveVoice *>(original)->unknown_1c));
  return copy;
}

void *const wave_voice_table_006f2938[] = {
    reinterpret_cast<void *>(destroy_voice_base_004eca20),
    reinterpret_cast<void *>(pure_call_006c45d0),
    reinterpret_cast<void *>(pure_call_006c45d0),
    reinterpret_cast<void *>(pure_call_006c45d0),
    reinterpret_cast<void *>(pure_call_006c45d0),
    reinterpret_cast<void *>(pure_call_006c45d0),
    reinterpret_cast<void *>(pure_call_006c45d0),
    reinterpret_cast<void *>(pure_call_006c45d0),
    reinterpret_cast<void *>(voice_unit_004ec9f0),
    reinterpret_cast<void *>(voice_false_004ecef0),
    reinterpret_cast<void *>(voice_true_004ecf00)};

void *const pcm_voice_table_006f29f4[] = {
    reinterpret_cast<void *>(destroy_pcm_voice_004edc70),
    reinterpret_cast<void *>(pure_call_006c45d0),
    reinterpret_cast<void *>(pure_call_006c45d0),
    reinterpret_cast<void *>(pure_call_006c45d0),
    reinterpret_cast<void *>(pure_call_006c45d0),
    reinterpret_cast<void *>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void *>(pure_call_006c45d0),
    reinterpret_cast<void *>(pure_call_006c45d0),
    reinterpret_cast<void *>(voice_unit_004ec9f0),
    reinterpret_cast<void *>(voice_false_004ecef0),
    reinterpret_cast<void *>(voice_true_004ecf00),
    reinterpret_cast<void *>(pcm_one_004ee140),
    reinterpret_cast<void *>(pcm_one_004ee150)};

void *const callback_voice_table_006f2c0c[] = {
    reinterpret_cast<void *>(destroy_callback_voice_004f2db0),
    reinterpret_cast<void *>(clone_callback_voice_004f2bf0),
    reinterpret_cast<void *>(callback_voice_duration_004f31a0),
    reinterpret_cast<void *>(read_callback_voice_004f3230),
    reinterpret_cast<void *>(seek_callback_voice_004f3260),
    reinterpret_cast<void *>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void *>(callback_voice_noop_004f3280),
    reinterpret_cast<void *>(callback_voice_zero_004f3290),
    reinterpret_cast<void *>(voice_unit_004ec9f0),
    reinterpret_cast<void *>(voice_false_004ecef0),
    reinterpret_cast<void *>(voice_true_004ecf00),
    reinterpret_cast<void *>(pcm_one_004ee140),
    reinterpret_cast<void *>(pcm_one_004ee150)};

namespace {

extern void *const stereo_22050_16_voice_table_006f2a6c[13];
extern void *const mono_22050_16_voice_table_006f2aa0[13];
extern void *const mono_22050_voice_table_006f2ad4[13];
extern void *const mono_5500_voice_table_006f2b08[13];
extern void *const mono_11025_voice_table_006f2b3c[13];

volatile WaveVoicePool &sample_voice_pool() {
  return *static_cast<WaveVoicePool *volatile &>(wave_voice_pool_00a564a0);
}

WaveVoice *initialize_sample_voice(WaveVoice *voice, void *const *table,
                                   const volatile WaveWord *homes) {
  const auto flags = homes[2];
  WaveBuffer copy;
  const auto *const input = reinterpret_cast<const WaveBuffer *>(
      const_cast<const WaveWord *>(homes + 1));
  copy_wave_buffer_004edc30(&copy, nullptr, input);
  initialize_pcm_voice_004ed680(voice, nullptr, homes[0], copy, flags);

  auto *const block = reinterpret_cast<WaveBlock *>(homes[1]);
  static_cast<volatile WaveVoice *>(voice)->table = const_cast<void **>(table);
  if (block) {
    auto &references = static_cast<volatile WaveBlock *>(block)->references;
    references = references - 1;
    if (!references)
      ::_memFree(block);
  }
  return voice;
}

template <auto &Table>
WaveVoice *__fastcall clone_sample_voice(WaveVoice *original) {
  auto *const copy = pop_wave_pool_item<WaveVoice>(sample_voice_pool());
  // The callback and sample clones copy the same packed voice fields.
  if (copy)
    copy_callback_fields(copy, original,
                         const_cast<void **>(wave_voice_table_006f2938),
                         const_cast<void **>(Table));
  return copy;
}

#pragma runtime_checks("", off)
template <auto &Table>
__declspec(noinline)
WaveVoice *__fastcall destroy_sample_voice(WaveVoice *voice, void *,
                                           std::uint8_t) {
  static_cast<volatile WaveVoice *>(voice)->table = const_cast<void **>(Table);
  dispose_pcm_voice_004ed6e0(voice);
  const auto *const flags = reinterpret_cast<const volatile std::uint8_t *>(
                                _AddressOfReturnAddress()) +
                            4;
  if (*flags & 1)
    return_wave_pool_item(sample_voice_pool(), voice);
  return voice;
}
#pragma runtime_checks("", restore)

std::int32_t __fastcall stereo_sample_length(WaveVoice *voice) {
  const auto &fields = *static_cast<const volatile WaveVoice *>(voice);
  if (fields.argument_2d)
    return -1;
  const auto *const block =
      static_cast<const volatile WaveBlock *>(fields.input.block);
  return block ? block->size / 4 : 0;
}

std::uint8_t __fastcall stereo_sample_format(WaveVoice *) { return 1; }

// These tables share Main's playback methods where the bytes match.
void *const stereo_22050_16_voice_table_006f2a6c[] = {
    reinterpret_cast<void *>(
        destroy_sample_voice<stereo_22050_16_voice_table_006f2a6c>),
    reinterpret_cast<void *>(
        clone_sample_voice<stereo_22050_16_voice_table_006f2a6c>),
    reinterpret_cast<void *>(stereo_sample_length),
    reinterpret_cast<void *>(read_stereo_22050_16_voice_004f13b0),
    reinterpret_cast<void *>(skip_stereo_22050_16_voice_004f14c0),
    reinterpret_cast<void *>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void *>(seek_stereo_22050_16_voice_004f1550),
    reinterpret_cast<void *>(stereo_22050_16_voice_position_004f1590),
    reinterpret_cast<void *>(voice_unit_004ec9f0),
    reinterpret_cast<void *>(stereo_sample_format),
    reinterpret_cast<void *>(voice_true_004ecf00),
    reinterpret_cast<void *>(pcm_one_004ee140),
    reinterpret_cast<void *>(pcm_one_004ee150)};

void *const mono_22050_16_voice_table_006f2aa0[] = {
    reinterpret_cast<void *>(
        destroy_sample_voice<mono_22050_16_voice_table_006f2aa0>),
    reinterpret_cast<void *>(
        clone_sample_voice<mono_22050_16_voice_table_006f2aa0>),
    reinterpret_cast<void *>(mono_22050_16_voice_length_004f16e0),
    reinterpret_cast<void *>(read_mono_22050_16_voice_004f1750),
    reinterpret_cast<void *>(skip_mono_22050_16_voice_004f1850),
    reinterpret_cast<void *>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void *>(seek_mono_22050_16_voice_004f18e0),
    reinterpret_cast<void *>(mono_22050_16_voice_position_004f1920),
    reinterpret_cast<void *>(voice_unit_004ec9f0),
    reinterpret_cast<void *>(voice_false_004ecef0),
    reinterpret_cast<void *>(voice_true_004ecf00),
    reinterpret_cast<void *>(pcm_one_004ee140),
    reinterpret_cast<void *>(pcm_one_004ee150)};

void *const mono_22050_voice_table_006f2ad4[] = {
    reinterpret_cast<void *>(
        destroy_sample_voice<mono_22050_voice_table_006f2ad4>),
    reinterpret_cast<void *>(
        clone_sample_voice<mono_22050_voice_table_006f2ad4>),
    reinterpret_cast<void *>(mono_22050_voice_length_004f1aa0),
    reinterpret_cast<void *>(read_mono_22050_voice_004f1ac0),
    reinterpret_cast<void *>(skip_mono_22050_voice_004f1ba0),
    reinterpret_cast<void *>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void *>(seek_mono_22050_voice_004f1c20),
    reinterpret_cast<void *>(mono_22050_voice_position_004f1c60),
    reinterpret_cast<void *>(voice_unit_004ec9f0),
    reinterpret_cast<void *>(voice_false_004ecef0),
    reinterpret_cast<void *>(voice_true_004ecf00),
    reinterpret_cast<void *>(pcm_one_004ee140),
    reinterpret_cast<void *>(pcm_one_004ee150)};

void *const mono_5500_voice_table_006f2b08[] = {
    reinterpret_cast<void *>(
        destroy_sample_voice<mono_5500_voice_table_006f2b08>),
    reinterpret_cast<void *>(
        clone_sample_voice<mono_5500_voice_table_006f2b08>),
    reinterpret_cast<void *>(mono_5500_voice_length_004f1de0),
    reinterpret_cast<void *>(read_mono_5500_voice_004f1e00),
    reinterpret_cast<void *>(skip_mono_5500_voice_004f1f50),
    reinterpret_cast<void *>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void *>(seek_mono_5500_voice_004f2010),
    reinterpret_cast<void *>(mono_5500_voice_position_004f2050),
    reinterpret_cast<void *>(voice_unit_004ec9f0),
    reinterpret_cast<void *>(voice_false_004ecef0),
    reinterpret_cast<void *>(voice_true_004ecf00),
    reinterpret_cast<void *>(pcm_one_004ee140),
    reinterpret_cast<void *>(pcm_one_004ee150)};

void *const mono_11025_voice_table_006f2b3c[] = {
    reinterpret_cast<void *>(
        destroy_sample_voice<mono_11025_voice_table_006f2b3c>),
    reinterpret_cast<void *>(
        clone_sample_voice<mono_11025_voice_table_006f2b3c>),
    reinterpret_cast<void *>(mono_voice_length_004f21d0),
    reinterpret_cast<void *>(read_mono_voice_004f21f0),
    reinterpret_cast<void *>(skip_mono_voice_004f2330),
    reinterpret_cast<void *>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void *>(seek_mono_voice_004f23f0),
    reinterpret_cast<void *>(mono_voice_position_004f2430),
    reinterpret_cast<void *>(voice_unit_004ec9f0),
    reinterpret_cast<void *>(voice_false_004ecef0),
    reinterpret_cast<void *>(voice_true_004ecf00),
    reinterpret_cast<void *>(pcm_one_004ee140),
    reinterpret_cast<void *>(pcm_one_004ee150)};

} // namespace

#pragma runtime_checks("", off)
__declspec(noinline)
WaveVoice *__fastcall initialize_wave_voice_004f0d70(WaveVoice *voice, void *,
                                                     float, WaveBuffer,
                                                     std::int32_t) {
  const auto *const homes =
      static_cast<const volatile WaveWord *>(_AddressOfReturnAddress()) + 1;
  return initialize_sample_voice(voice, stereo_22050_16_voice_table_006f2a6c,
                                 homes);
}

__declspec(noinline) WaveVoice *__fastcall
initialize_wave_voice_004f1110(WaveVoice *voice, void *, float, WaveBuffer,
                               std::int32_t) {
  const auto *const homes =
      static_cast<const volatile WaveWord *>(_AddressOfReturnAddress()) + 1;
  return initialize_sample_voice(voice, mono_22050_16_voice_table_006f2aa0,
                                 homes);
}

__declspec(noinline) WaveVoice *__fastcall
initialize_wave_voice_004f1490(WaveVoice *voice, void *, float, WaveBuffer,
                               std::int32_t) {
  const auto *const homes =
      static_cast<const volatile WaveWord *>(_AddressOfReturnAddress()) + 1;
  return initialize_sample_voice(voice, mono_22050_voice_table_006f2ad4, homes);
}

__declspec(noinline) WaveVoice *__fastcall
initialize_wave_voice_004f17d0(WaveVoice *voice, void *, float, WaveBuffer,
                               std::int32_t) {
  const auto *const homes =
      static_cast<const volatile WaveWord *>(_AddressOfReturnAddress()) + 1;
  return initialize_sample_voice(voice, mono_5500_voice_table_006f2b08, homes);
}

__declspec(noinline) WaveVoice *__fastcall
initialize_wave_voice_004f1bc0(WaveVoice *voice, void *, float, WaveBuffer,
                               std::int32_t) {
  const auto *const homes =
      static_cast<const volatile WaveWord *>(_AddressOfReturnAddress()) + 1;
  return initialize_sample_voice(voice, mono_11025_voice_table_006f2b3c, homes);
}
#pragma runtime_checks("", restore)

namespace {

extern void *const compressed_voice_table_006f2a38[13];

CompressedWaveState *compressed_state(WaveVoice *voice) {
  return reinterpret_cast<CompressedWaveState *>(
      static_cast<volatile WaveVoice *>(voice)->unknown_20);
}

void return_compressed_state(CompressedWaveState *state) {
  auto &block = static_cast<volatile CompressedWaveState *>(state)->input.block;
  release_wave_block<::_memFree>(block);
  block = nullptr;
  free_compressed_state_004f08b0(state, 0x2ed);
}

// Server 004ED1A0 opens a separate decoder over the source voice's data.
void __fastcall rebuild_compressed_state_004ed1a0(WaveVoice *voice, void *,
                                                  WaveVoice *source) {
  if (!compressed_state(source))
    return;
  if (auto *const prior = compressed_state(voice))
    return_compressed_state(prior);
  auto *state = allocate_compressed_state_004f0890(0x2ed);
  if (state)
    state = initialize_compressed_state_004f0870(state);
  static_cast<volatile WaveVoice *>(voice)->unknown_20 =
      nr::platform::ptr_to_u32(state);
  if (!state)
    return;

  WaveBuffer input{
      static_cast<volatile CompressedWaveState *>(compressed_state(source))
          ->input.block};
  if (input.block)
    ++static_cast<volatile WaveBlock *>(input.block)->references;
  std::uint16_t channels = 0;
  std::uint32_t rate = 0;
  read_compressed_wave_004ed880(&input, state, &channels, &rate);
  release_wave_block<::_memFree>(input.block);
}

WaveVoice *__fastcall clone_compressed_voice_004f0b30(WaveVoice *voice) {
  auto *const copy = pop_wave_pool_item<WaveVoice>(sample_voice_pool());
  if (copy)
    copy_callback_fields(copy, voice,
                         const_cast<void **>(wave_voice_table_006f2938),
                         const_cast<void **>(compressed_voice_table_006f2a38));
  // The stock clone writes this word even when the pool is empty.
  *reinterpret_cast<volatile WaveWord *>(nr::platform::ptr_to_u32(copy) +
                                         0x20) = 0;
  rebuild_compressed_state_004ed1a0(copy, nullptr, voice);
  return copy;
}

void __fastcall dispose_compressed_voice_004f0ae0(WaveVoice *voice) {
  auto *const state = compressed_state(voice);
  auto &fields = *static_cast<volatile WaveVoice *>(voice);
  fields.table = const_cast<void **>(compressed_voice_table_006f2a38);
  if (state) {
    return_compressed_state(state);
    fields.unknown_20 = 0;
  }
  dispose_pcm_voice_004ed6e0(voice);
}

#pragma runtime_checks("", off)
__declspec(noinline)
WaveVoice *__fastcall destroy_compressed_voice_004f0d40(WaveVoice *voice,
                                                        void *, std::uint8_t) {
  dispose_compressed_voice_004f0ae0(voice);
  const auto *const flags = reinterpret_cast<const volatile std::uint8_t *>(
                                _AddressOfReturnAddress()) +
                            4;
  if (*flags & 1)
    return_wave_pool_item(sample_voice_pool(), voice);
  return voice;
}
#pragma runtime_checks("", restore)

void *const compressed_voice_table_006f2a38[13]{
    reinterpret_cast<void *>(destroy_compressed_voice_004f0d40),
    reinterpret_cast<void *>(clone_compressed_voice_004f0b30),
    reinterpret_cast<void *>(compressed_voice_length_004f10c0),
    reinterpret_cast<void *>(read_compressed_voice_004f1120),
    reinterpret_cast<void *>(skip_compressed_voice_004f1140),
    reinterpret_cast<void *>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void *>(seek_compressed_voice_004f11a0),
    reinterpret_cast<void *>(compressed_voice_position_004f11e0),
    reinterpret_cast<void *>(voice_unit_004ec9f0),
    reinterpret_cast<void *>(voice_false_004ecef0),
    reinterpret_cast<void *>(voice_true_004ecf00),
    reinterpret_cast<void *>(pcm_one_004ee140),
    reinterpret_cast<void *>(pcm_one_004ee150),
};

} // namespace

// Server 004F0AB0 initializes the PCM base with no decoded buffer.
#pragma runtime_checks("", off)
__declspec(noinline) WaveVoice *__fastcall
initialize_compressed_voice_004f0ab0(WaveVoice *voice, void *, float,
                                     std::int32_t, CompressedWaveState *) {
  const auto *const homes =
      static_cast<const volatile WaveWord *>(_AddressOfReturnAddress()) + 1;
  const auto option = homes[1];
  initialize_pcm_voice_004ed680(voice, nullptr, homes[0], WaveBuffer{nullptr},
                                option);
  const auto state = homes[2];
  auto &fields = *static_cast<volatile WaveVoice *>(voice);
  fields.table = const_cast<void **>(compressed_voice_table_006f2a38);
  fields.unknown_20 = state;
  return voice;
}
#pragma runtime_checks("", restore)

extern std::uint8_t server_zero_state_00760000[0x84f000];
extern void *const audio_reference_base_table_006f2a34[1];
void __cdecl register_replay_voice_004ee630(void *const *, std::uint32_t);

namespace {
using menus::pump_detail::field;

volatile WaveVoicePool &replay_voice_pool() {
  return **reinterpret_cast<WaveVoicePool *volatile *>(
      server_zero_state_00760000 + (0x00ac5b64 - 0x00760000));
}

extern void *const replay_voice_table_006f2a30[1];
using DeleteVoice = void *(__thiscall *)(void *, std::uint32_t);

// Server 004F05C0 restores the base table before returning the voice to its
// pool.
void *__fastcall delete_replay_voice_004f05c0(void *voice, void *,
                                              std::uint8_t flags) {
  field<void *const *>(voice, 0) = replay_voice_table_006f2a30;
  if (auto *child = field<void *>(voice, 8)) {
    reinterpret_cast<DeleteVoice>(field<void **>(child, 0)[0])(child, 1);
  }
  field<void *const *>(voice, 0) = audio_reference_base_table_006f2a34;
  if (flags & 1)
    return_wave_pool_item(replay_voice_pool(), voice);
  return voice;
}

void *const replay_voice_table_006f2a30[]{
    reinterpret_cast<void *>(delete_replay_voice_004f05c0),
};

// 004F02A0 clamps ordered inputs and keeps the incoming NaN bits.
__declspec(noinline) void set_replay_voice_gain_004f02a0(void *voice,
                                                         std::uint32_t bits) {
  float gain;
  std::memcpy(&gain, &bits, sizeof(gain));
  if (gain < 0.0f)
    bits = 0;
  else if (gain > 1.0f)
    bits = 0x3f800000;
  field<std::uint32_t>(voice, 0x20) = bits;
}

} // namespace

// Server 004ECBD0.
void **__fastcall clear_replay_voice_holder_004ecbd0(void **holder) {
  *holder = nullptr;
  return holder;
}

// Server 004ECC70.
void __fastcall release_replay_voice_holder_004ecc70(void **holder) {
  auto *voice = *static_cast<void *volatile *>(holder);
  if (!voice) {
    return;
  }
  if (--field<std::uint32_t>(voice, 4) == 0) {
    using Destroy = void *(__thiscall *)(void *, std::uint32_t);
    reinterpret_cast<Destroy>((*static_cast<void ***>(voice))[0])(voice, 1);
  }
}

double __fastcall replay_voice_holder_gain_004eccc0(void **holder) {
  auto *const voice = *static_cast<void *volatile *>(holder);
  return voice ? field<float>(voice, 0x20) : 0.0;
}

// Server 004ECCE0 / 004F02F0: replace ordered nonpositive pitch; preserve NaN bits.
void __fastcall set_replay_voice_holder_pitch_004ecce0(void **holder, void *,
                                                       WaveWord pitch) {
  auto *const voice = *static_cast<void *volatile *>(holder);
  if (!voice)
    return;
  float value = 0.0f;
  std::memcpy(&value, &pitch, sizeof(value));
  field<WaveWord>(voice, 0x28) = value <= 0.0f ? 0x3f800000u : pitch;
}

void __fastcall set_replay_voice_blend_004f05b0(void *voice, void *,
                                                WaveWord blend) {
  field<WaveWord>(voice, 0x157) = blend;
}

// 004ECCA0 forwards the raw gain only when the holder owns a voice.
void __fastcall set_replay_voice_holder_gain_004ecca0(void **holder, void *,
                                                      std::uint32_t gain) {
  if (auto *const voice = *static_cast<void *volatile *>(holder))
    set_replay_voice_gain_004f02a0(voice, gain);
}

#pragma runtime_checks("", off)
// 004F0100 consumes ten raw stack words and reuses the seventh for the sample
// count.
__declspec(noinline) void *__fastcall
initialize_replay_voice_004f0100(void *voice, void *, WaveWord, WaveWord,
                                 WaveWord, WaveWord, WaveWord, WaveWord,
                                 WaveWord, WaveWord, WaveWord, WaveWord) {
  auto *const args =
      static_cast<volatile WaveWord *>(_AddressOfReturnAddress()) + 1;
  const auto callback = args[7];
  const auto position = args[1];
  const auto user = args[8];
  field<WaveWord>(voice, 0xc) = callback;
  const auto bus = args[5];
  field<WaveWord>(voice, 0x10) = user;
  const auto flags = args[3];
  field<WaveWord>(voice, 0x14) = position;
  const auto group = args[2];
  field<WaveWord>(voice, 0x24) = bus;
  field<WaveWord>(voice, 0x48) = flags;
  const auto active = static_cast<std::uint8_t>(args[9]);
  field<WaveWord>(voice, 0x4c) = group;
  const auto gain = args[4];
  field<WaveWord>(voice, 0x28) = 0x3f800000;
  field<WaveWord>(voice, 0x30) = 0x3f800000;
  field<WaveWord>(voice, 0x3c) = 0x3f800000;
  const auto looping = static_cast<std::uint8_t>(args[6]);
  field<std::uint8_t>(voice, 0x155) = active;
  field<WaveWord>(voice, 4) = 0;
  field<void *>(voice, 8) = nullptr;
  field<WaveWord>(voice, 0x18) = 0;
  field<WaveWord>(voice, 0x1c) = 0;
  field<WaveWord>(voice, 0x2c) = 0;
  field<WaveWord>(voice, 0x34) = 0;
  field<WaveWord>(voice, 0x38) = 0;
  field<std::uint8_t>(voice, 0x50) = 0;
  field<std::uint8_t>(voice, 0x51) = 0;
  field<WaveWord>(voice, 0x14e) = 0;
  field<std::uint8_t>(voice, 0x152) = 0;
  field<std::uint8_t>(voice, 0x153) = looping;
  field<std::uint8_t>(voice, 0x154) = 0;
  field<std::uint8_t>(voice, 0x156) = 0;
  field<WaveWord>(voice, 0x157) = 0;
  field<void *const *>(voice, 0) = replay_voice_table_006f2a30;
  set_replay_voice_gain_004f02a0(voice, gain);

  auto *const source = reinterpret_cast<void *>(args[0]);
  if (!source)
    return voice;
  using Open = void *(__thiscall *)(void *);
  auto *const child =
      reinterpret_cast<Open>(field<void **>(source, 0)[1])(source);
  field<void *>(voice, 8) = child;
  if (!child)
    return voice;
  using Prepare = void(__thiscall *)(void *);
  using Length = std::int32_t(__thiscall *)(void *);
  reinterpret_cast<Prepare>(field<void **>(child, 0)[5])(child);
  const auto count =
      reinterpret_cast<Length>(field<void **>(child, 0)[2])(child);
  args[6] = static_cast<WaveWord>(count);
  if (count == -1) {
    field<float>(voice, 0x18) = -1.0f;
  } else {
    constexpr WaveWord scale_bits = 0x383e37c6;
    float scale;
    std::memcpy(&scale, &scale_bits, sizeof(scale));
    field<float>(voice, 0x18) = static_cast<float>(
        static_cast<double>(static_cast<std::int32_t>(args[6])) * scale);
  }
  return voice;
}

// 004ECBE0 publishes the caller's reference before registering it for playback.
__declspec(noinline) void **__fastcall
construct_replay_voice_004ecbe0(void **output, void *, WaveWord, WaveWord,
                                WaveWord, WaveWord, WaveWord, WaveWord,
                                WaveWord, WaveWord, WaveWord, WaveWord) {
  const auto *const args =
      static_cast<const volatile WaveWord *>(_AddressOfReturnAddress()) + 1;
  const auto source = args[0];
  auto &slot = *static_cast<void *volatile *>(output);
  slot = nullptr;
  if (!source)
    return output;
  auto *const storage = pop_wave_pool_item<void>(replay_voice_pool());
  if (!storage)
    return output;
  const auto active = args[9];
  const auto user = args[8];
  const auto callback = args[7];
  const auto group = args[2];
  const auto looping = args[6];
  const auto bus = args[5];
  const auto gain = args[4];
  const auto flags = args[3];
  const auto position = args[1];
  auto *const voice = initialize_replay_voice_004f0100(
      storage, nullptr, source, position, group, flags, gain, bus, looping,
      callback, user, active);
  if (!voice)
    return output;
  auto &references = field<WaveWord>(voice, 4);
  const auto old = references;
  slot = voice;
  references = old + 1;
  references = old + 2;
  references = old + 1;
  if (old + 1 == 0)
    reinterpret_cast<DeleteVoice>(field<void **>(voice, 0)[0])(voice, 1);
  register_replay_voice_004ee630(output, group);
  return output;
}
#pragma runtime_checks("", restore)

} // namespace nr2003::server
