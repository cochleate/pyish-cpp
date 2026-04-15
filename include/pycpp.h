#pragma once

// ——— Core types and utilities ———


// ——— Object protocol (includes none.h internally) ———
#include "pycpp/object.h"     // declares object<Derived>
//#include "pycpp/object.tpp"   // defines object<Derived> implementation
#include "pycpp/exceptions.h"
#include "pycpp/iterator.h"

// ——— String class (depends on object.tpp) ———
#include "pycpp/str.h"
#include "pycpp/none.h"

#include "pycpp/builtins.h"   // defines object<Derived> implementation
#include "pycpp/runtime.h"
#include "pycpp/collections/abc/immutable_sequence.h"
#include "pycpp/collections/abc/mutable_sequence.h"

// ——— Standard library includes (for completeness) ———
#include <string>
#include <vector>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <stdexcept>
#include <cstddef>

// ——— Export key types ———
namespace pycpp {
    // code_point is defined in str.h, but we re-export for convenience
    using code_point = uint32_t;
}

// ——— Convenience includes ———
// (Optional: add if you need ICU types directly)
// #include <unicode/uchar.h>
// #include <unicode/unistr.h>
