[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": the lint and its tools run locally, at most 4 jobs, under build/m4.5e2/lint-run.lock (the
lint's own lock from now: NOT local-run.lock).]

Your role is lint-owner (instance 4). Yours: scripts/lint_viper.py, scripts/test_lint_viper.py,
scripts/testdata/**, scripts/lint_mutate.py and scripts/lintcmp.py with their self-tests. Never yours: src/,
tests/, any other script. You are the only holder of the lint.

The boundary, unchanged: you do not loosen any rule about an amount, a guard, a kept flag or offset zero
(question 505's three conditions hold). You continue from build/m4.5e2/lint-owner-state.md; read it first,
then build/m4.5e2/lint-owner-report-3.md (refs/tmp/e2-lint42: the rule lint_offset_calls; the question about
the amount rule; what was NOT RUN on the final lint).

THE ANSWER TO YOUR PREDECESSOR'S QUESTION (question 532): the production in `_range_amount_inner` is THE
OWNER'S decision (an amount rule); the owner has been asked and has not answered. So in scripts/ the amount
rule stays exactly as it is, and the refusal stays pinned. What you may do, and are asked to do in item 3
below, is PROVE THE PRODUCTION AS A PATCH ON A COPY under build/m4.5e2/lint/amount-patch/ (a copy of scripts/
and of what the lint reads): never in scripts/, never in a snapshot.

Task 4, in this order:
 1. NOT RUN so far on the final lint (e2-lint42 = the worktree's scripts/): the full
    `python3 scripts/test_lint_viper.py`, and the old-class mutation battery over vir-il64 with the final lint.
    Run both; report the numbers.
 2. LOOP CONJUNCTS OVER A RANGE AT AN OFFSET (record 0065 item 25: "an offset in a range atom's bounds", the
    plan's Part C lint list: "requires, ensures, call rows, loop conjuncts"). The real text: the VIR self-test
    output of the il-analyst's proved snapshot refs/tmp/e2-il68 is in the session worktree at
    build/e2s11-d/vir (3,940 cases; the 27 verdict cases e2c3b3_* hold loops in a function whose requires
    holds a range atom at an offset: the place's bounds `offset_of(p) + k` and `(offset_of(p) + k) + n` at
    their entry values, the marked entry and back-edge rows, the conjuncts, the interval frame of a read in an
    invariant, the sum form of two read places; and markers at an offset). COPY it to
    build/m4.5e2/lint/vir-il68/ first. First the unchanged lint over it: what it refuses, by line kind (your
    predecessor: `_loop_conjunct` refuses a conjunct at an offset). Then the rule, from that text only, with
    the three proofs (a refusing twin on REAL text, fixtures under scripts/testdata/part_c/; lintcmp against
    e2-lint42 and against the frozen base over vir-il68, probe51k and the old corpus = the local lane's
    build/e2s3-base/regen, read-only: no real file newly refused, every newly clean line explained by the
    rule; lint_mutate classes over the loop row groups: the offset dropped from one bound of a conjunct, the
    two bounds' offsets differing, an entry row and a back-edge row with different bounds, the interval frame
    without the offset: the rule's own mutants refused, none clean that the previous lint refused). IF a line
    kind the unchanged lint refuses can only be admitted by touching an amount, guard, kept-flag or
    offset-zero rule: STOP on that line kind, do not edit, describe it exactly as your predecessor did for
    the amount line (it joins the owner's question 532), and go on with the rest.
 3. THE AMOUNT PRODUCTION, AS A PATCH ON A COPY (build/m4.5e2/lint/amount-patch/), so that the owner's answer
    can be applied at once if it is "admit". The advisor's conditions:
    - the zero branch byte for byte as it is;
    - the production `loc(block_of(B), offset_of(B) + T)`, T one identifier, all three `perm` terms of the
      slot at the same T, is REACHABLE ONLY WHEN THE CALLER HANDS IN THAT CALL GROUP'S (B, T): the hole to
      close is that `_range_amount_inner` serves every `Perm` assignment, and rule U is gated on callees with
      an offset row, so as first proposed `offset_of(B) + <any identifier>` would become admissible on a
      ZERO-FORM call's amount line, where nothing ties T;
    - the proof of that: a mutation class that ADDS `+ t` (an existing Int local) to the first slot of
      zero-form amount lines over the OLD CORPUS and vir-il68: 0 clean under the patched lint (lintcmp cannot
      show this: it reads only real text);
    - lintcmp of the patched lint against e2-lint42 over vir-il64, vir-il68, probe51k and the old corpus: the
      only newly clean lines are the amount lines of calls of a reads range at an offset, each named; no file
      of the old corpus changes;
    - mutation classes on the newly admitted lines: the offset dropped from one `perm`, another local in one
      `perm`, the liveness term dropped;
    - the same production for the structure minimum (`_struct_range_minimum_ok`) ONLY if real text shows it
      (vir-il68 or probe51k); otherwise say that no text exists yet.
    Deliver: the patch file (build/m4.5e2/lint/amount-patch/amount.patch against the worktree's scripts/), its
    twins as a patch too, and the numbers. DO NOT APPLY IT.
Snapshot your scripts/ files when item 2's rule is proved (names from refs/tmp/e2-lint43; the patch is in no
snapshot). Hand back when items 1 to 3 are done or at about 35 minutes with the state file exact.
Report 4 (build/m4.5e2/lint-owner-report-4.md): item 1's numbers; item 2's rule, what it checks and what it
does not, the three proofs' numbers, anything stopped for the owner; item 3's patch and its proofs; every
admission by name; every run with its command, as "local"; the lint's md5; the next free snapshot name.
