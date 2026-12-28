// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The C++ libraries of this installation and `--stdlib=` (decision 0083 items 1 and 2).  The table is the one
// scripts/bootstrap.sh made, compiled in (0011 item 3: never read from the environment).  No EDG headers.
#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "verify_config.h"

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

// Why the library of a row cannot be read on this machine as it is now (record 0083 item 5), or nothing: every one of its
// directories is a directory and the first holds `cstddef`.  The front end passes a missing directory by.
std::optional<std::string> library_missing(const Library& library);

// The line of `cerastes --version` that names the default and the rows; with `mark_missing` a row that library_missing
// refuses is marked as not installed any more.
std::string versions_line(const std::vector<Library>& table, bool mark_missing = true);

// The libraries of a run as the back end reads them (record 0083 item 5): none for a C program, else the chosen
// one first and then every other row whose directories no row before it has (`libstdc++` and `libstdc++-16` may
// name one installation).  The directories are canonical.
std::vector<CxxLibraryRow> back_end_rows(const Library& chosen, bool c_mode, const std::vector<Library>& table);

// What the success line names after "; built with " (record 0083 item 5): the label of the chosen row where
// `read`, else nothing.
std::string built_with(const std::vector<CxxLibraryRow>& rows, bool read);

// Why `-I<dir>` is refused (record 0083 item 5), or nothing: `dir` is, or lies under, a library directory of a
// row of `table`.  Compared by device and inode on the canonical path, up to its root.
std::optional<std::string> library_directory_refusal(const std::string& dir, const std::vector<Library>& table);

} // namespace cerastes::cxx
