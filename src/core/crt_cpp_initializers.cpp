// Main/Server 00414EA0. The binary writes the value-table pointer into two
// 48-entry clock arrays, then writes one more pointer word.
void __cdecl cpp_initializer_00414ea0() {
    constexpr std::uint32_t value_table = CRT_IMAGE(0x006eccf0u, 0x006ebcf0u);
    auto* const first = startup_zero_storage<CRT_IMAGE(0x007a7258u, 0x007a62c8u), 1>();
    auto* const second = startup_zero_storage<CRT_IMAGE(0x007a7498u, 0x007a6508u), 1>();
    for (std::uint32_t i = 0; i != 48; ++i)
        store_startup_record<std::uint32_t>(first, i * 12, value_table);
    for (std::uint32_t i = 0; i != 48; ++i)
        store_startup_record<std::uint32_t>(second, i * 12, value_table);
    store_startup_record<std::uint32_t>(
        startup_zero_storage<CRT_IMAGE(0x007a6e28u, 0x007a5e98u), 1>(), 0,
        CRT_IMAGE(0x006eccb0u, 0x006ebcb0u));
}
// Main/Server 00414EF0. The binary fills 12- and 48-entry clock arrays and
// writes the observed pointer words in between and after them.
void __cdecl cpp_initializer_00414ef0() {
    constexpr std::uint32_t value_table = CRT_IMAGE(0x006eccf0u, 0x006ebcf0u);
    auto* const first = startup_zero_storage<CRT_IMAGE(0x0076b255u, 0x0076a2c5u), 1>();
    for (std::uint32_t i = 0; i != 12; ++i)
        store_startup_record<std::uint32_t>(first, i * 12, value_table);
    store_startup_record<std::uint32_t>(
        startup_zero_storage<CRT_IMAGE(0x0076b2edu, 0x0076a35du), 1>(), 0, value_table);
    store_startup_record<std::uint32_t>(
        startup_zero_storage<CRT_IMAGE(0x0076f285u, 0x0076e2f5u), 1>(), 0, value_table);
    auto* const second = startup_zero_storage<CRT_IMAGE(0x0076f2c1u, 0x0076e331u), 1>();
    for (std::uint32_t i = 0; i != 48; ++i)
        store_startup_record<std::uint32_t>(second, i * 12, value_table);
    store_startup_record<std::uint32_t>(
        startup_zero_storage<CRT_IMAGE(0x0076b230u, 0x0076a2a0u), 1>(), 0,
        CRT_IMAGE(0x006eccf8u, 0x006ebcf8u));
}

// Main/Server 00415020. The binary writes one pointer word.
void __cdecl cpp_initializer_00415020() {
    store_startup_record<std::uint32_t>(
        startup_zero_storage<CRT_IMAGE(0x0076b140u, 0x0076a1b0u), 1>(), 0,
        CRT_IMAGE(0x006ecdccu, 0x006ebdccu));
}

