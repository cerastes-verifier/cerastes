// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// From Silicon's verdict to what `cerastes verify` prints (decision 0011 items 8, 9 and 11): the position map is
// read, each Silicon error is matched to its entry by Viper line and error id, and the user-facing errors are
// sorted and rendered.  No EDG headers.
#pragma once

#include <string>
#include <vector>

#include "silicon_output.h"

namespace cerastes {

// One line of the position map (internal/encoding.md section 5).
struct MapRow
{
    int vpr_line {0};
    std::string viper_id;
    // A marked row (decision 0059 item 7; record 0077 item 12): the second column was `<viper_id>[<reason>]`; `viper_id` is the part before the bracket and this
    // the reason in it, the one Silicon reason that map_errors accepts on this row instead of `assertion.false`.  Empty for every other row.  Valid:
    // `assert.failed[insufficient.permission]` (a marked range row) and `fold.failed[assertion.false]`, `fold.failed[insufficient.permission]` (the two rows of
    // the `fold` in a K2 walk's script, told apart by Silicon's reason); parse_position_map refuses any other bracket.
    std::string expected_reason;
    std::string category;
    std::string file;
    int line {0};
    int column {0};
    std::string message;
    bool has_note {false};
    std::string note_file;
    int note_line {0};
    std::string note_text;
};

// Parses the map text; `problem` is set (and the rows so far returned) when a line is malformed.
std::vector<MapRow> parse_position_map(const std::string& text, std::string* problem);

// One verification error as printed.
struct UserError
{
    std::string file;
    int line {0};
    std::string category;
    std::string message;
    bool has_note {false};
    std::string note_file;
    int note_line {0};
    std::string note_text;
};

// An internal check that failed in a C function which has a user error of its own (decision 0088 item 2): printed as a note behind the errors.
struct InternalNote
{
    std::string file;
    int line {0};
    std::string message; // the row's message
};

struct MappedVerdict
{
    std::vector<UserError> errors;     // sorted, without duplicates
    std::vector<std::string> failures; // reasons for exit status 3 (tool failures), one line each
    // Set only when every failure of the run is an internal row that the errors of its function explain; `failures` is then empty, and there is at least one
    // error.  Sorted by file, line and message, without duplicates.
    std::vector<InternalNote> notes;
};

// `vpr_name` is the file name Silicon was given (its positions must name it) and `vpr` the text of that file, which says in which method a row stands
// (decision 0088 item 2a).  Without the text no internal row is explained: that is how the caller turns the rule off.
MappedVerdict map_errors(const SiliconVerdict& verdict, const std::vector<MapRow>& map, const std::string& vpr_name,
                         const std::string& vpr = std::string());

// `<file>:<line>: error: <category>: <message>` and the `note:` line, each ending in a newline.
std::string render_error(const UserError& e);

// `<file>:<line>: note: an internal check of cerastes failed as well: <message> (...)`, ending in a newline (decision 0088 item 2a).  The harness reads this
// line and fails a test that does not list it (scripts/run_tests.py).
std::string render_note(const InternalNote& n);

} // namespace cerastes
