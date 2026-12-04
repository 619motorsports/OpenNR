namespace nr::graphics {

extern const short dxg_shader_grammar[0x7a8 / 2];
extern const short dxg_effect_grammar[0x912 / 2];
extern const short dxg_vertex_declaration_grammar[0x1d4 / 2];
extern void* volatile dxg_shader_compiler_100c64e8;
extern void* volatile dxg_effect_compiler_100c70c8;
extern void* volatile dxg_vertex_declaration_compiler_100c7cc0;

int __fastcall lex_dxg_shader_10066fc1(void*);
int __fastcall lex_dxg_effect_1006952a(void*);
int __fastcall lex_dxg_vertex_declaration_10075618(void*);
void __fastcall reduce_dxg_shader_100674d9(void*, void*, int action);
void __fastcall reduce_dxg_effect_10069e86(void*, void*, int action, int arguments);
void __fastcall reduce_dxg_vertex_declaration_10075bee(void*, void*, int action, int arguments);
void __cdecl report_dxg_shader_error_10065f93(void*, const char*, ...);
void __cdecl report_dxg_effect_error_10068a94(void*, const char*, ...);
void __cdecl report_dxg_vertex_declaration_error_10075400(void*, const char*, ...);

namespace {

struct Grammar {
    const short* left_side;
    const short* rule_length;
    const short* default_rule;
    const short* default_goto;
    const short* shift_base;
    const short* reduce_base;
    const short* goto_base;
    const short* actions;
    const short* checks;
    int action_count;
    short final_state;

    int find_action(int base, int key) const {
        const auto slot = static_cast<unsigned>(key) + static_cast<unsigned>(base);
        return base && slot < static_cast<unsigned>(action_count) && checks[slot] == key
            ? static_cast<int>(slot) : -1;
    }
};

constexpr Grammar shader_grammar{
    dxg_shader_grammar, dxg_shader_grammar + 0x68 / 2, dxg_shader_grammar + 0xd0 / 2,
    dxg_shader_grammar + 0x198 / 2, dxg_shader_grammar + 0x1c8 / 2, dxg_shader_grammar + 0x290 / 2,
    dxg_shader_grammar + 0x358 / 2, dxg_shader_grammar + 0x388 / 2, dxg_shader_grammar + 0x598 / 2,
    264, 3,
};
constexpr Grammar effect_grammar{
    dxg_effect_grammar, dxg_effect_grammar + 0x80 / 2, dxg_effect_grammar + 0x100 / 2,
    dxg_effect_grammar + 0x248 / 2, dxg_effect_grammar + 0x280 / 2, dxg_effect_grammar + 0x3c8 / 2,
    dxg_effect_grammar + 0x510 / 2, dxg_effect_grammar + 0x548 / 2, dxg_effect_grammar + 0x730 / 2,
    241, 4,
};
constexpr const short* vertex_rules = dxg_vertex_declaration_grammar;
constexpr Grammar vertex_declaration_grammar{
    vertex_rules, vertex_rules + 0x28 / 2, vertex_rules + 0x50 / 2,
    vertex_rules + 0x94 / 2, vertex_rules + 0xa8 / 2, vertex_rules + 0xf0 / 2,
    vertex_rules + 0x134 / 2, vertex_rules + 0x148 / 2, vertex_rules + 0x190 / 2,
    34, 9,
};

using Lexer = int (__fastcall*)(void*);
using Error = void (__cdecl*)(void*, const char*, ...);

// Neither lexer nor reducer reads or writes the native semantic stack.
int parse(const Grammar& grammar, void* volatile& compiler, Lexer lex, Error error, void (*reduce)(void*, int)) {
    short stack[500];
    auto* top = stack;
    auto* const limit = stack + 499;
    *top = 0;
    int token = -1;
    int recovering = 0;
    const auto look_ahead = [&] {
        if (token < 0) {
            const int next = lex(compiler);
            token = next < 0 ? 0 : next;
        }
    };
    const auto push = [&](short state) {
        if (top == limit) {
            error(compiler, "yacc stack overflow");
            return false;
        }
        *++top = state;
        return true;
    };

    for (;;) {
        const auto state = *top;
        int rule = grammar.default_rule[state];
        if (!rule) {
            look_ahead();
            const int shift = grammar.find_action(grammar.shift_base[state], token);
            if (shift >= 0) {
                if (!push(grammar.actions[shift])) return 1;
                token = -1;
                if (recovering) --recovering;
                continue;
            }
            const int reduction = grammar.find_action(grammar.reduce_base[state], token);
            if (reduction >= 0) {
                rule = grammar.actions[reduction];
            } else {
                if (!recovering) error(compiler, "syntax error");
                if (recovering < 3) {
                    recovering = 3;
                    for (;;) {
                        constexpr int error_token = 256;
                        const int retry = grammar.find_action(grammar.shift_base[*top], error_token);
                        if (retry >= 0) {
                            if (!push(grammar.actions[retry])) return 1;
                            break;
                        }
                        if (top == stack) return 1;
                        --top;
                    }
                } else {
                    if (!token) return 1;
                    token = -1;
                }
                continue;
            }
        }

        reduce(compiler, rule);
        top -= grammar.rule_length[rule];
        const auto left = grammar.left_side[rule];
        if (*top == 0 && left == 0) {
            *++top = grammar.final_state;
            look_ahead();
            if (!token) return 0;
        } else {
            const int next = grammar.find_action(grammar.goto_base[left], *top);
            if (!push(next < 0 ? grammar.default_goto[left] : grammar.actions[next])) return 1;
        }
    }
}

void reduce_shader(void* compiler, int rule) {
    if (rule >= 1 && rule <= 49)
        reduce_dxg_shader_100674d9(compiler, nullptr, rule <= 2 ? rule - 1 : rule + 1);
}

void reduce_effect(void* compiler, int rule) {
    constexpr unsigned char arguments[] = {
        0, 1, 1, 2, 1, 1, 2, 3, 0, 2, 0, 1, 1, 2, 1, 2,
        0, 1, 1, 2, 2, 2, 1, 2, 1, 2, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2,
        3, 3, 4, 4, 16, 16, 1, 2, 1, 0, 0, 0, 1, 2, 0,
    };
    const auto action = static_cast<unsigned>(rule) - 1;
    if (action < sizeof arguments)
        reduce_dxg_effect_10069e86(compiler, nullptr, static_cast<int>(action), arguments[action]);
}

void reduce_vertex_declaration(void* compiler, int rule) {
    constexpr unsigned char arguments[] = {0, 1, 1, 2, 1, 1, 1, 2, 3, 0, 0, 0, 0, 1, 2, 0, 0, 0};
    const auto action = static_cast<unsigned>(rule) - 1;
    if (action < sizeof arguments)
        reduce_dxg_vertex_declaration_10075bee(compiler, nullptr, static_cast<int>(action), arguments[action]);
}

} // namespace

// 10067E10, grammar 100AB3A0 and rule dispatch 10068205.
int __cdecl parse_dxg_shader_10067e10() {
    return parse(shader_grammar, dxg_shader_compiler_100c64e8, lex_dxg_shader_10066fc1,
                 report_dxg_shader_error_10065f93, reduce_shader);
}

// 1006AB79, grammar 100ABB48 and rule dispatch 1006B055.
int __cdecl parse_dxg_effect_1006ab79() {
    return parse(effect_grammar, dxg_effect_compiler_100c70c8, lex_dxg_effect_1006952a,
                 report_dxg_effect_error_10068a94, reduce_effect);
}

// 100760A7, grammar 100AECC8 and rule dispatch 10076402.
int __cdecl parse_dxg_vertex_declaration_100760a7() {
    return parse(vertex_declaration_grammar, dxg_vertex_declaration_compiler_100c7cc0,
                 lex_dxg_vertex_declaration_10075618, report_dxg_vertex_declaration_error_10075400,
                 reduce_vertex_declaration);
}

} // namespace nr::graphics
