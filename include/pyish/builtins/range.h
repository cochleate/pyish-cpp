#pragma once

#include "pyish/builtins/int.h"
#include "pyish/collections/abc/immutable_sequence.h"
#include "pyish/object.h"
#include "pyish/str.h"
#include <cstddef>

namespace pyish {

class AnyIterator;

class Range : public object<Range>, public immutable_sequence<Range, Int> {
public:
    using size_type = std::size_t;
    using value_type = Int;

    explicit Range(long long stop);
    Range(long long start, long long stop, long long step = 1);
    explicit Range(const Int& stop);
    Range(const Int& start, const Int& stop, const Int& step = Int(1));

    size_type size() const noexcept { return length_; }
    Int at(size_type index) const;  // computed, so returned by value

    long long start() const noexcept { return start_; }
    long long stop() const noexcept { return stop_; }
    long long step() const noexcept { return step_; }

    bool contains_value(long long value) const noexcept;
    bool __contains__(const Int& value) const noexcept;

    str __repr__() const;
    str __str__() const;
    bool __bool__() const;
    std::size_t __hash__() const;
    bool __eq__(const Range& other) const;
    bool __lt__(const Range& other) const;
    AnyIterator __iter__() const;

private:
    void compute_length_();
    Int value_at_(size_type index) const;

    long long start_ = 0;
    long long stop_ = 0;
    long long step_ = 1;
    size_type length_ = 0;
};

} // namespace pyish

#include "pyish/builtins/impl/range.tpp"
