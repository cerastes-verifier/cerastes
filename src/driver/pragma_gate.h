// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The gates that ask what the front end skipped: record 0017's closed list of pragmas (its amendment: a `#pragma` line of a
// verified file that is not on the list is refused, unless the front end skipped it in both readings of the program) and record
// 0083 item 10 (a read of a name that only cerastes may see is excused where the front end processed the program's own include
// of its header before it).  The scan of the text finds the lines (the back end); what was skipped is read from the front end's
// raw listing (`--list`) of the two readings, which are made once more, only when there is such a line.  No EDG headers.
#pragma once

#include <string>
#include <vector>

#include "two_readings.h"
#include "verify_config.h"

namespace cerastes {

// One entry of a file into a front end's listing: the lines that the front end read, with the mark it gave each (`N` live,
// `S` skipped), and the file it names.
struct ListedFile
{
    std::string name; // as the front end opened it
    std::vector<std::pair<char, std::string>> lines;
    // the line of each includer, from the primary file's down, at which the entry stands: `path` followed by a line number is
    // that line's place in the order of translation
    std::vector<unsigned long> path {};
};

struct Listing
{
    // false: a line or a name that cannot be read, so that nothing may be taken for skipped (fail closed)
    bool usable {false};
    std::vector<ListedFile> files;
};

Listing parse_listing(const std::string& text);

// The lines of a file as they are written, each without its trailing blanks and carriage return, the byte order mark left out.
std::vector<std::string> written_lines(const std::string& text);

// Whether the front end skipped the lines `first` to `last` (1-based) of the file `path`, whose lines are `lines`, at every
// time it read that file, and read it at least once.  False where the listing of an occurrence is not the file's lines, every
// one, in number and text.
bool skipped_everywhere(const Listing& listing, const std::string& path, const std::vector<std::string>& lines,
                        unsigned long first, unsigned long last);

// Record 0083 item 10: whether the listing shows the line `include` processed (`N`) at a time whose place in the order of
// translation is before the first time the front end read the line `read`.  False where the listing cannot be read, a name in
// it does not resolve, or the entries of `read`'s file are not its lines.
bool processed_before(const Listing& listing, const SourcePlace& include, const SourcePlace& read);

// The errors of `errors` that stand, as text: those that no include line excuses (both listings, `processed_before`; a read with
// no place, by a line processed anywhere), one for a
// line of a file among those that get one.
std::vector<std::string> standing_late_errors(const std::vector<LateError>& errors, const Listing (&listings)[2]);

// The last gate.  Runs the two listings where an error could be excused.  `evidenced`: the lines that the back end took for
// processed without them, given only under the self-test hook `include_evidence`; a listing that does not show one of them
// processed is an internal error.  Exit code 0: nothing stands; 2: the errors; 3: a tool failure.
ReadingsResult check_late_errors(const std::vector<LateError>& errors, const std::vector<SourcePlace>& evidenced,
                                 const std::vector<std::string>& edg, const std::string& primary, bool cplusplus,
                                 const std::string& header);

// The unlisted pragmas that the front end did not skip.  `listings`: the two readings' raw listings (annotated, erased).
// Each is judged against the text the scan read (no file is read again); one error for a line, however many names the
// file has.
std::vector<std::string> live_unlisted_pragmas(const std::vector<UnlistedPragma>& pragmas,
                                               const Listing (&listings)[2]);

// The gate.  `edg` is the command line of the verify run, the source file last (as TwoReadings::start takes it).  Exit code
// 0: nothing refused; 2: the errors; 3: a tool failure.  `fail_a_listing`: the self-test hook `listing_failure`, which
// makes one of the two listing runs fail.
ReadingsResult check_unlisted_pragmas(const std::vector<UnlistedPragma>& pragmas, const std::vector<std::string>& edg,
                                      const std::string& primary, bool cplusplus, const std::string& header,
                                      bool fail_a_listing);

} // namespace cerastes
