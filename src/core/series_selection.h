#pragma once

#include <cstdint>
#include <cstddef>

namespace nr2003 {
namespace core {

struct CategoryState {
    void** table;
    std::int32_t category;
    std::int32_t __thiscall set_category_005995a0(std::int32_t category);
    std::int32_t __thiscall valid_category_005996f0(std::int32_t category);
};

static_assert(sizeof(CategoryState) == 8, "Category state prefix size");
static_assert(offsetof(CategoryState, category) == 4, "Category value offset");
extern void* category_table_006f6d8c[9];
extern CategoryState category_state_00d9568c;
void __cdecl clear_cars_0056c870();
std::int32_t __cdecl select_series_0056c050(std::int32_t index);
std::int32_t __cdecl find_series_directory_0056c190(const char* directory,
                                                  std::int32_t* index);
std::int32_t __cdecl compare_strings_006c6530(const char* left, const char* right);

}
}
