#pragma once

#ifndef PYISH_MODULE_JSON_H
#define PYISH_MODULE_JSON_H

#include <pyish.h>
#include <string>

namespace pyish::json {

class JSONError : public ValueError {
public:
    using ValueError::ValueError;
};

class JSONDecodeError : public JSONError {
public:
    using JSONError::JSONError;
};

std::string module_name();

AnyObject loads(const str& text);
AnyObject loads(const std::string& text);
AnyObject loads(const char* text);

str dumps(const AnyObject& value);

} // namespace pyish::json

#endif // PYISH_MODULE_JSON_H
