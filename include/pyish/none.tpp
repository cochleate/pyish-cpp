#pragma once

#if !defined(PYISH_NONE_H)
#  error "none.tpp must be included AFTER none.h"
#endif

#include "pyish/none.h"

namespace pyish {

inline str NoneType::__repr__() const { return str("None"); }
inline str NoneType::__str__() const  { return str("None"); }
inline bool NoneType::__bool__() const{ return false; }
inline std::size_t NoneType::__hash__() const { return 0; }
inline bool NoneType::__eq__(const NoneType&) const { return true; }

} // namespace pyish
