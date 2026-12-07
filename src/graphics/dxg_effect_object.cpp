#include "../platform/msvc_alias.h"
#include "runtime/rts.h"

#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <cstring>
#include <new>
#include <type_traits>

namespace nr::graphics {

void* __fastcall construct_dxg_effect_100772f4(void*);
HRESULT __fastcall initialize_dxg_effect_100766cf(void*, void*, void*, void*, void*);

using DxgEffectWord = std::uint32_t;
using DxgEffectElementDestructor = void (__fastcall*)(void*);
void* __cdecl allocate_effect_value_10085940(void*, DxgEffectWord);
void __stdcall transpose_dxg_projection_1006296d(float*, const float*);

namespace {
using Word = DxgEffectWord;
using ComReference = ULONG (__stdcall*)(void*);
using Method0 = HRESULT (__stdcall*)(void*);
using Method1 = HRESULT (__stdcall*)(void*, Word);
using Method2 = HRESULT (__stdcall*)(void*, Word, Word);
using ReadValue = HRESULT (__stdcall*)(void*, Word, void*);

constexpr auto invalid_call = static_cast<HRESULT>(0x8876086cu);
constexpr auto invalid_effect = static_cast<HRESULT>(0x88760b59u);
constexpr GUID effect_iid = {0x648b1cebu, 0x8d4e, 0x4d66,
                             {0xb6, 0xfa, 0xe4, 0x49, 0x69, 0xe8, 0x2e, 0x89}};
constexpr GUID unknown_iid = {0, 0, 0, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}};

struct EffectDescription {
    Word parameters;
    Word techniques;
};

struct EffectTable {
    HRESULT (__stdcall* query_interface)(void*, const GUID&, void**);
    ComReference add_ref;
    ComReference release;
    HRESULT (__stdcall* get_device)(void*, void**);
    HRESULT (__stdcall* get_description)(void*, EffectDescription*);
    HRESULT (__stdcall* get_parameter_description)(void*, Word, void*);
    HRESULT (__stdcall* get_technique_description)(void*, Word, void*);
    HRESULT (__stdcall* get_pass_description)(void*, Word, Word, void*);
    HRESULT (__stdcall* find_valid_technique)(void*, Word, void*);
    HRESULT (__stdcall* clone)(void*, void*, void**);
    HRESULT (__stdcall* get_bytecode)(void*, void**);
    HRESULT (__stdcall* select_technique)(void*, Word);
    HRESULT (__stdcall* get_technique)(void*, const char**);
    Method2 set13;
    ReadValue get14;
    HRESULT (__stdcall* set15)(void*, Word, float);
    ReadValue get16;
    HRESULT (__stdcall* set17)(void*, Word, const void*);
    ReadValue get18;
    HRESULT (__stdcall* set19)(void*, Word, const void*);
    ReadValue get20;
    HRESULT (__stdcall* set21)(void*, Word, void*);
    ReadValue get22;
    Method2 set23;
    ReadValue get24;
    Method2 set25;
    ReadValue get26;
    HRESULT (__stdcall* set27)(void*, Word, const char*);
    ReadValue get28;
    BOOL (__stdcall* uses_parameter)(void*, Word);
    Method0 validate;
    HRESULT (__stdcall* begin)(void*, Word*, Word);
    Method1 pass;
    Method0 end, invalidate, reset;
    HRESULT (__stdcall* set36)(void*, Word, const void*);
    ReadValue get37;
};
NR_ASSERT_LAYOUT_32((sizeof(EffectTable) == 0x98 && offsetof(EffectTable, invalidate) == 0x88), "");
extern const EffectTable dxg_effect_table_1009d440;

struct Parameter;
struct Technique;
struct Pass;

struct Effect {
    const EffectTable* table;
    ULONG references;
    void* device;
    void* bytecode;
    EffectDescription description;
    Parameter* parameters;
    Technique* techniques;
    Technique* selected_technique;
    Pass* active_pass;
    Word active;
};
NR_ASSERT_LAYOUT_32((sizeof(Effect) == 0x2c && offsetof(Effect, device) == 0x08 &&
              offsetof(Effect, description) == 0x10 && offsetof(Effect, parameters) == 0x18 &&
              offsetof(Effect, active_pass) == 0x24), "");

struct Parameter {
    const char* name;
    Word index, type;
    void* value;
};
struct StateBlock {
    Word references, handle;
    void* device;
};
struct PassBinding {
    void* device;
    Word flags, selector, index;
    void* value;
    Parameter* parameter;
    PassBinding* next;
    void* storage;
};
struct Pass {
    const char* name;
    Word index;
    void* device;
    StateBlock* state;
    Word binding_count;
    PassBinding* bindings;
    PassBinding** by_parameter;
};
NR_ASSERT_LAYOUT_32((sizeof(PassBinding) == 0x20 && offsetof(Pass, by_parameter) == 0x18), "");
struct Technique {
    const char* name;
    Word index, pass_count;
    void* device;
    Pass* passes;
    StateBlock* state;
    Word flags;
};
NR_ASSERT_LAYOUT_32((sizeof(Parameter) == 0x10 && sizeof(Technique) == 0x1c && sizeof(Pass) == 0x1c), "");

// 100768C3, 10076950 and 10081EF3 share the index/name rule.
template<class Entry>
Entry* find_effect_entry(Entry* entries, Word count, Word selector) {
    if (selector <= 0xffff) return selector < count ? entries + selector : nullptr;
    auto* const name = reinterpret_cast<const char*>(selector);
    for (Word i = 0; i < count; ++i)
        if (!std::strcmp(name, entries[i].name)) return entries + i;
    return nullptr;
}

Technique* find_technique(Effect& effect, Word selector) {
    return find_effect_entry(effect.techniques, effect.description.techniques, selector);
}

Parameter* find_parameter(Effect& effect, Word selector) {
    return find_effect_entry(effect.parameters, effect.description.parameters, selector);
}

HRESULT __stdcall get_parameter_description_10076a7b(void* object, Word selector, void* result) {
    if (!result) return invalid_call;
    const auto* entry = find_parameter(*static_cast<Effect*>(object), selector);
    if (!entry) return invalid_call;
    std::memcpy(result, entry, 3 * sizeof(Word));
    return S_OK;
}

HRESULT __stdcall get_technique_description_10076aab(void* object, Word selector, void* result) {
    if (!result) return invalid_call;
    const auto* entry = find_technique(*static_cast<Effect*>(object), selector);
    if (!entry) return invalid_call;
    std::memcpy(result, entry, 3 * sizeof(Word));
    return S_OK;
}

HRESULT __stdcall get_pass_description_10076adb(void* object, Word selector, Word pass, void* result) {
    if (!result) return invalid_call;
    const auto* technique = find_technique(*static_cast<Effect*>(object), selector);
    if (!technique) return invalid_call;
    const auto* entry = find_effect_entry(technique->passes, technique->pass_count, pass);
    if (!entry) return invalid_call;
    std::memcpy(result, entry, 2 * sizeof(Word));
    return S_OK;
}

HRESULT __stdcall select_technique_10076bb2(void* object, Word selector) {
    auto& effect = *static_cast<Effect*>(object);
    if (effect.active) return invalid_call;
    auto* const technique = find_technique(effect, selector);
    if (!technique) return invalid_call;
    effect.selected_technique = technique;
    return S_OK;
}

HRESULT __stdcall get_technique_10076bde(void* object, const char** result) {
    if (!result) return invalid_call;
    const auto* technique = static_cast<Effect*>(object)->selected_technique;
    if (!technique) return E_FAIL;
    *result = technique->name;
    return S_OK;
}

// 10081D33. The parameter owns a value with its own device-loss method.
void invalidate_value(void* value) {
    using Invalidate = void (__fastcall*)(void*);
    const std::byte* table;
    std::memcpy(&table, value, sizeof table);
    Invalidate call;
    std::memcpy(&call, table + 0x54, sizeof call);
    call(value);
}

// 10081C3A and 10084506 release a parameter's non-COM value.
void release_value(void*& value) {
    if (!value) return;
    auto& count = reinterpret_cast<Word*>(value)[1];
    if (!--count) {
        using Delete = void* (__fastcall*)(void*, void*, Word);
        const void* table;
        std::memcpy(&table, value, sizeof table);
        Delete destroy;
        std::memcpy(&destroy, table, sizeof destroy);
        destroy(value, nullptr, 1);
    }
    value = nullptr;
}

void __fastcall destroy_dxg_effect_parameter_10081c3a(void* object) {
    release_value(static_cast<Parameter*>(object)->value);
}

template<class Method>
Method com_method(void* object, std::size_t slot) {
    const void* table;
    std::memcpy(&table, object, sizeof table);
    Method call;
    std::memcpy(&call, static_cast<const std::byte*>(table) + slot * sizeof call, sizeof call);
    return call;
}

template<class T>
T value_field(const void* value, std::size_t offset) {
    T result;
    std::memcpy(&result, static_cast<const std::byte*>(value) + offset, sizeof result);
    return result;
}

template<std::size_t Offset, class... Args>
HRESULT value_call(void* value, Args... args) {
    using Call = HRESULT (__fastcall*)(void*, void*, Args...);
    return com_method<Call>(value, Offset / 4)(value, nullptr, args...);
}

// 10084525. Matching shader values also pass the source device.
HRESULT copy_effect_value(void* result, void* source) {
    if (result == source) return S_OK;
    const auto type = value_field<Word>(source, 8);
    const auto* bytes = static_cast<const std::byte*>(source);
    switch (type) {
    case 0: return value_call<0xc>(result, value_field<Word>(source, 0xc));
    case 1: return value_call<0x10>(result, value_field<float>(source, 0xc));
    case 2: return value_call<0x14>(result, static_cast<const void*>(bytes + 0xc));
    case 3: return value_call<0x18>(result, static_cast<const void*>(bytes + 0xc));
    case 4: return value_call<0x20>(result, value_field<void*>(source, 0xc));
    case 5:
    case 6: {
        Word handle;
        const auto status = type == 5 ? value_call<0x48>(source, &handle) : value_call<0x4c>(source, &handle);
        if (status < 0) return status;
        if (value_field<Word>(result, 8) == type)
            return value_call<0x60>(result, handle, value_field<void*>(source, type == 5 ? 0x34 : 0x20));
        return type == 5 ? value_call<0x24>(result, handle) : value_call<0x28>(result, handle);
    }
    case 8: return value_call<0x2c>(result, value_field<const char*>(source, 0x10));
    default: return invalid_effect;
    }
}

// 10082417. Translate the native caps tests without assuming a newer D3D caps layout.
HRESULT validate_pass_binding(PassBinding& binding, const void* caps) {
    if (auto* const parameter = binding.parameter) {
        const auto result = copy_effect_value(binding.value, parameter->value);
        if (result < 0) return result;
    }
    const auto cap = [&](std::size_t offset) { return value_field<Word>(caps, offset); };
    const auto result = [](bool supported) { return supported ? S_OK : E_FAIL; };
    const auto selector = binding.selector;
    const auto state = selector & 0xffffff;
    const auto index = binding.index;
    auto* const value = binding.value;
    switch (selector >> 24) {
    case 1: {
        if (value_field<Word>(value, 8)) return S_OK;
        const auto word = value_field<Word>(value, 0xc);
        const auto bit = 1u << ((word - 1) & 31);
        switch (state) {
        case 0x13: return result(word && (cap(0x2c) & bit));
        case 0x14: return result(word && (cap(0x30) & bit));
        case 0x17: return result(word && (cap(0x28) & bit));
        case 0x19: return result(word && (cap(0x34) & bit));
        case 0x35:
        case 0x36:
        case 0x37: return result(word && (cap(0x88) & bit));
        case 0xab: return result(word == 1 || (word && (cap(0x20) & 0x800)));
        default: return S_OK;
        }
    }
    case 2: {
        if (index >= 8) return E_FAIL;
        if (value_field<Word>(value, 8)) return S_OK;
        const auto word = value_field<Word>(value, 0xc);
        const auto shift = (word - 1) & 31;
        switch (state) {
        case 1:
        case 4:
            return result((word == 1 || index < cap(0x94)) && word && (cap(0x90) & (1u << shift)));
        case 0xb: return result(!word || (cap(0x9c) & 1));
        case 0xd:
        case 0xe: return result(word && (cap(0x4c) & (1u << shift)));
        case 0x10: return result(word && (cap(0x40) & (0x1000000u << shift)));
        case 0x11: return result(word && (cap(0x40) & (0x100u << shift)));
        case 0x12: return result(!word || (cap(0x40) & (0x10000u << shift)));
        case 0x18: {
            const auto projected = (word >> 8) & 1;
            if (projected && !(cap(0x3c) & 0x400)) return E_FAIL;
            const auto count = (word & 0xff) - projected;
            return result(count <= 2 || (count == 3 && (cap(0x3c) & 0x2800)));
        }
        case 0x19: return result(word && (cap(0x50) & (1u << shift)));
        case 0x1c: return result(word == 1 || (word == 5 && (cap(0x20) & 0x400)));
        default: return S_OK;
        }
    }
    case 5: return result(index < 8);
    case 6:
        if (state <= 1) {
            Word handle;
            const auto status = state ? value_call<0x4c>(value, &handle) : value_call<0x48>(value, &handle);
            return result(status >= 0 && handle != UINT32_MAX);
        }
        switch (state) {
        case 0x002: case 0x102: case 0x202: case 0x302: case 0x402:
        case 0x003: case 0x103: case 0x203: case 0x303: case 0x403: {
            if (!value_field<const void*>(value, 0x14)) return E_FAIL;
            const auto available = value_field<Word>(value, 0xc);
            const auto count = state < 0x100 ? available : state >> 8;
            return result(count <= available && index + count <= ((state & 0xff) == 2 ? cap(0xc8) : 16));
        }
        default: return S_OK;
        }
    case 7:
        if (state == 2) return result(index <= cap(0xac));
        if (state == 3) return result(index < 8);
        return S_OK;
    default: return S_OK;
    }
}

ComReference reference_method(void* object, std::size_t slot) {
    return com_method<ComReference>(object, slot);
}

// The getters read the stored parameter, not the active pass overrides.
template<std::size_t Offset>
HRESULT read_parameter(void* object, Word selector, void* result) {
    if (!result) return invalid_call;
    const auto* parameter = find_parameter(*static_cast<Effect*>(object), selector);
    if (!parameter) return invalid_call;
    using Read = HRESULT (__fastcall*)(void*, void*, void*);
    auto* const value = parameter->value;
    return com_method<Read>(value, Offset / 4)(value, nullptr, result);
}

HRESULT __stdcall get_effect_value_10076c65(void* effect, Word name, void* result) {
    return read_parameter<0x30>(effect, name, result);
}
HRESULT __stdcall get_effect_float_10076cfa(void* effect, Word name, void* result) {
    return read_parameter<0x34>(effect, name, result);
}
HRESULT __stdcall get_effect_value_10076d94(void* effect, Word name, void* result) {
    return read_parameter<0x38>(effect, name, result);
}
HRESULT __stdcall get_effect_value_10076e2e(void* effect, Word name, void* result) {
    return read_parameter<0x3c>(effect, name, result);
}
HRESULT __stdcall get_effect_value_10076ec8(void* effect, Word name, void* result) {
    return read_parameter<0x40>(effect, name, result);
}
HRESULT __stdcall get_effect_value_10076f55(void* effect, Word name, void* result) {
    return read_parameter<0x44>(effect, name, result);
}
HRESULT __stdcall get_effect_value_10076fe2(void* effect, Word name, void* result) {
    return read_parameter<0x48>(effect, name, result);
}
HRESULT __stdcall get_effect_value_1007706f(void* effect, Word name, void* result) {
    return read_parameter<0x4c>(effect, name, result);
}
HRESULT __stdcall get_effect_value_100770fc(void* effect, Word name, void* result) {
    return read_parameter<0x50>(effect, name, result);
}

void release_and_clear(void*& value) {
    if (auto* const object = value) {
        reference_method(object, 2)(object);
        value = nullptr;
    }
}

// 100871EB. Continue backward during unwind; a second destructor exception terminates.
void destroy_effect_elements(void* object, Word stride, Word count, DxgEffectElementDestructor destroy) {
    auto* end = static_cast<std::byte*>(object) + stride * count;
    const auto remaining = [&] {
        while (count) {
            --count;
            end -= stride;
            destroy(end);
        }
    };
    try {
        remaining();
    } catch (...) {
        try {
            remaining();
        } catch (...) {
            std::terminate();
        }
        throw;
    }
}

// 10076639 / 10076684: the vector branch has a one-word count cookie.
template<Word ElementSize, DxgEffectElementDestructor Destroy>
void* delete_elements(void* object, Word flags) {
    auto* allocation = static_cast<std::byte*>(object);
    if (flags & 2) {
        allocation -= sizeof(Word);
        Word count;
        std::memcpy(&count, allocation, sizeof count);
        destroy_effect_elements(object, ElementSize, count, Destroy);
    } else {
        Destroy(object);
    }
    if (flags & 1) ::_memFree(allocation);
    return allocation;
}

template<std::size_t Offset, class... Args>
HRESULT device_call(void* device, Args... arguments) {
    using Call = HRESULT (__stdcall*)(void*, Args...);
    return com_method<Call>(device, Offset / 4)(device, arguments...);
}

HRESULT apply_binding_value(PassBinding& binding, void* value);

// 10082DB8 and 10082F58 use the same register selection.
void upload_shader_constants(const PassBinding& binding, const void* data, Word available) {
    if (binding.selector >> 24 != 6) return;
    const auto state = binding.selector & 0xffffff;
    const auto bank = state & 0xff;
    const auto count = state >> 8;
    if (count > 4) return;
    if (bank == 2) device_call<0x13c>(binding.device, binding.index, data, count ? count : available);
    else if (bank == 3) device_call<0x16c>(binding.device, binding.index, data, count ? count : available);
}

void set_vector_fields(std::byte* destination, const void* source, Word words) {
    for (Word i = 0; i < words; ++i) {
        const auto value = value_field<Word>(source, i * 4);
        std::memcpy(destination + i * 4, &value, sizeof value);
    }
}

// 1008284E through 10083081. Device calls do not contribute an HRESULT.
template<Word Type, class Input>
HRESULT set_binding_value(PassBinding& binding, Input input) {
    auto* const value = binding.value;
    if (value_field<Word>(value, 8) != Type) {
        const auto status = value_call<0xc + 4 * Type>(value, input);
        if (status < 0) return status;
        const auto applied = apply_binding_value(binding, value);
        return applied < 0 ? applied : S_OK;
    }

    const auto group = binding.selector >> 24;
    const auto state = binding.selector & 0xffffff;
    auto* const device = binding.device;
    auto* const storage = static_cast<std::byte*>(binding.storage);
    if constexpr (Type == 0 || Type == 1) {
        if (group == 1) {
            Word bits;
            std::memcpy(&bits, &input, sizeof bits);
            device_call<0xc8>(device, state, bits);
        } else if (group == 2) {
            Word bits;
            std::memcpy(&bits, &input, sizeof bits);
            device_call<0xfc>(device, binding.index, state, bits);
        } else if constexpr (Type == 0) {
            if (group == 3 && state == 0) {
                std::memcpy(storage, &input, sizeof input);
                device_call<0xb0>(device, binding.index, storage);
            } else if (group == 3 && state == 0xd) {
                device_call<0xb8>(device, binding.index, input);
            }
        } else {
            if (group == 3 && state >= 6 && state <= 0xc) {
                std::memcpy(storage + 0x4c + (state - 6) * 4, &input, sizeof input);
                device_call<0xb0>(device, binding.index, storage);
            } else if (group == 4 && state == 4) {
                std::memcpy(storage + 0x40, &input, sizeof input);
                device_call<0xa8>(device, storage);
            }
        }
    } else if constexpr (Type == 2) {
        if (group == 3 && state >= 1 && state <= 5) {
            constexpr std::size_t offset[] = {0x04, 0x14, 0x24, 0x34, 0x40};
            set_vector_fields(storage + offset[state - 1], input, state < 4 ? 4 : 3);
            device_call<0xb0>(device, binding.index, storage);
        } else if (group == 4 && state < 4) {
            set_vector_fields(storage + state * 0x10, input, 4);
            device_call<0xa8>(device, storage);
        }
    } else if constexpr (Type == 3) {
        if (group == 7 && state < 4) {
            const auto transform = state == 0 ? 3 : state == 1 ? 2 : binding.index + (state == 2 ? 0x100 : 0x10);
            device_call<0x94>(device, transform, input);
        }
    } else if constexpr (Type == 4) {
        if (group == 5) device_call<0xf4>(device, binding.index, input);
    } else if constexpr (Type == 5) {
        if (binding.selector == 0x06000000) device_call<0x130>(device, input);
    } else if constexpr (Type == 6) {
        if (binding.selector == 0x06000001) device_call<0x160>(device, input);
    } else if constexpr (Type == 7) {
        upload_shader_constants(binding, input, value_field<Word>(value, 0xc));
    }
    return S_OK;
}

// 10082E8F. The shader getter writes over the original stack argument.
HRESULT apply_binding_value(PassBinding& binding, void* value) {
    const auto* const bytes = static_cast<const std::byte*>(value);
    switch (value_field<Word>(value, 8)) {
    case 0: return set_binding_value<0>(binding, value_field<Word>(value, 0xc));
    case 1: return set_binding_value<1>(binding, value_field<float>(value, 0xc));
    case 2: return set_binding_value<2>(binding, static_cast<const void*>(bytes + 0xc));
    case 3: return set_binding_value<3>(binding, static_cast<const void*>(bytes + 0xc));
    case 4: return set_binding_value<4>(binding, value_field<void*>(value, 0xc));
    case 5: {
        auto handle = reinterpret_cast<Word>(value);
        value_call<0x48>(value, &handle);
        return set_binding_value<5>(binding, handle);
    }
    case 6: {
        auto handle = reinterpret_cast<Word>(value);
        value_call<0x4c>(value, &handle);
        return set_binding_value<6>(binding, handle);
    }
    case 7:
        upload_shader_constants(binding, value_field<const void*>(value, 0x14), value_field<Word>(value, 0xc));
        return S_OK;
    case 8: return set_binding_value<8>(binding, value_field<const char*>(value, 0x10));
    default: return S_OK;
    }
}

// 10076C08 through 100770FB. During a pass, only its matching bindings change.
template<Word Type, class Input>
HRESULT __stdcall set_effect_parameter(void* object, Word selector, Input input) {
    if constexpr (Type == 2 || Type == 3 || Type == 7) {
        if (!input) return invalid_call;
    }
    auto& effect = *static_cast<Effect*>(object);
    const auto* const parameter = find_parameter(effect, selector);
    if (!parameter) return invalid_call;
    if (!effect.active_pass) {
        const auto status = value_call<0xc + 4 * Type>(parameter->value, input);
        return status < 0 ? status : S_OK;
    }
    for (auto* binding = effect.active_pass->by_parameter[parameter->index]; binding; binding = binding->next) {
        const auto status = set_binding_value<Type>(*binding, input);
        if (status < 0) return status;
    }
    return S_OK;
}

// 10085B26, 10085B4F, 10085B60, 10085B7B and 10085B96.
void clear_state_block(StateBlock& state) {
    if (state.handle) {
        device_call<0xe0>(state.device, state.handle);
        state.handle = 0;
    }
}

void release_state_block(StateBlock*& state) {
    if (!state) return;
    if (!--state->references) {
        if (state->handle) device_call<0xe0>(state->device, state->handle);
        release_and_clear(state->device);
        ::_memFree(state);
    }
    state = nullptr;
}

template<std::size_t Offset>
void use_state_block(const StateBlock& state) {
    if (state.handle) device_call<Offset>(state.device, state.handle);
}

void begin_recording_state(StateBlock& state) {
    clear_state_block(state);
    device_call<0xd0>(state.device);
}

void end_recording_state(StateBlock& state) {
    device_call<0xd4>(state.device, &state.handle);
}

// 10082166, 100833CD and 10082085 release nested arrays before state blocks.
void __fastcall destroy_pass_binding_10082166(void* object) {
    auto& binding = *static_cast<PassBinding*>(object);
    if (binding.flags & 2) ::_memFree(binding.storage);
    if (binding.flags & 4) ::_memFree(binding.storage);
    release_value(binding.value);
}

void __fastcall destroy_effect_pass_100833cd(void* object) {
    auto& pass = *static_cast<Pass*>(object);
    if (pass.bindings) delete_elements<0x20, destroy_pass_binding_10082166>(pass.bindings, 3);
    ::_memFree(pass.by_parameter);
    release_state_block(pass.state);
}

void __fastcall destroy_dxg_effect_technique_10082085(void* object) {
    auto& technique = *static_cast<Technique*>(object);
    if (technique.passes) delete_elements<0x1c, destroy_effect_pass_100833cd>(technique.passes, 3);
    release_state_block(technique.state);
}

// 10082056 and 1008339C invalidate technique and pass caches in native order.
void invalidate_technique(Technique& technique) {
    clear_state_block(*technique.state);
    for (Word i = 0; i < technique.pass_count; ++i) {
        auto& pass = technique.passes[i];
        clear_state_block(*pass.state);
        for (Word j = 0; j < pass.binding_count; ++j) invalidate_value(pass.bindings[j].value);
    }
}

void apply_binding(PassBinding& binding) {
    apply_binding_value(binding, binding.parameter ? binding.parameter->value : binding.value);
}

// 10083301. Cache fixed bindings, then apply the dynamic values.
void apply_pass(Pass& pass, bool use_cache) {
    if (use_cache) {
        if (!pass.state->handle) {
            begin_recording_state(*pass.state);
            for (Word i = 0; i < pass.binding_count; ++i) {
                auto& binding = pass.bindings[i];
                if (binding.flags & 1) apply_binding(binding);
            }
            end_recording_state(*pass.state);
        }
        use_state_block<0xd8>(*pass.state);
    }
    for (Word i = 0; i < pass.binding_count; ++i) {
        auto& binding = pass.bindings[i];
        if (!use_cache || !(binding.flags & 1)) apply_binding(binding);
    }
}

// 10081FB6 and 10082045. Flag 1 bypasses capture and restore.
void begin_technique(Technique& technique, Word* pass_count, Word flags) {
    technique.flags = flags;
    if (!(flags & 1)) {
        auto& state = *technique.state;
        if (!state.handle) {
            begin_recording_state(state);
            for (Word i = 0; i < technique.pass_count; ++i) apply_pass(technique.passes[i], false);
            end_recording_state(state);
        }
        use_state_block<0xdc>(state);
    }
    if (pass_count) *pass_count = technique.pass_count;
}

void end_technique(Technique& technique) {
    if (!(technique.flags & 1)) use_state_block<0xd8>(*technique.state);
}

// 100832D0 and 100820A8. Capability checks run before recording device state.
HRESULT validate_technique(Technique& technique) {
    alignas(4) std::byte caps[0xd8];
    device_call<0x1c>(technique.device, static_cast<void*>(caps));
    for (Word i = 0; i < technique.pass_count; ++i) {
        auto& pass = technique.passes[i];
        for (Word j = 0; j < pass.binding_count; ++j) {
            const auto status = validate_pass_binding(pass.bindings[j], caps);
            if (status < 0) return status;
        }
    }
    begin_technique(technique, nullptr, 0);
    for (Word i = 0; i < technique.pass_count; ++i) {
        apply_pass(technique.passes[i], true);
        Word passes;
        const auto status = device_call<0x100>(technique.device, &passes);
        if (status < 0) {
            end_technique(technique);
            return status;
        }
    }
    end_technique(technique);
    return S_OK;
}

HRESULT __stdcall find_valid_technique_10076b1f(void* object, Word selector, void* result) {
    if (!result) return invalid_call;
    auto& effect = *static_cast<Effect*>(object);
    auto* const first = find_technique(effect, selector);
    if (!first) return invalid_call;
    for (Word i = first->index; i < effect.description.techniques; ++i) {
        auto& technique = effect.techniques[i];
        if (validate_technique(technique) >= 0) {
            std::memcpy(result, &technique, 3 * sizeof(Word));
            return S_OK;
        }
    }
    return E_FAIL;
}

BOOL __stdcall effect_uses_parameter_1007712c(void* object, Word selector) {
    auto& effect = *static_cast<Effect*>(object);
    const auto* parameter = find_parameter(effect, selector);
    if (!parameter) return FALSE;
    if (auto* const pass = effect.active_pass) return pass->by_parameter[parameter->index] != nullptr;
    if (const auto* technique = effect.selected_technique) {
        for (Word i = 0; i < technique->pass_count; ++i)
            if (technique->passes[i].by_parameter[parameter->index]) return TRUE;
    }
    return FALSE;
}

HRESULT __stdcall validate_effect_1007716a(void* object) {
    auto& effect = *static_cast<Effect*>(object);
    if (effect.active) return invalid_call;
    return effect.selected_technique ? validate_technique(*effect.selected_technique) : S_OK;
}

HRESULT __stdcall begin_effect_1007718e(void* object, Word* pass_count, Word flags) {
    auto& effect = *static_cast<Effect*>(object);
    if (effect.active) return invalid_call;
    if (auto* technique = effect.selected_technique) begin_technique(*technique, pass_count, flags);
    effect.active_pass = nullptr;
    effect.active = 1;
    return S_OK;
}

HRESULT __stdcall effect_pass_100771c9(void* object, Word index) {
    auto& effect = *static_cast<Effect*>(object);
    auto* const technique = effect.selected_technique;
    if (!effect.active || !technique || index >= technique->pass_count) return invalid_call;
    apply_pass(technique->passes[index], true);
    effect.active_pass = effect.selected_technique->passes + index;
    return S_OK;
}

HRESULT __stdcall end_effect_10077210(void* object) {
    auto& effect = *static_cast<Effect*>(object);
    if (!effect.active) return invalid_call;
    if (auto* technique = effect.selected_technique) end_technique(*technique);
    effect.active_pass = nullptr;
    effect.active = 0;
    return S_OK;
}

// 1007728F and 100772D8. Neither array field is cleared by the destructor.
void destroy_effect(Effect* self) {
    self->table = &dxg_effect_table_1009d440;
    if (self->parameters) delete_elements<0x10, destroy_dxg_effect_parameter_10081c3a>(self->parameters, 3);
    if (self->techniques) delete_elements<0x1c, destroy_dxg_effect_technique_10082085>(self->techniques, 3);
    release_and_clear(self->device);
    release_and_clear(self->bytecode);
}

void* delete_effect(Effect* self, Word flags) {
    destroy_effect(self);
    if (flags & 1) ::_memFree(self);
    return self;
}

HRESULT __stdcall query_effect_100769dd(void* object, const GUID& iid, void** result) {
    if (std::memcmp(&iid, &effect_iid, sizeof iid) && std::memcmp(&iid, &unknown_iid, sizeof iid))
        return E_NOINTERFACE;
    *result = object;
    reference_method(object, 1)(object);
    return S_OK;
}

ULONG __stdcall add_effect_ref_10076a21(void* object) {
    return ++static_cast<Effect*>(object)->references;
}

ULONG __stdcall release_effect_10077322(void* object) {
    auto* const self = static_cast<Effect*>(object);
    const ULONG remaining = --self->references;
    if (!remaining) delete_effect(self, 1);
    return remaining;
}

HRESULT __stdcall get_effect_device_10076a2e(void* object, void** result) {
    if (!result) return invalid_call;
    auto* const self = static_cast<Effect*>(object);
    reference_method(self->device, 1)(self->device);
    *result = self->device;
    return S_OK;
}

HRESULT __stdcall get_effect_description_10076a58(void* object, EffectDescription* result) {
    if (!result) return invalid_call;
    *result = static_cast<Effect*>(object)->description;
    return S_OK;
}

HRESULT __stdcall get_effect_bytecode_10076b8c(void* object, void** result) {
    if (!result) return invalid_call;
    auto* const self = static_cast<Effect*>(object);
    *result = self->bytecode;
    reference_method(self->bytecode, 1)(self->bytecode);
    return S_OK;
}

HRESULT __stdcall clone_effect_1007733a(void* object, void* device, void** result) {
    if (!device || !result) return invalid_call;
    void* storage = reinterpret_cast<void*>(sizeof(Effect));
    if (!::_memAlloc(&storage, sizeof(Effect)) || !storage) return E_OUTOFMEMORY;
    auto* const copy = static_cast<Effect*>(construct_dxg_effect_100772f4(storage));
    const HRESULT status = initialize_dxg_effect_100766cf(copy, nullptr, device,
                                                         static_cast<Effect*>(object)->bytecode, object);
    if (status < 0) {
        delete_effect(copy, 1);
        return status;
    }
    *result = copy;
    return S_OK;
}

HRESULT __stdcall invalidate_effect_10077240(void* object) {
    auto* const self = static_cast<Effect*>(object);
    self->active_pass = nullptr;
    self->active = 0;
    for (Word i = 0; i < self->description.techniques; ++i)
        invalidate_technique(self->techniques[i]);
    for (Word i = 0; i < self->description.parameters; ++i)
        invalidate_value(self->parameters[i].value);
    return S_OK;
}

// Stock 10065DA7 is the shared success-only reset method.
HRESULT __stdcall reset_effect_10065da7(void*) { return S_OK; }

const EffectTable dxg_effect_table_1009d440 = {
    query_effect_100769dd, add_effect_ref_10076a21, release_effect_10077322,
    get_effect_device_10076a2e, get_effect_description_10076a58,
    get_parameter_description_10076a7b, get_technique_description_10076aab, get_pass_description_10076adb,
    find_valid_technique_10076b1f, clone_effect_1007733a,
    get_effect_bytecode_10076b8c, select_technique_10076bb2, get_technique_10076bde,
    set_effect_parameter<0>, get_effect_value_10076c65, set_effect_parameter<1>,
    get_effect_float_10076cfa, set_effect_parameter<2>, get_effect_value_10076d94,
    set_effect_parameter<3>, get_effect_value_10076e2e, set_effect_parameter<4>,
    get_effect_value_10076f55, set_effect_parameter<5>, get_effect_value_10076fe2,
    set_effect_parameter<6>, get_effect_value_1007706f, set_effect_parameter<8>,
    get_effect_value_100770fc, effect_uses_parameter_1007712c, validate_effect_1007716a,
    begin_effect_1007718e, effect_pass_100771c9, end_effect_10077210,
    invalidate_effect_10077240, reset_effect_10065da7, set_effect_parameter<7>,
    get_effect_value_10076ec8,
};

constexpr Word effect_signature = 0x31385846, parameter_tag = 0x4d524150, technique_tag = 0x48434554;

// 10076600 and 10076611. The third word is the total size of the child records.
struct EffectRecords {
    const Word* words;
    Word size;

    Word first() const { return words[2] ? words[1] + 3 : size; }

    Word next(Word offset) const {
        return static_cast<Word>(offset + 3 + static_cast<std::uint64_t>(words[offset + 1]) + words[offset + 2]);
    }

    bool contains_record(Word offset) const {
        return offset <= size && size - offset >= 3 &&
               static_cast<std::uint64_t>(words[offset + 1]) + words[offset + 2] <= size - offset - 3;
    }
};

template<class Element, std::size_t InitializedBytes = sizeof(Element)>
Element* allocate_effect_elements(Word count) {
    if (count > (UINT32_MAX - sizeof(Word)) / sizeof(Element)) return nullptr;
    const auto bytes = static_cast<Word>(sizeof(Word) + count * sizeof(Element));
    auto* storage = reinterpret_cast<void*>(bytes);
    if (!::_memAlloc(&storage, bytes)) return nullptr;
    auto* const allocation = ::new (storage) Word(count);
    auto* const elements = reinterpret_cast<Element*>(allocation + 1);
    for (Word i = 0; i < count; ++i) {
        ::new (elements + i) Element;
        // Native constructors leave the technique flags untouched.
        std::memset(elements + i, 0, InitializedBytes);
    }
    return elements;
}

constexpr Word pass_tag = 0x53534150, assignment_tag = 0x4e475341;
constexpr Word value_tag = 0x554c4156, reference_tag = 0x45464552;

void* allocate_effect_bytes(Word bytes) {
    auto* storage = reinterpret_cast<void*>(bytes);
    return ::_memAlloc(&storage, bytes) ? storage : nullptr;
}

struct ValueTable;
struct ValueHeader {
    const ValueTable* table;
    Word references, type;
};
template<class T> struct InlineValue { ValueHeader header; T data; };
using IntValue = InlineValue<Word>;
using FloatValue = InlineValue<float>;
using VectorValue = InlineValue<float[4]>;
using MatrixValue = InlineValue<float[16]>;
struct TextureValue { ValueHeader header; void* texture; void* device; };
struct ShaderHandle { Word ready, handle; };
struct VertexValue {
    ValueHeader header;
    Word software_version;
    ShaderHandle software;
    Word hardware_version;
    ShaderHandle hardware;
    Word declaration_size;
    void* declaration;
    Word function_size;
    void* function;
    void* device;
};
struct PixelValue {
    ValueHeader header;
    Word version;
    ShaderHandle shader;
    Word function_size;
    void* function;
    void* device;
};
struct ConstantsValue { ValueHeader header; Word count, capacity; float* data; };
struct StringValue { ValueHeader header; Word capacity; char* data; };
NR_ASSERT_LAYOUT_32((sizeof(IntValue) == 0x10 && sizeof(FloatValue) == 0x10 &&
              sizeof(VectorValue) == 0x1c && sizeof(MatrixValue) == 0x4c &&
              sizeof(TextureValue) == 0x14 && sizeof(VertexValue) == 0x38 &&
              sizeof(PixelValue) == 0x24 && sizeof(ConstantsValue) == 0x18 &&
              sizeof(StringValue) == 0x14 && offsetof(VertexValue, device) == 0x34 &&
              offsetof(PixelValue, device) == 0x20), "");

using ValueNoArg = HRESULT (__fastcall*)(void*, void*);
template<class T> using ValueOneArg = HRESULT (__fastcall*)(void*, void*, T);
using ValueDelete = void* (__fastcall*)(void*, void*, Word);
using ValueShaderSet = HRESULT (__fastcall*)(void*, void*, Word, void*);
template<class T> HRESULT __fastcall reject_value(void*, void*, T) { return invalid_effect; }
HRESULT __fastcall value_zero(void*, void*) { return S_OK; }
HRESULT __fastcall value_any_device(void*, void*, void*) { return 1; }

struct ValueTable {
    ValueDelete destroy;
    ValueNoArg reset;
    ValueOneArg<const Word*> load;
    ValueOneArg<Word> set_int = reject_value<Word>;
    ValueOneArg<float> set_float = reject_value<float>;
    ValueOneArg<const void*> set_vector = reject_value<const void*>;
    ValueOneArg<const void*> set_matrix = reject_value<const void*>;
    ValueOneArg<const void*> set_transpose = reject_value<const void*>;
    ValueOneArg<void*> set_texture = reject_value<void*>;
    ValueOneArg<Word> set_vertex = reject_value<Word>;
    ValueOneArg<Word> set_pixel = reject_value<Word>;
    ValueOneArg<const char*> set_string = reject_value<const char*>;
    ValueOneArg<Word*> get_int = reject_value<Word*>;
    ValueOneArg<float*> get_float = reject_value<float*>;
    ValueOneArg<void*> get_vector = reject_value<void*>;
    ValueOneArg<void*> get_matrix = reject_value<void*>;
    ValueOneArg<void*> get_transpose = reject_value<void*>;
    ValueOneArg<void**> get_texture = reject_value<void**>;
    ValueOneArg<Word*> get_vertex = reject_value<Word*>;
    ValueOneArg<Word*> get_pixel = reject_value<Word*>;
    ValueOneArg<const char**> get_string = reject_value<const char**>;
    ValueNoArg invalidate = value_zero;
    ValueNoArg dynamic = value_zero;
    ValueOneArg<void*> same_device = value_any_device;
};
struct ShaderValueTable { ValueTable value; ValueShaderSet set_from_device; };
NR_ASSERT_LAYOUT_32((sizeof(ValueTable) == 0x60 && offsetof(ValueTable, invalidate) == 0x54 &&
              offsetof(ShaderValueTable, set_from_device) == 0x60), "");

void free_value_bytes(void* pointer) {
    if (pointer) ::_memFree(pointer);
}

template<class... Args>
HRESULT value_device_call(void* device, std::size_t offset, Args... args) {
    using Call = HRESULT (__stdcall*)(void*, Args...);
    return com_method<Call>(device, offset / 4)(device, args...);
}

constexpr Word no_shader = ~Word{0};
bool owns_vertex_handle(Word handle) { return handle != no_shader && (handle & 1); }
bool owns_pixel_handle(Word handle) { return handle != no_shader && handle != 0; }

void clear_texture(TextureValue& value) {
    if (!value.texture) return;
    com_method<ComReference>(value.texture, 2)(value.texture);
    value.texture = nullptr;
}

void clear_vertex(VertexValue& value) {
    if (owns_vertex_handle(value.software.handle))
        value_device_call(value.device, 0x138, value.software.handle);
    if (owns_vertex_handle(value.hardware.handle))
        value_device_call(value.device, 0x138, value.hardware.handle);
    free_value_bytes(value.declaration);
    free_value_bytes(value.function);
}

void clear_pixel(PixelValue& value) {
    if (owns_pixel_handle(value.shader.handle))
        value_device_call(value.device, 0x168, value.shader.handle);
    free_value_bytes(value.function);
}

template<class T>
void* __fastcall delete_value(void* object, void*, Word flags);
HRESULT __fastcall load_value_base(void*, void*, const Word*) { return S_OK; }
constexpr ValueTable base_value_table{
    delete_value<ValueHeader>, value_zero, load_value_base
};

template<class T>
void* __fastcall delete_value(void* object, void*, Word flags) {
    auto& header = *static_cast<ValueHeader*>(object);
    if constexpr (!std::is_same_v<T, ValueHeader>) {
        auto& value = *static_cast<T*>(object);
        if constexpr (std::is_same_v<T, TextureValue>) clear_texture(value);
        if constexpr (std::is_same_v<T, VertexValue>) clear_vertex(value);
        if constexpr (std::is_same_v<T, PixelValue>) clear_pixel(value);
        if constexpr (std::is_same_v<T, ConstantsValue> || std::is_same_v<T, StringValue>)
            free_value_bytes(value.data);
    }
    header.table = &base_value_table;
    if (flags & 1) free_value_bytes(object);
    return object;
}

template<class T>
HRESULT __fastcall reset_inline_value(void* object, void*) {
    auto& data = static_cast<T*>(object)->data;
    if constexpr (std::is_same_v<T, MatrixValue>) {
        for (Word i = 0; i < 16; ++i) data[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    } else if constexpr (std::is_same_v<T, VectorValue>) {
        data[0] = data[1] = data[2] = 0.0f;
        data[3] = 1.0f;
    } else {
        data = 0;
    }
    return S_OK;
}

template<class T>
HRESULT __fastcall load_inline_value(void* object, void*, const Word* record) {
    auto& data = static_cast<T*>(object)->data;
    std::memcpy(&data, record + 4, sizeof data);
    return S_OK;
}

template<class T, class U>
HRESULT __fastcall set_inline_scalar(void* object, void*, U data) {
    static_cast<T*>(object)->data = data;
    return S_OK;
}

template<class T, class U>
HRESULT __fastcall get_inline_scalar(void* object, void*, U* data) {
    *data = static_cast<T*>(object)->data;
    return S_OK;
}

template<class T>
HRESULT __fastcall set_inline_array(void* object, void*, const void* source) {
    auto& data = static_cast<T*>(object)->data;
    std::memmove(data, source, sizeof data);
    return S_OK;
}

template<class T>
HRESULT __fastcall get_inline_array(void* object, void*, void* destination) {
    const auto& data = static_cast<T*>(object)->data;
    std::memmove(destination, data, sizeof data);
    return S_OK;
}

// The x87 helper truncates to signed 64 bits and returns the low word.
Word truncate_value(float input) {
    const double value = input;
    if (!(value >= -0x1p63 && value < 0x1p63)) return 0;
    return static_cast<Word>(static_cast<std::int64_t>(value));
}

HRESULT __fastcall set_integer_from_float(void* object, void*, float input) {
    return set_inline_scalar<IntValue>(object, nullptr, truncate_value(input));
}
HRESULT __fastcall get_integer_from_float(void* object, void*, Word* result) {
    *result = truncate_value(static_cast<FloatValue*>(object)->data);
    return S_OK;
}
HRESULT __fastcall set_float_from_integer(void* object, void*, Word input) {
    return set_inline_scalar<FloatValue>(object, nullptr, static_cast<float>(static_cast<std::int32_t>(input)));
}
HRESULT __fastcall get_float_from_integer(void* object, void*, float* result) {
    *result = static_cast<float>(static_cast<std::int32_t>(static_cast<IntValue*>(object)->data));
    return S_OK;
}

void unpack_value_color(float* output, Word color) {
    constexpr float scale = 0x1.010102p-8f;
    output[0] = static_cast<float>((color >> 16) & 255) * scale;
    output[1] = static_cast<float>((color >> 8) & 255) * scale;
    output[2] = static_cast<float>(color & 255) * scale;
    output[3] = static_cast<float>(color >> 24) * scale;
}
Word pack_value_color(const float* values) {
    const auto channel = [](float value) -> Word {
        if (value >= 1.0f) return 255;
        if (!(value > 0.0f)) return 0;
        return static_cast<Word>(static_cast<double>(value) * 255.0 + 0.5);
    };
    return (channel(values[3]) << 24) | (channel(values[0]) << 16) |
           (channel(values[1]) << 8) | channel(values[2]);
}
HRESULT __fastcall set_integer_from_vector(void* object, void*, const void* input) {
    return set_inline_scalar<IntValue>(object, nullptr, pack_value_color(static_cast<const float*>(input)));
}
HRESULT __fastcall get_vector_from_integer(void* object, void*, void* output) {
    unpack_value_color(static_cast<float*>(output), static_cast<IntValue*>(object)->data);
    return S_OK;
}
HRESULT __fastcall set_vector_from_integer(void* object, void*, Word input) {
    unpack_value_color(static_cast<VectorValue*>(object)->data, input);
    return S_OK;
}
HRESULT __fastcall get_integer_from_vector(void* object, void*, Word* output) {
    *output = pack_value_color(static_cast<VectorValue*>(object)->data);
    return S_OK;
}
HRESULT __fastcall set_vector_from_float(void* object, void*, float input) {
    for (auto& component : static_cast<VectorValue*>(object)->data) component = input;
    return S_OK;
}

HRESULT __fastcall set_transposed_value(void* object, void*, const void* input) {
    transpose_dxg_projection_1006296d(static_cast<MatrixValue*>(object)->data, static_cast<const float*>(input));
    return S_OK;
}
HRESULT __fastcall get_transposed_value(void* object, void*, void* output) {
    transpose_dxg_projection_1006296d(static_cast<float*>(output), static_cast<MatrixValue*>(object)->data);
    return S_OK;
}

HRESULT __fastcall reset_texture_value(void* object, void*) {
    clear_texture(*static_cast<TextureValue*>(object));
    return S_OK;
}
HRESULT __fastcall load_texture_value(void* object, void*, const Word*) {
    return reset_texture_value(object, nullptr);
}
HRESULT __fastcall set_texture_from_integer(void* object, void*, Word input) {
    return input ? invalid_effect : reset_texture_value(object, nullptr);
}
HRESULT __fastcall set_texture_value(void* object, void*, void* texture) {
    auto& value = *static_cast<TextureValue*>(object);
    if (texture) {
        void* device;
        value_device_call(texture, 0xc, &device);
        if (device == value.device) com_method<ComReference>(texture, 1)(texture);
        else texture = nullptr;
        if (device) com_method<ComReference>(device, 2)(device);
    }
    clear_texture(value);
    value.texture = texture;
    return S_OK;
}
HRESULT __fastcall get_integer_from_texture(void*, void*, Word* output) {
    *output = 0;
    return S_OK;
}
HRESULT __fastcall get_texture_value(void* object, void*, void** output) {
    auto* texture = static_cast<TextureValue*>(object)->texture;
    if (texture) com_method<ComReference>(texture, 1)(texture);
    *output = texture;
    return S_OK;
}
HRESULT __fastcall invalidate_texture_value(void* object, void*) {
    auto& value = *static_cast<TextureValue*>(object);
    if (value.texture) {
        using ResourceType = Word (__stdcall*)(void*);
        const Word type = com_method<ResourceType>(value.texture, 0x28 / 4)(value.texture);
        if (type >= 3 && type <= 5) {
            Word description[8];
            value_device_call(value.texture, 0x38, Word{0}, description);
            if (description[3]) return S_OK;
        }
        clear_texture(value);
    }
    return S_OK;
}
template<class T>
HRESULT __fastcall match_value_device(void* object, void*, void* device) {
    return static_cast<T*>(object)->device == device;
}

HRESULT __fastcall reset_vertex_value(void* object, void*) {
    auto& value = *static_cast<VertexValue*>(object);
    clear_vertex(value);
    value.hardware = value.software = {1, no_shader};
    value.declaration_size = value.function_size = 0;
    value.declaration = value.function = nullptr;
    return S_OK;
}
HRESULT __fastcall reset_pixel_value(void* object, void*) {
    auto& value = *static_cast<PixelValue*>(object);
    clear_pixel(value);
    value.shader = {1, 0};
    value.function_size = 0;
    value.function = nullptr;
    return S_OK;
}

HRESULT __fastcall load_vertex_value(void* object, void*, const Word* record) {
    auto& value = *static_cast<VertexValue*>(object);
    const Word declaration_bytes = record[4] * 4;
    const Word function_bytes = (record[1] - record[4] - 2) * 4;
    auto* declaration = declaration_bytes ? allocate_effect_bytes(declaration_bytes) : nullptr;
    if (declaration_bytes && !declaration) return E_OUTOFMEMORY;
    auto* function = function_bytes ? allocate_effect_bytes(function_bytes) : nullptr;
    if (function_bytes && !function) {
        free_value_bytes(declaration);
        return E_OUTOFMEMORY;
    }
    if (declaration_bytes) std::memcpy(declaration, record + 5, declaration_bytes);
    if (function_bytes) std::memcpy(function, record + 5 + declaration_bytes / 4, function_bytes);
    clear_vertex(value);
    value.hardware = value.software = {0, no_shader};
    value.declaration_size = declaration_bytes * 4;
    value.function_size = function_bytes * 4;
    value.declaration = declaration;
    value.function = function;
    return S_OK;
}
HRESULT __fastcall load_pixel_value(void* object, void*, const Word* record) {
    auto& value = *static_cast<PixelValue*>(object);
    const Word function_bytes = (record[1] - record[4] - 2) * 4;
    auto* function = function_bytes ? allocate_effect_bytes(function_bytes) : nullptr;
    if (function_bytes && !function) return E_OUTOFMEMORY;
    if (function_bytes) std::memcpy(function, record + 5 + (record[4] & 0x3fffffffu), function_bytes);
    clear_pixel(value);
    value.shader = {0, no_shader};
    value.function_size = function_bytes * 4;
    value.function = function;
    return S_OK;
}

HRESULT __fastcall set_vertex_from_device(void* object, void*, Word handle, void* device) {
    auto& value = *static_cast<VertexValue*>(object);
    if (handle == value.hardware.handle || handle == value.software.handle) return S_OK;
    if (!owns_vertex_handle(handle)) {
        reset_vertex_value(object, nullptr);
        value.hardware.handle = value.software.handle = handle;
        return S_OK;
    }
    Word declaration_bytes, function_bytes;
    auto status = value_device_call(device, 0x144, handle, static_cast<void*>(nullptr), &declaration_bytes);
    if (status < 0) return status;
    status = value_device_call(device, 0x148, handle, static_cast<void*>(nullptr), &function_bytes);
    if (status < 0) return status;
    auto* declaration = declaration_bytes ? allocate_effect_bytes(declaration_bytes) : nullptr;
    auto* function = static_cast<void*>(nullptr);
    if (!declaration_bytes || declaration) {
        if (function_bytes) function = allocate_effect_bytes(function_bytes);
        if (!function_bytes || function) {
            status = value_device_call(device, 0x144, handle, declaration, &declaration_bytes);
            if (status >= 0) status = value_device_call(device, 0x148, handle, function, &function_bytes);
            if (status >= 0) {
                clear_vertex(value);
                value.hardware = value.software = {0, no_shader};
                value.declaration_size = declaration_bytes;
                value.function_size = function_bytes;
                value.declaration = declaration;
                value.function = function;
                return S_OK;
            }
        } else {
            status = E_OUTOFMEMORY;
        }
    } else {
        status = E_OUTOFMEMORY;
    }
    free_value_bytes(declaration);
    free_value_bytes(function);
    return status;
}
HRESULT __fastcall set_pixel_from_device(void* object, void*, Word handle, void* device) {
    auto& value = *static_cast<PixelValue*>(object);
    if (handle == value.shader.handle) return S_OK;
    if (!handle || value.shader.handle == no_shader) {
        reset_pixel_value(object, nullptr);
        value.shader.handle = handle;
        return S_OK;
    }
    Word function_bytes;
    auto status = value_device_call(device, 0x174, handle, static_cast<void*>(nullptr), &function_bytes);
    if (status < 0) return status;
    auto* function = allocate_effect_bytes(function_bytes);
    if (!function) return E_OUTOFMEMORY;
    status = value_device_call(device, 0x174, handle, function, &function_bytes);
    if (status < 0) {
        free_value_bytes(function);
        return status;
    }
    clear_pixel(value);
    value.shader = {0, no_shader};
    value.function_size = function_bytes;
    value.function = function;
    return S_OK;
}
template<class T>
HRESULT __fastcall set_shader_from_self(void* object, void*, Word handle) {
    const auto& value = *static_cast<T*>(object);
    return com_method<ValueShaderSet>(object, 0x60 / 4)(object, nullptr, handle, value.device);
}

HRESULT __fastcall get_vertex_value(void* object, void*, Word* output) {
    auto& value = *static_cast<VertexValue*>(object);
    Word primary;
    if (value.hardware_version && value.software_version)
        value_device_call(value.device, 0xcc, Word{0x99}, &primary);
    else
        primary = value.software_version != 0;
    auto& shader = primary ? value.software : value.hardware;
    if (!shader.ready) {
        shader = {1, no_shader};
        const Word version = primary ? value.software_version : value.hardware_version;
        if (version && (!value.function || *static_cast<const Word*>(value.function) == 0xfffeffffu ||
                        (*static_cast<const Word*>(value.function) & 0xffff) <= (version & 0xffff))) {
            value_device_call(value.device, 0x12c, value.declaration, value.function,
                              &shader.handle, primary ? Word{0x10} : Word{0});
        }
    }
    *output = shader.handle;
    return S_OK;
}
HRESULT __fastcall get_pixel_value(void* object, void*, Word* output) {
    auto& value = *static_cast<PixelValue*>(object);
    if (!value.shader.ready) {
        value.shader = {1, no_shader};
        if (value.version) {
            const auto token = *static_cast<const Word*>(value.function);
            if (token == no_shader || (token & 0xffff) <= (value.version & 0xffff))
                value_device_call(value.device, 0x15c, value.function, &value.shader.handle);
        }
    }
    *output = value.shader.handle;
    return S_OK;
}
HRESULT __fastcall invalidate_vertex_value(void* object, void*) {
    auto& value = *static_cast<VertexValue*>(object);
    ShaderHandle* shaders[] = {&value.software, &value.hardware};
    for (auto* shader : shaders) {
        if (owns_vertex_handle(shader->handle)) {
            value_device_call(value.device, 0x138, shader->handle);
            *shader = {0, no_shader};
        }
    }
    return S_OK;
}
HRESULT __fastcall invalidate_pixel_value(void* object, void*) {
    auto& value = *static_cast<PixelValue*>(object);
    if (owns_pixel_handle(value.shader.handle)) {
        value_device_call(value.device, 0x168, value.shader.handle);
        value.shader = {0, no_shader};
    }
    return S_OK;
}
HRESULT __fastcall is_dynamic_vertex(void* object, void*) {
    auto& value = *static_cast<VertexValue*>(object);
    return value.hardware_version && value.software_version;
}

HRESULT __fastcall reset_constants_value(void* object, void*) {
    static_cast<ConstantsValue*>(object)->count = 0;
    return S_OK;
}
HRESULT __fastcall load_constants_value(void* object, void*, const Word*) {
    return reset_constants_value(object, nullptr);
}
bool reserve_constants(ConstantsValue& value, Word count) {
    if (value.capacity >= count) return true;
    auto* data = static_cast<float*>(allocate_effect_bytes(count * 4 * sizeof(float)));
    if (!data) return false;
    free_value_bytes(value.data);
    value.capacity = count;
    value.data = data;
    return true;
}
HRESULT __fastcall set_constants_integer(void* object, void*, Word input) {
    auto& value = *static_cast<ConstantsValue*>(object);
    if (!reserve_constants(value, 1)) return E_OUTOFMEMORY;
    value.count = 1;
    unpack_value_color(value.data, input);
    return S_OK;
}
HRESULT __fastcall set_constants_float(void* object, void*, float input) {
    auto& value = *static_cast<ConstantsValue*>(object);
    if (!reserve_constants(value, 1)) return E_OUTOFMEMORY;
    value.count = 1;
    value.data[0] = value.data[1] = value.data[2] = value.data[3] = input;
    return S_OK;
}
template<Word Count, bool Transpose = false>
HRESULT __fastcall set_constants_array(void* object, void*, const void* input) {
    auto& value = *static_cast<ConstantsValue*>(object);
    if (!reserve_constants(value, Count)) return E_OUTOFMEMORY;
    value.count = Count;
    if constexpr (Transpose) transpose_dxg_projection_1006296d(value.data, static_cast<const float*>(input));
    else std::memmove(value.data, input, Count * 4 * sizeof(float));
    return S_OK;
}

HRESULT __fastcall reset_string_value(void* object, void*) {
    auto* data = static_cast<StringValue*>(object)->data;
    if (data) *data = '\0';
    return S_OK;
}
HRESULT __fastcall set_string_value(void* object, void*, const char* input) {
    if (!input) return reset_string_value(object, nullptr);
    auto& value = *static_cast<StringValue*>(object);
    const auto bytes = static_cast<Word>(std::strlen(input) + 1);
    if (bytes > value.capacity) {
        auto* data = static_cast<char*>(allocate_effect_bytes(bytes));
        if (!data) return E_OUTOFMEMORY;
        // Native growth replaces the pointer without freeing its previous allocation.
        value.capacity = bytes;
        value.data = data;
    }
    std::memmove(value.data, input, bytes);
    return S_OK;
}
HRESULT __fastcall load_string_value(void* object, void*, const Word* record) {
    return set_string_value(object, nullptr, reinterpret_cast<const char*>(record + 4));
}
HRESULT __fastcall get_string_value(void* object, void*, const char** output) {
    *output = static_cast<StringValue*>(object)->data;
    return S_OK;
}

constexpr auto integer_value_table = [] {
    ValueTable table{delete_value<IntValue>, reset_inline_value<IntValue>, load_inline_value<IntValue>};
    table.set_int = set_inline_scalar<IntValue, Word>;
    table.set_float = set_integer_from_float;
    table.set_vector = set_integer_from_vector;
    table.get_int = get_inline_scalar<IntValue, Word>;
    table.get_float = get_float_from_integer;
    table.get_vector = get_vector_from_integer;
    return table;
}();
constexpr auto float_value_table = [] {
    ValueTable table{delete_value<FloatValue>, reset_inline_value<FloatValue>, load_inline_value<FloatValue>};
    table.set_int = set_float_from_integer;
    table.set_float = set_inline_scalar<FloatValue, float>;
    table.get_int = get_integer_from_float;
    table.get_float = get_inline_scalar<FloatValue, float>;
    return table;
}();
constexpr auto vector_value_table = [] {
    ValueTable table{delete_value<VectorValue>, reset_inline_value<VectorValue>, load_inline_value<VectorValue>};
    table.set_int = set_vector_from_integer;
    table.set_float = set_vector_from_float;
    table.set_vector = set_inline_array<VectorValue>;
    table.get_int = get_integer_from_vector;
    table.get_float = get_inline_scalar<FloatValue, float>;
    table.get_vector = get_inline_array<VectorValue>;
    return table;
}();
constexpr auto matrix_value_table = [] {
    ValueTable table{delete_value<MatrixValue>, reset_inline_value<MatrixValue>, load_inline_value<MatrixValue>};
    table.set_matrix = set_inline_array<MatrixValue>;
    table.set_transpose = set_transposed_value;
    table.get_matrix = get_inline_array<MatrixValue>;
    table.get_transpose = get_transposed_value;
    return table;
}();
constexpr auto texture_value_table = [] {
    ValueTable table{delete_value<TextureValue>, reset_texture_value, load_texture_value};
    table.set_int = set_texture_from_integer;
    table.set_texture = set_texture_value;
    table.get_int = get_integer_from_texture;
    table.get_texture = get_texture_value;
    table.invalidate = invalidate_texture_value;
    table.same_device = match_value_device<TextureValue>;
    return table;
}();
constexpr auto vertex_value_table = [] {
    ShaderValueTable table{{delete_value<VertexValue>, reset_vertex_value, load_vertex_value}, set_vertex_from_device};
    table.value.set_int = table.value.set_vertex = set_shader_from_self<VertexValue>;
    table.value.get_int = table.value.get_vertex = get_vertex_value;
    table.value.invalidate = invalidate_vertex_value;
    table.value.dynamic = is_dynamic_vertex;
    table.value.same_device = match_value_device<VertexValue>;
    return table;
}();
constexpr auto pixel_value_table = [] {
    ShaderValueTable table{{delete_value<PixelValue>, reset_pixel_value, load_pixel_value}, set_pixel_from_device};
    table.value.set_int = table.value.set_pixel = set_shader_from_self<PixelValue>;
    table.value.get_int = table.value.get_pixel = get_pixel_value;
    table.value.invalidate = invalidate_pixel_value;
    table.value.same_device = match_value_device<PixelValue>;
    return table;
}();
constexpr auto constants_value_table = [] {
    ValueTable table{delete_value<ConstantsValue>, reset_constants_value, load_constants_value};
    table.set_int = set_constants_integer;
    table.set_float = set_constants_float;
    table.set_vector = set_constants_array<1>;
    table.set_matrix = set_constants_array<4, true>;
    table.set_transpose = set_constants_array<4>;
    return table;
}();
constexpr auto string_value_table = [] {
    ValueTable table{delete_value<StringValue>, reset_string_value, load_string_value};
    table.set_string = set_string_value;
    table.get_string = get_string_value;
    return table;
}();

template<class T>
T* construct_value(void* storage, const ValueTable& table) {
    auto* value = ::new (storage) T;
    value->header.table = &table;
    value->header.references = 1;
    return value;
}

void construct_vertex_value(VertexValue& value, void* device) {
    value.hardware = value.software = {1, no_shader};
    value.declaration_size = value.function_size = 0;
    value.declaration = value.function = nullptr;
    value.device = device;
    Word creation[4];
    value_device_call(device, 0x24, creation);
    if (creation[3] & 0x20) {
        value.software_version = 0xfffe0101u;
        value.hardware_version = 0;
    } else {
        Word caps[53];
        if (creation[3] & 0x40) {
            value_device_call(device, 0x1c, caps);
            value.software_version = 0;
        } else {
            void* d3d;
            value_device_call(device, 0x18, &d3d);
            value_device_call(d3d, 0x34, creation[0], creation[1], caps);
            com_method<ComReference>(d3d, 2)(d3d);
            value.software_version = 0xfffe0101u;
        }
        value.hardware_version = caps[49];
    }
}

void construct_pixel_value(PixelValue& value, void* device) {
    value.shader = {1, 0};
    value.function_size = 0;
    value.function = nullptr;
    value.device = device;
    Word caps[53];
    value_device_call(device, 0x1c, caps);
    value.version = caps[51];
}

const Word* first_child(const Word* record) {
    return record[2] ? record + 3 + record[1] : nullptr;
}

const Word* next_child(const Word* parent, const Word* child) {
    const auto* next = child + 3 + child[1] + child[2];
    return next >= parent + 3 && next < parent + 3 + parent[1] + parent[2] ? next : nullptr;
}

Word count_children(const Word* record) {
    Word count = 0;
    for (const auto* child = first_child(record); child; child = next_child(record, child)) ++count;
    return count;
}

HRESULT load_effect_value(void* destination, void* device, Word type, const Word* record) {
    if (record[3] == type) return value_call<8>(destination, record);
    auto* source = allocate_effect_value_10085940(device, record[3]);
    if (!source) return E_OUTOFMEMORY;
    auto status = value_call<8>(source, record);
    if (status >= 0) status = copy_effect_value(destination, source);
    release_value(source);
    return status;
}

// 10081C4F.
HRESULT initialize_effect_parameter(Parameter& self, Effect& effect, const Word* record,
                                    Word index, const Parameter& original) {
    if (record[0] != parameter_tag) return invalid_effect;
    self.name = reinterpret_cast<const char*>(record + 4);
    self.index = index;
    self.type = record[3];
    self.value = allocate_effect_value_10085940(effect.device, self.type);
    if (!self.value) return E_OUTOFMEMORY;
    const auto* child = first_child(record);
    const auto status = &original != &self ? copy_effect_value(self.value, original.value)
                      : child ? load_effect_value(self.value, effect.device, self.type, child)
                              : value_call<4>(self.value);
    return status < 0 ? status : S_OK;
}

// 10085AA3, 10085AED and 10085B17.
StateBlock* acquire_state_block(void* device, StateBlock* original) {
    if (original && original->device == device) {
        ++original->references;
        return original;
    }
    auto* storage = allocate_effect_bytes(sizeof(StateBlock));
    if (!storage) return nullptr;
    auto* const state = ::new (storage) StateBlock{1, 0, device};
    reference_method(device, 1)(device);
    return state;
}

// 10082199. The first binding for each group owns its shared device data.
HRESULT initialize_pass_binding(PassBinding& self, Effect& effect, const Word* record,
                                PassBinding* first, const PassBinding& original) {
    self.device = effect.device;
    if (record[0] != assignment_tag) return E_FAIL;
    const auto type = record[3];
    self.selector = record[4];
    self.index = record[5];
    const auto* child = first_child(record);
    if (!child) return E_FAIL;
    const bool clone = &original != &self;
    if (child[0] == value_tag) {
        if (clone && value_call<0x5c>(original.value, effect.device)) {
            self.value = original.value;
            ++static_cast<Word*>(self.value)[1];
        } else {
            self.value = allocate_effect_value_10085940(effect.device, type);
            if (!self.value) return E_OUTOFMEMORY;
            if (clone) {
                const auto status = copy_effect_value(self.value, original.value);
                if (status < 0) return status;
            }
            const auto status = load_effect_value(self.value, effect.device, type, child);
            if (status < 0) return status;
        }
        if (!value_call<0x58>(self.value)) self.flags |= 1;
    } else if (child[0] == reference_tag) {
        self.parameter = find_parameter(effect, child[4] & 0xffff);
        if (!self.parameter) return E_FAIL;
        self.value = allocate_effect_value_10085940(effect.device, type);
        if (!self.value) return E_OUTOFMEMORY;
    } else {
        return E_FAIL;
    }

    const auto group = self.selector >> 24;
    if (group == 3 || group == 4) {
        for (; first != &self; ++first) {
            if (first->selector >> 24 == group) {
                self.storage = first->storage;
                break;
            }
        }
        if (!self.storage) {
            const Word bytes = group == 3 ? 0x68 : 0x44;
            self.storage = allocate_effect_bytes(bytes);
            if (!self.storage) return E_OUTOFMEMORY;
            if (clone) {
                std::memcpy(self.storage, original.storage, bytes);
            } else {
                std::memset(self.storage, 0, bytes);
                if (group == 3) {
                    auto* fields = static_cast<Word*>(self.storage);
                    fields[0] = 3;
                    fields[1] = fields[2] = fields[3] = fields[0x12] = 0x3f800000;
                }
            }
            self.flags |= group == 3 ? 2 : 4;
        }
        self.flags &= ~1u;
    }
    return S_OK;
}

// 100830FD.
HRESULT initialize_effect_pass(Pass& self, Effect& effect, const Word* record, Word index,
                               const Pass& original) {
    self.device = effect.device;
    if (record[0] != pass_tag) return E_FAIL;
    self.name = reinterpret_cast<const char*>(record + 3);
    self.index = index;
    self.binding_count = count_children(record);
    self.bindings = allocate_effect_elements<PassBinding>(self.binding_count);
    if (!self.bindings) return E_OUTOFMEMORY;
    Word binding_index = 0;
    for (const auto* child = first_child(record); child; child = next_child(record, child), ++binding_index) {
        const auto status = initialize_pass_binding(self.bindings[binding_index], effect, child,
                                                    self.bindings, original.bindings[binding_index]);
        if (status < 0) return status;
    }
    self.state = acquire_state_block(self.device, &original != &self ? original.state : nullptr);
    if (!self.state) return E_OUTOFMEMORY;
    const Word bytes = effect.description.parameters * sizeof(PassBinding*);
    auto* storage = allocate_effect_bytes(bytes);
    if (!storage) return E_OUTOFMEMORY;
    self.by_parameter = static_cast<PassBinding**>(storage);
    std::memset(self.by_parameter, 0, bytes);
    for (Word i = 0; i < self.binding_count; ++i) {
        auto& binding = self.bindings[i];
        if (binding.parameter) {
            auto& head = self.by_parameter[binding.parameter->index];
            binding.next = head;
            head = &binding;
        }
    }
    return S_OK;
}

// 10081D9E.
HRESULT initialize_effect_technique(Technique& self, Effect& effect, const Word* record, Word index,
                                    const Technique& original) {
    self.device = effect.device;
    if (record[0] != technique_tag) return E_FAIL;
    self.name = reinterpret_cast<const char*>(record + 3);
    self.index = index;
    self.pass_count = count_children(record);
    self.passes = allocate_effect_elements<Pass>(self.pass_count);
    if (!self.passes) return E_OUTOFMEMORY;
    Word pass_index = 0;
    for (const auto* child = first_child(record); child; child = next_child(record, child), ++pass_index) {
        const auto status = initialize_effect_pass(self.passes[pass_index], effect, child,
                                                   pass_index, original.passes[pass_index]);
        if (status < 0) return status;
    }
    self.state = acquire_state_block(self.device, &original != &self ? original.state : nullptr);
    return self.state ? S_OK : E_OUTOFMEMORY;
}
} // namespace

void* __cdecl allocate_effect_value_10085940(void* device, Word type) {
    constexpr Word sizes[] = {
        sizeof(IntValue), sizeof(FloatValue), sizeof(VectorValue), sizeof(MatrixValue),
        sizeof(TextureValue), sizeof(VertexValue), sizeof(PixelValue), sizeof(ConstantsValue),
        sizeof(StringValue)
    };
    if (type >= sizeof sizes / sizeof *sizes) return nullptr;
    auto* storage = allocate_effect_bytes(sizes[type]);
    if (!storage) return nullptr;
    switch (type) {
    case 0: construct_value<IntValue>(storage, integer_value_table); break;
    case 1: construct_value<FloatValue>(storage, float_value_table); break;
    case 2: construct_value<VectorValue>(storage, vector_value_table); break;
    case 3: construct_value<MatrixValue>(storage, matrix_value_table); break;
    case 4: {
        auto& value = *construct_value<TextureValue>(storage, texture_value_table);
        value.texture = nullptr;
        value.device = device;
        break;
    }
    case 5:
        construct_vertex_value(*construct_value<VertexValue>(storage, vertex_value_table.value), device);
        break;
    case 6:
        construct_pixel_value(*construct_value<PixelValue>(storage, pixel_value_table.value), device);
        break;
    case 7: {
        auto& value = *construct_value<ConstantsValue>(storage, constants_value_table);
        value.count = value.capacity = 0;
        value.data = nullptr;
        break;
    }
    case 8: {
        auto& value = *construct_value<StringValue>(storage, string_value_table);
        value.capacity = 0;
        value.data = nullptr;
        break;
    }
    }
    static_cast<ValueHeader*>(storage)->type = type;
    return storage;
}

void* __fastcall construct_dxg_effect_100772f4(void* storage) {
    return ::new (storage) Effect{&dxg_effect_table_1009d440, 1};
}

// 100766CF. The effect keeps both references even when its bytecode is rejected.
HRESULT __fastcall initialize_dxg_effect_100766cf(void* object, void*, void* device, void* bytecode, void* source) {
    auto& self = *static_cast<Effect*>(object);
    self.device = device;
    reference_method(device, 1)(device);
    self.bytecode = bytecode;
    reference_method(bytecode, 1)(bytecode);
    const auto& original = source ? *static_cast<Effect*>(source) : self;

    auto* const words = com_method<const Word* (__stdcall*)(void*)>(bytecode, 3)(bytecode);
    const auto length = com_method<Word (__stdcall*)(void*)>(bytecode, 4);
    if (length(bytecode) / 4 < 3 || words[0] != effect_signature) return invalid_effect;
    const Word bytes = length(bytecode);
    const auto total = static_cast<std::uint64_t>(words[1]) + words[2] + 3;
    if (total * 4 != bytes) return invalid_effect;

    const EffectRecords children{words, static_cast<Word>(total)};
    self.description = {};
    for (auto i = children.first(); i < children.size; i = children.next(i)) {
        if (!children.contains_record(i)) return invalid_effect;
        if (words[i] == parameter_tag) ++self.description.parameters;
        else if (words[i] == technique_tag) ++self.description.techniques;
    }
    self.parameters = allocate_effect_elements<Parameter>(self.description.parameters);
    if (!self.parameters) return E_OUTOFMEMORY;
    self.techniques = allocate_effect_elements<Technique, offsetof(Technique, flags)>(self.description.techniques);
    if (!self.techniques) return E_OUTOFMEMORY;

    Word parameter = 0, technique = 0;
    for (auto i = children.first(); i < children.size; i = children.next(i)) {
        if (words[i] == parameter_tag) {
            const auto result = initialize_effect_parameter(
                self.parameters[parameter], self, words + i, parameter, original.parameters[parameter]);
            if (result < 0) return result;
            ++parameter;
        } else if (words[i] == technique_tag) {
            const auto result = initialize_effect_technique(
                self.techniques[technique], self, words + i, technique, original.techniques[technique]);
            if (result < 0) return result;
            ++technique;
        }
    }
    self.selected_technique = self.description.techniques ? self.techniques : nullptr;
    self.active_pass = nullptr;
    self.active = 0;
    return S_OK;
}

} // namespace nr::graphics
