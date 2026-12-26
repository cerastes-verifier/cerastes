// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The reader of the front end's preprocessing events (decision 0074, the amendment "what the front end itself reports" for
// item 18; decision 0011, the amendment "every written attribute is accounted for").  The front end records every expansion of
// `__COUNTER__`, every execution of a pragma operator and every attribute that no program registered, kept or dropped; cerastes
// judges them as a last gate, only in a run that has no other report.
#pragma once
// No EDG headers: the driver calls request_front_end_events() without a front end header.

namespace cerastes {

// Asks the front end to record the events.  Call before the front end starts, in every mode that runs one; reading them
// without this is an internal error.
void request_front_end_events();

// back_end(), verify mode only: reads the list the front end recorded and classes it.  An event of a kind that cerastes does not
// know is an internal error (exit status 3).  Runs before anything is judged, on every verify run.
void read_front_end_events();

// The last gate for `__COUNTER__` and the pragma operators (record 0074 item 18): a refusal of every one that the program's text
// had a part in.  Does nothing when something else was already reported.  Returns whether it reported anything.
bool report_preprocessing_events();

// The last gate for attributes (record 0011): a refusal of every written attribute that neither the list of allowed names nor an
// entry that the encoder accepted accounts for.  Call after the encoder ran (accepted_attributes.h); does nothing when something
// else was already reported.  Returns whether it reported anything.
bool report_unaccounted_attributes();

} // namespace cerastes
