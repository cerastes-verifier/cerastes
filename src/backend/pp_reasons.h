// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The reason that the message of `preprocessor_state_change` gives (decision 0074 item 18): the second `%s` of its template
// in diagnostics.def, the first being the subject.  The back end and the driver's check of the annotated reading both report
// the tag.  No EDG headers.
#pragma once

namespace cerastes {

// an operator that the program's text had a part in, or a hazard that the scan found
inline constexpr const char kStateChangeExpansion[] {
    "changes the state of the preprocessor when it is expanded, and cerastes expands the arguments of the annotation macros "
    "where another compiler does not, so cerastes would read another program than the one that is built: it is not allowed "
    "in a program cerastes verifies"};

// a `_Pragma` whose operand is not known to be the header's own
inline constexpr const char kStateChangeOperand[] {
    "can take its operand from the program, so another compiler may run a pragma that no check of cerastes has seen: it is "
    "not allowed in a program cerastes verifies"};

} // namespace cerastes
