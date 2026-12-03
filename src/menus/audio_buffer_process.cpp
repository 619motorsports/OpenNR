#include "../core/task_clock_math.h"
#include "../network/socket_service.h"
#include "audio_buffer_layout.h"
#include <cstring>

namespace nr2003::server {
std::int32_t __cdecl task_get_rate_005f7760();
}

namespace nr2003::menus {

namespace {

std::uint8_t voice_ready(void *storage) {
  auto *source = *reinterpret_cast<void *const volatile *>(
      static_cast<std::uint8_t *>(storage) + 8);
  if (!source)
    return 1;
  auto **table = *reinterpret_cast<void **const volatile *>(source);
  using Ready = std::uint8_t(__fastcall *)(void *);
  return reinterpret_cast<Ready>(table[10])(source);
}

// The two images use separate scheduler rates.
template <auto TaskRate>
std::uint32_t process_native_audio_buffer(AudioBuffer *storage) {
  using nr2003::core::_ftol;
  auto *buffer = static_cast<volatile AudioBuffer *>(storage);
  if (buffer->flag_1c) {
    auto *voice = buffer->voice;
    if (voice && !voice_ready(voice))
      buffer->flag_1c = 0;
    else {
      buffer->native->Stop();
      buffer->flag_3b = 0;
    }
  }
  DWORD play, write;
  if (buffer->native->GetCurrentPosition(&play, &write) >= 0) {
    if (!buffer->flag_3b) {
      const auto next = write + 1;
      const auto channels = static_cast<std::uint32_t>(buffer->channels);
      buffer->flag_3b = 1;
      buffer->cursor = next & ~(channels * 2 - 1);
    }
    const auto cursor = buffer->cursor;
    if (play > cursor)
      buffer->cursor = buffer->bytes + cursor;
    std::uint32_t target;
    std::uint32_t channels;
    std::uint32_t minimum = 0;
    const bool marked = buffer->flag_1c != 0;
    bool from_voice = false;
    if (marked) {
      auto *voice = buffer->voice;
      from_voice = voice && voice_ready(voice);
    }
    if (from_voice) {
      const auto current = buffer->cursor;
      const auto distance =
          current < play ? buffer->bytes - play + current : current - play;
      channels = buffer->channels;
      const auto rate = static_cast<std::uint32_t>(TaskRate());
      target = buffer->bytes - channels * 44100 / rate - distance;
    } else {
      channels = buffer->channels;
      float product;
      std::int32_t rate;
      if (!marked) {
        const float factor = *reinterpret_cast<const volatile float *>(
            reinterpret_cast<const volatile std::uint8_t *>(buffer) + 0x44);
        float byte_rate = 0.0f;
        std::memcpy(&byte_rate, &audio_buffer_byte_rate_006ffa1c, sizeof(byte_rate));
        product = static_cast<float>(
            static_cast<double>(static_cast<std::int32_t>(channels)) *
            static_cast<double>(factor) *
            static_cast<double>(byte_rate));
        rate = TaskRate();
        minimum = static_cast<std::uint32_t>(static_cast<std::int32_t>(
            static_cast<double>(product) / static_cast<double>(rate)));
      }
      const std::uint64_t bytes = buffer->value_40 * channels * 44100;
      const float actual_rate = *reinterpret_cast<const volatile float *>(
          reinterpret_cast<const volatile std::uint8_t *>(buffer) + 0x10);
      product = static_cast<float>(static_cast<double>(bytes) *
                                   static_cast<double>(actual_rate));
      rate = TaskRate();
      target = static_cast<std::uint32_t>(static_cast<std::int32_t>(
          static_cast<double>(product) / static_cast<double>(rate)));
      if (!marked && target < minimum) target = minimum;
    }
    if (marked)
      buffer->flag_1c = 0;
    const auto current = buffer->cursor;
    const auto requested = (target - current + play + 1) & ~(channels * 2 - 1);
    if (static_cast<std::int32_t>(requested) > 0) {
      const auto bytes = buffer->bytes;
      if (current >= bytes)
        buffer->cursor = current - bytes;
      void *blocks[2];
      DWORD sizes[2];
      auto *native = buffer->native;
      auto offset = buffer->cursor;
      auto result = native->Lock(offset, requested, &blocks[0], &sizes[0],
                                 &blocks[1], &sizes[1], 0);
      if (result == static_cast<HRESULT>(0x88780096)) {
        buffer->native->Restore();
        native = buffer->native;
        offset = buffer->cursor;
        result = native->Lock(offset, requested, &blocks[0], &sizes[0],
                              &blocks[1], &sizes[1], 0);
      }
      if (result >= 0) {
        for (std::uint32_t index = 0; index < 2; ++index) {
          auto *block = static_cast<std::uint8_t *>(blocks[index]);
          if (block && sizes[index]) {
            const auto frames = sizes[index] / (channels * 2);
            auto *voice = static_cast<std::uint8_t *>(buffer->voice);
            std::uint32_t read = 0;
            if (voice &&
                !*reinterpret_cast<volatile std::uint8_t *>(voice + 0x155)) {
              auto *source =
                  *reinterpret_cast<void *const volatile *>(voice + 8);
              if (source) {
                auto **table =
                    *reinterpret_cast<void **const volatile *>(source);
                using Read = std::uint32_t(__fastcall *)(
                    void *, void *, void *, std::uint32_t, std::uint32_t);
                read = reinterpret_cast<Read>(table[3])(source, nullptr, block,
                                                        frames, channels == 1);
              }
            }
            if (read != frames)
              zero_audio_words_004ed030(block + channels * read * 2,
                                        (frames - read) * channels);
            buffer->cursor = buffer->cursor + sizes[index];
          }
        }
        buffer->native->Unlock(blocks[0], sizes[0], blocks[1], sizes[1]);
      }
    }
  }
  auto *native = buffer->native;
  DWORD status = 0;
  native->GetStatus(&status);
  if (!(status & 1))
    native->Play(0, 0, 1);
  const auto cursor = buffer->cursor;
  buffer->cursor = cursor % buffer->bytes;
  auto *voice = static_cast<std::uint8_t *>(buffer->voice);
  return !voice || !*reinterpret_cast<void *const volatile *>(voice + 8);
}

} // namespace

#if !defined(NR2003_SERVER_AUDIO)
std::uint32_t __fastcall process_native_audio_buffer_006c4270(void *storage) {
  return process_native_audio_buffer<network::task_rate_005f7c50>(
      static_cast<AudioBuffer *>(storage));
}

std::uint8_t __fastcall audio_voice_ready_004f0a90(void *storage) {
  return voice_ready(storage);
}
#endif

} // namespace nr2003::menus
#if defined(NR2003_SERVER_AUDIO)

namespace nr2003::server {

std::uint32_t __fastcall
process_native_audio_buffer_006c3d80(menus::AudioBuffer *storage) {
  return menus::process_native_audio_buffer<task_get_rate_005f7760>(storage);
}

} // namespace nr2003::server
#endif
