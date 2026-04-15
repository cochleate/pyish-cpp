#include "pycpp/builtins/slice.h"
#include "pycpp/exceptions.h"

namespace pycpp {

inline Slice::Slice(std::optional<long long> stop)
    : Slice(std::nullopt, stop, std::nullopt) {}

inline Slice::Slice(std::optional<long long> start, std::optional<long long> stop,
    std::optional<long long> step)
    : start_(start), stop_(stop), step_(step) {
    if (step_ && *step_ == 0) {
        throw ValueError("slice step cannot be zero");
    }
}

inline std::tuple<long long, long long, long long> Slice::indices(long long length) const {
    if (length < 0) {
        throw ValueError("length should not be negative");
    }

    const long long step = step_.value_or(1);
    long long start = 0;
    long long stop = 0;

    if (step > 0) {
        start = start_.value_or(0);
        stop = stop_.value_or(length);

        if (start < 0) start += length;
        if (stop < 0) stop += length;

        if (start < 0) start = 0;
        if (start > length) start = length;
        if (stop < 0) stop = 0;
        if (stop > length) stop = length;
    } else {
        start = start_.value_or(length - 1);
        stop = stop_.value_or(-1);

        if (start < 0) start += length;
        if (stop_ && stop < 0) stop += length;

        if (start < -1) start = -1;
        if (start >= length) start = length - 1;
        if (stop < -1) stop = -1;
        if (stop >= length) stop = length - 1;
    }

    return {start, stop, step};
}

inline str Slice::part_repr_(const std::optional<long long>& value) {
    return value ? str(std::to_string(*value)) : str("None");
}

inline str Slice::__repr__() const {
    return str("slice(") + part_repr_(start_) + str(", ") + part_repr_(stop_) +
        str(", ") + part_repr_(step_) + str(")");
}

inline str Slice::__str__() const {
    return __repr__();
}

inline bool Slice::__bool__() const {
    return true;
}

inline std::size_t Slice::__hash__() const {
    throw TypeError("unhashable type: 'slice'");
}

inline bool Slice::__eq__(const Slice& other) const {
    return start_ == other.start_ && stop_ == other.stop_ && step_ == other.step_;
}

inline bool Slice::__lt__(const Slice&) const {
    throw TypeError("'<' not supported between instances of 'slice' and 'slice'");
}

} // namespace pycpp
