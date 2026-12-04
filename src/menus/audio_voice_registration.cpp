#include "audio_device_lifetime.h"
#include "../core/task_scheduler.h"

namespace nr2003::menus {

void __cdecl register_audio_voice_004eeb20(void* const* input, std::uint32_t group) {
    if (!*static_cast<volatile std::uint8_t*>(&audio_started_00a6c240)) return;
    if (group == 0 || group == 3) {
        if (nr2003::core::in_foreground_005f8850()) {
            auto* cursor = *static_cast<AudioReferenceRingNode* volatile*>(&audio_registration_head_00a6c1f0);
            auto* tail = *static_cast<AudioReferenceRingNode* volatile*>(&audio_registration_tail_00a6c1f4);
            if (static_cast<volatile AudioReferenceRingNode*>(cursor)->next == tail) return;
            auto* captured = cursor;
            auto* old = static_cast<volatile AudioReferenceRingNode*>(captured)->payload;
            auto* value = *static_cast<void* const volatile*>(input);
            if (old != value) {
                if (old && --reinterpret_cast<volatile std::uint32_t*>(old)[1] == 0) {
                    using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
                    reinterpret_cast<Destroy>((*reinterpret_cast<void***>(old))[0])(old, nullptr, 1);
                    cursor = *static_cast<AudioReferenceRingNode* volatile*>(&audio_registration_head_00a6c1f0);
                }
                static_cast<volatile AudioReferenceRingNode*>(captured)->payload = value;
                if (value) ++reinterpret_cast<volatile std::uint32_t*>(value)[1];
            }
            *static_cast<AudioReferenceRingNode* volatile*>(&audio_registration_head_00a6c1f0) =
                static_cast<volatile AudioReferenceRingNode*>(cursor)->next;
            return;
        }
        if (group == 3) group = 0;
    }
    const auto offset = static_cast<std::uint32_t>(group << 4);
    auto* storage = reinterpret_cast<AudioChannelList*>(reinterpret_cast<std::uintptr_t>(audio_registration_lists_00a6bfb8) + offset);
    auto* list = static_cast<volatile AudioChannelList*>(storage);
    auto* pool = list->pool;
    auto* previous = static_cast<AudioChannelNode*>(list->previous);
    auto* head = reinterpret_cast<AudioChannelNode**>(static_cast<std::uint8_t*>(pool) + 0x3000);
    auto* node = allocate_registered_audio_node_004eff80(head, nullptr, 12, 1, audio_root_node_label_00740780);
    if (!node) return;
    node = initialize_registered_audio_node_004eff40(node, nullptr, input, nullptr, nullptr);
    if (!node) return;
    auto* next = static_cast<volatile AudioChannelNode*>(previous)->next;
    static_cast<volatile AudioChannelNode*>(node)->previous = previous;
    static_cast<volatile AudioChannelNode*>(node)->next = next;
    static_cast<volatile AudioChannelNode*>(previous)->next = node;
    static_cast<volatile AudioChannelNode*>(next)->previous = node;
    list->count = list->count + 1;
}

}
