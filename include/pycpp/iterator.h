#pragma once

#include "pycpp/object.h"

namespace pycpp {

template<typename Derived>
class iterator : public object<Derived> {
public:
    Derived __iter__() const {
        return static_cast<const Derived&>(*this);
    }

protected:
    iterator() = default;
    ~iterator() = default;
};

} // namespace pycpp
