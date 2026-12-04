[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is edg-backend (instance 9). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, the local lane, every composed snapshot and end-to-end probe. Never yours: tests/, scripts/lint_*,
src/vir, src/viper (the il-analyst is editing and building in the session worktree: never build there).

You continue from build/m4.5e2/edg-backend-state.md; read it first, then build/m4.5e2/edg-backend-report-9.md
(e2-edg51 proved; the third probe; snap51.sh, run50.sh, cmp50.py). Since then the il-analyst has proved
refs/tmp/e2-il66 (the return rows of an ensures with a range at an offset beside a second atom; no change to
what a caller or a callee of the probed files sees), and the test-mutator has written THREE NEW DOC EXAMPLES
that no probe has run: build/m4.5e2/partC-tests/doc-examples/memory/{range_offset.c,range_offset_error.c,
element_atom.c} (build/m4.5e2/test-mutator-report-5.md has their registered rows and what is unsure in each).

Task 11, a short one (no neutrality proof in this instance: the final composition's joined proof is the one
that counts):
(a) Compose refs/tmp/e2-edg52p = e2-il66's tree with the session worktree's encode.cpp with BOTH constants
    true (probe only, never a commit candidate; snap51.sh is the template; say the blob of the closed file it
    was made from), check it out in the local lane, build.
(b) Run the three new doc examples there, both modes, `--keep-vpr` (copies under build/m4.5e2/edg/probe52/, not
    edited): for each file and mode MATCH, or MISMATCH with every error's category, line and message in full.
    range_offset_error.c registers ONE `error permission` at its call line: say exactly what is printed (one
    row or two, and the message text with its place spelling).
(c) Also print, for the orchestrator's page, the message of each error of these two files of the third probe
    when run on e2-edg52p: ptr_spec_range_offset_read_below_wrong.c and ptr_spec_range_offset_neg_k_wrong.c.
(d) Add the kept Viper of (b) to build/m4.5e2/edg/probe51k/ (and its INDEX.md) for the lint-owner.
(e) Leave the lane at e2-edg51 (closed), built, clean; "LOCAL LANE FREE at e2-edg51" in your state file.
Report 10 (build/m4.5e2/edg-backend-report-10.md): (b)'s table, (c)'s texts, every run with its command, as
"local". State file ready for the fresh instance that makes the final composition.
