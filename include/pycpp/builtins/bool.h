#pragma once

#include "pycpp/object.h"
#include "pycpp/str.h"
#include <string>

namespace pycpp {

class Bool : public object<Bool> {
public:
    Bool() = default;
    Bool(bool v) : value_(v) {}
    Bool(int v) : value_(v != 0) {}
    explicit Bool(const char* s) : Bool(std::string(s)) {}
    explicit Bool(const std::string& s);

    bool value() const noexcept { return value_; }

    std::string to_string() const;
    explicit operator std::string() const { return to_string(); }
    explicit operator bool() const noexcept { return value_; }

    Bool operator!() const { return Bool(!value_); }
    Bool operator&(const Bool& other) const { return Bool(value_ && other.value_); }
    Bool operator|(const Bool& other) const { return Bool(value_ || other.value_); }
    Bool operator^(const Bool& other) const { return Bool(value_ != other.value_); }

    bool operator==(const Bool& other) const;
    bool operator!=(const Bool& other) const { return !(*this == other); }
    bool operator<(const Bool& other) const;
    bool operator>(const Bool& other) const { return other < *this; }
    bool operator<=(const Bool& other) const { return !(*this > other); }
    bool operator>=(const Bool& other) const { return !(*this < other); }

    bool __bool__() const;
    std::size_t __hash__() const;
    Bool __invert__() const { return !(*this); }

    str __repr__() const;
    str __str__() const;

private:
    bool value_ = false;

    void parse_(const std::string& s);
};

inline Bool operator&(bool left, const Bool& right) { return Bool(left) & right; }
inline Bool operator|(bool left, const Bool& right) { return Bool(left) | right; }
inline Bool operator^(bool left, const Bool& right) { return Bool(left) ^ right; }

} // namespace pycpp

#include <pycpp/builtins/impl/bool.tpp>
