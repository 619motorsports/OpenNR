#include "wave_voice_pool.h"
#include "wave_voice_mono_22050.h"
#include "wave_voice_mono_22050_16.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_wave_voice_pool() {
    auto* saved = wave_voice_pool_00a57430;
    const auto saved_storage = wave_voice_storage_00a57438;
    initialize_voice_pool_004ed270();
    bind_voice_pool_004ed2f0();
    auto& storage = wave_voice_storage_00a57438;
    assert(wave_voice_pool_00a57430 == &storage.pool);
    assert(storage.begin == storage.entries);
    assert(storage.bytes == 0x11400 && storage.stride == 0x2E);
    for (unsigned i = 0; i < 1536; ++i) {
        void* next;
        std::memcpy(&next, storage.entries + i * 0x2E, sizeof(next));
        assert(next == (i == 1535 ? nullptr : storage.entries + (i + 1) * 0x2E));
    }
    auto* first = allocate_wave_voice_004f2190(0x2E);
    assert(first == reinterpret_cast<WaveVoice*>(storage.entries));
    for (unsigned i = 1; i < 1535; ++i) {
        auto* voice = i % 3 == 0 ? allocate_wave_voice_004f2190(0x2E) :
            i % 3 == 1 ? allocate_wave_voice_004f1a60(0x2E) : allocate_wave_voice_004f1710(0x2E);
        assert(voice == reinterpret_cast<WaveVoice*>(storage.entries + i * 0x2E));
    }
    assert(allocate_wave_voice_004f1a60(0x2E) == nullptr);
    assert(allocate_wave_voice_004f1710(0x2E) == nullptr);
    assert(allocate_wave_voice_004f2190(0x2E) == nullptr);
    free_wave_voice_004f1a80(first, 0x2E);
    auto* old_end = reinterpret_cast<WaveVoice*>(storage.entries + 1535 * 0x2E);
    assert(allocate_wave_voice_004f1a60(0x2E) == old_end);
    assert(allocate_wave_voice_004f2190(0x2E) == nullptr);
    assert(allocate_wave_voice_004f1a60(0x2E) == nullptr);
    assert(storage.pool.first == first && storage.pool.last == first);
    free_wave_voice_004f21b0(old_end, 0x2E);
    assert(allocate_wave_voice_004f1a60(0x2E) == first);
    assert(allocate_wave_voice_004f2190(0x2E) == nullptr);
    assert(allocate_wave_voice_004f1a60(0x2E) == nullptr);
    assert(storage.pool.first == old_end && storage.pool.last == old_end);
    free_wave_voice_004f1730(first, 0x2E);
    assert(allocate_wave_voice_004f1710(0x2E) == old_end);
    assert(allocate_wave_voice_004f1710(0x2E) == nullptr);
    assert(storage.pool.first == first && storage.pool.last == first);
    wave_voice_storage_00a57438 = saved_storage;
    wave_voice_pool_00a57430 = saved;
}

}
