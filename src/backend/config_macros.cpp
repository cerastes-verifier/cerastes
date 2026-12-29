// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// See config_macros.h.  The evidence of each name is the design's section 1 (internal/pending/m4.6/s9/667/design-667.md) and the session's
// regenerated comparison (internal/pending/m4.6/s10/667/).  One entry per line, sorted by name (the driver's self-test checks it): a name
// is added by adding a line, and with its group.  Every name is a target of every route (the direct read, the tainted names, the formed
// names, the command-line bodies, the expansion records), except where `ConfigWhere` says otherwise.  The measured groups are in
// config_macros_measured.inc: change them through scripts/config_macros_table.py.
#include "config_macros.h"

#include <algorithm>
#include <iterator>
#include <utility>

namespace cerastes {

namespace {

constexpr ConfigGroup A {ConfigGroup::front_end};
constexpr ConfigGroup B {ConfigGroup::build_flags};
constexpr ConfigGroup C {ConfigGroup::library};
constexpr ConfigGroup D {ConfigGroup::compiler};
constexpr ConfigGroup E {ConfigGroup::probes};
constexpr ConfigGroup H {ConfigGroup::build_headers};
constexpr ConfigGroup I {ConfigGroup::compiler_headers};
constexpr ConfigGroup F {ConfigGroup::feature_tests};
constexpr ConfigGroup O {ConfigGroup::optimization};

// clang-format off
const ConfigMacro kConfigMacros[] {
    {"DBL_IS_IEC_60559", H},
    {"DBL_SNAN", H},
    {"DEC128_EPSILON", H},
    {"DEC128_MANT_DIG", H},
    {"DEC128_MAX", H},
    {"DEC128_MAX_EXP", H},
    {"DEC128_MIN", H},
    {"DEC128_MIN_EXP", H},
    {"DEC128_SNAN", H},
    {"DEC128_TRUE_MIN", H},
    {"DEC32_EPSILON", H},
    {"DEC32_MANT_DIG", H},
    {"DEC32_MAX", H},
    {"DEC32_MAX_EXP", H},
    {"DEC32_MIN", H},
    {"DEC32_MIN_EXP", H},
    {"DEC32_SNAN", H},
    {"DEC32_TRUE_MIN", H},
    {"DEC64_EPSILON", H},
    {"DEC64_MANT_DIG", H},
    {"DEC64_MAX", H},
    {"DEC64_MAX_EXP", H},
    {"DEC64_MIN", H},
    {"DEC64_MIN_EXP", H},
    {"DEC64_SNAN", H},
    {"DEC64_TRUE_MIN", H},
    {"DEC_EVAL_METHOD", H},
    {"DEC_INFINITY", H},
    {"DEC_NAN", H},
    {"FLT_IS_IEC_60559", H},
    {"FLT_SNAN", H},
    {"ITIMER_PROF", H},
    {"ITIMER_REAL", H},
    {"ITIMER_VIRTUAL", H},
    {"LDBL_IS_IEC_60559", H},
    {"LDBL_SNAN", H},
    {"NL_CAT_LOCALE", H},
    {"NL_SETD", H},
    {"TIMESPEC_TO_TIMEVAL", H},
    {"TIMEVAL_TO_TIMESPEC", H},
    {"_ALIGNAS", A},
    {"_ALIGNAS_TYPE", A},
    {"_BOOL", A},
    {"_FORTIFY_SOURCE", B},
    {"_GLIBCXX_ASSERTIONS", B},
    {"_GLIBCXX_EXTERN_TEMPLATE", B},
    {"_GLIBCXX_RELEASE", C},
    {"_LIBCPP_ABI_VERSION", C},
    {"_LIBCPP_VERSION", C},
    {"_OPENMP", B},
    {"_REENTRANT", B},
    {"_THROW_BAD_ALLOC", A},
    {"_USE_FORTIFY_LEVEL", B},
    {"__APPLE_CC__", D},
    {"__ARRAY_OPERATORS", A},
    {"__ASSOCIATIVE_MATH__", B},
    {"__BITINT_MAXWIDTH__", D},
    {"__CET__", B},
    {"__CHAR16_T_AND_CHAR32_T", A},
    {"__CHAR8_TYPE__", D},
    {"__CHAR_UNSIGNED__", B},
    {"__DEC_EVAL_METHOD__", B},
    {"__EDG_CONSTEXPR_ENABLED__", A},
    {"__EDG_IA64_ABI", A},
    {"__EDG_PTRDIFF_TYPE__", A},
    {"__EDG_RUNTIME_USES_NAMESPACES", A},
    {"__EDG_SIZE_TYPE__", A},
    {"__EDG_TYPE_TRAITS_ENABLED", A},
    {"__EDG_VERSION__", A},
    {"__EDG__", A},
    {"__EXCEPTIONS", B},
    {"__FAST_MATH__", B},
    {"__FINITE_MATH_ONLY__", B},
    {"__FLOAT128__", D},
    {"__FLT_EVAL_METHOD_TS_18661_3__", B},
    {"__FLT_EVAL_METHOD__", B},
    {"__GCC_IEC_559", B},
    {"__GCC_IEC_559_COMPLEX", B},
    {"__GLIBCXX__", C},
    {"__GNUC_EXECUTION_CHARSET_NAME", D},
    {"__GNUC_GNU_INLINE__", D},
    {"__GNUC_MINOR__", D},
    {"__GNUC_PATCHLEVEL__", D},
    {"__GNUC_STDC_INLINE__", D},
    {"__GNUC_WIDE_EXECUTION_CHARSET_NAME", D},
    {"__GNUC__", D},
    {"__GNUG__", D},
    {"__GXX_ABI_VERSION", D},
    {"__GXX_RTTI", B},
    {"__INT_FAST16_MAX__", D},
    {"__INT_FAST16_TYPE__", D},
    {"__INT_FAST16_WIDTH__", D},
    {"__INT_FAST32_MAX__", D},
    {"__INT_FAST32_TYPE__", D},
    {"__INT_FAST32_WIDTH__", D},
    {"__LITTLE_ENDIAN__", D},
    {"__NO_INLINE__", B},
    {"__NO_MATH_ERRNO__", B},
    {"__NO_MATH_INLINES", B},
    {"__NO_SIGNED_ZEROS__", B},
    {"__NO_TRAPPING_MATH__", B},
    {"__OPTIMIZE_SIZE__", B},
    {"__OPTIMIZE__", B},
    {"__PIC__", B},
    {"__PIE__", B},
    {"__PLACEMENT_DELETE", A},
    {"__RECIPROCAL_MATH__", B},
    {"__RTTI", A},
    {"__SANITIZE_ADDRESS__", B},
    {"__SANITIZE_THREAD__", B},
    {"__SIGNED_CHARS__", A},
    {"__SIZEOF_FLOAT80__", D},
    {"__SSP_ALL__", B},
    {"__SSP_STRONG__", B},
    {"__SSP__", B},
    {"__STDC_HOSTED__", B},
    {"__STDC_IEC_559_COMPLEX__", B},
    {"__STDC_IEC_559__", B},
    {"__STDC_IEC_60559_BFP__", B},
    {"__STDC_IEC_60559_COMPLEX__", B},
    {"__STDC_ISO_10646__", B},
    {"__STDC_UTF_16__", B},
    {"__STDC_UTF_32__", B},
    {"__STRINGS_FORTIFIED", B},
    {"__UINT_FAST16_MAX__", D},
    {"__UINT_FAST16_TYPE__", D},
    {"__UINT_FAST32_MAX__", D},
    {"__UINT_FAST32_TYPE__", D},
    {"__USE_EXTERN_INLINES", B},
    {"__USE_FORTIFY_LEVEL", B},
    {"__VARIADIC_TEMPLATES", A},
    {"__VERSION__", D},
    {"__apple_build_version__", D},
    {"__clang__", D},
    {"__clang_literal_encoding__", D},
    {"__clang_major__", D},
    {"__clang_minor__", D},
    {"__clang_patchlevel__", D},
    {"__clang_version__", D},
    {"__clang_wide_literal_encoding__", D},
    {"__cpp_exceptions", B},
    {"__cpp_lib_is_layout_compatible", D},
    {"__cpp_lib_is_pointer_interconvertible", D},
    {"__cpp_lib_modules", A},
    {"__cpp_modules", A},
    {"__cpp_rtti", B},
    {"__has_attribute", E},
    {"__has_builtin", E},
    {"__has_c_attribute", E},
    {"__has_constexpr_builtin", E},
    {"__has_cpp_attribute", E},
    {"__has_declspec_attribute", E},
    {"__has_extension", E},
    {"__has_feature", E},
    {"__has_keyword", E},
    {"__has_warning", E},
    {"__is_identifier", E},
    {"__llvm__", D},
    {"__pic__", B},
    {"__pie__", B},
    {"acospi", H},
    {"asinpi", H},
    {"atan2pi", H},
    {"atanpi", H},
    {"compoundn", H},
    {"cospi", H},
    {"dadd", H},
    {"ddiv", H},
    {"dfma", H},
    {"dmul", H},
    {"dsqrt", H},
    {"dsub", H},
    {"exp10", H},
    {"exp10m1", H},
    {"exp2m1", H},
    {"fadd", H},
    {"fdiv", H},
    {"ffma", H},
    {"fmaximum", H},
    {"fmaximum_mag", H},
    {"fmaximum_mag_num", H},
    {"fmaximum_num", H},
    {"fminimum", H},
    {"fminimum_mag", H},
    {"fminimum_mag_num", H},
    {"fminimum_num", H},
    {"fmul", H},
    {"fromfp", H},
    {"fromfpx", H},
    {"fsqrt", H},
    {"fsub", H},
    {"isalnum_l", H},
    {"isalpha_l", H},
    {"isascii", H},
    {"isascii_l", H},
    {"isblank_l", H},
    {"iscntrl_l", H},
    {"isdigit_l", H},
    {"isgraph_l", H},
    {"islower_l", H},
    {"isprint_l", H},
    {"ispunct_l", H},
    {"isspace_l", H},
    {"isupper_l", H},
    {"isxdigit_l", H},
    {"linux", A},
    {"llogb", H},
    {"log10p1", H},
    {"log2p1", H},
    {"logp1", H},
    {"nextdown", H},
    {"nextup", H},
    {"pown", H},
    {"powr", H},
    {"rootn", H},
    {"roundeven", H},
    {"rsqrt", H},
    {"sinpi", H},
    {"tanpi", H},
    {"timeradd", H},
    {"timerclear", H},
    {"timercmp", H},
    {"timerisset", H},
    {"timersub", H},
    {"toascii", H},
    {"toascii_l", H},
    {"ufromfp", H},
    {"ufromfpx", H},
    {"unix", A},
};
// clang-format on

#include "config_macros_measured.inc"

// Record 0011 (6): each expands to a listed name whose value and type do not differ here, where the definition is the platform's:
// to `__BOOL_WIDTH__` and its kin, to `__CLANG_ATOMIC_INT_LOCK_FREE` and its kin, and in clang's <cpuid.h> from `bit_AES` to
// `bit_AESNI` and its kin, where gcc writes the number (the text differs there, which only a paste or `#` shows)
constexpr std::string_view kPlatformAliases[] {"ATOMIC_BOOL_LOCK_FREE",
                                               "ATOMIC_CHAR16_T_LOCK_FREE",
                                               "ATOMIC_CHAR32_T_LOCK_FREE",
                                               "ATOMIC_CHAR_LOCK_FREE",
                                               "ATOMIC_INT_LOCK_FREE",
                                               "ATOMIC_LLONG_LOCK_FREE",
                                               "ATOMIC_LONG_LOCK_FREE",
                                               "ATOMIC_POINTER_LOCK_FREE",
                                               "ATOMIC_SHORT_LOCK_FREE",
                                               "ATOMIC_WCHAR_T_LOCK_FREE",
                                               "BOOL_WIDTH",
                                               "LLONG_WIDTH",
                                               "ULLONG_WIDTH",
                                               "bit_AES",
                                               "bit_CMPXCHG8B",
                                               "bit_FXSAVE",
                                               "bit_PCLMUL",
                                               "bit_SSE4_1",
                                               "bit_SSE4_2"};

bool by_name(const ConfigMacro& a, const ConfigMacro& b)
{
    return std::string_view {a.name} < std::string_view {b.name};
}

} // namespace

const std::vector<ConfigMacro>& config_macros()
{
    // the two tables, each sorted, merged: the driver's self-test checks that the result is strictly sorted
    static const std::vector<ConfigMacro> list {[]
                                                {
                                                    std::vector<ConfigMacro> all;
                                                    std::merge(std::begin(kConfigMacros), std::end(kConfigMacros),
                                                               std::begin(kMeasuredMacros), std::end(kMeasuredMacros),
                                                               std::back_inserter(all), by_name);
                                                    return all;
                                                }()};
    return list;
}

std::set<std::string> optimized_public_names(bool cplusplus)
{
    std::set<std::string> names;
    for (const ConfigMacro& m : config_macros())
    {
        if (m.group == ConfigGroup::optimization && m.name[0] != '_' && (cplusplus ? m.in_cpp : m.in_c))
        {
            names.insert(m.name);
        }
    }
    return names;
}

std::string_view optimized_macro_header(std::string_view name)
{
    constexpr std::pair<std::string_view, std::string_view> kHeaders[] {
        {"dgettext", "libintl.h"},      {"dngettext", "libintl.h"}, {"fread_unlocked", "stdio.h"},
        {"fwrite_unlocked", "stdio.h"}, {"gettext", "libintl.h"},   {"htonl", "netinet/in.h"},
        {"htons", "netinet/in.h"},      {"ngettext", "libintl.h"},  {"ntohl", "netinet/in.h"},
        {"ntohs", "netinet/in.h"},      {"tolower", "ctype.h"},     {"tolower_l", "ctype.h"},
        {"toupper", "ctype.h"},         {"toupper_l", "ctype.h"}};
    for (const auto& [macro, header] : kHeaders)
    {
        if (macro == name)
        {
            return header;
        }
    }
    return {};
}

std::string optimized_call_what(std::string_view name)
{
    return "\"" + std::string(name) +
           "\" is followed by `(` here: a build with optimization (-O1 and up) defines it as a macro of glibc's, which then "
           "replaces the program's own function or object of that name, so cerastes would verify another program than the one "
           "that is built (decision 0011 item 4, question 2154). Give yours another name";
}

const std::vector<std::string_view>& other_spellings()
{
    static const std::vector<std::string_view> list(std::begin(kOtherSpellings), std::end(kOtherSpellings));
    return list;
}

bool has_other_spelling(std::string_view name)
{
    return std::binary_search(other_spellings().begin(), other_spellings().end(), name);
}

bool headers_use_spelling(std::string_view name)
{
    return std::binary_search(std::begin(kUsedSpellings), std::end(kUsedSpellings), name,
                              [](std::string_view a, std::string_view b)
                              {
                                  return a < b;
                              });
}

bool is_platform_alias_macro(std::string_view name)
{
    return std::find(std::begin(kPlatformAliases), std::end(kPlatformAliases), name) != std::end(kPlatformAliases);
}

const ConfigMacro* find_config_macro(std::string_view name)
{
    const std::vector<ConfigMacro>& list {config_macros()};
    const auto it {std::lower_bound(list.begin(), list.end(), name,
                                    [](const ConfigMacro& m, std::string_view n)
                                    {
                                        return std::string_view {m.name} < n;
                                    })};
    return it != list.end() && std::string_view {it->name} == name ? &*it : nullptr;
}

const char* config_group_clause(ConfigGroup g)
{
    switch (g)
    {
        case ConfigGroup::front_end:
            return "cerastes defines it, and an ordinary build may not";
        case ConfigGroup::build_flags:
            return "an ordinary build defines it from its optimization, hardening, sanitizer, floating-point or hosted-environment "
                   "flags, or from its compiler's own defaults, which cerastes does not model";
        case ConfigGroup::library:
            return "it names the C++ library that cerastes reads, and a build with another library or another version of it reads "
                   "another";
        case ConfigGroup::compiler:
            return "cerastes defines it as Clang 21 does, and your build may be gcc, another Clang or Apple clang";
        case ConfigGroup::probes:
            return "the answer is the front end's, not your compiler's";
        case ConfigGroup::build_headers:
            return "a compiler or a C++ library exists whose headers define it differently, in C or in C++, from the ones cerastes "
                   "reads";
        case ConfigGroup::compiler_headers:
            return "gcc and clang bring headers and predefined macros of their own (<stddef.h>, <limits.h>, <float.h>, <cpuid.h> "
                   "and more), cerastes reads clang's, and this one is not the same in all of them";
        case ConfigGroup::feature_tests:
            return "g++, clang and cerastes do not all define this feature-test macro alike";
        case ConfigGroup::optimization:
            return "a build with optimization (-O1 and up) defines it as a macro and one without does not, and cerastes does not "
                   "model the build's flags: test it in no condition";
    }
    return "";
}

} // namespace cerastes
