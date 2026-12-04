[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is test-mutator (instance 12). Yours: tests/** (exactly the Flips of the plan's section 11),
scripts/run_tests.py and its self-test, the example files under doc/modules/ROOT/examples/. Never yours: src/,
scripts/lint_*, scripts/testdata/, doc/modules/ROOT/pages/.

You continue from build/m4.5e2/test-mutator-state.md; read it first, then build/m4.5e2/test-mutator-report-11.md
(the timed run: 430 passed on the joined tree e2-j43) and build/m4.5e2/il-analyst-report-18.md. SINCE THE TIMED
RUN THE CHECKER CHANGED ONCE MORE (question 543; record 0065 item 10, the paragraph "Amended before the code
(session 3, 2026-12-04; question 543 ...)", commit d838002f: read it): A `pure` APPLICATION WHOSE POINTER
ARGUMENT IS AT AN OFFSET IS REJECTED AT THE APPLICATION'S C LINE WHEN THE CALLEE'S CONTRACT HOLDS A
`cerastes_forall` (requires or ensures), M8; the workaround is a second pointer (`q == p + 1 && g(q, n)`, or a
pointer variable in a check or an invariant). The session worktree's build is the final joined build of that
tree (src/ = refs/tmp/e2-j44; no agent rebuilds there): run the harness in the session worktree (TMPDIR
outside it: /tmp/claude-1000/s/074123931779/scratchpad); single files need no lock; a set of files takes
build/m4.5e2/local-run.lock.

Task 13 (new files of this session only: corrections under question 160, each listed with its reason):
 1. THE FILES THE RULING CHANGES (report 18's list; it found them with a heuristic grep: make your OWN list:
    every test of this session and every doc example in which a `pure` function whose contract holds a
    `cerastes_forall` is applied to `p + c`, `&p[c]`, `a + c`, `&a[c]` or `c + p`, by reading each
    application; say how you made the list):
    - tests/memory/ptr_spec_apply_offset_quant.c (expects verified; 7 applications now rejected) and its
      twins negative/ptr_spec_apply_offset_quant_{check,contract,caller}_wrong.c: these four files become
      ONE PIN FILE, negative/ptr_spec_reject_apply_quantified_callee.c: the application at an offset of a
      callee with a quantified clause in a contract (requires and ensures), a check, a loop invariant, a
      do-once invariant; with the clause in the callee's ENSURES; `&p[1]`; a global array plus a constant in
      a check: one `rejected` row each at the application's line (tag and line from the tool), and a
      verified positive of the WORKAROUND in tests/memory/ptr_spec_apply_quantified_callee_second_pointer.c
      (`q == p + 1 && g(q, n - 1)` in a contract with a caller; a pointer variable `int *q = a + 1;` in a
      check) with one twin; the four old files are removed by exact name (they are new this session and
      untracked: plain `rm`).
    - tests/memory/ptr_spec_loop_offset_apply.c (one application at L77 now rejected) and
      negative/ptr_spec_loop_offset_apply_wrong.c (L92): REPAIR the programs so that they keep pinning what
      they were written for (a READING application at an offset in a loop invariant: a callee WITHOUT a
      quantified clause, e.g. the recursive `sum_to` or a callee with `reads_range` only), dropping or
      moving the one function that used a quantified callee into the pin file above.
    - negative/ptr_spec_reject_apply_unindexed_read.c keeps its lines (the message changed): bring its
      header comment to the new rule.
 2. OWED PINS (record 0065 item 8's "As built" calls them pinned; none exists): a BARE enumerator as an
    atom's offset: `owns_range(p + N, n)` with `enum { N = 1 }`: verified in C23 (a `// c-only:` positive
    with a twin) and rejected in C++20 (a .cpp pin: the encoder's "an enumeration value as an array index"
    text); a CAST enumerator `p + (int)N` and `p + static_cast<int>(N)`: rejected in C++20 (the checker's
    constants-only rule: they verified before it); an ENUMERATION PARAMETER as the offset
    (`void f(int *p, enum E e, int n) requires(owns_range(p + e, n))`): rejected in both modes. Tags and
    lines from the tool.
 3. Rerun, through the harness: EVERY file you changed or added, and every file of your item 1 list (one
    run of that set, 8 jobs, under the lock, timed); nothing else. Then `python3 scripts/run_tests.py
    --check-headers`; `git status --short tests/ doc/modules/ROOT/examples/` counted.
 4. ONE re-time on a quiet machine (check `uptime`: load under 4; if not, say so and give the load): the
    repaired negative/ptr_spec_loop_offset_apply_wrong.c alone, both modes (it took 76 s and 71 s under load
    40 in the timed run; 34 s alone before): the plan's rule names a test near or over 60 s.
Report 12 (build/m4.5e2/test-mutator-report-12.md): your list of item 1 and how it was made; the files in
full that are new; item 3's result FIRST (passed/failed, every failure with the harness's message); item 4's
times with `uptime`; the question-160 rows added (30 and up); the final counts (new / deleted / modified).
No commit.
