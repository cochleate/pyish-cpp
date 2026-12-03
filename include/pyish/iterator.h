#pragma once

#include "pyish/object.h"

namespace pyish {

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

} // namespace pyish
