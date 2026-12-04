#include "series_selection.h"

#include "series_flag.h"

namespace nr2003 {
namespace core {

std::int32_t __cdecl select_series_0056c050(std::int32_t index) {
    if (index < 0 || index >= series_state.count) {
        return 0;
    }
    clear_cars_0056c870();
    series_state.selected = index;
    category_state_00d9568c.set_category_005995a0(series_state.records[index].category);
    return 1;
}

std::int32_t __cdecl find_series_directory_0056c190(const char* directory,
                                                  std::int32_t* index) {
    for (std::int32_t candidate = 0; candidate < series_count_0056c030(); ++candidate) {
        if (compare_strings_006c6530(directory, series_directory_0056c0c0(candidate)) == 0) {
            *index = candidate;
            return 1;
        }
    }
    return 0;
}

}
}
