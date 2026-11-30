#include "coefficient_loader.h"
#include "core/car_resources.h"
#include "core/profile_single_value_exports.h"


namespace nr::physics {

PhysicsFloatProfile::PhysicsFloatProfile() { nr2003::core::single_construct_default_float(this, nullptr); }

PhysicsFloatProfile* __thiscall PhysicsFloatProfile::delete_00422ff0(std::uint8_t flags) {
    PhysicsFloatProfile* self = this;
    base.destroy_005cfcd2();
    if ((flags & 1) != 0 && self != nullptr) {
        nr2003::core::memory_free_005cfccc(self);
    }
    return self;
}

}
