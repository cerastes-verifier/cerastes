// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// Decision 0011 item 4, "No program macro inside a trusted file" (M4.6 session 3, question 624).  What cerastes reads at a
// position of a system file, a library file, <cerastes.h> or one of vlibc's own sources (a protected file) is that file's own
// text.  A macro the program defines (in a verified file that is not protected, or on the command line) that is invoked from
// the text of a protected file rewrites it; every rule that reads a position as its author (item 5's trust of system bodies
// and contracts, the specification-marker check, `restrict` from a library declaration, a library contract's identity,
// vlibc's source path, <cerastes.h>'s recognition) would then trust text the program wrote.  The decision is read from EDG's
// macro invocation records (MACRO_INVOCATION_TREE_IN_IL, cmake/EdgFrontEnd.cmake), which hold one record per invocation
// actually performed, an erasing one included.
#pragma once
// No EDG headers: the driver's unit tests (`cerastes --selftest`) use the directive classifier without a front end.

#include <functional>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace cerastes {

// Reports `program_macro_in_system_file` once per program-defined macro that a protected file invokes (not in an `#if` or
// `#elif` line of that file) and returns whether it reported any.  Verify mode only (the caller checks); called after the
// encoder and only when nothing else was reported (decision 0011 item 4: the last gate before the Viper is written).
bool report_program_macros_in_protected_files();

struct IlEntities;

// Record 0075 item 10 (l) (question 647): reports `unsupported_expression` for every evaluation of `__has_embed`, `__has_include`
// or `__has_include_next` that is not a system file's own, read from the macro invocation records, however the operator was
// formed (a paste, a macro of the program or of the command line, a system macro the program invokes, a macro of the program in
// the operand).  An evaluation whose operator name lies on a line in `written` (a file's full name and a 1-based line where the
// scan of written tokens refused a written operator, item 10 (h)) is not reported again.  Verify mode only (the caller checks).
// An inconsistent invocation tree is an internal error (exit status 3), never a skip.
void report_file_queries_of_the_program(const std::set<std::pair<std::string, unsigned long>>& written);

// Decision 0011 item 4, "No configuration macro read in a verified file" (M4.6 session 10, questions 667 and 672): reports `config_macro_read`
// for every read of a configuration macro (config_macros.h) by the text of a verified file, directly, through a macro of a system header, the
// command line or the front end that reaches one, by a name the preprocessor can form, or through an expansion that the program's text starts (read
// from the macro invocation records), a line once, and returns whether it reported anything.  Verify mode only (the caller checks); called after the
// encoder and item 4's channel check, only when nothing else was reported.  An inconsistent invocation tree is an internal error (exit status 3).
bool report_config_macro_reads(const IlEntities& entities);

// The reads of `reads` (name_reads) and those that the macro invocation records show, each given to `sink`: a line once, or with
// `target.every_read` a line once for each name; a read with no position once.
struct NameReads;
struct ConfigRead;
struct DiagPos;
void collect_name_reads(
    const std::vector<ConfigRead>& reads, const NameReads& target,
    const std::function<void(const DiagPos&, const std::string& what, const std::string& name)>& sink);

// Record 0076 items 25 and 26 (S18): the files the front end opened and what its macro invocation records say of the includes, for
// the driver's check (two_readings.h, check_includes_first).  Verify mode only; called last, when nothing was reported.  An
// inconsistent invocation tree is an internal error (exit status 3), never a skip.
struct IncludeFacts;
void collect_include_facts(IncludeFacts& out);

// The directive classifier, exposed for the driver's self-test: whether line `line` (1-based) of `text` belongs to a logical
// line that, after backslash-newline continuations are joined, begins in code (not inside a block comment, a line comment,
// a string or character literal or a C++ raw string literal, read from the top of the text) with blanks, `#`, blanks, then `if`
// or `elif` and a character that is not part of an identifier.  Where the text can be read two ways it is read both and the
// line must qualify in each.  Anything else, a line beyond the text included, is false (fail closed).
bool line_is_if_or_elif_directive(const std::string& text, unsigned long line);

} // namespace cerastes
