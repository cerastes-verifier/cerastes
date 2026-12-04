[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is edg-backend (instance 7). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, scripts/box_lane.sh, scripts/check.sh, the local lane, the baseline, every composed snapshot,
end-to-end probe, joined proof and flip proof, internal/encoding.md and the developer guide's paragraphs. Never
yours: tests/, scripts/lint_*, scripts/testdata/, src/vir, src/viper (the il-analyst is editing them in the
session worktree: never touch them there).

You continue from build/m4.5e2/edg-backend-state.md; read it first, then build/m4.5e2/edg-backend-report-7.md
(the local baseline in the local lane; build/m4.5e2/edg/proof-local.sh <ref> <tag>) and -report-6.md (the
callee-side probe; the probe-only constant kOffsetAtomsLowered; snap49.sh). Since then the il-analyst has
proved refs/tmp/e2-il60: audit round C-a's fixes in the lowering and the checker (a pointer difference in an
annotation that is the direct operand of a comparison with a signed operand draws no overflow row; the
invariant of do { } while (0) is an annotation; `&p[e]` as a value refused where `p ± i` is; the value form
over a pointer to structures in a contract and a loop invariant is BUILT). Callers of a function with an
offset range, loops, markers, the pure framers and the quantifier's offset argument are still loud.

Task 9:
(a) Compose refs/tmp/e2-edg50 = e2-il60's tree with the session worktree's encode.cpp (closed: both constants
    false) and prove it neutral against the local baseline with build/m4.5e2/edg/proof-local.sh (the self-test:
    0 problems, the baseline's files identical EXCEPT that none of the baseline's 3,738 cases may differ: the
    il-analyst changed seven of ITS OWN new cases, which are not in the baseline; rejections identical; regen
    7,832 identical). Then refs/tmp/e2-edg50p (both constants true; probe only).
(b) THE SECOND END-TO-END PROBE, in the local lane on e2-edg50p, single-file `build/cerastes verify <file>
    --std=<mode> --keep-vpr`, both modes where the file's `// mode:` line has both: EVERY file of the
    test-mutator's set (build/m4.5e2/partC-tests/memory/*.c*, .../negative/*.c*, and
    partC-tests/doc-examples/memory/*.c; copy them to build/m4.5e2/edg/probe50/; do not edit them, do not put
    them under tests/). For each file and mode: the outcome beside the file's registered `// expect:` rows and
    one of: MATCH; MISMATCH (say exactly: a missing row, an extra error with category, line and message, another
    tag); WAITS (the run stopped at a loud internal error of something not built yet: name the site string,
    e.g. "reached call_atoms": callers, C3 B2; "apply_node": the quantifier's or application's offset argument,
    C4; a loop place: C3 B3). Anything that VERIFIES against a registered error row, and any exit 3 that is not
    one of those loud sites, comes FIRST in your report. The table goes to the test-mutator, who corrects its
    new files' programs and rows from it, so quote each mismatching message in full.
(c) For the orchestrator's pages, quote once each distinct NEW message text the probe printed for: a range at
    an offset (the place's spelling in "… needs to own …", "… returns without owning …", "the contract of f
    reads … without owning it"), an element atom, the element read `*(p + i)`, the difference's rows.
(d) Leave the lane at e2-edg50 (closed), built, clean; "LOCAL LANE FREE at e2-edg50" in your state file. Kept
    Viper of the runs under build/m4.5e2/edg/probe50k/ (as probe49k: flat, with an index).
Report 8 (build/m4.5e2/edg-backend-report-8.md): (a)'s outputs; (b)'s table (file, mode, registered rows,
outcome, verdict); (c); every run with its command, as "local". State file ready for a fresh instance.
