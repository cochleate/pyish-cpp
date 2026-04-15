#include "pycpp/builtins/float.h"
#include <cmath>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace pycpp {

namespace {

inline std::string trim_float_literal(std::string s) {
    const auto start = s.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) {
        throw std::invalid_argument("empty float literal");
    }
    const auto end = s.find_last_not_of(" \t\n\r");
    return s.substr(start, end - start + 1);
}

inline std::string format_float_value(double value) {
    if (std::isnan(value)) {
        return "nan";
    }
    if (std::isinf(value)) {
        return std::signbit(value) ? "-inf" : "inf";
    }

    std::ostringstream oss;
    oss << std::setprecision(std::numeric_limits<double>::max_digits10) << value;
    std::string result = oss.str();

    if (result.find_first_of(".eE") == std::string::npos) {
        result += ".0";
    }

    return result;
}

} // namespace

inline Float::Float(const std::string& s) {
    parse_(s);
}

inline void Float::parse_(const std::string& s) {
    std::string trimmed = trim_float_literal(s);
    size_t consumed = 0;
    value_ = std::stod(trimmed, &consumed);
    if (consumed != trimmed.size()) {
        throw std::invalid_argument("invalid float literal");
    }
}

inline std::string Float::to_string() const {
    return format_float_value(value_);
}

inline Float Float::operator+(const Float& other) const {
    return Float(value_ + other.value_);
}

inline Float Float::operator-(const Float& other) const {
    return Float(value_ - other.value_);
}

inline Float Float::operator*(const Float& other) const {
    return Float(value_ * other.value_);
}

inline Float Float::operator/(const Float& other) const {
    auto result = __truediv__(other);
    if (!result) {
        throw std::runtime_error("division by zero");
    }
    return *result;
}

inline Float Float::operator-() const {
    return Float(-value_);
}

inline bool Float::operator==(const Float& other) const {
    if (std::isnan(value_) || std::isnan(other.value_)) {
        return false;
    }
    return value_ == other.value_;
}

inline bool Float::operator<(const Float& other) const {
    if (std::isnan(value_) || std::isnan(other.value_)) {
        return false;
    }
    return value_ < other.value_;
}

inline bool Float::__bool__() const {
    return value_ != 0.0;
}

inline std::size_t Float::__hash__() const {
    return std::hash<double>{}(value_);
}

inline Float Float::__abs__() const {
    return Float(std::fabs(value_));
}

inline std::optional<Float> Float::__truediv__(const Float& other) const {
    if (other.value_ == 0.0) {
        return std::nullopt;
    }
    return Float(value_ / other.value_);
}

inline str Float::__repr__() const {
    return str(to_string());
}

inline str Float::__str__() const {
    return str(to_string());
}

} // namespace pycpp
