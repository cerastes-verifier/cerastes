// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The last gates of a `cerastes verify` run over a program that nothing else refuses: what a compiler reads or types otherwise
// than the front end (decision 0011, amendment of 2026-12-28, session 2).  The errors are collected, not reported: the driver
// prints them behind every other gate of the run, its own included.
#pragma once

#include "verify_config.h"

namespace cerastes {

// Fills `out.late_errors`.  Called once, at the end of the encoding, in a run with no report.
void collect_late_errors(VerifyOutput& out);

} // namespace cerastes
