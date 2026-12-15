#pragma once
#include "../platform/msvc_alias.h"
#ifndef _WIN32
#include "../platform/ptr32.h"
#include <type_traits>
#endif

#include <cstdint>
#include <cstddef>

namespace nr2003::menus {

#pragma pack(push, 1)
#ifndef _WIN32
template<class T>
struct SoundPtr32 {
    std::uint32_t token;
    T get() const volatile {
        return nr::platform::u32_to_ptr<std::remove_pointer_t<T>>(token);
    }
    SoundPtr32& operator=(T ptr) {
        token = nr::platform::ptr_to_u32(ptr);
        return *this;
    }
    void operator=(T ptr) volatile {
        token = nr::platform::ptr_to_u32(ptr);
    }
    SoundPtr32& operator=(std::nullptr_t) {
        token = 0u;
        return *this;
    }
    void operator=(std::nullptr_t) volatile {
        token = 0u;
    }
    operator T() const { return get(); }
    operator T() const volatile { return get(); }
    explicit operator bool() const volatile { return get() != nullptr; }
    T operator->() const volatile { return get(); }
    template<class U = std::remove_pointer_t<T>, std::enable_if_t<!std::is_void_v<U>, int> = 0>
    U& operator*() const volatile { return *get(); }
    bool operator==(T other) const volatile { return get() == other; }
    bool operator!=(T other) const volatile { return get() != other; }
    bool operator==(std::nullptr_t) const volatile { return get() == nullptr; }
    bool operator!=(std::nullptr_t) const volatile { return get() != nullptr; }
};
template<class T>
using SoundFieldPtr = SoundPtr32<T>;
#else
template<class T>
using SoundFieldPtr = T;
#endif

struct SoundBuffer {
    SoundFieldPtr<const void* const*> table;
    std::uint32_t decoder_kind;
    std::uint8_t unknown_08[12];
    SoundFieldPtr<void*> decoder;
};
struct SoundBufferPair { SoundBuffer buffers[2]; };
struct SoundSample {
    char filename[64];
    SoundBufferPair buffer_pairs[2];
    std::uint32_t value_a0;
    std::uint32_t value_a4;
    std::uint32_t value_a8;
    std::uint32_t value_ac;
    std::uint32_t value_b0;
    SoundFieldPtr<void*> resource;
    std::uint8_t flag_b8;
    std::uint32_t index;
};
struct SoundBank {
    SoundSample samples[32];
    SoundFieldPtr<SoundSample*> ordered_samples[32];
    std::int32_t sample_count;
    std::uint32_t values_1824[2];
    std::uint32_t values_182c[8];
    std::uint32_t values_184c[8];
    std::uint32_t values_186c[4];
    std::int32_t version;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(SoundBuffer) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBuffer, decoder) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(SoundSample) == 0xBD), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundSample, buffer_pairs) == 0x40), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundSample, value_a0) == 0xA0), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundSample, resource) == 0xB4), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundSample, flag_b8) == 0xB8), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundSample, index) == 0xB9), "");
NR_ASSERT_LAYOUT_32((sizeof(SoundBank) == 0x1880), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBank, ordered_samples) == 0x17A0), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBank, sample_count) == 0x1820), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBank, values_1824) == 0x1824), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBank, values_182c) == 0x182C), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBank, values_184c) == 0x184C), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBank, values_186c) == 0x186C), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBank, version) == 0x187C), "");

}
