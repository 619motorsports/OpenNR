#include "ogl_resource_factory_lists.h"

namespace nr::graphics {
namespace {
using hierarchy_detail::at;
using hierarchy_detail::field;

struct PopulationFrame {
    std::uint32_t saved[4];
    std::uint32_t scratch[4];
    std::uint32_t return_pc;
    void* incoming;
};
struct InsertionFrame {
    void* raw;
    std::uint32_t return_pc;
    void* output;
    const void* position;
    const void* payload;
};
static_assert(sizeof(void*) == 4);
static_assert(offsetof(PopulationFrame, scratch) == 0x10);
static_assert(offsetof(PopulationFrame, return_pc) == 0x20);
static_assert(offsetof(PopulationFrame, incoming) == 0x24);
static_assert(sizeof(PopulationFrame) == 0x28);
static_assert(offsetof(InsertionFrame, output) == 8);
static_assert(offsetof(InsertionFrame, position) == 12);
static_assert(offsetof(InsertionFrame, payload) == 16);
static_assert(sizeof(InsertionFrame) == 20);

__declspec(noinline) void* __cdecl insert_words(void* frame, void* receiver) {
    field<void*>(frame, 0) = nullptr;
    const auto status = ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(frame), 12);
    void* node = nullptr;
    if (status != 0) node = field<void*>(frame, 0);
    if (node == nullptr) {
        auto* output = field<void*>(frame, 8);
        field<void*>(output, 0) = receiver;
        return output;
    }

    auto* payload_word = field<const void*>(frame, 16);
    field<std::uint32_t>(node, 0) = 0;
    field<std::uint32_t>(node, 4) = 0;
    const auto payload = field<std::uint32_t>(const_cast<void*>(payload_word), 0);
    auto* position_word = field<const void*>(frame, 12);
    field<std::uint32_t>(node, 8) = payload;
    auto* position = field<void*>(const_cast<void*>(position_word), 0);
    field<void*>(node, 4) = position;
    auto* previous = field<void*>(position, 0);
    field<void*>(position, 0) = node;
    auto count = field<std::uint32_t>(receiver, 8);
    field<void*>(node, 0) = previous;
    ++count;
    field<void*>(previous, 4) = node;
    field<std::uint32_t>(receiver, 8) = count;
    auto* output = field<void*>(frame, 8);
    field<void*>(output, 0) = node;
    return output;
}

__declspec(noinline) std::uint32_t __cdecl populate_words(void* frame, void* receiver,
    const void* initial_source, std::uint32_t first_count) {
    field<const void*>(receiver, 0x10) = initial_source;
    std::uint32_t index = 0;
    if (static_cast<std::int32_t>(first_count) > 0) {
        auto* list = at(receiver, 0x2bf56);
        do {
            auto* source = field<void*>(receiver, 0x10);
            field<void*>(frame, 0x10) = list;
            auto* array = field<void*>(source, 0x18);
            field<void*>(frame, 0x24) = field<void*>(array, index * 4);
            insert_ogl_resource_list_10042fc0(list, nullptr, at(frame, 0x14), at(frame, 0x10), at(frame, 0x24));
            if (field<void*>(frame, 0x14) == list) return 0;
            add_reference_ogl_object_100060d0(field<void*>(frame, 0x24));
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(first_count));
    }

    auto* source = field<void*>(receiver, 0x10);
    index = 0;
    auto second_count = field<std::uint32_t>(source, 0x24);
    field<std::uint32_t>(frame, 0x10) = second_count;
    if (static_cast<std::int32_t>(second_count) > 0) {
        auto* list = at(receiver, 0x2bf66);
        do {
            source = field<void*>(receiver, 0x10);
            field<void*>(frame, 0x14) = list;
            auto* array = field<void*>(source, 0x20);
            field<void*>(frame, 0x24) = field<void*>(array, index * 4);
            insert_ogl_resource_list_10042fc0(list, nullptr, at(frame, 0x18), at(frame, 0x14), at(frame, 0x24));
            if (field<void*>(frame, 0x18) == list) return 0;
            auto* payload = field<void*>(frame, 0x24);
            auto* state = field<void*>(payload, 0x30);
            const auto flags = field<std::uint32_t>(state, 0x0c);
            if ((flags >> 5) & 1) {
                auto* filtered = at(receiver, 0x2bf76);
                field<void*>(frame, 0x14) = filtered;
                insert_ogl_resource_list_10042fc0(filtered, nullptr, at(frame, 0x1c), at(frame, 0x14), at(frame, 0x24));
                if (field<void*>(frame, 0x1c) == filtered) return 0;
                second_count = field<std::uint32_t>(frame, 0x10);
            }
            add_reference_ogl_object_100060d0(field<void*>(frame, 0x24));
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(second_count));
    }

    source = field<void*>(receiver, 0x10);
    index = 0;
    const auto third_count = field<std::uint32_t>(source, 0x2c);
    field<std::uint32_t>(frame, 0x10) = third_count;
    if (static_cast<std::int32_t>(third_count) > 0) {
        auto* list = at(receiver, 0x2bf86);
        do {
            source = field<void*>(receiver, 0x10);
            field<void*>(frame, 0x1c) = list;
            auto* array = field<void*>(source, 0x28);
            field<void*>(frame, 0x24) = field<void*>(array, index * 4);
            insert_ogl_resource_list_10042fc0(list, nullptr, at(frame, 0x18), at(frame, 0x1c), at(frame, 0x24));
            if (field<void*>(frame, 0x18) == list) return 0;
            add_reference_ogl_object_100060d0(field<void*>(frame, 0x24));
            if (read_ogl_resource_list_flag_1004ac10(field<void*>(frame, 0x24)) != 0) {
                auto* filtered = at(receiver, 0x2bf96);
                field<void*>(frame, 0x1c) = filtered;
                insert_ogl_resource_list_10042fc0(filtered, nullptr, at(frame, 0x14), at(frame, 0x1c), at(frame, 0x24));
                if (field<void*>(frame, 0x14) == filtered) return 0;
                add_reference_ogl_object_100060d0(field<void*>(frame, 0x24));
            }
            const auto limit = field<std::uint32_t>(frame, 0x10);
            ++index;
            if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(limit)) break;
        } while (true);
    }
    if (rebuild_ogl_resource_hierarchy_10053680(receiver) != 1) return 0;
    return rebuild_ogl_resource_partition_100531e0(receiver) == 1 ? 1u : 0u;
}
}

// rend_ogl.dll 1004AC10..1004AC1C: AND EAX,1 defines the full result.
std::uint32_t __fastcall read_ogl_resource_list_flag_1004ac10(const void* resource) {
    auto* state = field<void*>(const_cast<void*>(resource), 0x28);
    return field<std::uint8_t>(state, 0xbc) & 1u;
}

// rend_ogl.dll 10042FC0..1004302F: F is the actual S-4 output/public-word frame.
__declspec(naked) void* __fastcall insert_ogl_resource_list_10042fc0(void*, void*, void*, const void*, const void*) {
    __asm {
        push ecx
        push esi
        lea eax, [esp + 4]
        mov esi, ecx
        push esi
        push eax
        call insert_words
        add esp, 8
        pop esi
        pop ecx
        ret 0ch
    }
}

// rend_ogl.dll 100525D0..10052788: preserve B+24 as the actual incoming word.
__declspec(naked) std::uint32_t __fastcall populate_ogl_resource_factory_lists_100525d0(void*, void*, const void*) {
    __asm {
        mov eax, [esp + 4]
        sub esp, 10h
        push ebx
        push ebp
        mov ebp, [eax + 1ch]
        push esi
        push edi
        mov esi, ecx
        mov edx, esp
        push ebp
        push eax
        push esi
        push edx
        call populate_words
        add esp, 10h
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 10h
        ret 4
    }
}
}
