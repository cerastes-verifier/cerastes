[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is test-mutator (instance 5). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/.

You continue from build/m4.5e2/test-mutator-state.md; read it first, then build/m4.5e2/test-mutator-report-4.md
(the set: 74 files under build/m4.5e2/partC-tests/ and three doc examples under
partC-tests/doc-examples/memory/). Nothing goes into tests/ or doc/ in this instance: the copy, Flips C and the
one run of the set are the NEXT instance's, on the joined build.

Task 6, desk work (no run through the verifier; `--check-headers` in a scratch copy, check_here.py and
native.sh over the positives are yours to run as before):
 1. THE DOC EXAMPLES OF RECORD 0065 ITEMS 8 AND 9, for the Memory page's new subsection "A range that starts
    inside an array, and one element" (read it: doc/modules/ROOT/pages/memory.adoc, the anchor
    `[#ranges-at-an-offset]`, uncommitted in the worktree; the orchestrator wrote it and includes the three
    files below with `[tag=source]`). Write them under build/m4.5e2/partC-tests/doc-examples/memory/ in the
    form of the existing examples (the `// expect:` header, `// mode: c23, c++20`, the tag lines), short enough
    to read on a page, each pre-registered from the record before any run:
    - range_offset.c (verified, native-ok): a function that owns `cerastes_owns_range(p + 1, n)` and writes
      its elements in a recursion or without a loop (a LOOP over a range at an offset is not built yet: do
      not use one), and a caller that holds an array, keeps `a[0]` for itself and lends the rest; the caller's
      ensures or a check states that `a[0]` kept its value and what the callee's ensures gives;
    - range_offset_error.c (one `error permission` row at the call): the same callee, a caller whose array is
      one element too short for `k + n` (the plan's "caller whose array is one short"); the row's line is
      the call's;
    - element_atom.c (verified, native-ok): a setter with `cerastes_owns(p[i])`, a getter that takes the
      element with `cerastes_reads(p[i])`, and a caller that holds a range and uses both on one element
      (the page explains why a getter that OWNS the element must say `p[i] == cerastes_old(p[i])`: your own
      finding of report 4; the example shows the `reads` form).
    Take programs that the second and third probes already ran where you can (ptr_spec_range_offset_get_set.c,
    ptr_spec_elem_atom_get_set.c and their twins): an example that is a cut of a probed file is less likely to
    need a correction.
 2. The `Pins:` comments of the five touched files whose home words are stale (your state file's list):
    re-point them in the staged copies and list each change.
 3. One paragraph for the next instance in your state file: the exact copy commands (the 74 files and all doc
    examples into tests/ and doc/modules/ROOT/examples/), the Flips C list with the four staging pins deleted
    (the owner's answer to question 501: all four files are deleted with Part C), and the command of the one
    timed run.
Report 5 (build/m4.5e2/test-mutator-report-5.md): the three examples in full with their registered rows and
what is unsure in each; item 2's list; the count of the set. Hand back when done (a short instance).
