#include "ogl_exception_runtime.h"

#include <array>
#include <cassert>
#include <cerrno>
#include <intrin.h>
#include <vector>

namespace nr::graphics {

void check_ogl_native_text() {
    alignas(16) unsigned char saved_fpu[MAXIMUM_SUPPORTED_EXTENSION];
    __asm {
        lea eax, saved_fpu
        fxsave [eax]
    }
    const DWORD saved_error = GetLastError();
    const int saved_errno = errno;
    const LCID saved_thread_locale = GetThreadLocale();
    const auto saved_classify = ogl_classify_mode_1017ab60;
    const auto saved_mapping = ogl_mapping_mode_1017abb4;
    const auto saved_lcid = ogl_locale_lcid_1017ab9c;
    const auto saved_codepage = ogl_locale_codepage_1017abac;
    const auto saved_chain = __readfsdword(0);
    assert(saved_classify == 0 && saved_mapping == 0);
    {
        const char text[] = "Ab7 ";
        std::array<WORD, 4> expected{};
        assert(GetStringTypeA(saved_thread_locale, CT_CTYPE1, text, 4, expected.data()));
        const wchar_t probe[] = L"";
        WORD probe_type = 0;
        const auto native_classify = GetStringTypeW(CT_CTYPE1, probe, 1, &probe_type) ? 1u : 2u;
        for (int repeat = 0; repeat != 2; ++repeat) {
            std::array<WORD, 6> actual;
            actual.fill(0x5a5a);
            assert(classify_ogl_text_100624f9(CT_CTYPE1, text, 4, actual.data() + 1,
                1252, saved_thread_locale, 0));
            assert(__readfsdword(0) == saved_chain);
            assert(ogl_classify_mode_1017ab60 == native_classify);
            assert(actual.front() == 0x5a5a && actual.back() == 0x5a5a);
            for (std::size_t index = 0; index != expected.size(); ++index) {
                assert(actual[index + 1] == expected[index]);
            }
        }

        const char letters[] = "AbCz";
        std::array<char, 4> expected_lower{};
        const int lower_count = LCMapStringA(saved_thread_locale, LCMAP_LOWERCASE,
            letters, 4, expected_lower.data(), static_cast<int>(expected_lower.size()));
        assert(lower_count == 4);
        std::array<char, 10> actual_lower;
        actual_lower.fill('!');
        assert(map_ogl_characters_10063234(saved_thread_locale, LCMAP_LOWERCASE,
            letters, 4, actual_lower.data() + 1, 4, 1252, 0) == lower_count);
        assert(__readfsdword(0) == saved_chain);
        assert(ogl_mapping_mode_1017abb4 == 1 || ogl_mapping_mode_1017abb4 == 2);
        const auto produced_mapping = ogl_mapping_mode_1017abb4;
        for (std::size_t index = 0; index != actual_lower.size(); ++index) {
            assert(actual_lower[index] == (index >= 1 && index <= 4 ? expected_lower[index - 1] : '!'));
        }
        const int query_count = LCMapStringA(saved_thread_locale, LCMAP_LOWERCASE,
            letters, 4, nullptr, 0);
        assert(query_count > 0);
        assert(map_ogl_characters_10063234(saved_thread_locale, LCMAP_LOWERCASE,
            letters, 4, nullptr, 0, 1252, 0) == query_count);
        assert(__readfsdword(0) == saved_chain);

        const int key_count = LCMapStringA(saved_thread_locale, LCMAP_SORTKEY, letters, 4, nullptr, 0);
        assert(key_count > 0);
        std::vector<char> expected_key(static_cast<std::size_t>(key_count));
        assert(LCMapStringA(saved_thread_locale, LCMAP_SORTKEY, letters, 4,
            expected_key.data(), key_count) == key_count);
        assert(map_ogl_characters_10063234(saved_thread_locale, LCMAP_SORTKEY,
            letters, 4, nullptr, 0, 1252, 0) == key_count);
        assert(__readfsdword(0) == saved_chain);
        std::vector<char> actual_key(static_cast<std::size_t>(key_count) + 2, '!');
        assert(map_ogl_characters_10063234(saved_thread_locale, LCMAP_SORTKEY,
            letters, 4, actual_key.data() + 1, key_count, 1252, 0) == key_count);
        assert(__readfsdword(0) == saved_chain);
        assert(actual_key.front() == '!' && actual_key.back() == '!');
        for (std::size_t index = 0; index != expected_key.size(); ++index) {
            assert(actual_key[index + 1] == expected_key[index]);
        }
        actual_key.assign(actual_key.size(), '!');
        assert(map_ogl_characters_10063234(saved_thread_locale, LCMAP_SORTKEY,
            letters, 4, actual_key.data() + 1, key_count - 1, 1252, 0) == 0);
        assert(__readfsdword(0) == saved_chain);
        for (const auto value : actual_key) assert(value == '!');
        assert(ogl_mapping_mode_1017abb4 == produced_mapping);
        assert(ogl_locale_lcid_1017ab9c == saved_lcid);
        assert(ogl_locale_codepage_1017abac == saved_codepage);
    }
    assert(GetThreadLocale() == saved_thread_locale);
    assert(__readfsdword(0) == saved_chain);
    ogl_classify_mode_1017ab60 = saved_classify;
    ogl_mapping_mode_1017abb4 = saved_mapping;
    ogl_locale_lcid_1017ab9c = saved_lcid;
    ogl_locale_codepage_1017abac = saved_codepage;
    errno = saved_errno;
    SetLastError(saved_error);
    __asm {
        lea eax, saved_fpu
        fxrstor [eax]
    }
}

}
