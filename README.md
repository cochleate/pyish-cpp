# pycpp

`pycpp` is a C++ library for giving C++ code a Pythonic semantic layer.

The main motivation is practical: when writing C++ extensions for Python, it is often useful to move polymorphic data across the boundary without inventing a bespoke type system for every project. `pycpp` aims to make that kind of code feel more like Python while staying in C++.

## Why This Exists

This library is especially aimed at extension and embedding scenarios where you want:

- Python-like scalar types in C++
- heterogeneous containers
- iterator-friendly traversal
- predictable exceptions and builtin behavior
- a foundation for higher-level libraries like `json`

In other words, the goal is not “reimplement all of Python.” The goal is to make useful C++ libraries feel Pythonic enough that moving data and behavior between C++ and Python becomes simpler.

## Current Scope

`pycpp` currently includes:

- Core object protocol via `object<Derived>`
- Python-style exception hierarchy
- `None`, `str`, `Bool`, `Int`, `Float`
- Heterogeneous `Tuple`, `List`, `Dict`
- `Set` and `FrozenSet`
- `Bytes` and `ByteArray`
- `Range` and `Slice`
- Type-erased `AnyObject` and `AnyIterator`
- Builtin-style helpers like `repr`, `len`, `hash`, `iter`, `next`, `sorted`, `reversed`, `enumerate`, `zip`
- An `itertools` module under `modules/itertools`

Some Python features are intentionally incomplete or still represented as `Unsupported`. This is expected: the project is being built around the pieces that are most useful for real library work.

## Example

```cpp
#include <pycpp.h>

using namespace pycpp;

int main() {
    Dict payload{
        {"name", "example"},
        {"count", 3},
        {"values", List{1, 2, 3}},
        {"enabled", true},
    };

    auto keys = payload.keys();
    auto it = iter(keys);

    while (true) {
        try {
            AnyObject key = next(it);
        } catch (const StopIteration&) {
            break;
        }
    }
}
```

## Building

Requirements:

- CMake 3.20+
- A C++17 compiler
- ICU (`uc`)

Build:

```bash
cmake -S . -B build
cmake --build build
```

Run tests:

```bash
cd build
ctest --output-on-failure
```

## Project Layout

- [include/pycpp.h](/Users/rick/git/cochleate/pycpp/include/pycpp.h): main public umbrella header
- [include/pycpp/builtins](/Users/rick/git/cochleate/pycpp/include/pycpp/builtins): builtin-style types and helpers
- [include/pycpp/collections/abc](/Users/rick/git/cochleate/pycpp/include/pycpp/collections/abc): sequence mixins
- [modules](/Users/rick/git/cochleate/pycpp/modules): separately built extension-style modules
- [tests](/Users/rick/git/cochleate/pycpp/tests): test suites
- [scripts](/Users/rick/git/cochleate/pycpp/scripts): project utilities

## Near-Term Direction

The next major target is a `json` module.

That work is meant to build directly on the current `AnyObject` / `Dict` / `List` / `str` / numeric foundation so that parsed JSON can naturally become polymorphic C++ data and serialized output can be produced from the same object graph.

## Status

This is an actively evolving library, not a complete Python runtime.

What matters most right now is:

- solid semantics for the core builtins and containers
- a stable substrate for practical modules
- making the Python-extension use case smooth
