#include "pycpp/builtins/any_object.h"

namespace pycpp {

inline AnyObject::AnyObject()
    : self_(std::make_unique<model<NoneType>>(None)) {}

inline AnyObject::AnyObject(const AnyObject& other)
    : self_(other.self_ ? other.self_->clone() : nullptr) {}

inline AnyObject& AnyObject::operator=(const AnyObject& other) {
    if (this != &other) {
        self_ = other.self_ ? other.self_->clone() : nullptr;
    }
    return *this;
}

inline AnyObject::AnyObject(const NoneType& value)
    : self_(std::make_unique<model<NoneType>>(value)) {}

inline AnyObject::AnyObject(const Bool& value)
    : self_(std::make_unique<model<Bool>>(value)) {}

inline AnyObject::AnyObject(const Int& value)
    : self_(std::make_unique<model<Int>>(value)) {}

inline AnyObject::AnyObject(const Float& value)
    : self_(std::make_unique<model<Float>>(value)) {}

inline AnyObject::AnyObject(const str& value)
    : self_(std::make_unique<model<str>>(value)) {}

inline AnyObject::AnyObject(bool value)
    : AnyObject(Bool(value)) {}

inline AnyObject::AnyObject(const char* value)
    : AnyObject(str(value)) {}

inline AnyObject::AnyObject(const std::string& value)
    : AnyObject(str(value)) {}

inline AnyObject::AnyObject(std::string_view value)
    : AnyObject(str(value)) {}

template<typename T>
inline bool AnyObject::is() const {
    return dynamic_cast<const model<T>*>(self_.get()) != nullptr;
}

template<typename T>
inline const T& AnyObject::as() const {
    auto ptr = dynamic_cast<const model<T>*>(self_.get());
    if (!ptr) {
        throw TypeError("AnyObject: requested type does not match stored value");
    }
    return ptr->value;
}

inline str AnyObject::__repr__() const {
    return self_->repr();
}

inline str AnyObject::__str__() const {
    return self_->str_();
}

inline bool AnyObject::__bool__() const {
    return self_->truthy();
}

inline std::size_t AnyObject::__hash__() const {
    return self_->hash();
}

inline bool AnyObject::__eq__(const AnyObject& other) const {
    return self_->equals(*other.self_);
}

inline bool AnyObject::__lt__(const AnyObject& other) const {
    return self_->less(*other.self_);
}

inline std::type_index AnyObject::type_index() const {
    return self_->type();
}

inline std::string AnyObject::type_name() const {
    return self_->type_name();
}

inline bool AnyObject::callable() const {
    return self_->callable();
}

} // namespace pycpp
