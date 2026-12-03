#pragma once

#include <memory>
#include <utility>

namespace pyish::detail {

// Optional-like value stored on the heap: one pointer wide instead of sizeof(T) + flag.
// Copies are deep. Use for rarely-present payloads (e.g. big-integer digits) so the
// common case keeps the owning object small.
template<typename T>
class deep_box {
public:
    deep_box() noexcept = default;
    deep_box(T value) : ptr_(std::make_unique<T>(std::move(value))) {}

    deep_box(const deep_box& other)
        : ptr_(other.ptr_ ? std::make_unique<T>(*other.ptr_) : nullptr) {}
    deep_box(deep_box&&) noexcept = default;

    deep_box& operator=(const deep_box& other) {
        if (this != &other) {
            ptr_ = other.ptr_ ? std::make_unique<T>(*other.ptr_) : nullptr;
        }
        return *this;
    }
    deep_box& operator=(deep_box&&) noexcept = default;

    deep_box& operator=(T value) {
        if (ptr_) {
            *ptr_ = std::move(value);
        } else {
            ptr_ = std::make_unique<T>(std::move(value));
        }
        return *this;
    }

    [[nodiscard]] bool has_value() const noexcept { return static_cast<bool>(ptr_); }
    explicit operator bool() const noexcept { return has_value(); }
    void reset() noexcept { ptr_.reset(); }

    T& operator*() noexcept { return *ptr_; }
    const T& operator*() const noexcept { return *ptr_; }
    T* operator->() noexcept { return ptr_.get(); }
    const T* operator->() const noexcept { return ptr_.get(); }

private:
    std::unique_ptr<T> ptr_;
};

// Lazily-computed derived data held on the heap. Copying yields an empty cache
// (it is recomputed on demand), so copying the owner never duplicates the cache.
template<typename T>
class cache_box {
public:
    cache_box() noexcept = default;
    cache_box(const cache_box&) noexcept {}
    cache_box(cache_box&&) noexcept = default;
    cache_box& operator=(const cache_box&) noexcept {
        ptr_.reset();
        return *this;
    }
    cache_box& operator=(cache_box&&) noexcept = default;

    [[nodiscard]] bool has_value() const noexcept { return static_cast<bool>(ptr_); }
    void reset() noexcept { ptr_.reset(); }

    T& emplace() {
        ptr_ = std::make_unique<T>();
        return *ptr_;
    }

    const T& operator*() const noexcept { return *ptr_; }

private:
    std::unique_ptr<T> ptr_;
};

} // namespace pyish::detail
