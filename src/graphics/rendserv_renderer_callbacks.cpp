#include "rendserv_renderer_state.h"

namespace nr::graphics {
namespace {
using Word = std::uint32_t;
}

Word rendserv_mode_word_100422b4 = 1; // 0x1000A4D6

extern "C" {

void __fastcall rendserv_set_state_providers_10006cb0(
    RendservRenderer* renderer, void*, StateDefaults state, ValueDefaults values, Word extra) {
    renderer->state_defaults = state;
    renderer->value_defaults = values;
    renderer->word_0c = extra;
}

// 10006360 only calls the empty 10006390 entry when mode is 1.
void __fastcall rendserv_skip_mode_10006360(RendservRenderer*, void*, Word, Word, Word) {}
void __fastcall rendserv_skip_100064e0(RendservRenderer*, void*, Word, Word, Word) {}
void __fastcall rendserv_skip_100064f0(RendservRenderer*, void*, Word, Word, Word) {}

void __fastcall rendserv_forward_10006500(RendservRenderer* renderer, void*, Word a, Word b) {
    using Target = void (__thiscall*)(RendservRenderer*, Word, Word, Word);
    reinterpret_cast<Target>(const_cast<void*>(renderer->table[23]))(renderer, a, 0, b);
}

void __fastcall rendserv_forward_10006520(RendservRenderer* renderer, void*, Word a, Word b) {
    using Target = void (__thiscall*)(RendservRenderer*, Word, Word, Word);
    reinterpret_cast<Target>(const_cast<void*>(renderer->table[24]))(renderer, a, 0, b);
}

void __fastcall rendserv_skip_10006540(RendservRenderer*, void*, Word, Word) {}
void __fastcall rendserv_skip_10006550(RendservRenderer*, void*, Word, Word) {}
void __fastcall rendserv_skip_10006560(RendservRenderer*) {}
void __fastcall rendserv_skip_10006570(RendservRenderer*, void*, Word, Word) {}
void __fastcall rendserv_skip_10006580(RendservRenderer*, void*, Word, Word, Word, Word) {}
void __fastcall rendserv_skip_10006970(RendservRenderer*, void*, Word, Word, Word, Word) {}
Word __fastcall rendserv_zero_10006980(RendservRenderer*, void*, Word) { return 0; }

Word __fastcall rendserv_fixed_limit_10006ce0(RendservRenderer*) { return 0x2000; }
Word __fastcall rendserv_get_mode_word_1000fc30(RendservRenderer*) { return rendserv_mode_word_100422b4; }
Word __fastcall rendserv_get_mode_from_table_10006cf0(RendservRenderer* renderer) {
    using Query = Word (__thiscall*)(RendservRenderer*);
    return reinterpret_cast<Query>(const_cast<void*>(renderer->table[50]))(renderer);
}

Word __fastcall rendserv_one_1000fca0(RendservRenderer*, void*, Word, Word, Word) { return 1; }
Word __fastcall rendserv_one_1000fc90(RendservRenderer*) { return 1; }

// 10006A90 calls 1000FDC0 with the shared device object. The callee only returns.
void __fastcall rendserv_skip_device_10006a90(RendservRenderer*) {}

Word __fastcall rendserv_zero_10006920(RendservRenderer*, void*, Word, Word, Word, Word) { return 0; }
float __fastcall rendserv_unit_10006930(RendservRenderer*, void*, Word, Word, Word) { return 1.0f; }
void __fastcall rendserv_skip_10006940(RendservRenderer*, void*, Word, Word) {}
Word __fastcall rendserv_zero_10006ab0(RendservRenderer*, void*, Word) { return 0; }
void __fastcall rendserv_skip_10006960(RendservRenderer*, void*, Word) {}
void __fastcall rendserv_skip_10006950(RendservRenderer*, void*, Word) {}
Word __fastcall rendserv_one_100061a0(RendservRenderer*, void*, Word) { return 1; }
void __fastcall rendserv_skip_10006380(RendservRenderer*, void*, Word) {}

} // extern "C"
} // namespace nr::graphics
