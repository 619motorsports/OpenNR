#include "../platform/msvc_alias.h"
#include "rts_program_profile_setters.h"
#include "network/rts_options_profile.h"
#include "network/rts_message_format.h"
#include "physics/rts_profile.h"

// Preserve public argument homes instead of optimized buffer-security shadow copies.
#pragma optimize("", off)
namespace nr2003::network {
namespace {
template<class T> volatile T& field(std::uint8_t* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(object + offset);
}

struct Link {
    std::uint8_t* volatile entry;
    Link* volatile next;
};
struct Scratch {
    void* allocation;
    char assignment[100];
    char section[100];
};
NR_ASSERT_LAYOUT_32((sizeof(Link) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(Scratch) == 0xCC && offsetof(Scratch, assignment) == 4 && offsetof(Scratch, section) == 104), "");
}

// rts.dll 1000DA20..1000DC66. Failed link allocations retain the native success and leak behavior.
__declspec(noinline) std::uint32_t __fastcall rts_program_profile_set_text_1000da20(std::uint8_t* object, void*,
    const char* volatile section, const char* volatile key, const char* volatile value, std::uint32_t volatile flags) {
    std::uint8_t* volatile owner = object;
    Scratch scratch;
    if (static_cast<std::uint8_t>(static_cast<volatile std::uint32_t&>(flags)) == 0)
        field<std::uint8_t>(owner, 0x10D) = 1;
    const char* volatile name = static_cast<const char* volatile&>(key);
    const auto text = static_cast<const char* volatile&>(value);
    rts_format_buffer_100166e0(scratch.assignment, rts_program_profile_assignment_format_1002b9e4, name, text);
    const char* volatile section_name = static_cast<const char* volatile&>(section);
    auto* entry = rts_program_profile_find_entry_1000e090(owner, nullptr, section_name, name);
    if (entry != nullptr) {
        auto* input = reinterpret_cast<const volatile char*>(scratch.assignment);
        auto* output = reinterpret_cast<volatile char*>(entry);
        char character;
        do { character = *input++; *output++ = character; } while (character != 0);
        field<std::uint8_t>(entry, 0x65) = static_cast<std::uint8_t>(static_cast<volatile std::uint32_t&>(flags));
        return 1;
    }
    std::uint8_t* volatile section_entry = rts_program_profile_find_section_1000e000(owner, nullptr, section_name);
    if (section_entry == nullptr) {
        rts_format_buffer_100166e0(scratch.section, rts_program_profile_new_section_format_1002b9ec, section_name);
        if (nr::physics::rts_memory_allocate_1000c530(&scratch.allocation, 0x66) == 0) return 0;
        auto* allocated = *reinterpret_cast<std::uint8_t* volatile*>(&scratch.allocation);
        if (allocated == nullptr) return 0;
        section_entry = rts_options_entry_1000d850(allocated, nullptr, scratch.section);
        if (section_entry == nullptr) return 0;
        if (nr::physics::rts_memory_allocate_1000c530(&scratch.allocation, 8) != 0) {
            auto* link = *reinterpret_cast<Link* volatile*>(&scratch.allocation);
            if (link != nullptr) {
                auto* head = field<Link*>(owner, 0x105);
                link->entry = section_entry;
                link->next = head;
                field<Link*>(owner, 0x105) = link;
            }
        }
        auto* previous = field<Link*>(owner, 0x105);
        if (previous->entry == section_entry) {
            auto* node = previous->next;
            if (node != nullptr) {
                auto* next = node->next;
                field<Link*>(owner, 0x105) = node;
                while (next != nullptr) { node = next; next = node->next; }
                node->next = previous;
                previous->next = nullptr;
            }
        } else {
            auto* node = previous->next;
            while (node != nullptr) {
                if (node->entry == section_entry) {
                    auto* next = node->next;
                    if (next != nullptr) {
                        Link* volatile* tail = &previous->next;
                        *tail = next;
                        do {
                            previous = *tail;
                            next = previous->next;
                            tail = &previous->next;
                        } while (next != nullptr);
                        previous->next = node;
                        node->next = nullptr;
                    }
                    break;
                }
                previous = node;
                node = node->next;
            }
        }
    }
    if (nr::physics::rts_memory_allocate_1000c530(&scratch.allocation, 0x66) == 0) return 0;
    auto* allocated = *reinterpret_cast<std::uint8_t* volatile*>(&scratch.allocation);
    if (allocated == nullptr) return 0;
    std::uint8_t* volatile created = rts_options_entry_1000d850(allocated, nullptr, scratch.assignment);
    if (created == nullptr) return 0;
    field<std::uint8_t>(created, 0x65) = static_cast<std::uint8_t>(static_cast<volatile std::uint32_t&>(flags));
    auto* head = field<Link*>(owner, 0x105);
    auto* node = head;
    while (node != nullptr && node->entry != section_entry) node = node->next;
    if (node != nullptr) {
        field<Link*>(owner, 0x109) = head;
        while (head != nullptr) {
            auto* cursor = field<Link*>(owner, 0x109);
            if (cursor->entry == section_entry) break;
            head = cursor->next;
            field<Link*>(owner, 0x109) = head;
        }
    }
    Link* volatile insertion = field<Link*>(owner, 0x109);
    if (insertion != nullptr && nr::physics::rts_memory_allocate_1000c530(&scratch.allocation, 8) != 0) {
        auto* link = *reinterpret_cast<Link* volatile*>(&scratch.allocation);
        if (link != nullptr) {
            link->entry = created;
            auto* next = insertion->next;
            link->next = next;
            insertion->next = link;
        }
    }
    return 1;
}

// rts.dll 1000DC70..1000DCAE. Capture the value before format; reload the other public words afterward.
__declspec(noinline) std::uint32_t __fastcall rts_program_profile_set_integer_1000dc70(std::uint8_t* object, void*,
    const char* volatile section, const char* volatile key, std::int32_t volatile value, std::uint32_t volatile flags) {
    std::uint8_t* volatile owner = object;
    const auto number = static_cast<volatile std::int32_t&>(value);
    char text[20];
    rts_format_buffer_100166e0(text, rts_program_profile_set_number_format_1002b9f4, number);
    return rts_program_profile_set_text_1000da20(owner, nullptr,
        static_cast<const char* volatile&>(section), static_cast<const char* volatile&>(key), text,
        static_cast<volatile std::uint32_t&>(flags));
}

}
#pragma optimize("", on)
