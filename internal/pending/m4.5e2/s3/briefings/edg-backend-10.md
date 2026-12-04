[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is edg-backend (instance 10). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, the local lane, every composed snapshot and end-to-end probe. Never yours: tests/, scripts/lint_*,
src/vir, src/viper (the il-analyst is editing and building in the session worktree: never build there).

You continue from build/m4.5e2/edg-backend-state.md; read it first, then build/m4.5e2/edg-backend-report-10.md
and -report-9.md (the third probe: run50.sh, cmp50.py, probe51/, probe51k/; snap52p.sh). Since then:
- the il-analyst has proved refs/tmp/e2-il68: LOOPS in a function whose requires holds a range atom at an
  offset, the MARKERS (must_init, ref_to_uninit) on such a parameter (check.cpp's refusal lifted), and THE
  PLACE'S SPELLING in messages (a range at an offset prints `q[1..4)` or `q[k..k + n)`, an element atom the
  element `q[n]`; before, the call message printed `q[0..3)`). Still loud: the pure-application framers
  against a held range at an offset, and the quantifier's and the application's offset ARGUMENT (C4);
- the test-mutator has added 8 staged files (build/m4.5e2/test-mutator-report-6.md: loops and markers over a
  range at an offset: ptr_spec_range_offset_loop*.c, ptr_spec_range_offset_markers*.c); the set is 82 files
  under build/m4.5e2/partC-tests/memory/ and memory/negative/, and 6 doc examples under
  partC-tests/doc-examples/memory/.

Task 12 (no neutrality proof in this instance: the final composition's joined proof is the one that counts):
(a) Compose refs/tmp/e2-edg53p = e2-il68's tree with the session worktree's encode.cpp with BOTH constants
    true (probe only, never a commit candidate; snap52p.sh is the template; say the closed blob it was made
    from), check it out in the local lane, build.
(b) THE FOURTH END-TO-END PROBE: EVERY file of the set (82 + 6; a fresh copy under build/m4.5e2/edg/probe53/,
    not edited, never under tests/), both modes where the `// mode:` line has both, `--keep-vpr`. Per file and
    mode: MATCH; MISMATCH (exactly: a missing row, an extra error with category, line and message IN FULL,
    another tag); WAITS (the loud site's string). FIRST in the report: anything that VERIFIES against a
    registered error or rejection row, and any exit 3 that is not a named loud site of C4 or of the
    pure-application framers. Then: the 8 new files one by one (the test-mutator registered them from the
    record with no run: for each mismatch say whether the program or the row looks at fault, with the
    message); against report 9: any file that changed its outcome.
(c) THE MESSAGES, for the orchestrator's page and the audit: every distinct message of the run that spells a
    range at an offset or an element atom's place, quoted in full with its file and line, and for each
    whether the spelled elements are the right ones for the program (compute them from the call's arguments
    and the callee's contract: e.g. `set1(q, 3, 7)` against `owns_range(p + 1, n)` is `q[1..4)`). In
    particular: is the element atom written in the C spelling `cerastes_owns(p[i])` spelled as the element
    (`q[n]`) or as a range (`q[n..n + 1)`)? (The lowering recognises an element atom for the spelling by the
    atom's text beginning `owns(` or `reads(`: say what the encoder's text is for each spelling of the atom:
    cerastes_owns, cerastes::owns, the macro forms.) Any message that still prints `[0..` for a range at a
    non-zero offset comes first.
(d) Kept Viper under build/m4.5e2/edg/probe53k/ (flat, INDEX.md), for the lint-owner: "PROBE53 KEPT VIPER
    READY" in your state file.
(e) The slowest five runs with their local times and `uptime` (any run near 60 s is reported).
(f) Leave the lane at e2-edg51 (closed), built, clean; "LOCAL LANE FREE at e2-edg51" in your state file.
Report 11 (build/m4.5e2/edg-backend-report-11.md): (b)'s table, (c)'s texts, (e); every run with its command,
as "local". State file ready for the instance that makes the final composition.
