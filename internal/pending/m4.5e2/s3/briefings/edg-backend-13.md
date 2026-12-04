[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is edg-backend (instance 13). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, the local lane, every composed snapshot, end-to-end probe, joined proof and flip proof,
internal/encoding.md and the developer guide's paragraphs. Never yours: tests/, scripts/lint_*, src/vir,
src/viper.

You continue from build/m4.5e2/edg-backend-state.md; read it first (the JOIN'S RECIPE your predecessor
wrote), then build/m4.5e2/edg-backend-report-13.md (the encoder's final form = build/m4.5e2/edg/encode55.cpp,
blob 6d6388e9; refs/tmp/e2-edg55; the fifth probe: run50.sh, cmp50.py, probe55/). Since then THE LOWERING IS
COMPLETE: refs/tmp/e2-il74 (C4 whole + the fixes of audit round C-b: the block-site internal error fixed,
check.cpp refuses a constant-valued negative offset such as `p + (0 - 1)` by VIR's own evaluator, message
wordings); the il-analyst has left the session worktree, whose src/vir and src/viper equal e2-il74, so in
THIS instance you may put the encoder's final file into the session worktree.

Task 15, THE JOIN:
(a) Put build/m4.5e2/edg/encode55.cpp into the session worktree as src/backend/encode.cpp in one cp (check
    first that the worktree's file is still blob ff0b1784 and that encode55.cpp's diff against it is exactly
    report 13's changes; scripts/format.sh --check over it). Compose refs/tmp/e2-edg56 = e2-il74's tree + that
    file: THE JOINED TREE of src/ (say its tree hash and that `git diff --quiet refs/tmp/e2-edg56 -- src/`
    holds in the session worktree, counting the untracked src/viper/selftest_cases43.inc by cmp). Build the
    session worktree (flock build/m4.5e2/build.lock cmake --build build/cmake -j 8) and the lane at e2-edg56.
(b) THE JOINED PROOF against the local baseline, in the lane (proof-local.sh e2-edg56 e56, or its parts):
    - the VIR self-test: 0 problems; the baseline's 3,738 cases' files byte-identical;
    - the regeneration over tests/ and the doc examples (the tests/ of the BASE: nothing of Part C's staged
      set is in tests/ yet): every file that was generated at the base is byte-identical, EXCEPT the files of
      programs whose verdict Part C changes; list every difference by file;
    - the rejection corpus (scripts/rejections.py as proof-local.sh runs it): the gate is OPEN now, so
      differences are EXPECTED and must be EXACTLY the rows the plan's Flips C names (the plan's section 11,
      line "C:": array_reject_element_atom.c L9; range_reject_address_in_contract.c L10;
      range_struct_reject_later.c L26, L33, L45; forall_reject_base_address.c L15;
      forall_reject_base_arithmetic.c L15; reject_pure_argument_address_in_check.c L19;
      reject_pure_argument_address_in_contract.c L18; and the staging pins the owner retired with question
      501: reject_contract_pointer_add.c, reject_range_at_offset.c, reject_range_at_element_address.c,
      ptr_arith_reject_pure_arg.c). For EVERY run that differs from the baseline give: the file, the mode,
      the baseline's lines, the new lines (a rejection gone and the program now verified, or reporting
      which error; a rejection whose tag or line changed; an exit 3: FIRST). A difference in a file that
      Flips C does not name is an invariant 1 matter: list it FIRST, change nothing, and say what the
      program is. The files the plan says STAY rejected (global_array_reject_expressions.c L47,
      array_rows_reject_forms.c L17, array_struct_reject_loop_pointer.c L18; range_struct_reject_later.c L39,
      L58, L67, L74) must be unchanged in tag and line.
(c) THE SIXTH END-TO-END PROBE on the joined tree (the lane at e2-edg56): every staged file under
    build/m4.5e2/partC-tests/memory/ and memory/negative/ as they are NOW (the test-mutator has repaired two
    programs and added pins since the fifth probe: build/m4.5e2/test-mutator-report-8.md when it exists; if
    its state file says it is still writing, wait for "Task 9 done" there, at most 15 minutes, then run what
    is on disk and say so), the 6 doc examples and the 4 pin copies under partC-tests/pins/ (overlay each on
    its tests/ original's path name for the run: they are existing tests with one comment line changed).
    Per file and mode: MATCH / MISMATCH with the message in full / exit 3. FIRST: anything that verifies
    against a registered error or rejection row; any exit 3. The four block-site files and
    ptr_spec_reject_negative_constants_folded.c are expected to MATCH now: say what each prints.
(d) Kept Viper of (c) under build/m4.5e2/edg/probe56k/ (INDEX.md); "PROBE56 KEPT VIPER READY" in your state
    file. The slowest ten runs with local times and `uptime` (any run near 60 s is named).
(e) Leave the lane at e2-edg56, built, clean: "LOCAL LANE AT e2-edg56 (the joined tree), built" in your state
    file (the soundness auditor borrows it next for round three).
(f) internal/encoding.md and the developer guide: NOT yet in internal/ (the orchestrator commits documents at
    Part C's commit): bring build/m4.5e2/edg/encoding-partC-draft55.md up to the joined tree (the block rows
    beside a range at an offset; the checker's constant-valued negative offset; the messages' spellings) as
    build/m4.5e2/edg/encoding-partC-final.md with its insertion points, and list the developer guide's
    paragraphs that need a sentence (page and anchor), with the sentence.
Report 14 (build/m4.5e2/edg-backend-report-14.md): (a) the hashes; (b) the three parts with every difference
listed and judged against Flips C; (c)'s table; (d); every run with its command, as "local".
