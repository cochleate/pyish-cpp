#pragma once

#define PYISH_NONE_H

#include "pyish/object.h"

namespace pyish {

class NoneType : public object<NoneType> {
public:
    str __repr__() const;
    str __str__() const;
    bool __bool__() const;
    std::size_t __hash__() const;
    bool __eq__(const NoneType&) const;
};

inline const NoneType None{};

} // namespace pyish

#include "pyish/none.tpp"
