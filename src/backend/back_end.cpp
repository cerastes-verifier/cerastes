// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The in-process EDG back end.  cfe.c calls the global back_end() after the
// front end has finished without errors (decision 0002).  EDG declares it as
// `extern void back_end(void)` in the global namespace with C++ linkage.
#include <cstdio>
#include <cstdlib>

#include "annotation_checks.h"
#include "diagnostics.h"
#include "encode.h"
#include "edg_il.h"
#include "options.h"
#include "pp_events.h"
#include "run_state.h"
#include "system_read.h"
#include "verify_config.h"
#include "walker.h"

void back_end(void)
{
    cerastes::note_back_end_ran();
    cerastes::refuse_unsupported_mode();
    // EDG accepts unambiguous abbreviations of --remove_unneeded_entities, so the
    // driver's own check on the option string can be bypassed.  Check the runtime
    // state itself: with pruning on, never-instantiated templates and unused
    // entities are missing from the IL, which the walker would then report as
    // genuinely absent.
    if (remove_unneeded_entities || okay_to_eliminate_unneeded_il_entries)
    {
        std::fprintf(stderr, "error: cerastes requires --no_remove_unneeded_entities\n");
        std::exit(2);
    }
    // Decision 0011 item 4, "No program file read as a system file" (question 628): the first check of a verify run, before anything reads a
    // position as its author.  A file of the program's own that the front end read as a system file was read without its own errors, so nothing
    // below (the annotation checks, the encoder) may read it: the run ends here.
    if (cerastes::verify_config().on && cerastes::report_program_files_read_as_system())
    {
        cerastes::flush_diagnostics();
        return;
    }
    // Decision 0083 item 5: the C++ library that the unit read, for the success line; a file of another library than the chosen one, or a
    // table whose version is not the library's, ends the run here.
    if (cerastes::verify_config().on && cerastes::report_cxx_libraries_read())
    {
        cerastes::flush_diagnostics();
        return;
    }
    // Decision 0074 item 18 and decision 0011 (M5b's pin move): what the front end recorded about the preprocessor and about the written attributes,
    // read on every verify run before anything is judged (an event of a kind cerastes does not know is an internal error).  The encoder's last gates
    // judge it (verify_encode).  The walker reads none of it: its output does not change.
    if (cerastes::verify_config().on)
    {
        cerastes::read_front_end_events();
    }
    // The back end's own checks run on every invocation, after EDG's (this
    // function is only reached when EDG reported no errors).  Their diagnostics are
    // printed after the walk so that --cerastes_walk still lists the IL.
    cerastes::check_annotations();
    if (cerastes::options().walk)
    {
        cerastes::walk_il_and_print();
    }
    // `cerastes verify` (decision 0011): encode the IL when the annotation checks found nothing wrong.
    if (cerastes::verify_config().on && cerastes::reported_count() == 0U)
    {
        cerastes::verify_encode();
    }
    cerastes::flush_diagnostics();
}
