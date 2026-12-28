// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The C++ libraries of this installation and `--stdlib=` (decision 0083 items 1 and 2).  The table is the one
// scripts/bootstrap.sh made, compiled in (0011 item 3: never read from the environment).  No EDG headers.
#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace cerastes::cxx {

// One value of `--stdlib=`.  Two values may name the same installation (`libstdc++` and `libstdc++-16`).
struct Library
{
    std::string value; // "libc++", "libstdc++", "libstdc++-15"
    std::string name;  // "libc++" or "libstdc++"
    int major {0};
    std::vector<std::string> directories;  // the library's own: the head of `sys_includes`
    std::vector<std::string> sys_includes; // the whole C++ search list, in the order it is searched
};

// The rows of the table, the default first (never empty).
const std::vector<Library>& libraries();

// What the `--stdlib=` options of a command line choose.  `library` is never null when `refusal` is empty.
struct Choice
{
    const Library* library {nullptr};
    std::string refusal;
};

// `given` holds the value of every `--stdlib=` in the order they stand; `c_mode` says that the program is C.  With none
// given the first row of `table` is chosen.  Refused: the option twice, the option for a C program, and a value
// with no row in `table` (the message lists what is installed).
Choice choose_library(const std::vector<std::string>& given, bool c_mode, const std::vector<Library>& table);

// The system include directories of a run: the C list for a C program, the chosen library's whole list for C++.
std::vector<std::string> system_includes_of(bool c_mode, const Library& library,
                                            const std::vector<std::string>& c_includes);

// The line of `cerastes --version` that names the default and the rows.
std::string versions_line(const std::vector<Library>& table);

} // namespace cerastes::cxx
