#include "../platform/msvc_alias.h"
#include "rendserv_control_services.h"
#include "../runtime/rts_startup.h"

#include <cstring>
#include <new>

namespace nr::graphics {
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(float) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(RendservRefCounted) == 8 && offsetof(RendservRefCounted, references) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(RendservControlEmbedded, flag) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(RendservControlRate, word_04) == 4 && offsetof(RendservControlRate, word_08) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(RendservControlService) == 0x40 && offsetof(RendservControlService, root) == 0), "");
NR_ASSERT_LAYOUT_32((offsetof(RendservControlService, secondary_table) == 8 &&
              offsetof(RendservControlService, word_0c) == 0xc &&
              offsetof(RendservControlService, embedded) == 0x10 &&
              offsetof(RendservControlService, inner) == 0x2c &&
              offsetof(RendservControlService, rate) == 0x34), "");

extern "C" {
void __cdecl rendserv_pure_call_10029160();
void __cdecl rendserv_noop_10004e10();
void __fastcall rendserv_ignore_word_10026f50(void*, void*, std::uint32_t);

RendservControlService* volatile rendserv_control_service_10042adc;
RendservControlService* volatile rendserv_control_service_10042ae0;
RendservControlService* volatile rendserv_control_service_10042ae4;
}

namespace {
constexpr float scale_10034e30 = 0x1.111112p-6f;
constexpr float scale_10034e34 = 0x1.234568p-12f;

using ApplyRate = void (__thiscall*)(RendservControlRate*, std::uint32_t);
using ApplyScaledRate = void (__thiscall*)(RendservControlRate*, float);

void scale_service(RendservControlService& service, std::uint32_t rate_bits, float scale) {
    float rate;
    std::memcpy(&rate, &rate_bits, sizeof(rate));
    const auto product = static_cast<long double>(rate) * scale;
    auto& receiver = service.rate;
    const auto apply = reinterpret_cast<ApplyScaledRate>(const_cast<void*>(receiver.table[0]));
    apply(&receiver, static_cast<float>(product));
}
const char type_name_1003e6e0[] = "CompiledStateVariable";

RendservRefCounted* root_from_secondary(void* receiver) {
    return reinterpret_cast<RendservRefCounted*>(reinterpret_cast<std::uintptr_t>(receiver) - 8);
}

RendservControlService* allocate_service(void** home) {
    if (static_cast<int>(::_memAlloc(home, sizeof(RendservControlService))) == 0) return nullptr;
    void* const allocation = *home;
    if (allocation == nullptr) return nullptr;

    auto* const service = ::new (allocation) RendservControlService;
    service->root.references = 1;
    service->root.table = rendserv_control_table_10034a00;
    service->secondary_table = rendserv_control_table_10034a70;
    service->word_0c = 0;
    rendserv_control_embedded_init_1000f810(&service->embedded);
    service->inner.references = 1;
    service->inner.table = rendserv_control_table_10034b54;
    service->rate.table = rendserv_control_table_10034e28;
    service->rate.word_04 = 0;
    service->rate.word_08 = 0;
    service->root.table = rendserv_control_table_10034e08;
    service->secondary_table = rendserv_control_table_10034e00;
    service->inner.table = rendserv_control_table_10034dfc;
    service->rate.table = rendserv_control_table_10034df4;
    return service;
}
} // namespace

// 10005260. Only AL carries the result. The decrement wraps before the signed test.
extern "C" __declspec(noinline) bool __cdecl rendserv_ref_release_10005260(RendservRefCounted* object) {
    if (object == nullptr) return true;
    const std::uint32_t references = object->references - 1u;
    object->references = references;
    if (references != 0 && references < 0x80000000u) return false;

    using Delete = void* (__thiscall*)(RendservRefCounted*, std::uint32_t);
    reinterpret_cast<Delete>(const_cast<void*>(object->table[1]))(object, 1);
    return true;
}

// 10005290. The receiver is in ECX with no stack arguments.
extern "C" __declspec(noinline) void __fastcall rendserv_ref_retain_10005290(RendservRefCounted* object) {
    object->references = object->references + 1u;
}

// 1000F810. Leave the three bytes after the flag unchanged.
extern "C" __declspec(noinline) RendservControlEmbedded* __fastcall
rendserv_control_embedded_init_1000f810(RendservControlEmbedded* fields) {
    fields->words[0] = 0;
    fields->words[1] = 0;
    fields->words[2] = 0;
    fields->words[3] = 0;
    fields->words[4] = 0;
    fields->words[5] = 0;
    fields->flag = 0;
    return fields;
}

// 10013A10. Round the first two products with x87. Pass the third word unchanged.
extern "C" __declspec(noinline) void __cdecl rendserv_subservices_scale_10013a10(
    volatile std::uint32_t rate_bits) {
    scale_service(*rendserv_control_service_10042adc, rate_bits, scale_10034e34);
    scale_service(*rendserv_control_service_10042ae0, rate_bits, scale_10034e30);
    auto& receiver = rendserv_control_service_10042ae4->rate;
    reinterpret_cast<ApplyRate>(const_cast<void*>(receiver.table[0]))(&receiver, rate_bits);
}

// 10013810. Reuse one allocator output cell. Do not unwind a partial result.
extern "C" std::int32_t __cdecl rendserv_subservices_init_10013810() {
    void* home;
    rendserv_control_service_10042adc = allocate_service(&home);
    rendserv_control_service_10042ae0 = allocate_service(&home);
    auto* const third = allocate_service(&home);
    auto* const first = rendserv_control_service_10042adc;
    rendserv_control_service_10042ae4 = third;

    if (first == nullptr || rendserv_control_service_10042ae0 == nullptr || third == nullptr) return 0;
    rendserv_subservices_scale_10013a10(0);
    return 1;
}

// 100139B0. Read each receiver at its turn, then clear all three globals.
extern "C" void __cdecl rendserv_subservices_drop_100139b0() {
    if (auto* const first = rendserv_control_service_10042adc)
        rendserv_ref_release_10005260(&first->root);
    if (auto* const second = rendserv_control_service_10042ae0)
        rendserv_ref_release_10005260(&second->root);
    if (auto* const third = rendserv_control_service_10042ae4)
        rendserv_ref_release_10005260(&third->root);

    rendserv_control_service_10042adc = nullptr;
    rendserv_control_service_10042ae0 = nullptr;
    rendserv_control_service_10042ae4 = nullptr;
}

// 1000C8F0 and 1000F7F0. Reinstall the base table before a flagged free.
extern "C" void* __fastcall rendserv_control_base_delete_1000c8f0(
    RendservRefCounted* object, void*, std::uint32_t flags) {
    object->table = rendserv_control_table_10034a00;
    if (flags & 1u) ::_memFree(object);
    return object;
}

extern "C" void* __fastcall rendserv_control_inner_base_delete_1000f7f0(
    RendservRefCounted* object, void*, std::uint32_t flags) {
    object->table = rendserv_control_table_10034b54;
    if (flags & 1u) ::_memFree(object);
    return object;
}

extern "C" void* __fastcall rendserv_control_self_1000f300(void* receiver) { return receiver; }

// 10014280 and 10014290. The incoming receiver is eight bytes past the root.
extern "C" void __fastcall rendserv_control_retain_secondary_10014280(void* receiver) {
    rendserv_ref_retain_10005290(root_from_secondary(receiver));
}

extern "C" bool __fastcall rendserv_control_release_secondary_10014290(void* receiver) {
    return rendserv_ref_release_10005260(root_from_secondary(receiver));
}

extern "C" const char* __fastcall rendserv_control_type_10014620() { return type_name_1003e6e0; }

// 10014630. The inner table changes twice. Neither count changes here.
extern "C" __declspec(noinline) void* __fastcall rendserv_control_delete_10014630(
    RendservControlService* service, void*, std::uint32_t flags) {
    service->secondary_table = rendserv_control_table_10034e00;
    service->inner.table = rendserv_control_table_10034dfc;
    service->rate.table = rendserv_control_table_10034df4;
    service->inner.table = rendserv_control_table_10034b54;
    service->root.table = rendserv_control_table_10034a00;
    if (flags & 1u) ::_memFree(service);
    return service;
}

// 10014AC0. Adjust the receiver back to the full allocation before deletion.
extern "C" void* __fastcall rendserv_control_delete_inner_10014ac0(
    void* receiver, void* edx, std::uint32_t flags) {
    auto* const service = reinterpret_cast<RendservControlService*>(
        reinterpret_cast<std::uintptr_t>(receiver) - offsetof(RendservControlService, inner));
    return rendserv_control_delete_10014630(service, edx, flags);
}

// 100234D0 and 10023600. Copy the stack word without a floating-point conversion.
extern "C" void __fastcall rendserv_control_rate_store_100234d0(
    RendservControlRate* receiver, void*, std::uint32_t bits) {
    receiver->word_04 = bits;
}

extern "C" void __fastcall rendserv_control_rate_store_second_10023600(
    RendservControlRate* receiver, void*, std::uint32_t bits) {
    receiver->word_08 = bits;
}

extern "C" const void* const rendserv_control_table_10034a00[2] = {
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_control_base_delete_1000c8f0),
};
extern "C" const void* const rendserv_control_table_10034a70[2] = {
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
};
extern "C" const void* const rendserv_control_table_10034b54[1] = {
    reinterpret_cast<const void*>(&rendserv_control_inner_base_delete_1000f7f0),
};
extern "C" const void* const rendserv_control_table_10034df4[2] = {
    reinterpret_cast<const void*>(&rendserv_control_rate_store_100234d0),
    reinterpret_cast<const void*>(&rendserv_control_rate_store_second_10023600),
};
extern "C" const void* const rendserv_control_table_10034dfc[1] = {
    reinterpret_cast<const void*>(&rendserv_control_delete_inner_10014ac0),
};
extern "C" const void* const rendserv_control_table_10034e00[2] = {
    reinterpret_cast<const void*>(&rendserv_control_retain_secondary_10014280),
    reinterpret_cast<const void*>(&rendserv_control_release_secondary_10014290),
};
extern "C" const void* const rendserv_control_table_10034e08[8] = {
    reinterpret_cast<const void*>(&rendserv_control_type_10014620),
    reinterpret_cast<const void*>(&rendserv_control_delete_10014630),
    reinterpret_cast<const void*>(&rendserv_control_self_1000f300),
    reinterpret_cast<const void*>(&rendserv_noop_10004e10),
    reinterpret_cast<const void*>(&rendserv_noop_10004e10),
    reinterpret_cast<const void*>(&rendserv_noop_10004e10),
    reinterpret_cast<const void*>(&rendserv_noop_10004e10),
    reinterpret_cast<const void*>(&rendserv_ignore_word_10026f50),
};
extern "C" const void* const rendserv_control_table_10034e28[2] = {
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
};
} // namespace nr::graphics
