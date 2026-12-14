// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The checks of the annotation layer that EDG does not make (decision 0006
// item 10).  Each reports through diagnostics.h; nothing is printed here.
#pragma once

#include <set>

#include "edg_il.h"

namespace cerastes {

// Runs every check over the IL of the translation unit (routines, their
// contracts, and the statements with annotations).  Called from back_end() on
// every run; the caller prints the diagnostics with flush_diagnostics().
void check_annotations();

// Decision 0074 item 18, the second half of the sweep of ghost code (the first half runs in check_annotations): called by the encoder when it has read every function
// body, with the spec-only variables, marked statements and spec-only routines (lemmas) it read (or refused with a report of its own).  Every spec-only variable, marked
// statement and lemma that stands where the reader reads it and is not in the sets is refused (`ghost`).  `encoded` false: no encoder ran (the run does not verify): nothing
// was read.
void sweep_unread_ghost_code(const std::set<a_variable_ptr>& read_variables,
                             const std::set<a_statement_ptr>& read_statements,
                             const std::set<a_routine_ptr>& read_routines, bool encoded);

} // namespace cerastes
