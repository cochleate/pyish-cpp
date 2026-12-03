#pragma once

#ifndef PYCPP_MODULE_JSON_H
#define PYCPP_MODULE_JSON_H

#include <pycpp.h>
#include <string>

namespace pycpp::json {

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

} // namespace pycpp::json

#endif // PYCPP_MODULE_JSON_H
