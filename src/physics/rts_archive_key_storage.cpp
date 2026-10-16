#include "rts_archive_key_tree.h"

namespace nr::physics {
namespace {
template<class T> T volatile& field(void* object, std::uint32_t offset = 0) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
void* add(void* pointer, std::uint32_t offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(pointer) + offset);
}
void copy_forward(void* output, const void* input, std::uint32_t bytes) {
    auto destination = reinterpret_cast<std::uintptr_t>(output);
    auto source = reinterpret_cast<std::uintptr_t>(input);
    for (auto words = bytes >> 2; words != 0; --words, destination += 4, source += 4) {
        *reinterpret_cast<volatile std::uint32_t*>(destination) = *reinterpret_cast<const volatile std::uint32_t*>(source);
    }
    for (auto tail = bytes & 3u; tail != 0; --tail, ++destination, ++source) {
        *reinterpret_cast<volatile std::uint8_t*>(destination) = *reinterpret_cast<const volatile std::uint8_t*>(source);
    }
}
}

// rts.dll 1000A9A0, 57 bytes. Retain the shared buffer before the three DWORD and final WORD copies.
void* RtsArchiveKeyOpaque::copy_record_1000a9a0(void* input) {
    auto* source = *reinterpret_cast<void* volatile*>(&input);
    field<std::uint32_t>(this) = field<std::uint32_t>(source);
    auto* buffer = field<void*>(source, 4);
    field<void*>(this, 4) = buffer;
    if (buffer != nullptr) ++field<std::uint32_t>(buffer);
    for (std::uint32_t offset = 8; offset != 20; offset += 4) field<std::uint32_t>(this, offset) = field<std::uint32_t>(source, offset);
    field<std::uint16_t>(this, 20) = field<std::uint16_t>(source, 20);
    return this;
}

// rts.dll 1000A9E0, 25 bytes.
void* RtsArchiveKeyOpaque::copy_key_1000a9e0(void* input) {
    auto* source = *reinterpret_cast<void* volatile*>(&input);
    field<std::uint32_t>(this) = field<std::uint32_t>(source);
    auto* buffer = field<void*>(source, 4);
    field<void*>(this, 4) = buffer;
    if (buffer != nullptr) ++field<std::uint32_t>(buffer);
    return this;
}

// rts.dll 1000AB30, 41 bytes. Clear the pointer only after the native release callback.
void RtsArchiveKeyOpaque::clear_key_1000ab30() {
    field<std::uint32_t>(this) = 0;
    auto* buffer = field<void*>(this, 4);
    if (buffer != nullptr && --field<std::uint32_t>(buffer) == 0) rts_memory_free_1000c5b0(buffer);
    field<void*>(this, 4) = nullptr;
}

// rts.dll 1000AB60, 20 bytes. The terminator store precedes the returned text pointer.
char* RtsArchiveKeyOpaque::text_1000ab60() {
    auto* buffer = field<void*>(this, 4);
    if (buffer == nullptr) return nullptr;
    const auto size = field<std::uint32_t>(this);
    auto* text = add(buffer, 8);
    field<std::uint8_t>(text, size) = 0;
    return static_cast<char*>(text);
}

// rts.dll 1000AC30, 19 bytes.
void* RtsArchiveKeyOpaque::copy_reference_1000ac30(void** input) {
    auto* buffer = *reinterpret_cast<void* volatile*>(input);
    field<void*>(this) = buffer;
    if (buffer != nullptr) ++field<std::uint32_t>(buffer);
    return this;
}

// rts.dll 1000AC50, 47 bytes. Capture the retained replacement across the old-buffer release.
void* RtsArchiveKeyOpaque::assign_reference_1000ac50(void** input) {
    auto* buffer = *reinterpret_cast<void* volatile*>(input);
    if (buffer != nullptr) ++field<std::uint32_t>(buffer);
    auto* old = field<void*>(this);
    if (old != nullptr && --field<std::uint32_t>(old) == 0) rts_memory_free_1000c5b0(old);
    field<void*>(this) = buffer;
    return this;
}

// rts.dll 1000AC80, 33 bytes.
void RtsArchiveKeyOpaque::clear_reference_1000ac80() {
    auto* buffer = field<void*>(this);
    if (buffer != nullptr && --field<std::uint32_t>(buffer) == 0) rts_memory_free_1000c5b0(buffer);
    field<void*>(this) = nullptr;
}

// rts.dll 1000ACB0, 25 bytes. The native callee pops its one stack incoming_word.
void __stdcall rts_archive_release_buffer_1000acb0(void* buffer) {
    auto* captured = *reinterpret_cast<void* volatile*>(&buffer);
    if (captured != nullptr && --field<std::uint32_t>(captured) == 0) rts_memory_free_1000c5b0(captured);
}

// rts.dll 1000ACD0, one byte. This is the complete native hook.
__declspec(naked) void __cdecl rts_archive_buffer_hook_1000acd0() { __asm _emit 0xc3 }

// rts.dll 1000ACE0, 25 bytes.
std::uint32_t __cdecl rts_archive_text_length_1000ace0(const char* text) {
    auto* current = *reinterpret_cast<const char* volatile*>(&text);
    std::uint32_t count = 0;
    if (current != nullptr) while (*reinterpret_cast<const volatile std::uint8_t*>(current++) != 0) ++count;
    return count;
}

// rts.dll 1000AD00, 35 bytes. Keep the forward DWORD copy before its BYTE tail.
void __cdecl rts_archive_copy_bytes_1000ad00(void* output, const void* input, std::uint32_t bytes) {
    const auto count = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    if (count != 0) copy_forward(output, input, count);
}

// rts.dll 1000AEA0, 17 bytes.
void* RtsArchiveKeyOpaque::retain_buffer_1000aea0(void* buffer) {
    auto* captured = *reinterpret_cast<void* volatile*>(&buffer);
    field<void*>(this) = captured;
    if (captured != nullptr) ++field<std::uint32_t>(captured);
    return this;
}

// rts.dll 1000AEC0, 59 bytes. Reload the captured fill source BYTE for every output BYTE.
void* RtsArchiveKeyOpaque::fill_buffer_1000aec0(std::int32_t capacity, const std::uint8_t* fill) {
    const auto count = *reinterpret_cast<volatile std::int32_t*>(&capacity);
    field<std::uint32_t>(this) = 0;
    field<std::int32_t>(this, 4) = count;
    if (count > 0) {
        auto* value = *reinterpret_cast<const std::uint8_t* volatile*>(&fill);
        for (std::uint32_t offset = 0; static_cast<std::int32_t>(offset) < count; ++offset) {
            auto* destination = add(this, offset + 8u);
            if (destination != nullptr) field<std::uint8_t>(destination) = *reinterpret_cast<const volatile std::uint8_t*>(value);
        }
    }
    return this;
}

// rts.dll 1000AA00, 270 bytes. Keep the actual incoming fill BYTE and both adjacent reference words.
__declspec(noinline) void* RtsArchiveKeyOpaque::construct_text_1000aa00(const char*) {
    std::uint32_t* incoming_word;
    __asm {
        lea eax, dword ptr [ebp + 8]
        mov incoming_word, eax
    }
    auto* text = reinterpret_cast<const void*>(field<std::uint32_t>(incoming_word));
    field<std::uint32_t>(this) = 0;
    field<void*>(this, 4) = nullptr;
    if (text == nullptr) return this;
    std::uint32_t count = 0;
    while (field<std::uint8_t>(const_cast<void*>(text), count) != 0) ++count;
    const auto capacity = (count + 16u) & 0xfffffff0u;
    field<std::uint8_t>(incoming_word) = 0;
    using Allocate = void* (__cdecl*)(std::uint32_t, std::uint32_t, const char*, const char*, std::uint32_t);
    auto* allocation = reinterpret_cast<Allocate>(&rts_profile_allocate_1000ab10)(capacity + 8u, 1,
        rts_archive_key_allocation_name_1002b478, rts_archive_key_source_name_1002b488, 0x12d);
    auto* buffer = allocation != nullptr ? reinterpret_cast<RtsArchiveKeyOpaque*>(allocation)->fill_buffer_1000aec0(
        static_cast<std::int32_t>(capacity), reinterpret_cast<std::uint8_t*>(incoming_word)) : nullptr;
    struct References { void* first; void* second; } references;
    reinterpret_cast<RtsArchiveKeyOpaque*>(&references.first)->retain_buffer_1000aea0(buffer);
    buffer = field<void*>(&references.first);
    if (buffer != nullptr && count != 0) copy_forward(add(buffer, 8), text, count);
    reinterpret_cast<RtsArchiveKeyOpaque*>(&references.second)->copy_reference_1000ac30(&references.first);
    reinterpret_cast<RtsArchiveKeyOpaque*>(&references.first)->clear_reference_1000ac80();
    auto* replacement = field<void*>(&references.second);
    if (replacement != nullptr) {
        ++field<std::uint32_t>(replacement);
        replacement = field<void*>(&references.second);
    }
    auto* old = field<void*>(this, 4);
    if (old != nullptr) {
        if (--field<std::uint32_t>(old) == 0) rts_memory_free_1000c5b0(old);
        replacement = field<void*>(&references.second);
    }
    field<void*>(this, 4) = replacement;
    if (replacement != nullptr) {
        --field<std::uint32_t>(replacement);
        if (field<std::uint32_t>(replacement) == 0) rts_memory_free_1000c5b0(replacement);
    }
    if (field<void*>(this, 4) != nullptr) field<std::uint32_t>(this) = count;
    return this;
}

// rts.dll 1000AD30, 186 bytes. The actual capacity argument becomes the shared-buffer reference word.
__declspec(noinline) void** __cdecl rts_archive_allocate_text_1000ad30(void**, const void*, std::uint32_t, std::uint32_t) {
    std::uint32_t* words;
    __asm {
        lea eax, dword ptr [ebp + 8]
        mov words, eax
    }
    auto* input = reinterpret_cast<const void*>(field<std::uint32_t>(words, 4));
    if (input == nullptr) {
        auto** output = reinterpret_cast<void**>(field<std::uint32_t>(words));
        *reinterpret_cast<void* volatile*>(output) = nullptr;
        return output;
    }
    const auto capacity = field<std::uint32_t>(words, 12);
    field<std::uint8_t>(words, 4) = 0;
    void* allocation;
    const auto allocated = rts_memory_allocate_1000c530(&allocation, capacity + 8u);
    if (allocated != 0 && field<void*>(&allocation) != nullptr) {
        auto* buffer = reinterpret_cast<RtsArchiveKeyOpaque*>(field<void*>(&allocation))->fill_buffer_1000aec0(
            static_cast<std::int32_t>(capacity), reinterpret_cast<std::uint8_t*>(words) + 4);
        field<void*>(words, 12) = buffer;
        if (buffer != nullptr) ++field<std::uint32_t>(buffer);
    } else reinterpret_cast<RtsArchiveKeyOpaque*>(reinterpret_cast<std::uint8_t*>(words) + 12)->retain_buffer_1000aea0(nullptr);
    auto* buffer = field<void*>(words, 12);
    if (buffer != nullptr) {
        const auto count = field<std::uint32_t>(words, 8);
        if (count != 0) copy_forward(add(buffer, 8), input, count);
        buffer = field<void*>(words, 12);
    }
    auto** output = reinterpret_cast<void**>(field<std::uint32_t>(words));
    *reinterpret_cast<void* volatile*>(output) = buffer;
    if (buffer != nullptr) {
        ++field<std::uint32_t>(buffer);
        auto* released = field<void*>(words, 12);
        if (released != nullptr) {
            --field<std::uint32_t>(released);
            if (field<std::uint32_t>(released) == 0) rts_memory_free_1000c5b0(released);
        }
    }
    return output;
}

}
