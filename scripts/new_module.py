#!/usr/bin/env python3

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path


def validate_module_name(name: str) -> str:
    if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", name):
        raise ValueError(
            "module name must be a valid identifier-like name: [A-Za-z_][A-Za-z0-9_]*"
        )
    return name


def repo_root_from_script() -> Path:
    return Path(__file__).resolve().parents[1]


def write_file(path: Path, content: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content, encoding="utf-8")


def module_root_cmake(name: str) -> str:
    return f"""add_library({name} SHARED
    src/{name}.cpp
)

target_link_libraries({name} PUBLIC pycpp)

target_include_directories({name}
    PUBLIC
        ${{CMAKE_CURRENT_SOURCE_DIR}}/include
)

set_target_properties({name} PROPERTIES
    OUTPUT_NAME "pycpp-{name}"
)

install(TARGETS {name}
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES include/{name}.h
    DESTINATION include/pycpp
)

add_subdirectory(tests)
add_subdirectory(benchmarks)
"""


def module_header(name: str) -> str:
    guard = f"PYCPP_MODULE_{name.upper()}_H"
    return f"""#pragma once

#ifndef {guard}
#define {guard}

#include <string>

namespace pycpp::{name} {{

std::string module_name();

}} // namespace pycpp::{name}

#endif // {guard}
"""


def module_source(name: str) -> str:
    return f"""#include "{name}.h"

namespace pycpp::{name} {{

std::string module_name() {{
    return "{name}";
}}

}} // namespace pycpp::{name}
"""


def module_test_cmake(name: str) -> str:
    return f"""add_executable({name}_tests
    {name}.t.cpp
)

target_link_libraries({name}_tests PRIVATE
    {name}
    GTest::gtest_main
)

add_test(NAME {name}_tests COMMAND $<TARGET_FILE:{name}_tests>)
"""


def module_test(name: str) -> str:
    return f"""#include <gtest/gtest.h>

#include "{name}.h"

TEST({name.capitalize()}ModuleTest, ReturnsModuleName) {{
    EXPECT_EQ(pycpp::{name}::module_name(), "{name}");
}}
"""


def module_benchmark_cmake(name: str) -> str:
    return f"""add_executable({name}_benchmarks
    {name}.b.cpp
)

target_link_libraries({name}_benchmarks PRIVATE
    {name}
)
"""


def module_benchmark(name: str) -> str:
    return f"""#include <iostream>

#include "{name}.h"

int main() {{
    std::cout << pycpp::{name}::module_name() << '\\n';
    return 0;
}}
"""


def update_modules_cmakelists(cmake_path: Path, name: str) -> None:
    line = f"add_subdirectory({name})"
    existing = cmake_path.read_text(encoding="utf-8") if cmake_path.exists() else ""
    lines = [entry.rstrip() for entry in existing.splitlines()]

    if line in lines:
        return

    if existing and not existing.endswith("\n"):
        existing += "\n"
    existing += f"{line}\n"
    cmake_path.write_text(existing, encoding="utf-8")


def create_module(repo_root: Path, name: str) -> int:
    modules_dir = repo_root / "modules"
    module_dir = modules_dir / name

    if module_dir.exists():
        has_contents = any(module_dir.iterdir())
        if has_contents:
            return 0
    else:
        module_dir.mkdir(parents=True, exist_ok=True)

    write_file(module_dir / "CMakeLists.txt", module_root_cmake(name))
    write_file(module_dir / "include" / f"{name}.h", module_header(name))
    write_file(module_dir / "src" / f"{name}.cpp", module_source(name))
    write_file(module_dir / "tests" / "CMakeLists.txt", module_test_cmake(name))
    write_file(module_dir / "tests" / f"{name}.t.cpp", module_test(name))
    write_file(module_dir / "benchmarks" / "CMakeLists.txt", module_benchmark_cmake(name))
    write_file(module_dir / "benchmarks" / f"{name}.b.cpp", module_benchmark(name))

    update_modules_cmakelists(modules_dir / "CMakeLists.txt", name)
    return 0


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(
        description="Create a new pycpp module skeleton under modules/."
    )
    parser.add_argument("module", help="module name to scaffold")
    args = parser.parse_args(argv)

    try:
        module_name = validate_module_name(args.module)
    except ValueError as exc:
        print(str(exc), file=sys.stderr)
        return 2

    return create_module(repo_root_from_script(), module_name)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
