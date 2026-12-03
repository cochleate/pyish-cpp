#pragma once

#include <string>

#include "json.h"

namespace pycpp::json::benchmark_support {

inline Dict make_record(int index) {
    List tags{
        "extensions",
        "marshal",
        str("tag-") + str(std::to_string(index % 17)),
    };

    List values;
    for (int i = 0; i < 8; ++i) {
        values.append(index * 10 + i);
    }

    Dict metrics{
        {"mean", Float(index * 0.125)},
        {"enabled", index % 2 == 0},
        {"count", index * 3},
    };

    return Dict{
        {"id", index},
        {"name", str("record-") + str(std::to_string(index))},
        {"active", index % 3 != 0},
        {"score", Float(index * 1.5)},
        {"tags", tags},
        {"values", values},
        {"metrics", metrics},
        {"note", index % 5 == 0 ? AnyObject(None) : AnyObject(str("payload"))},
    };
}

inline AnyObject make_payload() {
    List records;
    for (int i = 0; i < 2000; ++i) {
        records.append(make_record(i));
    }

    return AnyObject(Dict{
        {"type", "benchmark-payload"},
        {"version", 1},
        {"ok", true},
        {"records", records},
        {"meta", Dict{
            {"source", "pycpp-json-benchmark"},
            {"owner", "python-extension-bridge"},
            {"record_count", static_cast<int>(records.size())},
        }},
    });
}

} // namespace pycpp::json::benchmark_support
