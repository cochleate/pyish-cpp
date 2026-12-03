#pragma once

#include "pyish/builtins/bool.h"
#include "pyish/builtins/float.h"
#include "pyish/builtins/int.h"
#include "pyish/builtins/any_object.h"
#include "pyish/collections/abc/immutable_sequence.h"
#include "pyish/none.h"
#include "pyish/object.h"
#include "pyish/str.h"
#include <initializer_list>
#include <string>
#include <vector>

namespace pyish {

class AnyIterator;

class Tuple : public object<Tuple>, public immutable_sequence<Tuple, AnyObject> {
public:
    using value_type = AnyObject;
    using size_type = std::size_t;

    Tuple() = default;
    Tuple(std::initializer_list<AnyObject> items) : items_(items) {}
    explicit Tuple(std::vector<AnyObject> items) : items_(std::move(items)) {}

    size_type size() const noexcept { return items_.size(); }
    const AnyObject& at(size_type index) const { return items_.at(index); }

    std::string to_string() const;
    explicit operator std::string() const { return to_string(); }

    Tuple operator+(const Tuple& other) const;

    bool operator==(const Tuple& other) const;
    bool operator!=(const Tuple& other) const { return !(*this == other); }
    bool operator<(const Tuple& other) const;
    bool operator>(const Tuple& other) const { return other < *this; }
    bool operator<=(const Tuple& other) const { return !(*this > other); }
    bool operator>=(const Tuple& other) const { return !(*this < other); }

    bool __bool__() const;
    std::size_t __hash__() const;

    str __repr__() const;
    str __str__() const;
    AnyIterator __iter__() const;

private:
    std::vector<AnyObject> items_;
};

} // namespace pyish

#include <pyish/builtins/impl/tuple.tpp>
