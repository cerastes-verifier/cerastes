// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// Decision 0011 item 4, "No configuration macro read in a verified file" (M4.6 session 10, questions 667 and 672; the amendment of
// 2026-12-28, (6)): the closed list of the macros that cerastes's front end defines, or leaves undefined, differently from an ordinary
// build of the same platform, each with its group.  Exact names only: no pattern and no prefix, so that every member is evidenced and a
// name is added deliberately.  The groups A to E and H are written in config_macros.cpp; the groups I, F and O are generated from a
// measurement (config_macros_measured.inc, scripts/config_macros_table.py), as is the list of the names with another text.
// No EDG headers: the driver's self-test (`cerastes --selftest`) checks the list.
#pragma once

#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace cerastes {

enum class ConfigGroup
{
    front_end, // A: the front end's own macros, and `linux`/`unix` (defined in the strict modes)
    build_flags, // B: what the build's optimization, hardening, sanitizer, exception and floating-point flags and defaults set
    library,       // C: the C++ library's identity
    compiler,      // D: the compiler's identity and version
    probes,        // E: the capability probes the front end answers for itself
    build_headers, // H: names that the build's own headers (the compiler's, the C++ library's) define differently from the ones cerastes reads
    compiler_headers, // I: names of the compilers' own headers and predefinitions
    feature_tests,    // F: the `__cpp_*` macros that g++, clang and the front end do not define alike
    optimization      // O: names that only a build with optimization defines; refused where a condition tests them
};

// Where a listed name is refused: wherever a verified file reads it, in a condition (`#if` and its kin, and under `defined`) alone,
// anywhere but in a condition, or everywhere but as the operand of a presence test (`defined`, `#ifdef`, `#ifndef`, `#elifdef`,
// `#elifndef`): every measured reading defines it, so only its value differs
enum class ConfigWhere
{
    everywhere,
    in_conditions,
    in_code,
    beyond_presence
};

struct ConfigMacro
{
    const char* name;
    ConfigGroup group;
    // the languages in which the name was measured to differ
    bool in_c {true};
    bool in_cpp {true};
    ConfigWhere where {ConfigWhere::everywhere};
};

// The whole list, sorted by name.
const std::vector<ConfigMacro>& config_macros();

// The entry of `name`, or null when the name is not on the list.
const ConfigMacro* find_config_macro(std::string_view name);

// Why a build can differ, as a clause that follows "the macro N is read here, and ".
const char* config_group_clause(ConfigGroup g);

// The names of group O that are no reserved ones, those of the language (record 0011 (6)).
std::set<std::string> optimized_public_names(bool cplusplus);

// The header of glibc's that defines the public name as a macro in a build with `-O` (names-optimized.tsv), or empty where it is
// not known.
std::string_view optimized_macro_header(std::string_view name);

// The message for a public name that `-O` defines and that is followed by `(` (record 0011 (6)).
std::string optimized_call_what(std::string_view name);

// The names that have one value and type and another text in gcc than in clang and the front end, sorted (record 0011 (6)).
const std::vector<std::string_view>& other_spellings();

bool has_other_spelling(std::string_view name);

// Whether a macro of a header of gcc or clang is written with such a name, so that the program's own `#define` or `#undef` of it
// gives that macro another meaning in one build than in the other (`UINT_MAX` is written with `INT_MAX` by gcc alone).
bool headers_use_spelling(std::string_view name);

// A platform macro that reaches a listed name and has the same value, type and text for all three (record 0011 (6)): `BOOL_WIDTH` and
// the like.  A system definition of one is not followed and not read.
bool is_platform_alias_macro(std::string_view name);

} // namespace cerastes
