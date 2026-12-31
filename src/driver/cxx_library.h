// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The C++ libraries of this installation, `--stdlib=` and `--compiler=` (decision 0083 items 1 to 3).  The table is the
// one scripts/bootstrap.sh made, compiled in (0011 item 3: never read from the environment).  No EDG headers.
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

// A switch of a library that changes what its headers declare: `value` is what the library gives the name by default,
// nullptr for a name that is undefined by default.  An answer of `--compiler=` with another is refused (decision 0083
// item 3, 2163).  The list is item 6's.
struct LibrarySwitch
{
    const char* library; // "libstdc++" or "libc++"
    const char* name;
    const char* value;
};
const std::vector<LibrarySwitch>& library_switches();

// The words after the program's name with which `--compiler=` asks (decision 0083 item 3); `named` is the library that
// `--stdlib=` names, "" without that option.
std::vector<std::string> compiler_arguments(const std::string& named);

// What one run of the compiler gave (compiler_query.h).
struct CompilerAnswer
{
    bool started {false};
    std::string error; // why it could not be run
    bool timed_out {false};
    bool too_long {false}; // it printed more than is kept
    int signal {0};        // the signal that ended it, 0 for none
    int exit_code {0};
    std::string out; // standard output: the macros
    std::string err; // standard error: the search list
};

// The refusal of `--compiler=` that needs no run, or nothing: an empty program, the option twice, a C program, a
// version in the `--stdlib=` beside it.  `compilers` holds the value of every `--compiler=`, `stdlib` of every
// `--stdlib=` (which choose_library has accepted).
std::optional<std::string> compiler_option_refusal(const std::vector<std::string>& compilers, bool c_mode,
                                                   const std::vector<std::string>& stdlib);

// The row of `table` whose library `program` answered that it reads, or the refusal (decision 0083 item 3, 2132).
// `named` as in compiler_arguments; `c_includes` is the C search list of this cerastes.  Reads the file system only to
// resolve the directories of the answer and to look for <stdarg.h> and <cstddef> in them.  `macos`: cerastes runs on
// macOS, whose compiler lists framework directories by itself.
Choice choose_by_compiler(const std::string& program, const CompilerAnswer& answer, const std::string& named,
                          const std::vector<Library>& table, const std::vector<std::string>& c_includes, bool macos);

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
