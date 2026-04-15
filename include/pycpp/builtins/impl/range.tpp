#include "pycpp/builtins/range.h"
#include "pycpp/builtins/any_iterator.h"
#include "pycpp/builtins/sequence_iterator.h"
#include "pycpp/exceptions.h"

namespace pycpp {

inline Range::Range(long long stop)
    : start_(0), stop_(stop), step_(1) {
    compute_length_();
}

inline Range::Range(long long start, long long stop, long long step)
    : start_(start), stop_(stop), step_(step) {
    if (step_ == 0) {
        throw ValueError("range() arg 3 must not be zero");
    }
    compute_length_();
}

inline Range::Range(const Int& stop)
    : Range(stop.to_int64()) {}

inline Range::Range(const Int& start, const Int& stop, const Int& step)
    : Range(start.to_int64(), stop.to_int64(), step.to_int64()) {}

inline void Range::compute_length_() {
    if ((step_ > 0 && start_ >= stop_) || (step_ < 0 && start_ <= stop_)) {
        length_ = 0;
        return;
    }

    const long long distance = step_ > 0 ? (stop_ - start_) : (start_ - stop_);
    const long long step_mag = step_ > 0 ? step_ : -step_;
    length_ = static_cast<size_type>((distance - 1) / step_mag + 1);
}

inline Int Range::value_at_(size_type index) const {
    return Int(start_ + static_cast<long long>(index) * step_);
}

inline const Int& Range::at(size_type index) const {
    if (index >= length_) {
        throw IndexError("range object index out of range");
    }
    cache_ = value_at_(index);
    return cache_;
}

inline bool Range::contains_value(long long value) const noexcept {
    if (length_ == 0) {
        return false;
    }
    if (step_ > 0) {
        if (value < start_ || value >= stop_) {
            return false;
        }
    } else {
        if (value > start_ || value <= stop_) {
            return false;
        }
    }
    const long long diff = value - start_;
    const long long step_mag = step_ > 0 ? step_ : -step_;
    const long long diff_mag = diff >= 0 ? diff : -diff;
    return diff_mag % step_mag == 0;
}

inline bool Range::__contains__(const Int& value) const noexcept {
    return contains_value(value.to_int64());
}

inline str Range::__repr__() const {
    if (step_ == 1) {
        return str("range(") + str(std::to_string(start_)) + str(", ") + str(std::to_string(stop_)) + str(")");
    }
    return str("range(") + str(std::to_string(start_)) + str(", ") +
        str(std::to_string(stop_)) + str(", ") + str(std::to_string(step_)) + str(")");
}

inline str Range::__str__() const {
    return __repr__();
}

inline bool Range::__bool__() const {
    return length_ != 0;
}

inline std::size_t Range::__hash__() const {
    if (length_ == 0) {
        return 0;
    }
    if (length_ == 1) {
        std::size_t seed = std::hash<long long>{}(1);
        seed ^= std::hash<long long>{}(start_) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        return seed;
    }
    std::size_t seed = std::hash<long long>{}(static_cast<long long>(length_));
    seed ^= std::hash<long long>{}(start_) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    seed ^= std::hash<long long>{}(step_) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    return seed;
}

inline bool Range::__eq__(const Range& other) const {
    if (length_ != other.length_) {
        return false;
    }
    if (length_ == 0) {
        return true;
    }
    if (start_ != other.start_) {
        return false;
    }
    if (length_ == 1) {
        return true;
    }
    return step_ == other.step_;
}

inline bool Range::__lt__(const Range&) const {
    throw TypeError("'<' not supported between instances of 'range' and 'range'");
}

inline AnyIterator Range::__iter__() const {
    return AnyIterator(SequenceIterator<Range>(
        *this,
        [](const Range& value) -> std::size_t { return value.size(); },
        [](const Range& value, std::size_t index) -> AnyObject { return AnyObject(value.value_at_(index)); },
        "range"));
}

} // namespace pycpp
