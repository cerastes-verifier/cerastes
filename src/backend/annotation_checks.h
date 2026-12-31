// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The checks of the annotation layer that EDG does not make (decision 0006
// item 10).  Each reports through diagnostics.h; nothing is printed here.
#pragma once

#include <functional>
#include <optional>
#include <set>

#include <functional>
#include <string>
#include <string_view>
#include <vector>

#include "diagnostics.h"
#include "edg_il.h"

namespace cerastes {

struct IlEntities;

// Runs every check over the IL of the translation unit (routines, their
// contracts, and the statements with annotations).  Called from back_end() on
// every run; the caller prints the diagnostics with flush_diagnostics().
void check_annotations();

// Whether `e` stands in the arguments of a cerastes annotation, in a ghost value or in the body of a `pure` function or a predicate.
// `in_copy`: or in the `typeof` copy of its own operand that a macro of <cerastes.h> writes in one of those; no other type of code.
bool stands_in_specification(an_expr_node_ptr e, bool in_copy);

// Whether `closure` is the class of a lambda written in a contract or an invariant, as check_annotations' scan of the annotations met it: those keep their own rules
// (record 0020, question 1608).
bool is_annotation_lambda(a_type_ptr closure);

// Whether `r` is the call operator of such a lambda.
bool is_annotation_routine(a_routine_ptr r);

// Decision 0074 item 18, the second half of the sweep of ghost code (the first half runs in check_annotations): called by the encoder when it has read every function
// body, with the spec-only variables, marked statements and spec-only routines (lemmas) it read (or refused with a report of its own).  Every spec-only variable, marked
// statement and lemma that stands where the reader reads it and is not in the sets is refused (`ghost`).  `encoded` false: no encoder ran (the run does not verify): nothing
// was read.
void sweep_unread_ghost_code(const std::set<a_variable_ptr>& read_variables,
                             const std::set<a_statement_ptr>& read_statements,
                             const std::set<a_routine_ptr>& read_routines, bool encoded);

// Decision 0011 item 4, "No configuration macro read in a verified file": the reads of a listed name that the text of the verified files
// holds, by route (the order is the order in which a line is reported once: direct read, reached name, formed name, expansion record), and a macro
// of the command line that holds one (no position).  `what` is the argument of `config_macro_read`.
enum class ConfigRoute
{
    direct,
    reached,
    formed,
    expansion,
    command_line
};

struct ConfigRead
{
    DiagPos at; // `known` false: no position
    ConfigRoute route;
    std::string what;
    std::string name {}; // the listed or target name that the read is of
};

// The names whose reads in the program's text a gate looks for: the configuration macros (0011 item 4) and the names that only
// cerastes sees (0083 item 10).
struct NameReads
{
    std::set<std::string> names;
    std::function<std::string(const std::string&)> clause;
    std::string noun {"the macro "};
    std::function<bool(const char*)> skipped {}; // files of the program that are not scanned
    // The names are read where they are written too: by a `#define`, an `#undef`, a `-D`, `#pragma push_macro` and `pop_macro`
    bool writes {false};
    // A name that is not read inside `[[ ]]` ("" for none), and that no macro outside the program's text is followed to
    std::string plain_outside_attributes {};
    // Every read is reported, not one for a line and not only the first of a name: one of them may be excused and another not
    bool every_read {false};
    // Macros whose definition outside the program is not followed to a target (record 0011 (6): the platform's aliases)
    std::function<bool(std::string_view)> alias {};
    // A read of the name at the position that is none: the name is refused elsewhere (record 0011 (6): `__cpp_concepts` in code alone)
    std::function<bool(const std::string&, const DiagPos&)> excused {};
    // Names that the operand of a presence test (`defined`, `#ifdef`, `#ifndef` or their kin) does not read (record 0011 (6))
    std::function<bool(const std::string&)> presence_free {};
    // The names whose forming by a paste is judged by what was formed, not by what the identifiers in reach can spell (record 0011
    // (6): the measured groups, whose names ordinary `T##_##name` can spell).  `formed_later` takes such a name and the message,
    // where the identifiers can spell it; the driver reports it where a reading holds it as a token
    std::function<bool(const std::string&)> judged_formed {};
    std::function<void(const std::string&, const std::string&)> formed_later {};
    // The invocations of <cerastes.h>'s build checks that record 0083 item 6 exempts: the name written at such a place is no
    // read, and neither is what the invocation's expansion reads (asked by the index of its invocation record)
    std::function<bool(const std::string&, const DiagPos&)> build_check {};
    std::function<bool(long)> build_check_expansion {};
    // Why the build check written at such a place is not exempt; "" where nothing more is known than that it is not written so
    std::function<std::string(const std::string&, const DiagPos&)> build_check_refusal {};
};

// Record 0083 item 6: whether the name is one of the two build checks, and whether `m` is such a check as <cerastes.h> defines it
bool is_build_check_name(std::string_view name);
bool is_build_check_macro(a_macro_ptr m);
// Record 0083 item 6 (ii): the names that the expansion of the build checks `checks` reads: theirs, and every identifier that is
// no parameter in their replacement lists and in those of the <cerastes.h> macros that these name (the helpers)
std::set<std::string> build_check_names(const std::vector<a_macro_ptr>& checks);
// The first directive of a verified file, in a skipped group too, that changes what a name of `names` is: `#define`, `#undef`,
// or `#pragma push_macro` or `pop_macro` (a pop can leave the name undefined); as written, for the message.  Nothing otherwise
std::optional<std::string> own_macro_change(const std::set<std::string>& names);

std::vector<ConfigRead> name_reads(const NameReads& target);

// The names of record 0011's list that are refused wherever they are read, in the language of the translation unit, with their
// clauses, aliases and excuses: those of the measured groups (I, F, O) with `measured`, those of the written groups without.
NameReads config_macro_targets(bool measured);

// The text routes of those names (direct, reached, formed, command line); nothing is reported.  Verify mode, at the last gate
// (macro_channel.cpp).
std::vector<ConfigRead> config_macro_text_reads(const NameReads& target);

// The names that are refused only where a condition tests them (record 0011 (6)): an `#if`, `#elif`, `#ifdef`, `#ifndef`,
// `#elifdef` or `#elifndef` line of a verified file, and the replacement list of a `#define` or of a `-D` that holds `defined` or
// that a condition reaches.  Another replacement list is not read here.
std::vector<ConfigRead> config_macro_condition_reads();

// The two reads of record 0011 (6) whose `what` is the whole message: a `#define` or `#undef` of the program's of a name with
// another text in gcc that a system header of the unit defines, and a public name that `-O` defines followed by `(` in the text of
// a verified file.
// `entities`: the encoder's (il_query.h).  No other walk of the IL is made here: one between the encoder's and the late gates'
// changes what those find.
std::vector<ConfigRead> config_macro_program_reads(const IlEntities& entities);

// Decision 0011 item 7 (questions 1042 and 1603), the type-transforming builtins (`__remove_pointer` and the other names of
// the front end's list): a last gate, behind the attribute events'.  A refusal of each of the names that a verified file of a
// C++ program holds as an identifier (check_annotations' scan of the text, a skipped group included), at its first place in
// the file.  Does nothing when something else was already reported.  Returns whether it reported anything.
bool report_type_transform_builtins();

// The `#include` of a verified file through which the system file that sequence number `seq` lies in first comes in; no
// position where there is none, or `seq` lies in no system file that the include tree holds.  Verify mode.
DiagPos include_reaching_system_file(a_seq_number seq);

// Decision 0074 item 18 (question 679): reports `ambiguous_source_text`, with no position, for each macro of the command line that the
// front end, GCC and Clang may not all read alike.  Verify mode, at the last gate, after the configuration macros.
bool report_command_line_ambiguities();

// Decision 0011 item 4 (question 683): reports `ambiguous_source_text` for every text that the front end, GCC and Clang read alike
// and evaluate differently: `__LINE__`, `push_macro` with another argument, what an `#if` line holds or reaches, a computed include
// through a `<`, and the uses of the GNU comma form.  Verify mode, at the last gate, after the configuration macros, so that a
// program refused for another reason keeps exactly its errors.
bool report_evaluated_otherwise();

// A macro whose replacement list holds the GNU comma form `, ## __VA_ARGS__` (or `, ## args` of a named variadic parameter)
struct GnuCommaForm
{
    unsigned named {0U};   // the named parameters before the variadic one
    std::string parameter; // the variadic parameter
};

// Empty when the macro's list holds no GNU comma form.
std::optional<GnuCommaForm> gnu_comma_form(a_macro_ptr m);

// The macros of the program that an invocation rooted in an `#if` or `#elif` line of a protected file expands (the invocation
// records that decision 0011 item 4, "No program macro inside a trusted file", exempts), in the records' order, each once
// (macro_channel.cpp).
std::vector<a_macro_ptr> program_macros_in_protected_conditions();

// Calls `refuse` for every use, rooted in a verified file, of a macro whose replacement list holds the GNU comma form, but a call
// written in the program's text whose variadic argument the front end, GCC and Clang delete the comma before alike (pp_scan.h,
// `pp_comma_use_alike`).  The position is the outermost invocation's.  Read from the macro invocation records (macro_channel.cpp).
void report_gnu_comma_uses(
    const std::function<void(const DiagPos&, const std::string& macro, const std::string& parameter)>& refuse);

} // namespace cerastes
