#pragma once

#include "pycpp/object.h"
#include "pycpp/str.h"
#include <optional>
#include <tuple>

namespace pycpp {

class Slice : public object<Slice> {
public:
    Slice(std::optional<long long> stop);
    Slice(std::optional<long long> start, std::optional<long long> stop,
        std::optional<long long> step = std::nullopt);

    const std::optional<long long>& start() const noexcept { return start_; }
    const std::optional<long long>& stop() const noexcept { return stop_; }
    const std::optional<long long>& step() const noexcept { return step_; }

    std::tuple<long long, long long, long long> indices(long long length) const;

    str __repr__() const;
    str __str__() const;
    bool __bool__() const;
    std::size_t __hash__() const;
    bool __eq__(const Slice& other) const;
    bool __lt__(const Slice& other) const;

private:
    static str part_repr_(const std::optional<long long>& value);

    std::optional<long long> start_;
    std::optional<long long> stop_;
    std::optional<long long> step_;
};

} // namespace pycpp

#include "pycpp/builtins/impl/slice.tpp"
