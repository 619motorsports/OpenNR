#include "ogl_compiled_state.h"

#include <cassert>

namespace nr::graphics {

void check_ogl_compiled_state() {
    std::uint8_t guarded[90];
    std::memset(guarded, 0xA5, sizeof(guarded));
    assert(initialize_ogl_defaults_10011ef0(guarded + 1) == 0);
    assert(guarded[0] == 0xA5 && guarded[89] == 0xA5);
    for (unsigned i = 0; i < 88; ++i) {
        const auto expected = (i == 46 ? 0x80 : i == 47 ? 0x3F : 0);
        assert(guarded[i + 1] == expected);
    }
    std::uint32_t output[13];
    std::memset(output, 0xA5, sizeof(output));
    assert(initialize_ogl_outputs_10011f10(output, output+1, output+2, output+3, output+4, output+5,
        output+6, output+7, output+8, output+9, output+10) == 0);
    for (unsigned i = 0; i < 11; ++i) assert(output[i] == ((i == 6 || i == 8) ? 0x3F800000 : 0));
    assert(output[11] == 0xA5A5A5A5 && output[12] == 0xA5A5A5A5);
    assert(initialize_ogl_outputs_10011f90(output, output+1, output+2, output+3, output+4, output+5,
        output+6, output+7, output+8, output+9, output+10, output+11, output+12) == 0);
    for (unsigned i = 0; i < 13; ++i) assert(output[i] == ((i == 8 || i == 10) ? 0x3F800000 : 0));
    std::uint32_t alias = 0xA5A5A5A5;
    initialize_ogl_outputs_10011f10(&alias,&alias,&alias,&alias,&alias,&alias,&alias,&alias,&alias,&alias,&alias);
    assert(alias == 0);
    initialize_ogl_outputs_10011f90(&alias,&alias,&alias,&alias,&alias,&alias,&alias,&alias,&alias,&alias,&alias,&alias,&alias);
    assert(alias == 0);

    OglPoolStorage pool;
    std::memset(&pool, 0xA5, sizeof(pool));
    auto* parameter = pool.bytes + 0x34;
    set_compiled_word_10022fd0(parameter, nullptr, 0x7FC12345);
    set_compiled_word_10022fe0(parameter, nullptr, 0x3F800000);
    assert(ogl_module_field<std::uint32_t>(&pool, 0x38) == 0x7FC12345);
    assert(ogl_module_field<std::uint32_t>(&pool, 0x3C) == 0x3F800000);
    assert(ogl_module_field<std::uint32_t>(&pool, 0x34) == 0xA5A5A5A5);
    ogl_module_store(&pool, 4, std::uint32_t(2));
    add_reference_ogl_archive_10023040(pool.bytes + 8);
    assert(ogl_module_field<std::uint32_t>(&pool, 4) == 3);
    assert(!release_ogl_archive_10023050(pool.bytes + 8));
    assert(ogl_module_field<std::uint32_t>(&pool, 4) == 2);
    ogl_module_store(&pool, 4, std::uint32_t(0xFFFFFFFF));
    add_reference_ogl_object_100060d0(&pool);
    assert(ogl_module_field<std::uint32_t>(&pool, 4) == 0);
    assert(compiled_state_identity_10016c40(&pool) == &pool);
    assert(compiled_state_name_10022ff0(nullptr) == compiled_state_name_1007196c);
    assert(std::strcmp(compiled_state_name_1007196c, "CompiledStateVariable") == 0);
    assert(ogl_default_true_10005a30(nullptr) && !ogl_default_false_10005b00(nullptr));
    ogl_empty_one_word_10005bf0(nullptr, nullptr, 0x12345678);
    ogl_empty_two_words_10005c80(nullptr, nullptr, 1, 2);
    ogl_empty_three_words_10005bd0(nullptr, nullptr, 1, 2, 3);
    ogl_shared_exit_callback_10057a30();
}

}
