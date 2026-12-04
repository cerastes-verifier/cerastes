[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": the lint and its tools run locally, at most 4 jobs, under build/m4.5e2/lint-run.lock.]

Your role is lint-owner (instance 8). Yours: scripts/lint_viper.py, scripts/test_lint_viper.py,
scripts/testdata/**, scripts/lint_mutate.py and scripts/lintcmp.py with their self-tests. Never yours: src/,
tests/, any other script. You are the only holder of the lint.

The boundary, unchanged: you do not loosen any rule about an AMOUNT, a GUARD, a KEPT FLAG or OFFSET ZERO. THE
RESERVED RULES IN scripts/ ARE NOT EDITED: their productions for a range at an offset are the owner's
question 532 (unanswered) and live only as patches on a copy under build/m4.5e2/lint/amount-patch/ (amount.patch,
amount-twins.patch, keepfact.patch, keepfact-twins.patch: all four apply together; report 7 has the commands).
Never run `git checkout`, `git restore`, `git stash`; no `rm` with a wildcard; no `kill` by a pattern; NEVER
LINT IN PLACE a directory another run can overwrite: read only the copies named below.

You continue from build/m4.5e2/lint-owner-state.md; read it first, then build/m4.5e2/lint-owner-report-7.md IN
FULL (refs/tmp/e2-lint49 = the worktree's scripts/; its item 4: on the superseded tree, with both patches the
self-test output was 0 refused, but three test programs stayed refused that NEITHER patch clears, by
`app_guard_quantifier_problem`, `hva_fact_problem` and your own loop rule's L4).

THE FINAL TREE EXISTS NOW: src/ = refs/tmp/e2-j44 (the checker rejects a `pure` application at an offset whose
callee's contract holds a quantified clause: question 543; so no kept Viper holds such an application any
more), the tests as they will be committed, and:
- THE TESTS' VIPER OF THE FINAL TREE: build/m4.5e2/lint/vpr-final/ (the harness's build/vpr of the timed run of
  all 145 new and changed tests: 436 passed; 216 `.vpr` with maps and the MANIFEST; a COPY: read it there);
- THE SELF-TEST OUTPUT OF THE FINAL LOWERING (e2-il76): your predecessor's copy build/m4.5e2/lint/m7/vir-il76
  (4,077 files).

Task 8:
 1. THE FINAL MEASUREMENT, by check.sh's own two lint commands (read scripts/check.sh lines 98 and 117 for
    how each is invoked; do not run check.sh): the lint over vpr-final and over vir-il76, (i) with the
    worktree's scripts/ as they are, (ii) with all four patch files applied on a copy. For each: refused
    files and lines BY LINE KIND and by the refusing rule (its function name); for a test or doc example its
    name, must-verify or must-fail. THE EXPECTED RESULT OF (ii) IS ZERO REFUSED IN BOTH. Report (ii)'s
    remainder FIRST.
 2. FOR EVERY KIND THAT (ii) LEAVES REFUSED: describe it exactly as your predecessors described B1 to B7: one
    real line, the C contract shape that produces it (from the test's source under tests/memory/), the
    refusing rule (function, line, the record item it cites, when it was written), and what it protects.
    Then:
    - if the refusing rule is one this session's lint-owners wrote (lint_offset_calls, lint_offset_loops,
      quantifier_tie_problem and their helpers): FIX IT, with refusing twins on the real text, mutation
      classes on the admitted lines (0 clean) and lintcmp against e2-lint49 over vpr-final, vir-il76,
      vir-il72, probe56k and the old corpus (the local lane's build/e2s3-base/regen, read-only): nothing
      newly refused, every gone line named;
    - if it is an OLDER rule: DO NOT EDIT IT IN scripts/. Say whether it is about an amount, a guard, a kept
      flag or offset zero (by what it reads, not by its name), and write the production that would admit the
      real text AS A PATCH ON THE COPY (a third pair of patch files under build/m4.5e2/lint/amount-patch/,
      named for the rule), with the same gating proof as the other two (the zero form byte for byte; a
      mutation class that adds an offset to the zero form's lines over the old corpus: 0 clean under the
      patch, and the ungated variant that admits them; mutants on the newly admitted lines: 0 clean;
      lintcmp: the only gone lines are that kind's, each file named; the old corpus unchanged). The
      orchestrator and the advisor decide from your description whether the rule is reserved (then it joins
      the owner's question) or not (then your patch is applied by the next instance).
 3. With EVERYTHING applied on one copy (the four patches and whatever item 2 adds): item 1's two lint
    commands again: 0 refused in both, or the remainder FIRST; and the full `test_lint_viper.py`,
    `test_lint_mutate.py`, `test_lintcmp.py` on that copy and on the worktree's final scripts/.
Snapshot your scripts/ files if item 2 changed one of this session's rules (names from refs/tmp/e2-lint50; no
patch is in a snapshot). Hand back when done or at about 45 minutes with the state file exact; item 1's lists
go into the report even if item 2 is unfinished.
Report 8 (build/m4.5e2/lint-owner-report-8.md): item 1 (ii)'s remainder FIRST; item 2 kind by kind; item 3;
the list of patch files and the exact commands that apply all of them; every run with its command, as
"local"; the lint's md5; the next free snapshot name.
