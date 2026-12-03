#pragma once

#include "pyish/builtins/any_iterator.h"
#include "pyish/builtins/any_object.h"
#include "pyish/builtins/builtins.h"
#include "pyish/builtins/int.h"
#include "pyish/builtins/tuple.h"
#include "pyish/exceptions.h"
#include "pyish/iterator.h"
#include "pyish/object.h"
#include "pyish/str.h"
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace pyish::itertools {

namespace detail {

AnyObject add_objects(const AnyObject& lhs, const AnyObject& rhs);

class CountIterator : public iterator<CountIterator> {
public:
    CountIterator(Int start, Int step);

    AnyObject __next__();
    str __repr__() const;
    str __str__() const;
    bool __bool__() const;

private:
    Int current_;
    Int step_;
};

class RepeatIterator : public iterator<RepeatIterator> {
public:
    RepeatIterator(AnyObject value, std::optional<std::size_t> remaining = std::nullopt);

    AnyObject __next__();
    str __repr__() const;
    str __str__() const;
    bool __bool__() const;

private:
    AnyObject value_;
    std::optional<std::size_t> remaining_;
};

class ChainIterator : public iterator<ChainIterator> {
public:
    explicit ChainIterator(std::vector<AnyIterator> iterators);

    AnyObject __next__();
    str __repr__() const;
    str __str__() const;
    bool __bool__() const;

private:
    std::vector<AnyIterator> iterators_;
    std::size_t current_ = 0;
};

class ISliceIterator : public iterator<ISliceIterator> {
public:
    ISliceIterator(AnyIterator source, std::size_t start, std::optional<std::size_t> stop, std::size_t step);

    AnyObject __next__();
    str __repr__() const;
    str __str__() const;
    bool __bool__() const;

private:
    AnyIterator source_;
    std::size_t current_index_ = 0;
    std::size_t next_index_ = 0;
    std::optional<std::size_t> stop_;
    std::size_t step_ = 1;
};

class EnumerateIterator : public iterator<EnumerateIterator> {
public:
    EnumerateIterator(AnyIterator source, Int start);

    AnyObject __next__();
    str __repr__() const;
    str __str__() const;
    bool __bool__() const;

private:
    AnyIterator source_;
    Int index_;
};

class CycleIterator : public iterator<CycleIterator> {
public:
    explicit CycleIterator(AnyIterator source);

    AnyObject __next__();
    str __repr__() const;
    str __str__() const;
    bool __bool__() const;

private:
    AnyIterator source_;
    std::vector<AnyObject> cache_;
    std::size_t index_ = 0;
    bool source_exhausted_ = false;
};

class AccumulateIterator : public iterator<AccumulateIterator> {
public:
    explicit AccumulateIterator(AnyIterator source);

    AnyObject __next__();
    str __repr__() const;
    str __str__() const;
    bool __bool__() const;

private:
    AnyIterator source_;
    bool started_ = false;
    AnyObject current_;
};

class CompressIterator : public iterator<CompressIterator> {
public:
    CompressIterator(AnyIterator data, AnyIterator selectors);

    AnyObject __next__();
    str __repr__() const;
    str __str__() const;
    bool __bool__() const;

private:
    AnyIterator data_;
    AnyIterator selectors_;
};

class ZipLongestIterator : public iterator<ZipLongestIterator> {
public:
    ZipLongestIterator(std::vector<AnyIterator> iterators, AnyObject fillvalue);

    AnyObject __next__();
    str __repr__() const;
    str __str__() const;
    bool __bool__() const;

private:
    std::vector<AnyIterator> iterators_;
    std::vector<bool> exhausted_;
    AnyObject fillvalue_;
};

template<typename T>
AnyObject to_any_object(T&& value) {
    return AnyObject(std::forward<T>(value));
}

template<typename... Iterables>
std::vector<AnyIterator> to_iterators(Iterables&&... iterables) {
    return {iter(std::forward<Iterables>(iterables))...};
}

} // namespace detail

AnyIterator count(Int start = Int(0), Int step = Int(1));

template<typename T>
AnyIterator count(T start, T step) {
    return count(Int(static_cast<long long>(start)), Int(static_cast<long long>(step)));
}

template<typename T>
AnyIterator repeat(T&& value) {
    return AnyIterator(detail::RepeatIterator(detail::to_any_object(std::forward<T>(value))));
}

template<typename T>
AnyIterator repeat(T&& value, std::size_t times) {
    return AnyIterator(detail::RepeatIterator(detail::to_any_object(std::forward<T>(value)), times));
}

template<typename... Iterables>
AnyIterator chain(Iterables&&... iterables) {
    return AnyIterator(detail::ChainIterator(detail::to_iterators(std::forward<Iterables>(iterables)...)));
}

template<typename Iterable>
AnyIterator islice(const Iterable& iterable, std::size_t stop) {
    return AnyIterator(detail::ISliceIterator(iter(iterable), 0, stop, 1));
}

template<typename Iterable>
AnyIterator islice(const Iterable& iterable, std::size_t start, std::size_t stop, std::size_t step = 1) {
    return AnyIterator(detail::ISliceIterator(iter(iterable), start, stop, step));
}

template<typename Iterable>
AnyIterator enumerate(const Iterable& iterable, Int start = Int(0)) {
    return AnyIterator(detail::EnumerateIterator(iter(iterable), std::move(start)));
}

template<typename Iterable>
AnyIterator cycle(const Iterable& iterable) {
    return AnyIterator(detail::CycleIterator(iter(iterable)));
}

template<typename Iterable>
AnyIterator accumulate(const Iterable& iterable) {
    return AnyIterator(detail::AccumulateIterator(iter(iterable)));
}

template<typename DataIterable, typename SelectorIterable>
AnyIterator compress(const DataIterable& data, const SelectorIterable& selectors) {
    return AnyIterator(detail::CompressIterator(iter(data), iter(selectors)));
}

template<typename... Iterables>
AnyIterator zip_longest_with(AnyObject fillvalue, Iterables&&... iterables);

template<typename... Iterables>
AnyIterator zip_longest(Iterables&&... iterables) {
    return zip_longest_with(AnyObject(None), std::forward<Iterables>(iterables)...);
}

template<typename... Iterables>
AnyIterator zip_longest_with(AnyObject fillvalue, Iterables&&... iterables) {
    return AnyIterator(detail::ZipLongestIterator(
        detail::to_iterators(std::forward<Iterables>(iterables)...),
        std::move(fillvalue)));
}

} // namespace pyish::itertools
