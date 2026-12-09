#include "rts_product_version.h"
#include "rts_message_format.h"
#include "rts_product_version_queries.h"
#include "physics/rts_deferred_loader.h"
#include "physics/rts_profile_native_error.h"
#include <windows.h>
#include <intrin.h>
#include "rts_product_startup.h"

success __cdecl productFromVersionString(char* product, int* major, int* minor,
    int* mini, int* micro, const char* version) {
    auto* input = reinterpret_cast<const volatile signed char*>(
        *reinterpret_cast<const char* volatile*>(&version));
    auto* output = reinterpret_cast<volatile char*>(*reinterpret_cast<char* volatile*>(&product));
    auto* third = reinterpret_cast<volatile std::uint32_t*>(*reinterpret_cast<int* volatile*>(&mini));
    auto character = *input;
    auto* fourth = reinterpret_cast<volatile std::uint32_t*>(*reinterpret_cast<int* volatile*>(&micro));
    auto* first = reinterpret_cast<volatile std::uint32_t*>(*reinterpret_cast<int* volatile*>(&major));
    auto* second = reinterpret_cast<volatile std::uint32_t*>(*reinterpret_cast<int* volatile*>(&minor));
    *output = 0;
    *first = 0;
    *second = 0;
    *third = 0;
    *fourth = 0;
    while (character != 0 && character != '.') {
        *output = static_cast<char>(character);
        character = input[1];
        ++output;
        ++input;
    }
    character = *input;
    *output = 0;
    if (character != '.') return static_cast<success>(0);

    character = input[1];
    ++input;
    *first = 0;
    while (character >= '0' && character <= '9') {
        const auto old = *first;
        ++input;
        const auto next = old * 10u + static_cast<std::uint32_t>(character) - '0';
        character = *input;
        *first = next;
    }
    if (*input != '.') return static_cast<success>(0);

    character = input[1];
    ++input;
    *second = 0;
    while (character >= '0' && character <= '9') {
        const auto old = *second;
        ++input;
        const auto next = old * 10u + static_cast<std::uint32_t>(character) - '0';
        character = *input;
        *second = next;
    }
    if (*input != '.') return static_cast<success>(0);

    character = input[1];
    ++input;
    *third = 0;
    while (character >= '0' && character <= '9') {
        const auto old = *third;
        ++input;
        const auto next = old * 10u + static_cast<std::uint32_t>(character) - '0';
        character = *input;
        *third = next;
    }
    if (*input != '.') return static_cast<success>(0);

    character = input[1];
    ++input;
    *fourth = 0;
    while (character >= '0' && character <= '9') {
        const auto old = *fourth;
        ++input;
        const auto next = old * 10u + static_cast<std::uint32_t>(character) - '0';
        character = *input;
        *fourth = next;
    }
    return static_cast<success>(*input == 0 ? 1 : 0);
}

