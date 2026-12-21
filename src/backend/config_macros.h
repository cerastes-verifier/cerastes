// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// Decision 0011 item 4, "No configuration macro read in a verified file" (M4.6 session 10, questions 667 and 672): the closed list of the
// macros that cerastes's front end defines, or leaves undefined, differently from an ordinary build of the same platform, each with its
// group.  Exact names only: no pattern and no prefix, so that every member is evidenced and a name is added deliberately.
// No EDG headers: the driver's self-test (`cerastes --selftest`) checks the list.
#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace cerastes {

enum class ConfigGroup
{
    front_end, // A: the front end's own macros, and `linux`/`unix` (defined in the strict modes)
    build_flags, // B: what the build's optimization, hardening, sanitizer, exception and floating-point flags and defaults set
    library,      // C: the C++ library's identity
    compiler,     // D: the compiler's identity and version
    probes,       // E: the capability probes the front end answers for itself
    build_headers // H: names that the build's own headers (the compiler's, the C++ library's) define differently from the ones cerastes reads
};

struct ConfigMacro
{
    const char* name;
    ConfigGroup group;
};

// The whole list, sorted by name.
const std::vector<ConfigMacro>& config_macros();

// The entry of `name`, or null when the name is not on the list.
const ConfigMacro* find_config_macro(std::string_view name);

// Why a build can differ, as a clause that follows "the macro N is read here, and ".
const char* config_group_clause(ConfigGroup g);

} // namespace cerastes
