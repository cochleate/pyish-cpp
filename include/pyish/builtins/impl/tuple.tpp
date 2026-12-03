#include "pyish/builtins/tuple.h"
#include <sstream>

namespace pyish {

inline std::string Tuple::to_string() const {
    std::ostringstream oss;
    oss << "(";
    for (size_type i = 0; i < items_.size(); ++i) {
        if (i != 0) {
            oss << ", ";
        }
        oss << items_[i].repr().utf8();
    }
    if (items_.size() == 1) {
        oss << ",";
    }
    oss << ")";
    return oss.str();
}

inline Tuple Tuple::operator+(const Tuple& other) const {
    std::vector<AnyObject> result;
    result.reserve(items_.size() + other.items_.size());
    result.insert(result.end(), items_.begin(), items_.end());
    result.insert(result.end(), other.items_.begin(), other.items_.end());
    return Tuple(std::move(result));
}

inline bool Tuple::operator==(const Tuple& other) const {
    if (items_.size() != other.items_.size()) {
        return false;
    }
    for (size_type i = 0; i < items_.size(); ++i) {
        if (!(items_[i] == other.items_[i])) {
            return false;
        }
    }
    return true;
}

inline bool Tuple::operator<(const Tuple& other) const {
    const size_type common = items_.size() < other.items_.size() ? items_.size() : other.items_.size();
    for (size_type i = 0; i < common; ++i) {
        if (items_[i] == other.items_[i]) {
            continue;
        }
        return items_[i] < other.items_[i];
    }
    return items_.size() < other.items_.size();
}

inline bool Tuple::__bool__() const {
    return !items_.empty();
}

inline std::size_t Tuple::__hash__() const {
    std::size_t seed = 0x345678u;
    for (const auto& item : items_) {
        seed ^= item.hash() + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    }
    return seed;
}

inline str Tuple::__repr__() const {
    return str(to_string());
}

inline str Tuple::__str__() const {
    return str(to_string());
}

} // namespace pyish
