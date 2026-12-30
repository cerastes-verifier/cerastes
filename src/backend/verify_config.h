// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The state of a `cerastes verify` run that the in-process back end needs (decision 0011), and the
// classification of source files into verified and system files by path (0011 item 4).  No EDG headers:
// the driver's unit tests (`cerastes --selftest`) use the path classifier without a front end.
#pragma once

#include <algorithm>
#include <iterator>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <tuple>
#include <set>
#include <utility>
#include <vector>

namespace cerastes {

// A `#pragma` line that is not on record 0017's list: its file as the front end read it (full name), the lines of the
// directive, its error as text, and the text of the file that the scan found it in.  The driver judges the line against
// that text and does not read the file again.  That closes only the time between the scan and the listing runs: the scan
// itself reads the file after the front end did (about nine seconds after, in re-read R1's program), and a file rewritten in
// between is judged by its new text (record 0017, the amendment "a closed list of accepted pragmas", "Not closed"; M8).
struct UnlistedPragma
{
    std::string file;
    unsigned long line {0U};
    unsigned long last_line {0U};
    unsigned long col {0U};
    std::string error;
    std::shared_ptr<const std::string> scanned; // null: nothing is taken for skipped
};

// Record 0076 items 25 and 26 (S18): what the driver's check of the includes reads of the front end's records.  The back end fills it
// last, in a run with no report of its own.
struct IncludeFile
{
    std::string name;  // the full name as the front end read it
    bool user {false}; // a user header: not a protected file (0011 item 4)
    // the line of the primary file whose `#include` brings the file in, directly or through other files (0: not known)
    unsigned long include_line {0U};
    std::string includer; // the file whose `#include` opens it ("": the primary file, or none)
};

// A macro invocation in program text of the primary file, or at a place that is not known (item 26, N2 (i))
struct IncludeRootUse
{
    unsigned long line {0U};     // where it starts (0: not known)
    unsigned long end_line {0U}; // where it ends
    bool end_in_primary {false};
};

// A `#define` or `#undef` that the front end records with its place in the primary file
struct IncludeMacroLine
{
    unsigned long line {0U};
    std::string name;
    bool undef {false};
};

struct IncludeFacts
{
    bool collected {false};
    std::string primary;            // the primary file's full name as the front end read it
    std::vector<IncludeFile> files; // every file the front end opened but the primary one itself
    // The rest only where a user header was opened.
    std::vector<IncludeRootUse> primary_uses;
    // item 26, N2 (ii): the file of each invocation that starts in a user header and ends outside it (as an index into `files`)
    std::vector<size_t> unfinished;
    // the file of each `__BASE_FILE__` invocation that starts in a user header
    std::vector<size_t> base_file_uses;
    // item 25 (ii): a macro expanded outside the primary file, or at a place that is not known -> one such place ("" and 0: not known)
    std::map<std::string, std::pair<std::string, unsigned long>> expanded_elsewhere;
    // the macro definitions and removals that the front end places in the primary file
    std::vector<IncludeMacroLine> primary_macros;
};

// One installed C++ library (record 0083 item 5): the chosen row first; none for a C program.
struct CxxLibraryRow
{
    std::string label;             // "libstdc++ 16", as the success line and a refusal name it
    std::string version_macro;     // "_GLIBCXX_RELEASE" or "_LIBCPP_VERSION"
    int major {0};                 // 16, 21 (_LIBCPP_VERSION / 10000)
    std::vector<std::string> dirs; // canonical, the library's own
};

// Record 0011, amendment of 2026-12-28 (session 2): an error that the driver prints behind every other gate of a run, so that a program
// refused for another reason keeps its error alone.  The back end fills them in the order of translation (late_checks.h).
struct SourcePlace
{
    std::string file; // the full name as the front end read it
    unsigned long line {0U};
};

struct LateError
{
    std::string error; // as text
    // Record 0083 item 10, the reports of which one line gets one: the place ("" and 0: none)
    bool one_a_line {false};
    SourcePlace read;
    // The `#include` lines that would excuse it, where the front end's listing shows one of them processed before `read`, or
    // anywhere when `read` is no place (pragma_gate.h).  Empty: nothing does.
    std::vector<SourcePlace> includes;
};

// Record 0011, amendment of 2026-12-28 (session 2), (8): what the driver's check of the erased reading takes from the IL of a
// C++ program (two_readings.h, noreturn_findings).  Files by canonical path.
struct NoreturnFacts
{
    std::set<std::string> names; // the functions to which a declaration gives the GNU attribute `noreturn`
    std::set<std::pair<std::string, unsigned long>> reported; // lines that the back end refuses already
};

// Record 0083 item 5: whether the definition `text` ("#define NAME list") of a library's version macro says the major version
// `major` of a row: the list is one decimal number, that of `_LIBCPP_VERSION` in ten-thousands.
bool says_major_version(const std::string& text, const std::string& macro, int major);

// Record 0084 C7 (v): what the entities of one name of the program are, for the driver's scan of the empty braces behind the
// macro expansion (two_readings.h): only the IL knows which names are types, and of which kind.
namespace braced_name {
constexpr unsigned kClass {1U};         // a class
constexpr unsigned kClassTemplate {2U}; // a class template
constexpr unsigned kPlainType {4U};     // an enumeration, or a plain alias of a verified file
constexpr unsigned kOtherType {8U};     // any other type, alias template or template template parameter
constexpr unsigned kValue {16U};        // a variable, a member or an enumerator
constexpr unsigned kFunction {32U};
} // namespace braced_name

// Record 0084 C9: what a name of the program is to a template argument list that the program writes (the driver's scan behind
// the macro expansion)
namespace written_name {
constexpr unsigned kTypeTemplate {1U};        // a class or alias template: a list that may stand in a list
constexpr unsigned kOtherTemplate {2U};       // a variable template or a concept: a list, but no argument
constexpr unsigned kFindable {4U};            // such a template outside every namespace: an unqualified name finds it
constexpr unsigned kExplicitHeader {8U};      // a function template of <cerastes.h> that a list was written on
constexpr unsigned kAcceptedType {16U};       // a type that is written out (C9 (ii))
constexpr unsigned kOtherType {32U};          // a type that is not
constexpr unsigned kConstant {64U};           // a value of the library's in no class: a variable or an enumerator
constexpr unsigned kNamespace {128U};         // a namespace
constexpr unsigned kLibraryNamespace {256U};  // one that a library header declares
constexpr unsigned kVerifiedClass {512U};     // a class or enumeration of a verified file
constexpr unsigned kOtherEntity {1024U};      // anything else
constexpr unsigned kProgramValue {2048U};     // a value that a verified file declares: a variable, a parameter, an
                                              // enumerator, a static member, a member function or a variable template
constexpr unsigned kExplicitMember {4096U};   // a member template of <cerastes.h> that a list was written on
constexpr unsigned kStdTemplate {8192U};      // a template that `std` has (its inline namespaces counted)
constexpr unsigned kStdConstant {16384U};     // a constant that `std` has
constexpr unsigned kCerastesName {32768U};    // a name that `cerastes` has
constexpr unsigned kGlobalConstant {65536U};  // a value in no namespace and no class
constexpr unsigned kFunctionName {131072U};   // a function, no member
constexpr unsigned kGlobalFunction {262144U}; // one of the program's, or in no namespace
constexpr unsigned kStdFunction {524288U};    // one that `std` has
constexpr unsigned kCerastesFunction {1048576U}; // one that `cerastes` has
constexpr unsigned kProgramNamespace {2097152U}; // a namespace that a verified file declares
constexpr unsigned kLibraryMember {4194304U};    // a static member or member enumerator of the library's
constexpr unsigned kMemberFunction {8388608U};   // a member function of the library's
constexpr unsigned kAliasTemplate {16777216U};   // an alias template; on a key `std::name`, one that `std` has
constexpr unsigned kProgramAlias {33554432U};    // one that a verified file declares
constexpr unsigned kTraitTemplate {67108864U};   // a class template with an instance that is or derives from
                                                 // `std::integral_constant`
constexpr unsigned kInstanceName {134217728U};   // a typedef that leads to an instance of a class template
constexpr unsigned kProgramLocal {268435456U};   // a local variable or a parameter of a verified file

constexpr unsigned kLibraryScope {536870912U}; // on the empty name: a verified file declares something in a namespace
                                               // of a library header's, or in a class of one

// (of a scoped enumeration: found unqualified in its braces and through a `using` alone; kProgramValue is not set)
constexpr unsigned kScopedEnumerator {1073741824U};

// The members of an instance that hand on what it was given: the only ones that a written list may name
inline bool handed_on(std::string_view name)
{
    static constexpr std::string_view kNames[] {"value_type",      "size_type",
                                                "difference_type", "pointer",
                                                "const_pointer",   "reference",
                                                "const_reference", "iterator",
                                                "const_iterator",  "reverse_iterator",
                                                "local_iterator",  "const_reverse_iterator",
                                                "key_type",        "const_local_iterator",
                                                "mapped_type",     "node_type",
                                                "allocator_type",  "element_type",
                                                "first_type",      "second_type",
                                                "char_type",       "traits_type",
                                                "container_type"};
    return std::find(std::begin(kNames), std::end(kNames), name) != std::end(kNames);
}

// A class template that no written list may name, whatever it is given: the three that derive from the class that a trait
// picks, a trait by its name (one that the front end has not instantiated shows no base: libstdc++'s `is_invocable`), and
// any with a reserved name
inline bool refused_template(std::string_view name)
{
    return name == "conjunction" || name == "disjunction" || name == "negation" || name.substr(0U, 3U) == "is_" ||
           name.substr(0U, 4U) == "has_" ||
           (name.size() > 1U && name[0] == '_' && (name[1] == '_' || (name[1] >= 'A' && name[1] <= 'Z')));
}
} // namespace written_name

// What the encoder produced (set by verify_encode(), read by the driver after edg_main returns).
struct VerifyOutput
{
    bool encoded {false}; // the encoder ran to the end without rejecting anything
    std::string vpr;      // the Viper program
    std::string map;      // its position map (internal/encoding.md section 5)
    int functions {0};    // functions whose bodies were verified
    // Record 0011 (6): what the measured groups alone refuse, as text.  The driver prints it behind every other refusal, and
    // with any of it nothing is verified (pipeline.h)
    std::string kept_reads;
    int kept_reads_count {0};
    // Record 0011 (6): the public names that `-O` defines of which the program has an entity of its own (the driver's check of
    // the erased reading)
    std::set<std::string> optimized_own;
    // Record 0011 (6): listed names that a paste of the program's can spell, with the message of each.  The driver reports one
    // where a reading holds it as a token (what was formed, and is no macro here)
    std::map<std::string, std::string> formed_names;
    // The errors of the pragmas that no verified file may hold (record 0076 item 8), as text.  Not reported in the front
    // end: the driver refuses the program with them last, when nothing else did, so that a refusal of its own comparison of
    // the two compilers' readings keeps its error.
    std::string refused_pragmas;
    int refused_pragma_count {0}; // the errors that `refused_pragmas` holds
    // The errors of the constants that the front end computed and kept nothing of (record 0020, question 1610), as text: the
    // driver refuses the program with them behind its comparisons of the readings, whose gates say more.
    std::string constants_not_kept;
    int constants_not_kept_count {0};
    // Record 0084 C7 (v): every name of the program's IL with its `braced_name` bits; `braced_names_known` says that they
    // were gathered (without them the driver's scan cannot judge, and the run is a tool failure).
    std::map<std::string, unsigned, std::less<>> braced_names;
    bool braced_names_known {false};
    // Record 0084 C9: every name of the program's IL with its `written_name` bits, and that they were gathered
    std::map<std::string, unsigned, std::less<>> written_names;
    bool written_names_known {false};
    // The `#pragma` lines of verified files that record 0017's closed list does not have (its amendment), live or not: the
    // scan of the files' text finds them.  The driver refuses the ones that the front end did not skip, last of all.
    std::vector<UnlistedPragma> unlisted_pragmas;
    // Record 0076 items 25 and 26: filled last, when nothing else was reported
    IncludeFacts includes;
    // Filled last too, and reported by the driver behind the includes check and the third reading
    std::vector<LateError> late_errors;
    NoreturnFacts noreturn;
    // For the `include_evidence` self-test hook only: the `#include` lines that the back end itself took for processed
    std::vector<SourcePlace> evidenced_includes;
    bool read_cxx_library {false}; // a file under cxx_libraries.front().dirs was read
    // Decision 0022 item 12: lowering's internal errors, the emitter's problems or the encoder's "encoded twice" guard fired.  The
    // diagnostics are shown as usual, but the run is a tool failure (exit status 3), never a rejection (2).
    bool internal_inconsistency {false};
};

struct VerifyConfig
{
    bool on {false};
    // The self-test hook of 0011 item 13 ("" for none): the names and what each does are listed above is_hook in
    // src/driver/verify_main.cpp, the one place that accepts them.
    std::string hook;
    // The `include_evidence` self-test hook (record 0083 item 10): what the back end takes for processed is compared with the listing
    bool include_evidence {false};
    // `--strict-init` (decision 0042 item 8): every local without an initializer must carry `[[cerastes::uninit]]`, and an argument of a
    // `ref_to_uninit`/`must_init` parameter must be `&x` of such a local or the caller's own marked parameter passed unchanged.
    bool strict_init {false};
    // `--strict-owner` (decision 0058 item 3; P4417R0 [profiles.inval.owner] p4 and p6): a call whose contract gives its result's block must go to an owner
    // (an `owning` variable or field, a `return` of a function that gives its result's block, or the argument of a parameter that takes a block), and the
    // argument of a parameter whose contract takes a block must be an owner by name, an owner parameter or such a call.
    bool strict_owner {false};
    // Canonical (realpath) system directories: the driver's own system include directories, without
    // /usr/local/include (a user directory).  A file under one of them is a system file.
    std::vector<std::string> system_dirs;
    // Canonical library directories (decision 0046 item 3): vlibc's include/vlibc (the shim directory, which is also what `<vlibc/...>` resolves
    // to) and, with the `library_fixture` self-test hook, the harness's fixture directory.  A file below one is a library file: a
    // verified file, never a system file, whatever EDG's own flag says (the directories are system include directories of the front
    // end, so that macros used in the caller's file still point there); its contracts are trusted by the encoder (item 4).
    std::vector<std::string> library_dirs;
    // Canonical directories of vlibc's own sources (decision 0075 item 15): <vlibc>/src, and with the `vlibc_source_fixture` self-test
    // option the fixed directory tests/vlibc/negative.  A file below one is a vlibc source file (still a verified file, neither a system file
    // nor a library file): a definition of a reserved `vlibc_` name in it is verified against the header's contract.
    std::vector<std::string> vlibc_source_dirs;
    // Canonical path of cerastes's own include/cerastes.h: the one file of that directory that is a system file.
    std::string cerastes_header;
    // The installed C++ libraries of this run (record 0083 item 5): the chosen row first, then the others; empty for a C program.
    std::vector<CxxLibraryRow> cxx_libraries;
    VerifyOutput out;
};
VerifyConfig& verify_config();

// The driver's status after the front end returned `edg_status` (nonzero: a diagnostic was reported, by EDG or by the back end):
// 3 when the back end flagged an internal inconsistency (decision 0022 item 12, which amends 0011 item 8), else 2 for a nonzero
// `edg_status`, else 0.
int front_end_exit_status(const VerifyOutput& out, int edg_status);

// The canonical physical path (realpath: `..`, `.` and symbolic links resolved), or "" when the file does
// not exist.
std::string canonical_path(const std::string& path);

// Whether `path` lies strictly below `dir`, compared component by component (so `/a/bc` is not under `/a/b`).
// Both must be canonical.
bool path_is_under(const std::string& path, const std::string& dir);

// The one platform include directory that decision 0011 item 4 calls a user directory: `/usr/local/include`, canonical ("" when it does not
// exist).  `system_directories` leaves it out and the driver gives it to the front end as an ordinary include directory
// (`platform_include_options`), so that the two agree by construction (question 633).
std::string user_system_directory();

// The front end's options for the platform's include directories, in their order (decision 0011 item 4, question 633): `--sys_include=<d>`
// for each, except a directory whose canonical path is `user_dir` (the non-empty `user_system_directory()`), which is `-I<d>` at its place:
// the front end keeps one search list in command-line order, so the order is unchanged and only the file records' system flag differs.
std::vector<std::string> platform_include_options(const std::vector<std::string>& dirs, const std::string& user_dir);

// The canonicalized, de-duplicated system directories out of the driver's include directories: each is
// made canonical (a missing one is dropped), and `/usr/local/include` and anything the caller names in
// `user_dirs` is left out, as a user directory.  A directory equal to or below one of `library_dirs` (canonical) is left out too: a
// library file is never a system file (decision 0046 item 3).
std::vector<std::string> system_directories(const std::vector<std::string>& dirs,
                                            const std::vector<std::string>& user_dirs,
                                            const std::vector<std::string>& library_dirs = {});

// Decision 0046 item 3: a library file is one below a library directory (canonical `library_dirs`), decided by canonical path.  A file
// that does not exist is not a library file.
bool is_library_file(const std::vector<std::string>& library_dirs, const std::string& path);

// Convenience: is_library_file with the configuration of this run.
bool is_library_file(const std::string& path);

// Decision 0075 item 15: a vlibc source file is one whose canonical physical path lies strictly below a directory of `vlibc_source_dirs`
// (canonical).  A file that does not exist is not one (fail closed).
bool is_vlibc_source_file(const std::vector<std::string>& vlibc_source_dirs, const std::string& path);

// 0011 item 4: a system file is one under a system directory, or exactly the cerastes header; decided by
// canonical path.  A file that does not exist (so that it cannot be canonicalized) is not a system file:
// it is verified, or the run fails when the front end could not read it.  A library file (0046 item 3) is never a system file.
bool is_system_file(const std::vector<std::string>& system_dirs, const std::string& cerastes_header,
                    const std::string& path, const std::vector<std::string>& library_dirs = {});

// Convenience: is_system_file with the configuration of this run.
bool is_system_file(const std::string& path);

// 0011 item 4, "No program file read as a system file" (question 628): whether the front end's marking of a file as a system file (the file
// record's `from_system_include_dir`, which drops its warnings and softens its discretionary errors) disagrees with this classification, that is
// whether cerastes verifies `path` as the program's own: by canonical path it is neither a system file, nor a library file (0046 item 3), nor one of
// vlibc's own source files (0075 item 15).  A path that cannot be resolved is the program's (fail closed).
bool is_program_file(const std::vector<std::string>& system_dirs, const std::string& cerastes_header,
                     const std::vector<std::string>& library_dirs, const std::vector<std::string>& vlibc_source_dirs,
                     const std::string& path);

} // namespace cerastes
