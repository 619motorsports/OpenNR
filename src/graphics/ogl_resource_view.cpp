#if defined(NR2003_OGL_AUXILIARY_VECTOR_ONLY)
#if !defined(__clang__) || !defined(_M_IX86)
#error The auxiliary-vector method requires the selected Clang i686 thiscall profile.
#endif
#include <cstdint>

namespace nr::graphics {
// rend_ogl.dll 1001E4A0..1001E4BC, 29 bytes. ECX receiver, one output word, RET4.
__declspec(noinline) void* __attribute__((thiscall)) get_ogl_resource_auxiliary_vector_1001e4a0(
    void* object, void* output) {
    auto* const auxiliary = *reinterpret_cast<void* volatile*>(
        static_cast<std::uint8_t*>(object) + 0x0c);
    if (auxiliary) {
        auto* const table = *static_cast<void* volatile*>(auxiliary);
        using Method = void* (__thiscall*)(void*, void*);
        const auto method = *reinterpret_cast<Method volatile*>(
            static_cast<std::uint8_t*>(table) + 0x20);
        [[clang::musttail]] return method(auxiliary, static_cast<void* volatile&>(output));
    }
    auto* const result = static_cast<void* volatile&>(output);
    auto* const words = static_cast<volatile std::uint32_t*>(result);
    words[2] = 0;
    words[1] = 0;
    words[0] = 0;
    return result;
}
} // namespace nr::graphics

#elif defined(NR2003_OGL_TRANSFORM_DELETE_ONLY)
#if !defined(__clang__) || !defined(_M_IX86)
#error The transform delete methods require the selected Clang i686 thiscall profile.
#endif
#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_texture_interface.h"
#include <intrin.h>

namespace nr::graphics {
void __fastcall destroy_ogl_resource_transform_10020280(void*);

// rend_ogl.dll 10022B90..10022BB1, 34 bytes. Read the caller's flag after cleanup.
__declspec(noinline) void* __attribute__((thiscall)) delete_ogl_resource_transform_10022b90(
    void* object, std::uint32_t) {
    destroy_ogl_resource_transform_10020280(object);
    const auto* const flag_home =
        static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    const auto flag = *flag_home;
    if ((flag & 1u) != 0 && object) ogl_mem_free_10057d08(object);
    return object;
}

// rend_ogl.dll 10023530..10023537, eight bytes. Keep the original call packet.
__declspec(noinline) void* __attribute__((thiscall)) delete_ogl_resource_transform_interface_10023530(
    void* interface_pointer, std::uint32_t flags) {
    const auto object = reinterpret_cast<void*>(
        reinterpret_cast<std::uintptr_t>(interface_pointer) - std::uint32_t{0x30});
    [[clang::musttail]] return delete_ogl_resource_transform_10022b90(
        object, static_cast<volatile std::uint32_t&>(flags));
}

const char* __cdecl ogl_compiled_name_10022b80();
void* __fastcall clone_ogl_resource_transform_10016b60(void*);
void __attribute__((thiscall)) capture_ogl_compiled_instance_10020080(void*, void* volatile);
void __fastcall draw_ogl_compiled_pass_10020160(void*);
void __fastcall draw_ogl_compiled_pass32_100200f0(void*);
void __attribute__((thiscall)) set_ogl_compiled_child_vector_10020230(void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall set_ogl_compiled_child_values_10020250(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall set_ogl_compiled_child_pair_10020260(void*, void*, std::uint32_t, std::uint32_t);
void __attribute__((thiscall)) forward_ogl_transform_phase34_10022b60(void*);
void __attribute__((thiscall)) forward_ogl_transform_phase38_10022b70(void*);
bool __fastcall test_ogl_compiled_child_10020270(void*);
std::uint32_t __fastcall set_ogl_resource_transform_vector_10022ab0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall set_ogl_resource_transform_pair_10022ad0(void*, void*, std::uint32_t, std::uint32_t);
void* __fastcall set_ogl_transform_euler_1001fea0(void*, void*, float, float, float);
void* __fastcall set_ogl_transform_quaternion_1001ff30(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall get_ogl_resource_transform_angles_1001ff10(void*, void*, void*, void*, void*);
void* __fastcall get_ogl_resource_transform_vector_10022af0(void*, void*, void*);
void* __fastcall acquire_ogl_resource_transform_child_10022b10(void*);
void __fastcall replace_ogl_resource_transform_child_10022b30(void*, void*, void*);

#pragma section(".rdata", read)
__declspec(allocate(".rdata")) void* ogl_resource_transform_table_10066254[1] = {
    reinterpret_cast<void*>(&delete_ogl_resource_transform_interface_10023530),
};

__declspec(allocate(".rdata")) void* ogl_resource_transform_table_10066258[8] = {
    reinterpret_cast<void*>(&set_ogl_resource_transform_vector_10022ab0),
    reinterpret_cast<void*>(&set_ogl_resource_transform_pair_10022ad0),
    reinterpret_cast<void*>(&set_ogl_transform_euler_1001fea0),
    reinterpret_cast<void*>(&set_ogl_transform_quaternion_1001ff30),
    reinterpret_cast<void*>(&get_ogl_resource_transform_angles_1001ff10),
    reinterpret_cast<void*>(&get_ogl_resource_transform_vector_10022af0),
    reinterpret_cast<void*>(&acquire_ogl_resource_transform_child_10022b10),
    reinterpret_cast<void*>(&replace_ogl_resource_transform_child_10022b30),
};

__declspec(allocate(".rdata")) void* ogl_resource_transform_table_10066278[2] = {
    reinterpret_cast<void*>(&add_reference_ogl_archive_10023040),
    reinterpret_cast<void*>(&release_ogl_archive_10023050),
};

__declspec(allocate(".rdata")) void* ogl_resource_transform_table_10066280[17] = {
    reinterpret_cast<void*>(&ogl_compiled_name_10022b80),
    reinterpret_cast<void*>(&delete_ogl_resource_transform_10022b90),
    reinterpret_cast<void*>(&clone_ogl_resource_transform_10016b60),
    reinterpret_cast<void*>(&draw_ogl_compiled_pass16_100201c0),
    reinterpret_cast<void*>(&draw_ogl_compiled_pass8_1001ffa0),
    reinterpret_cast<void*>(&draw_ogl_compiled_instance_10020010),
    reinterpret_cast<void*>(&capture_ogl_compiled_instance_10020080),
    reinterpret_cast<void*>(&ogl_default_true_10005a30),
    reinterpret_cast<void*>(&draw_ogl_compiled_pass_10020160),
    reinterpret_cast<void*>(&draw_ogl_compiled_pass32_100200f0),
    reinterpret_cast<void*>(&set_ogl_compiled_child_vector_10020230),
    reinterpret_cast<void*>(&set_ogl_compiled_child_values_10020250),
    reinterpret_cast<void*>(&set_ogl_compiled_child_pair_10020260),
    reinterpret_cast<void*>(&forward_ogl_transform_phase34_10022b60),
    reinterpret_cast<void*>(&forward_ogl_transform_phase38_10022b70),
    reinterpret_cast<void*>(&test_ogl_compiled_child_10020270),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
};

__declspec(allocate(".rdata")) void* ogl_resource_transform_table_100662c4[8] = {
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
};

} // namespace nr::graphics

#else
#include "ogl_resource_constructor.h"
#include "ogl_compiled_state.h"
#include "ogl_renderer_module.h"
#include <intrin.h>

namespace nr::graphics {
// rend_ogl.dll 10005690, 201 bytes. Read the actual output argument after construction.
std::uint32_t __fastcall create_ogl_resource_view_10005690(void* renderer, void*, void** volatile output) {
    void* allocation = renderer;
    if (!ogl_mem_allocate_10057d0e(&allocation, 0x88) || !allocation) {
        *output = nullptr;
        return 0;
    }
    ogl_frame_field<void*>(allocation, 0) = ogl_named_resource_table_10065550;
    ogl_frame_field<std::uint32_t>(allocation, 8) = 1;
    ogl_frame_field<const void*>(allocation, 4) = ogl_resource_view_table_100654a8;
    ogl_frame_field<std::uint32_t>(allocation, 0x84) = 0;
    ogl_frame_field<std::uint32_t>(allocation, 0x78) = 0;
    ogl_frame_field<std::uint32_t>(allocation, 0x7C) = 0;
    ogl_frame_field<std::uint32_t>(allocation, 0x80) = 0;
    ogl_frame_field<const void*>(allocation, 0) = ogl_resource_view_table_1006568c;
    ogl_frame_field<const void*>(allocation, 4) = ogl_resource_view_table_10065628;
    ogl_frame_field<std::uint32_t>(allocation, 0x30) = 0;
    ogl_frame_field<std::uint32_t>(allocation, 0x34) = 0;
    ogl_frame_field<std::uint32_t>(allocation, 0x38) = 0;
    set_ogl_resource_view_parameters_10005950(allocation, nullptr, 0x3E800000, 0x47C35000, 0xC3480000, 0x43480000, 0xC3480000, 0x43480000);
    set_ogl_resource_rotation_10058300(static_cast<std::uint8_t*>(allocation) + 0x3C, 0.0f, 0.0f, 0.0f);
    *output = allocation;
    return 1;
}

// rend_ogl.dll 10005950, 45 bytes. Preserve actual incoming-word read/store order.
__declspec(noinline) std::uint32_t __fastcall set_ogl_resource_view_parameters_10005950(
    void* object, void*, volatile std::uint32_t first, volatile std::uint32_t second,
    volatile std::uint32_t third, volatile std::uint32_t fourth,
    volatile std::uint32_t fifth, volatile std::uint32_t sixth) {
    const auto a = first;
    const auto b = second;
    ogl_frame_field<std::uint32_t>(object, 0x60) = a;
    const auto c = third;
    ogl_frame_field<std::uint32_t>(object, 0x64) = b;
    const auto d = fourth;
    ogl_frame_field<std::uint32_t>(object, 0x68) = c;
    const auto f = sixth;
    ogl_frame_field<std::uint32_t>(object, 0x6C) = d;
    const auto e = fifth;
    ogl_frame_field<std::uint32_t>(object, 0x70) = f;
    ogl_frame_field<std::uint32_t>(object, 0x74) = e;
    return f;
}
}

#pragma optimize("", off)
namespace nr::graphics {
// rend_ogl.dll 1001DAA0..1001DAC0. Table 100659F8 slot12C, cell10065B24.
// This entry ignores ECX and consumes one public pointer word with RET4.
__declspec(noinline) std::uint32_t __stdcall get_ogl_resource_child_view_1001daa0(void*) {
    const auto* const homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto reference = homes[0];
    if (reference == 0) return 0;
    const auto object = reference - 8u;
    if (object == 0) return 0;
    const auto child = ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(object), 0x30);
    if (child == 0) return 0;
    return child + 0x2cu;
}

// rend_ogl.dll 1001DAD0..1001DAFA. Table 100659F8 slot130, cell10065B28.
// The root entry is stdcall/RET0Ch. Its child call is thiscall with two words.
__declspec(noinline) std::uint32_t __stdcall dispatch_ogl_resource_child_1001dad0(void*, std::uint32_t, std::uint32_t) {
    const auto* const homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto reference = homes[0];
    if (reference == 0) return 0;
    const auto object = reference - 8u;
    if (object == 0) return 0;
    const auto second = homes[2];
    const auto child = ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(object), 0x2c);
    const auto first = homes[1];
    const auto table = ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(child), 0);
    const auto target = ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(table), 0x0c);
    using Call = std::uint32_t (__thiscall*)(void*, std::uint32_t, std::uint32_t);
    return reinterpret_cast<Call>(target)(reinterpret_cast<void*>(child), first, second);
}
}
#pragma optimize("", on)

namespace nr::graphics {
// Constructor-published anchors, not table extents or replacement storage.
extern void* ogl_resource_instance_table_1006638c[];
extern void* ogl_resource_instance_table_10066340[];
extern void* ogl_resource_instance_table_10066338[];
extern void* ogl_resource_instance_table_10066334[];
extern void* ogl_resource_transform_table_100662c4[8];
extern void* ogl_resource_transform_table_10066280[17];
extern void* ogl_resource_transform_table_10066278[2];
extern void* ogl_resource_transform_table_10066258[8];
extern void* ogl_resource_transform_table_10066254[1];

// rend_ogl.dll 100723E8, eleven initialized bytes. Also used by 1003E8B9.
char ogl_resource_list_node_label_100723e8[] = "List node.";

// rend_ogl.dll 1001DDF0..1001DE47, 88 bytes. Untouched holes stay untouched.
__declspec(noinline) void* __fastcall construct_ogl_resource_instance_1001ddf0(void* object) {
    ogl_frame_field<std::uint32_t>(object, 4) = 1;
    ogl_frame_field<void*>(object, 8) = ogl_pool_table_1006597c;
    for (std::uint32_t offset = 0x0c; offset <= 0x24; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x28) = 0;
    ogl_frame_field<void*>(object, 0x2c) = ogl_resource_instance_table_1006638c;
    for (std::uint32_t offset = 0x30; offset <= 0x44; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    ogl_frame_field<void*>(object, 0) = ogl_resource_instance_table_10066340;
    ogl_frame_field<void*>(object, 8) = ogl_resource_instance_table_10066338;
    ogl_frame_field<void*>(object, 0x2c) = ogl_resource_instance_table_10066334;
    return object;
}

// rend_ogl.dll 10022A20..10022AA7, 136 bytes. Rotation uses the existing provider.
__declspec(noinline) void* __fastcall construct_ogl_resource_transform_10022a20(void* object) {
    ogl_frame_field<std::uint32_t>(object, 4) = 1;
    ogl_frame_field<void*>(object, 8) = ogl_pool_table_1006597c;
    for (std::uint32_t offset = 0x0c; offset <= 0x24; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x28) = 0;
    ogl_frame_field<void*>(object, 0x2c) = ogl_resource_transform_table_100662c4;
    ogl_frame_field<std::uint32_t>(object, 0x34) = 0;
    ogl_frame_field<void*>(object, 0x30) = ogl_pool_table_10065ef4;
    ogl_frame_field<std::uint32_t>(object, 0x38) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x3c) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x40) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x50) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x44) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x48) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x4c) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x54) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x58) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x5c) = 0;
    ogl_frame_field<void*>(object, 0) = ogl_resource_transform_table_10066280;
    ogl_frame_field<void*>(object, 8) = ogl_resource_transform_table_10066278;
    ogl_frame_field<void*>(object, 0x2c) = ogl_resource_transform_table_10066258;
    ogl_frame_field<void*>(object, 0x30) = ogl_resource_transform_table_10066254;
    set_ogl_resource_rotation_10058300(static_cast<std::uint8_t*>(object) + 0x60, 0.0f, 0.0f, 0.0f);
    return object;
}

// rend_ogl.dll 10043030..1004304A, 27 bytes. First argument is a borrowed word.
__declspec(noinline) void* __fastcall construct_ogl_resource_list_node_10043030(
    void* node, void*, void*, std::uint32_t, std::uint32_t) {
    const auto* const homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto second_link = homes[2];
    const auto first_link = homes[1];
    ogl_frame_field<std::uint32_t>(node, 0) = first_link;
    const auto input = homes[0];
    ogl_frame_field<std::uint32_t>(node, 4) = second_link;
    const auto value = ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(input), 0);
    ogl_frame_field<std::uint32_t>(node, 8) = value;
    return node;
}

// rend_ogl.dll 10042B80..10042B88, nine bytes. Full EAX is the output address.
__declspec(noinline) void* __fastcall get_ogl_resource_list_end_10042b80(
    void* list, void*, void** output_home) {
    void** const captured_output = static_cast<void** volatile&>(output_home);
    ogl_frame_field<void*>(captured_output, 0) = list;
    return captured_output;
}

// rend_ogl.dll 10052970..100529ED, 126 bytes. ECX receiver, one word, RET4.
__declspec(noinline) std::uint32_t __fastcall attach_ogl_resource_instance_10052970(
    void* object, void*, void*) {
    auto* const homes = static_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    const auto context = ogl_frame_field<std::uint32_t>(object, 0x2bf72);
    auto* const list = static_cast<std::uint8_t*>(object) + 0x2bf66;
    auto* const sentinel = ogl_frame_field<void*>(list, 4);
    auto* node = allocate_ogl_texture_node_100063e0(
        reinterpret_cast<void*>(context + 0x0cu), nullptr, 0x0c, 1, ogl_resource_list_node_label_100723e8);
    if (node)
        node = construct_ogl_resource_list_node_10043030(
            node, nullptr, const_cast<void**>(homes), 0, 0);
    if (node) {
        ogl_frame_field<void*>(node, 4) = sentinel;
        auto* const first = ogl_frame_field<void*>(sentinel, 0);
        ogl_frame_field<void*>(node, 0) = first;
        ogl_frame_field<void*>(first, 4) = node;
        const auto count = ogl_frame_field<std::uint32_t>(list, 8);
        ogl_frame_field<void*>(sentinel, 0) = node;
        ogl_frame_field<std::uint32_t>(list, 8) = count + 1u;
    } else {
        void* iterator = object;
        get_ogl_resource_list_end_10042b80(list, nullptr, &iterator);
        node = iterator;
    }
    if (node == list) return 0;
    add_reference_ogl_object_100060d0(homes[0]);
    return 1;
}

// rend_ogl.dll 1001D870..1001D940, 209 bytes. Cell10065B1C, anchor100659F8+124.
// ECX is not a public receiver. Three stack words, full EAX, RET0Ch.
__declspec(noinline) std::uint32_t __stdcall create_ogl_resource_instance_1001d870(
    void*, void*, void**) {
    auto* const homes = static_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    const auto reference = reinterpret_cast<std::uintptr_t>(homes[1]);
    auto* const source = reinterpret_cast<void*>(reference ? reference - 8u : 0u);
    void* instance = nullptr;
    if (ogl_mem_allocate_10057d0e(const_cast<void**>(homes + 1), 0x4c)) {
        auto* const allocation = homes[1];
        if (allocation) instance = construct_ogl_resource_instance_1001ddf0(allocation);
    }
    if (instance) {
        void* allocation;
        if (ogl_mem_allocate_10057d0e(&allocation, 0x84) && allocation) {
            auto* const child = construct_ogl_resource_transform_10022a20(allocation);
            if (child) {
                auto* owner = ogl_frame_field<void*>(source, 0x2c);
                auto* const resource = ogl_frame_field<void*>(owner, 8);
                ogl_frame_field<void*>(child, 0x40) = resource;
                add_reference_ogl_object_100060d0(resource);
                owner = ogl_frame_field<void*>(source, 0x2c);
                ogl_frame_field<void*>(instance, 0x30) = child;
                ogl_frame_field<void*>(instance, 0x34) = source;
                auto* const payload_owner = ogl_frame_field<void*>(owner, 8);
                const auto payload = ogl_frame_field<std::uint32_t>(payload_owner, 0x0c);
                ogl_frame_field<std::uint32_t>(child, 0x0c) = payload;
                add_reference_ogl_object_100060d0(source);
                if (attach_ogl_resource_instance_10052970(homes[0], nullptr, instance) == 1) {
                    ogl_frame_field<void*>(homes[2], 0) = static_cast<std::uint8_t*>(instance) + 8;
                    return 1;
                }
            }
        }
        release_ogl_object_100060a0(instance);
    }
    ogl_frame_field<void*>(homes[2], 0) = nullptr;
    return 0;
}

// rend_ogl.dll 1001E400..1001E45F, 96 bytes. Release fields at their native epochs.
__declspec(noinline) void __fastcall destroy_ogl_resource_instance_1001e400(void* object) {
    auto* const child = ogl_frame_field<void*>(object, 0x30);
    ogl_frame_field<void*>(object, 0) = ogl_resource_instance_table_10066340;
    ogl_frame_field<void*>(object, 8) = ogl_resource_instance_table_10066338;
    ogl_frame_field<void*>(object, 0x2c) = ogl_resource_instance_table_10066334;
    release_ogl_object_100060a0(child);
    auto* const source = ogl_frame_field<void*>(object, 0x34);
    release_ogl_object_100060a0(source);
    auto* const auxiliary = ogl_frame_field<void*>(object, 0x38);
    ogl_frame_field<void*>(object, 0x30) = nullptr;
    ogl_frame_field<void*>(object, 0x34) = nullptr;
    if (auxiliary) {
        auto* const table = ogl_frame_field<void*>(auxiliary, 0);
        const auto target = ogl_frame_field<std::uintptr_t>(table, 4);
        using ReleaseAuxiliary = void (__thiscall*)(void*);
        reinterpret_cast<ReleaseAuxiliary>(target)(auxiliary);
        ogl_frame_field<void*>(object, 0x38) = nullptr;
    }
    auto* const allocation = ogl_frame_field<void*>(object, 0x3c);
    if (allocation) {
        ogl_mem_free_10057d08(allocation);
        ogl_frame_field<void*>(object, 0x3c) = nullptr;
    }
    ogl_frame_field<void*>(object, 0) = ogl_pool_table_100658bc;
}

// rend_ogl.dll 10020280..100202BF, 64 bytes. Capture resource before publication.
__declspec(noinline) void __fastcall destroy_ogl_resource_transform_10020280(void* object) {
    auto* const resource = ogl_frame_field<void*>(object, 0x40);
    ogl_frame_field<void*>(object, 0) = ogl_resource_transform_table_10066280;
    ogl_frame_field<void*>(object, 8) = ogl_resource_transform_table_10066278;
    ogl_frame_field<void*>(object, 0x2c) = ogl_resource_transform_table_10066258;
    ogl_frame_field<void*>(object, 0x30) = ogl_resource_transform_table_10066254;
    release_ogl_object_100060a0(resource);
    ogl_frame_field<void*>(object, 0x40) = nullptr;
    ogl_frame_field<void*>(object, 0x30) = ogl_pool_table_10065ef4;
    ogl_frame_field<void*>(object, 0) = ogl_pool_table_100658bc;
}

// rend_ogl.dll 10022C60..10022C81, 34 bytes. Inspect the real flag byte after cleanup.
__declspec(noinline) void* __fastcall delete_ogl_resource_instance_10022c60(
    void* object, void*, std::uint32_t flags) {
    destroy_ogl_resource_instance_1001e400(object);
    const auto flag = *reinterpret_cast<const volatile std::uint8_t*>(&flags);
    if ((flag & 1u) != 0 && object) ogl_mem_free_10057d08(object);
    return object;
}

// Auxiliary-vector method 1001E4A0 uses the native-thiscall branch of this unit.

// rend_ogl.dll 10022AB0..10022AC7, 24 bytes. Third word follows the first store.
__declspec(noinline) std::uint32_t __fastcall set_ogl_resource_transform_vector_10022ab0(
    void* object, void*, std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    const auto x = static_cast<volatile std::uint32_t&>(first);
    const auto y = static_cast<volatile std::uint32_t&>(second);
    ogl_frame_field<std::uint32_t>(object, 0x18) = x;
    const auto z = static_cast<volatile std::uint32_t&>(third);
    ogl_frame_field<std::uint32_t>(object, 0x1c) = y;
    ogl_frame_field<std::uint32_t>(object, 0x20) = z;
    return z;
}

}
#endif
