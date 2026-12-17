// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// Decision 0011 item 4, "No program file read as a system file" (M4.6 session 4, question 628).  The front end marks a file it found through a
// system include directory, and every file such a file includes, as a system file (`a_source_file::from_system_include_dir`, il_def.h:218), and in
// it drops its warnings and softens its discretionary errors, among them the four the driver promotes because verifying would prove another
// program (#1162, #1828, #1422, #138).  cerastes decides by canonical path (item 4), so a file of the program's own that the front end reached
// that way would be verified while those constructs reach the encoder unseen.  This pass reads both facts of every file record and refuses the
// disagreement.
#pragma once
// No EDG headers: the declaration is all the back end's entry point needs.

namespace cerastes {

// Reports `program_file_read_as_system` once for each `#include` line of the program's unmarked text that reached a file record the front end
// marked as a system file and whose canonical path is the program's (`is_program_file`: not a system file, not a library file, not one of vlibc's
// own sources; a path that cannot be resolved is the program's), at that line, and returns whether it reported anything (an internal
// inconsistency in the include tree included).  A record below a reported one is covered by it; a record made for a `#line` directive, a linemarker
// or a pragma (no file name) is not read here.  Verify mode only (the caller checks); the back end's first check: when it returns true the run ends
// before the annotation checks and the encoder.
bool report_program_files_read_as_system();

} // namespace cerastes
