#pragma once

namespace nr2003::runtime::sierraup {

struct Object;
struct TextReference {
    Object* value;
    TextReference* __thiscall construct_00425d70(const char* bytes);
    void __thiscall dispose_0040e8c0() const;
};
static_assert(sizeof(TextReference) == 4);

}
