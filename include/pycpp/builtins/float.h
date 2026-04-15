#pragma once

#include "pycpp/object.h"
#include "pycpp/str.h"
#include <optional>
#include <string>

namespace pycpp {

class Float : public object<Float> {
public:
    Float() = default;
    Float(float v) : value_(static_cast<double>(v)) {}
    Float(double v) : value_(v) {}
    Float(int v) : value_(static_cast<double>(v)) {}
    explicit Float(const std::string& s);

    double value() const noexcept { return value_; }

    std::string to_string() const;
    explicit operator std::string() const { return to_string(); }

    Float operator+(const Float& other) const;
    Float operator-(const Float& other) const;
    Float operator*(const Float& other) const;
    Float operator/(const Float& other) const;
    Float operator-() const;

    bool operator==(const Float& other) const;
    bool operator!=(const Float& other) const { return !(*this == other); }
    bool operator<(const Float& other) const;
    bool operator>(const Float& other) const { return other < *this; }
    bool operator<=(const Float& other) const { return !(*this > other); }
    bool operator>=(const Float& other) const { return !(*this < other); }

    bool __bool__() const;
    std::size_t __hash__() const;
    Float __abs__() const;
    Float __neg__() const { return -(*this); }
    Float __pos__() const { return *this; }
    std::optional<Float> __truediv__(const Float& other) const;

    str __repr__() const;
    str __str__() const;

private:
    double value_ = 0.0;

    void parse_(const std::string& s);
};

inline Float operator+(double left, const Float& right) { return Float(left) + right; }
inline Float operator-(double left, const Float& right) { return Float(left) - right; }
inline Float operator*(double left, const Float& right) { return Float(left) * right; }
inline Float operator/(double left, const Float& right) { return Float(left) / right; }

} // namespace pycpp

#include <pycpp/builtins/impl/float.tpp>
