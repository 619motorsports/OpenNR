#include "audio_tick.h"
#include "audio_list_lifetime.h"
#include "../physics/track_coordinates.h"
#include "../physics/track_initialization.h"

namespace nr2003::server {

using menus::AudioChannelList;
using menus::AudioChannelNode;
using menus::AudioChannelNodeQueue;

AudioChannelNode** __fastcall pending_audio_list_begin_004ef9c0(AudioChannelList*, void*, AudioChannelNode**);
AudioChannelNode* __fastcall initialize_registered_audio_node_004efa50(AudioChannelNode*, void*,
    void* const*, AudioChannelNode*, AudioChannelNode*);
AudioChannelNode* __fastcall allocate_audio_priority_node_004f36d0(AudioChannelNodeQueue*, void*,
    std::uint32_t, std::uint32_t, const char*);
AudioChannelNode** __fastcall erase_audio_priority_node_004f3650(AudioChannelList*, void*,
    AudioChannelNode**, AudioChannelNode*);

void** __fastcall store_audio_priority_cursor_004f3640(void* value, void*, void** output) {
    *static_cast<void* volatile*>(output) = value;
    return output;
}

void** __fastcall initialize_audio_priority_reference_004f36f0(void** slot, void*, void* const* input) {
    auto* value = *static_cast<void* const volatile*>(input);
    *static_cast<void* volatile*>(slot) = value;
    if (value) ++reinterpret_cast<volatile std::uint32_t*>(value)[1];
    return slot;
}

}

namespace nr2003 {
namespace {

using menus::AudioChannelList;
using menus::AudioChannelNode;
using menus::AudioChannelQueuePool;
using menus::audio_links;

const float* priority_time(const void* voice, const float& zero) {
    const auto* fields = static_cast<const std::uint8_t*>(voice);
    const auto* clock = *reinterpret_cast<void* const volatile*>(fields + 0x08);
    if (!clock) return &zero;
    return reinterpret_cast<const float*>(static_cast<const std::uint8_t*>(clock) + 0x0c);
}

enum class Placement { tail, before_lower_score, before_earlier_time };

template <auto Begin, auto Allocate, auto Initialize, auto InitializeReference, auto StoreCursor, auto Erase>
void insert_priority_voice(AudioChannelList* storage, void* const* input,
    const void* threshold, const float& zero, const char* node_label) {
    auto* voice = *static_cast<void* const volatile*>(input);
    double score;
    unsigned char status;
    // Select the larger of gain * scale and the floor (the floor also wins
    // for unordered operands). Spill only the incoming score to double.
    __asm {
        mov ecx, voice
        fld dword ptr [ecx + 30h]
        fmul dword ptr [ecx + 2ch]
        fld dword ptr [ecx + 34h]
        fcompp
        fnstsw ax
        test ah, 05h
        jp incoming_floor
        fld dword ptr [ecx + 30h]
        fmul dword ptr [ecx + 2ch]
        jmp incoming_score
    incoming_floor:
        fld dword ptr [ecx + 34h]
    incoming_score:
        fst score
        mov ecx, threshold
        fcomp qword ptr [ecx]
        fnstsw ax
        mov status, ah
    }
    const auto threshold_status = status & 0x41;
    // Reject ordered negative/zero scores, but still enqueue unordered scores.
    if (threshold_status == 0x01 || threshold_status == 0x40) return;

    const auto* incoming_time = priority_time(voice, zero);
    double time_snapshot;
    __asm {
        mov ecx, incoming_time
        fld dword ptr [ecx]
        fstp time_snapshot
    }
    auto& list = *static_cast<volatile AudioChannelList*>(storage);
    auto* const sentinel = reinterpret_cast<AudioChannelNode*>(storage);
    AudioChannelNode* position;
    Begin(storage, nullptr, &position);
    auto placement = Placement::tail;
    while (position != sentinel) {
        auto* pending = static_cast<volatile AudioChannelNode*>(position)->payload;
        if (pending) {
            __asm {
                mov ecx, pending
                fld dword ptr [ecx + 30h]
                fmul dword ptr [ecx + 2ch]
                fld dword ptr [ecx + 34h]
                fcompp
                fnstsw ax
                test ah, 05h
                jp pending_floor
                fld dword ptr [ecx + 30h]
                fmul dword ptr [ecx + 2ch]
                jmp pending_score
            pending_floor:
                fld dword ptr [ecx + 34h]
            pending_score:
                fcom score
                fnstsw ax
                test ah, 05h
                jnp lower_score
                fcomp score
                fnstsw ax
                and ah, 44h
                jmp score_compared
            lower_score:
                fstp st(0)
                mov ah, 01h
            score_compared:
                mov status, ah
            }
            if (status == 0x01) {
                placement = Placement::before_lower_score;
                break;
            }
            if (status == 0x40) {
                const auto* pending_time = priority_time(pending, zero);
                __asm {
                    mov ecx, pending_time
                    fld dword ptr [ecx]
                    fcomp time_snapshot
                    fnstsw ax
                    mov status, ah
                }
                if ((status & 0x05) == 0x01) {
                    placement = Placement::before_earlier_time;
                    break;
                }
            }
        }
        position = audio_links(position).previous;
    }

    auto* pool = static_cast<AudioChannelQueuePool*>(list.pool);
    auto* node = Allocate(&pool->queue, nullptr, sizeof(AudioChannelNode), 1, node_label);
    if (placement != Placement::before_earlier_time && node) {
        node = Initialize(node, nullptr, input, nullptr, nullptr);
    }
    if (node) {
        auto& fields = *static_cast<volatile AudioChannelNode*>(node);
        auto& cursor = static_cast<AudioChannelNode* volatile&>(position);
        switch (placement) {
        case Placement::tail: {
            auto* tail = static_cast<AudioChannelNode*>(list.next);
            fields.previous = sentinel;
            fields.next = tail;
            list.next = node;
            audio_links(tail).previous = node;
            list.count = list.count + 1;
            break;
        }
        case Placement::before_lower_score:
            fields.previous = cursor;
            fields.next = audio_links(cursor).next;
            audio_links(audio_links(cursor).next).previous = node;
            audio_links(cursor).next = node;
            list.count = list.count + 1;
            break;
        case Placement::before_earlier_time: {
            fields.next = nullptr;
            fields.previous = nullptr;
            InitializeReference(&node->payload, nullptr, input);
            fields.previous = cursor;
            fields.next = audio_links(cursor).next;
            auto* neighbor = audio_links(cursor).next;
            const auto count = list.count;
            audio_links(neighbor).previous = node;
            list.count = count + 1;
            audio_links(cursor).next = node;
            break;
        }
        }
    } else if (placement != Placement::before_lower_score) {
        void* unused;
        StoreCursor(storage, nullptr, &unused);
    }

    const auto count = static_cast<std::int32_t>(list.count);
    const auto capacity = *reinterpret_cast<volatile std::int32_t*>(
        reinterpret_cast<std::uint8_t*>(storage) + sizeof(AudioChannelList));
    if (count > capacity) {
        AudioChannelNode* unused;
        Erase(storage, nullptr, &unused, static_cast<AudioChannelNode*>(list.next));
    }
}

} // namespace

namespace menus {

void __fastcall insert_audio_priority_voice_004f38a0(AudioChannelList* storage, void*, void* const* input) {
    insert_priority_voice<pending_audio_list_begin_004efeb0, allocate_audio_priority_node_004f3bc0,
        initialize_registered_audio_node_004eff40, initialize_audio_priority_reference_004f3be0,
        store_audio_priority_cursor_004f3b30, erase_audio_priority_node_004f3b40>(
        storage, input, nr::physics::track_constant_006ea4b0, nr::physics::track_zero_006ea454,
        audio_root_node_label_00740780);
}

}

namespace server {

namespace {
constexpr float priority_time_zero_006e9454 = 0.0f;
constexpr double priority_threshold_006e94b0 = 0.0;
constexpr char priority_node_label_0073f7e8[] = "List node.";
}

void __fastcall insert_audio_priority_voice_004f33b0(AudioChannelList* storage, void*, void* const* input) {
    insert_priority_voice<pending_audio_list_begin_004ef9c0, allocate_audio_priority_node_004f36d0,
        initialize_registered_audio_node_004efa50, initialize_audio_priority_reference_004f36f0,
        store_audio_priority_cursor_004f3640, erase_audio_priority_node_004f3650>(
        storage, input, &priority_threshold_006e94b0, priority_time_zero_006e9454, priority_node_label_0073f7e8);
}

}

}
