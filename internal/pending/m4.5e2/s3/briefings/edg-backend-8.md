[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is edg-backend (instance 8). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, scripts/box_lane.sh, scripts/check.sh, the local lane, the baseline, every composed snapshot,
end-to-end probe, joined proof and flip proof, internal/encoding.md and the developer guide's paragraphs. Never
yours: tests/, scripts/lint_*, scripts/testdata/, src/vir, src/viper (the il-analyst is editing them in the
session worktree: never touch them there, and never build in the session worktree).

You continue from build/m4.5e2/edg-backend-state.md; read it first, then build/m4.5e2/edg-backend-report-8.md
(the second end-to-end probe on e2-edg50p: 47 MATCH, 20 MISMATCH, 10 WAITS; build/m4.5e2/edg/{snap50.sh,
run50.sh,cmp50.py}; build/m4.5e2/edg/proof-local.sh <ref> <tag>). Since then:
- the il-analyst has proved refs/tmp/e2-il64: CALLERS of a function whose contract holds a range atom at an
  offset (call_atoms, the call's interval for sequencing). Still loud: the return rows of an ensures with a
  range at an offset beside a second atom, loops, markers, the pure-application framers, the quantifier's and
  the application's offset argument;
- the test-mutator has corrected its set from your probe: build/m4.5e2/partC-tests/{memory,negative}/ (74 files)
  and partC-tests/doc-examples/memory/ (3), build/m4.5e2/test-mutator-report-4.md (ten corrections; two .cpp
  files deleted; new pins).

Task 10:
(a) Compose refs/tmp/e2-edg51 = e2-il64's tree with the session worktree's encode.cpp (closed: both constants
    false; say the blob) and prove it neutral against the local baseline with proof-local.sh (self-test 0
    problems, none of the baseline's 3,738 cases' files differ; rejections identical; regen 7,832 identical).
    Then refs/tmp/e2-edg51p (both constants true; probe only, never a commit candidate).
(b) THE THIRD END-TO-END PROBE, in the local lane on e2-edg51p: EVERY file of the corrected set (a fresh copy
    under build/m4.5e2/edg/probe51/; do not edit the files, do not put them under tests/), both modes where
    the file's `// mode:` line has both, with `--keep-vpr`. For each file and mode: MATCH; MISMATCH (exactly:
    a missing row, an extra error with category, line and message in full, another tag); WAITS (the loud site's
    string, and which step builds it). FIRST in the report: anything that VERIFIES against a registered error or
    rejection row, and any exit 3 that is not a named loud site. Then, against report 8's table: which of its
    20 MISMATCH and 10 WAITS files now MATCH, which still differ and why (the seven the test-mutator corrected
    should MATCH; the caller files should no longer WAIT; the quantifier and application forms still wait for
    C4).
(c) Kept Viper of the runs under build/m4.5e2/edg/probe51k/ (flat, with INDEX.md, as probe50k): the lint-owner
    reads the callers' text from it; write "PROBE51 KEPT VIPER READY" into your state file when it is there.
(d) While the lane runs, DRAFT (in a file build/m4.5e2/edg/encoding-partC-draft.md, not yet in
    internal/encoding.md) the encoding.md paragraphs of record 0065 items 7 to 9 AS BUILT, from the kept Viper:
    the value forms and their obligations in an annotation; an ordering as a statement and the difference's
    rows (question 528's rule); the range atom at an offset (the shape line with `0 <= k`, the bounds
    `offset_of(p) + k` and `(offset_of(p) + k) + n`, the partners, the call rows with the offset bound to a
    local); the element atom as a range of one; the element read `*(p ± i)`. Quote emitted lines, do not
    paraphrase them. Item 10 (the quantifier's base) is not built yet: leave its heading empty.
(e) Leave the lane at e2-edg51 (closed), built, clean; "LOCAL LANE FREE at e2-edg51" in your state file.
Report 9 (build/m4.5e2/edg-backend-report-9.md): (a)'s outputs; (b)'s table and the comparison with report 8;
every run with its command, as "local". State file ready for a fresh instance (whose task is the final
composition after C3 and C4: drop kOffsetAtomsLowered and the final refusal, open the gate, the joined proof).
