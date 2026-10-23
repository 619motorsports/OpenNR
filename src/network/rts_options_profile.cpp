#include "rts_options_profile.h"
#include "../physics/rts_profile.h"
#include "../physics/rts_startup_providers.h"
#include "../physics/rts_native_scan.h"

namespace nr2003::network {
namespace {
template<class T> volatile T& field(std::uint8_t* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(object + offset);
}

struct Link {
    std::uint8_t* volatile entry;
    Link* volatile next;
};
static_assert(sizeof(Link) == 8);

struct ParseScratch {
    void* entry;
    void* link;
    volatile std::uint32_t success;
    char line[100];
};
static_assert(sizeof(ParseScratch) == 0x70);
static_assert(offsetof(ParseScratch, link) == 4);
static_assert(offsetof(ParseScratch, success) == 8);
static_assert(offsetof(ParseScratch, line) == 12);
}

// Keep real call boundaries: these bodies read or change actual incoming stack words.
// rts.dll 1000D850, 36 bytes. Capture the source before either destination BYTE store.
__declspec(noinline) std::uint8_t* __fastcall rts_options_entry_1000d850(std::uint8_t* object, void*, const char* text) {
    auto* const source = static_cast<const char* volatile&>(text);
    struct { std::uint8_t* volatile owner; const char* volatile source; } captured = {object, source};
    field<std::uint8_t>(captured.owner, 0) = 0;
    field<std::uint8_t>(captured.owner, 0x65) = 0;
    if (captured.source != nullptr)
        nr::physics::rts_strncpy(reinterpret_cast<char*>(captured.owner), captured.source, 100);
    return captured.owner;
}

// rts.dll 1000D930, 38 bytes. Release can change the actual incoming filename word.
__declspec(noinline) std::uint32_t __fastcall rts_runtime_load_options_1000d930(std::uint8_t* object, void*, const char* filename) {
    std::uint8_t* volatile captured = object;
    rts_runtime_release_options_1000df30(captured, nullptr);
    auto* input = reinterpret_cast<const volatile char*>(static_cast<const char* volatile&>(filename));
    auto* output = reinterpret_cast<volatile char*>(captured + 4);
    char character;
    do { character = *input++; *output++ = character; } while (character != 0);
    return rts_options_parse_1000dde0(captured, nullptr);
}

// rts.dll 1000D960, 182 bytes. The list cursor remains live across the formatter callback.
__declspec(noinline) std::uint32_t __fastcall rts_options_save_1000d960(std::uint8_t* object, void*, const char* filename) {
    const auto source = static_cast<const char* volatile&>(filename);
    struct {
        std::uint8_t* volatile owner;
        const char* volatile source;
        nr::physics::RtsFile* volatile stream;
    } captured;
    captured.owner = object;
    captured.source = source;
    if (captured.source != nullptr)
        nr::physics::rts_strncpy(reinterpret_cast<char*>(captured.owner + 4), captured.source, 0x100);
    if (field<Link*>(captured.owner, 0x105) == nullptr) return 1;
    if (field<std::uint8_t>(captured.owner, 4) == 0) return 1;
    captured.stream = nr::physics::rts_open_stream_100172b5(
        reinterpret_cast<char*>(captured.owner + 4), rts_options_write_mode_1002b9dc);
    if (captured.stream == nullptr) return 0;
    auto* node = field<Link*>(captured.owner, 0x105);
    if (node != nullptr) {
        auto* next = node->next;
        auto* entry = node->entry;
        field<Link*>(captured.owner, 0x109) = next;
        while (entry != nullptr) {
            if (field<std::uint8_t>(entry, 0x65) == 0)
                nr::physics::rts_print_stream_10017033(captured.stream, rts_options_line_format_1002b9e0, entry);
            node = field<Link*>(captured.owner, 0x109);
            if (node == nullptr) break;
            entry = node->entry;
            next = node->next;
            field<Link*>(captured.owner, 0x109) = next;
        }
    }
    nr::physics::rts_fclose(captured.stream);
    field<std::uint8_t>(captured.owner, 0x10D) = 0;
    return 1;
}

// RTS 1000DF30, 195 bytes. Keep native free packets and callback-driven reads.
#pragma runtime_checks("", off)
__declspec(naked) void __fastcall rts_runtime_release_options_1000df30(std::uint8_t* object, void*) {
    __asm {
    native_1000df30:
        push	esi
    native_1000df31:
        mov	esi, ecx
    native_1000df33:
        mov	al, byte ptr [esi + 10dh]
    native_1000df39:
        test	al, al
    native_1000df3b:
        je	native_1000df44
    native_1000df3d:
        push	0h
    native_1000df3f:
        call	rts_options_save_1000d960
    native_1000df44:
        mov	eax, dword ptr [esi + 105h]
    native_1000df4a:
        test	eax, eax
    native_1000df4c:
        je	native_1000dff1
    native_1000df52:
        push	edi
    native_1000df53:
        mov	eax, dword ptr [esi + 105h]
    native_1000df59:
        test	eax, eax
    native_1000df5b:
        jne	native_1000df61
    native_1000df5d:
        xor	edi, edi
    native_1000df5f:
        jmp	native_1000df6c
    native_1000df61:
        mov	ecx, dword ptr [eax + 4h]
    native_1000df64:
        mov	edi, dword ptr [eax]
    native_1000df66:
        mov	dword ptr [esi + 109h], ecx
    native_1000df6c:
        mov	ecx, dword ptr [esi + 105h]
    native_1000df72:
        test	ecx, ecx
    native_1000df74:
        je	native_1000dfd5
    native_1000df76:
        cmp	dword ptr [ecx], edi
    native_1000df78:
        jne	native_1000df9d
    native_1000df7a:
        mov	eax, dword ptr [esi + 109h]
    native_1000df80:
        cmp	eax, ecx
    native_1000df82:
        jne	native_1000df8d
    native_1000df84:
        mov	edx, dword ptr [eax + 4h]
    native_1000df87:
        mov	dword ptr [esi + 109h], edx
    native_1000df8d:
        mov	eax, dword ptr [ecx + 4h]
    native_1000df90:
        test	ecx, ecx
    native_1000df92:
        mov	dword ptr [esi + 105h], eax
    native_1000df98:
        je	native_1000dfd5
    native_1000df9a:
        push	ecx
    native_1000df9b:
        jmp	native_1000dfcd
    native_1000df9d:
        mov	eax, dword ptr [ecx + 4h]
    native_1000dfa0:
        test	eax, eax
    native_1000dfa2:
        je	native_1000dfd5
    native_1000dfa4:
        cmp	dword ptr [eax], edi
    native_1000dfa6:
        je	native_1000dfb3
    native_1000dfa8:
        mov	ecx, eax
    native_1000dfaa:
        mov	eax, dword ptr [eax + 4h]
    native_1000dfad:
        test	eax, eax
    native_1000dfaf:
        jne	native_1000dfa4
    native_1000dfb1:
        jmp	native_1000dfd5
    native_1000dfb3:
        mov	edx, dword ptr [esi + 109h]
    native_1000dfb9:
        cmp	edx, eax
    native_1000dfbb:
        jne	native_1000dfc6
    native_1000dfbd:
        mov	edx, dword ptr [edx + 4h]
    native_1000dfc0:
        mov	dword ptr [esi + 109h], edx
    native_1000dfc6:
        mov	edx, dword ptr [eax + 4h]
    native_1000dfc9:
        push	eax
    native_1000dfca:
        mov	dword ptr [ecx + 4h], edx
    native_1000dfcd:
        call	nr::physics::rts_memory_free_1000c5b0
    native_1000dfd2:
        add	esp, 4h
    native_1000dfd5:
        test	edi, edi
    native_1000dfd7:
        je	native_1000dfe2
    native_1000dfd9:
        push	edi
    native_1000dfda:
        call	nr::physics::rts_memory_free_1000c5b0
    native_1000dfdf:
        add	esp, 4h
    native_1000dfe2:
        mov	eax, dword ptr [esi + 105h]
    native_1000dfe8:
        test	eax, eax
    native_1000dfea:
        jne	native_1000df53
    native_1000dff0:
        pop	edi
    native_1000dff1:
        pop	esi
    native_1000dff2:
        ret
    }
}
#pragma runtime_checks("", restore)

// rts.dll 1000DDE0, 323 bytes. Keep the original scratch layout and allocation-failure paths.
__declspec(noinline) std::uint32_t __fastcall rts_options_parse_1000dde0(std::uint8_t* object, void*) {
    std::uint8_t* volatile captured = object;
    ParseScratch scratch;
    scratch.success = 1;
    rts_runtime_release_options_1000df30(captured, nullptr);
    nr::physics::RtsFile* volatile stream = nr::physics::rts_open_stream_100172b5(
        reinterpret_cast<char*>(captured + 4), rts_options_read_mode_1002b9fc);
    std::uint32_t result = 0;
    if (stream == nullptr) return 0;
    while (rts_options_read_line_1000e170(captured, nullptr, stream, scratch.line)) {
        if (nr::physics::rts_memory_allocate_1000c530(&scratch.entry, 0x66) == 0) goto close;
        auto* allocation = *reinterpret_cast<void* volatile*>(&scratch.entry);
        if (allocation == nullptr) goto close;
        std::uint8_t* volatile entry = rts_options_entry_1000d850(static_cast<std::uint8_t*>(allocation), nullptr, scratch.line);
        if (entry == nullptr) goto close;
        if (nr::physics::rts_memory_allocate_1000c530(&scratch.link, 8) != 0) {
            auto* node = static_cast<Link*>(*reinterpret_cast<void* volatile*>(&scratch.link));
            if (node != nullptr) {
                auto* head = field<Link*>(captured, 0x105);
                node->entry = entry;
                node->next = head;
                field<Link*>(captured, 0x105) = node;
            }
        }
        auto* previous = field<Link*>(captured, 0x105);
        if (previous->entry == entry) {
            auto* tail = previous->next;
            if (tail != nullptr) {
                auto* next = tail->next;
                field<Link*>(captured, 0x105) = tail;
                while (next != nullptr) { tail = next; next = tail->next; }
                tail->next = previous;
                previous->next = nullptr;
            }
        } else {
            auto* node = previous->next;
            while (node != nullptr && node->entry != entry) { previous = node; node = node->next; }
            if (node != nullptr) {
                auto* next = node->next;
                if (next != nullptr) {
                    auto* link = &previous->next;
                    *link = next;
                    Link* tail;
                    do {
                        tail = *link;
                        next = tail->next;
                        link = &tail->next;
                    } while (next != nullptr);
                    tail->next = node;
                    node->next = nullptr;
                }
            }
        }
    }
    result = scratch.success;
close:
    nr::physics::rts_fclose(stream);
    return result;
}

// rts.dll 1000E170, 55 bytes. Only the first LF changes; the buffer identity survives fgets.
__declspec(noinline) bool __fastcall rts_options_read_line_1000e170(std::uint8_t*, void*, nr::physics::RtsFile* stream, char* buffer) {
    const auto input = static_cast<nr::physics::RtsFile* volatile&>(stream);
    struct {
        nr::physics::RtsFile* volatile stream;
        char* volatile buffer;
        char* volatile newline;
    } captured;
    captured.stream = input;
    captured.buffer = static_cast<char* volatile&>(buffer);
    if (rts_options_fgets_10017aa2(captured.buffer, 100, captured.stream) == nullptr) return false;
    captured.newline = nr::physics::rts_strchr(captured.buffer, 10);
    if (captured.newline != nullptr) *reinterpret_cast<volatile char*>(captured.newline) = 0;
    return true;
}

// rts.dll 10017AA2, 98 bytes. Count and the EOF comparison use the actual caller words.
__declspec(noinline) char* __cdecl rts_options_fgets_10017aa2(char* buffer, std::int32_t count, nr::physics::RtsFile* input) {
    const auto positive = static_cast<volatile std::int32_t&>(count) > 0;
    char* volatile result = static_cast<char* volatile&>(buffer);
    auto* output = reinterpret_cast<volatile std::uint8_t*>(result);
    if (!positive) return nullptr;
    nr::physics::RtsFile* volatile stream = static_cast<nr::physics::RtsFile* volatile&>(input);
    nr::physics::rts_lock_file(stream);
    for (;;) {
        auto& remaining = static_cast<volatile std::int32_t&>(count);
        remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(remaining) - 1u);
        if (remaining == 0) break;
        const auto available = static_cast<std::int32_t>(static_cast<std::uint32_t>(stream->count) - 1u);
        stream->count = available;
        std::uint32_t character;
        if (available < 0) character = nr::physics::rts_filbuf_1001b0ca(stream);
        else {
            auto* cursor = stream->cursor;
            character = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
            stream->cursor = cursor + 1;
        }
        if (character == UINT32_MAX) {
            if (output == reinterpret_cast<volatile std::uint8_t*>(static_cast<char* volatile&>(buffer))) {
                result = nullptr;
                goto unlock;
            }
            break;
        }
        *output++ = static_cast<std::uint8_t>(character);
        if (static_cast<std::uint8_t>(character) == 10) break;
    }
    *output &= 0;
unlock:
    nr::physics::rts_unlock_file(stream);
    return result;
}

}
