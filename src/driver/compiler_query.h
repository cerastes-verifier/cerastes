// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// Running the program that `--compiler=` names (decision 0083 item 3).  What its answer means is judged in
// cxx_library.h.  No EDG headers.
#pragma once

#include <string>
#include <vector>

#include "cxx_library.h"

namespace cerastes::cxx {

// Runs `program` (found on PATH unless its name holds a `/`; no shell) with `arguments` and the one line
// `#include <version>` on its standard input, in cerastes's environment with its messages in English, and in its own
// process group.  `timeout_seconds` is a wall-clock limit for all of it; the group is killed when the program has ended
// or the limit passes, and the program is waited for.
CompilerAnswer run_compiler(const std::string& program, const std::vector<std::string>& arguments, int timeout_seconds);

// Async-signal-safe cleanup for a signal that arrives while run_compiler waits: kills the program's process group.
void compiler_signal_cleanup();

} // namespace cerastes::cxx
