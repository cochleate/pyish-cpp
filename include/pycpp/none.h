#pragma once

#define PYCPP_NONE_H

#include "pycpp/object.h"

namespace pycpp {

class NoneType : public object<NoneType> {
public:
    str __repr__() const;
    str __str__() const;
    bool __bool__() const;
    std::size_t __hash__() const;
    bool __eq__(const NoneType&) const;
};

inline const NoneType None{};

} // namespace pycpp

#include "pycpp/none.tpp"
