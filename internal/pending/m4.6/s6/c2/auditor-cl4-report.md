Re-read CL4 (M4.6 session 6): the lint after lint-owner-c4's fixes of Audit CL3's B1, S1, S2, S3, N1
Snapshot: build/m4.6/s6/audit-cl4-wt (8c966340). Previous: refs/tmp/m4.6-s6-cl3 (2906dd51).
Time box: 15:10 to 15:20 EST (10 of 25 minutes). [R] = I ran it and read the output; [I] = inferred from code or by argument.

VERDICT: PASS. Blocking list: empty.

Paths: W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6, A = W/build/m4.6/s6/audit-cl4-wt,
OLD = /tmp/claude-1000/s/148884288000/scratchpad/atk (CL3's exhibits, all still there),
NEW = /tmp/claude-1000/s/148884288000/scratchpad/cl4/atk (43 new files, each with its .vpr.map; builders cl4/b2.py, cl4/b3.py, cl4/b4.py).
Lint command, every file, one at a time: cd A && PYTHONDONTWRITEBYTECODE=1 CERASTES_JOBS=1 python3 scripts/lint_viper.py <file>
(the CLI, so the token stage ran: A7b's output carries its "what the lint reads as code differs from what Silicon tokenizes").
Silicon: $CERASTES_JAVA -Xss128m -jar $SILICON_JAR --z3Exe $Z3_EXE --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 <file>, under timeout 240.

---------------------------------------------------------------------------------------------------
(1) B1 CLOSED
---------------------------------------------------------------------------------------------------
CL3's exhibits, snapshot lint [R]: R1, X14, X15 refused, "a holder's body ends in exactly one `label l_end` (here 0; ...
Audit CL3 B1)". R0 (the twin) and R4 refused as before. R4b still lint-clean (see N1 below).
New variants on scripts/testdata/part_c2/emitted_ro_chain.vpr, return rows dropped unless said; g = the direct holder f_g__0,
f = the holder by its edge f_f__1. All refused [R] except A12:
  label renamed / removed:   A1 (g renamed), A2 (g, no label, no goto), A2b (g, `goto l_fin` in an `if`), F2, F3 (f): B1's rule.
  label duplicated:          A3 (two `label l_end`): B1's rule ("here 2") and the base's "duplicate `label l_end`".
  a goto elsewhere:          A4 (`label l_fin` then `label l_end`): "the end of a holder's body asserts the rows ... unless
                             it ends in `assert false`". A5 (`label l_fin` after `label l_end`): base rule, record 0067 item 15.
                             A12 (`goto l_fin` / `label l_fin` / `assert false` / `label l_end`, R4b's shape): lint ACCEPTS,
                             Silicon REFUSES ("Assertion false might not hold", line 71) [R]. Not a verifying variant.
  the label moved:           A6 (rows and `label l_end` at the top of the body, nothing at the real end), A6b (`if (false) {
                             assert false / label l_end }` at the top), A6c (the same at the end), A6d (the same, then
                             `label l_fin`): refused by the base's lint_leak_row_placement (lint_viper.py:6859 "the `label l_end`
                             ... is at the top level of its body", 6867 "between `label l_end` and the closing brace ... only leak rows").
  the rows moved:            A9 (after the label), A9b (after the goto), A9c (after the goto, `assert false` dropped), A11 (rows
                             and a goto in `if (false) { }`, the real goto bare), A13 (rows at `write / 4`): each refused by the
                             return rule ("a `return` of a holder asserts the rows ... just before this `goto`").
  fall-through:              A14, F4 (no goto, no `assert false`, bare `label l_end`), A15 (`assert true || false` above the label): refused.
  the goto hidden:           A7, F7 (`goto` and `l_end` on two lines), A7b (a tab), A8, F8 (`goto /* r */ l_end`), A8b, A8c (the only
                             `label l_end` inside a comment), A10 (`define gret() { goto l_end }`): refused (token stage, record
                             0067 items 15 and 17; A8b, A8c also by B1's rule: comments are not counted as the label).
  no return at all:          L1, L2 (`while (true) { }` then `assert false`), L3 (a backward goto): refused by the base ("`while`
                             loop without a `decreases` clause", "backward `goto`").
Control: A0 (the unedited file) lint-clean and "Silicon finished verification successfully" [R].
Why I think there is no verifying variant left [I]: with exactly one `label l_end` (B1's rule), the base pins it to the top level
with only leak rows after it, so the end is reached only through it; a `goto l_end` needs the run right before it; falling into
the label needs the run or `assert false` right above; a jump past that `assert false` has no label to land on. The closure
therefore leans on two things outside ro_body: lint_leak_row_placement (6859, 6867) and the token stage. See SF1 below.

---------------------------------------------------------------------------------------------------
(2) S1 TO S3 CLOSED, NOTHING OF THE ENCODER'S REFUSED IN MY SAMPLE
---------------------------------------------------------------------------------------------------
CL3's exhibits, snapshot lint [R]: S1 W1, W1c, W1d, W1e refused ("a store through a read-only block's address"); S2 X8 ("the global
facts row of the `requires` comes before the groups"), X9, X9b ("the rows of `GB_g__0` stand out of place"); S3 P7a, P7b, P7e, P7f
("names a read-only block in a place that is neither its group nor the contract's framed read"); P7c, Y1 still refused.
New S3 probes [R]: a guard row with `==> (false)` or `==> (loc(GB_K(), 0).v_int == 99)` (S3b, S3c), a raw cell beside a framed
read (S3e), `requires len(GB_K__0()) == 3` (S3f): refused.
Real files, one lint each, all "1 files clean" [R] (22 files): c2/vpr/tests/memory/const_array_{beside_mutable.c.c23,
beside_literal.c.c++20, contract.c.c23, holder_loop.c.c++20, global_list_forms.c.c23, static_local_recursive.c.c++20,
loop_calls_holder.c.c23, libc_strcmp.c.c23, constexpr_string.cpp.c++20, local_dynamic.c.c23, shared_callers.c.c++20}.vpr and
c2/st/ro_{contract_read, inv_read, mix_mutable, lit_write2, local_own, lend_conflict, strlen_array, contract_oob, two_sites,
static_rec, no_main}.vpr (stores, mutable arrays beside, loops, contract reads and the `__wf` guard row among them).
The lint-owner's corpus counts (c2/st 4588, c2/vpr 11848 clean) are NOT reproduced: 22 files are a sample.

---------------------------------------------------------------------------------------------------
(3) NOTHING IN THE DIFF WEAKENS AN OLDER RULE
---------------------------------------------------------------------------------------------------
[I, by reading `git -C W diff refs/tmp/m4.6-s6-cl3 refs/tmp/m4.6-s6-cl4 -- scripts/lint_viper.py scripts/lint_mutate.py`]
lint_viper.py: every hunk adds a refusal or is a move. ro_scan_rows: one new `elif` after the permission-row test, before the
same `i += 1`. program_start and the holder's `requires`: new `add` calls only. ro_body labels: `len == 1 and not in exits`
became `!= 1: add / elif not in exits`, a superset. The store: the old condition (a name in the lhs, or the leading identifier
tainted) is contained in the new one (a name in the lhs, or any identifier of the lhs tainted), plus the new "not a local"
refusal. ro_strip_reads is the chain code of ro_body_line_problem moved out, same text rules, same message, same early return.
lint_mutate.py: six classes added, nothing removed.
[R] test_lint_viper.py: the diff removes no line (137 added). test_lint_mutate.py: the class count 20 -> 26 and the two count
tables extended; every older count unchanged. The five new ReadOnlyBlockTests: "Ran 5 tests in 2.817s OK" from the snapshot.
The other six files of the `-- scripts` diff (check.sh, check_parts.py, ci_profile.py, ci_toolchains.toml, test_check_parts.py,
test_run_tests.py) are byte-identical to HEAD [R: git diff --quiet] and are the nightly-split commits, not the lint-owner's: NOT read here.

---------------------------------------------------------------------------------------------------
BLOCKING
---------------------------------------------------------------------------------------------------
None.

---------------------------------------------------------------------------------------------------
SHOULD FIX
---------------------------------------------------------------------------------------------------
SF1. B1's test has no twin for the moved label. A6, A6b, A6c, A6d are refused only by lint_leak_row_placement (lint_viper.py:6859,
    6867); ro_body (19923) checks neither that `label l_end` is at the top level nor that it is last. The new test's twelve twins
    (renamed, removed, a second label; read in the test) all die on the count [R]. A change to record 0067 item 15's rule would reopen B1 with every
    ReadOnlyBlockTests case still green. Fix: three twins (NEW/A6_g_rows_and_label_at_top.vpr,
    A6b_g_assert_false_label_in_dead_if_at_top.vpr, A6c_g_dead_if_with_label_at_end.vpr), or the two conditions in ro_body.
SF2. RO5 (CL3's S1 rule) taints by assignment only. NEW/S1a_g_store_through_alias_by_if.vpr: `var al__0: Ref`, then
    `if (al__0 == loc(block_of(ga_K__0), offset_of(ga_K__0) + 0)) { al__0.v_int := 9 }`: lint ACCEPTS [R]; Silicon REFUSES
    ("insufficient permission to access al__0.v_int") [R]. Same weight as CL3's S1: no share above write / 2, so not blocking; the
    rule's text ("no function writes a `const` array") is held there by the permission, not by the lint. Either say so in the rule
    or refuse a Ref local compared with a tagged block's cell in a branch or loop head.
SF3. CL3's S3: the guard row is accepted in any clause of any method but `program_start`, not only in a `__wf` method's `requires`, which is
    the one place the report and ro_guard_row's docstring name. NEW/S3a_g_guard_row_in_holder_ensures.vpr (`ensures (guard over
    loc(GB_K__0(), 0 + res)) ==> (res == res)` in the holder f_g__0): lint ACCEPTS, Silicon verifies [R]. The row says nothing of
    the block's cells (the consequent is `<ident> == <ident>`, the guard bounds an index), and a bodyless `ensures` stays refused
    [R: Y4 below], so no criterion is met. Fix: accept it only where `d.name.endswith("__wf")` and `kw == "requires"`.

---------------------------------------------------------------------------------------------------
NOTES
---------------------------------------------------------------------------------------------------
N1. R4b and A12 stay lint-clean and Silicon-refused [R]: the lint-owner's item 3.1 as reported. No rule pins a holder's goto
    targets; I found no verifying variant (see (1)).
N2. NEW/S3d_g_requires_framed_read_wrong_value.vpr (`requires <framed read of K[1]> == 99`, where program_start says 9): lint
    ACCEPTS [R], Silicon REFUSES at the caller ("The precondition of method f_g__0 might not hold") [R]. This is the form a user's
    contract writes, proved by each caller: as designed.
N2b. The guard row in a bodyless method (CL3's Y1 file, its `ensures` replaced): NEW/Y4_bodyless_ensures_guard_row.vpr is refused,
    "a bodyless method's `ensures` is assumed, and this one states a fact about a read-only block" [R]; as a `requires`
    (NEW/Y5) the read-only rules are silent [R] (the two messages left are the exhibit's missing trusted tag): a caller's obligation.
N3. test_lint_mutate.py's new test loops over each class's mutants of emitted_ro_chain.vpr without asserting the list is not
    empty (only `ro-group-moved` has an assertTrue). Today the lists hold 2, 2, 3, 2 and 4 mutants [R], so it is not vacuous; a
    class that stopped generating on that file would pass. The counts test pins emitted_ro_two_blocks.vpr only.
N4. The N1 test asserts `found or tokens` per variant: a variant the lint itself came to refuse would no longer show that the
    token stage ran. `assertIsNone(error)` is the only other evidence in that test [I].
N5. The snapshot's lint is not W's working tree's: `git -C W diff refs/tmp/m4.6-s6-cl4 -- scripts/lint_viper.py` is +46 -7 (Part
    H's character views, ARRAY_VIEW_SUFFIXES and the `calloc` zero row) [R]. This verdict is for 8c966340; those lines are unread.
N6. Weight of B1's shape [I, not checked against part-c2-vir.md]: a holder's `ensures` carries its groups (pinned: `got != want`)
    and Silicon exhales `acc(..., write / 2)` at the end of the body whatever the body asserts, so a dropped return run is a
    failure of record 0067's positive identification, not by itself a program that verifies while giving a group away.

---------------------------------------------------------------------------------------------------
NOT RUN / NOT READ
---------------------------------------------------------------------------------------------------
The corpus lints (c2/st, c2/vpr), test_lint_viper.py as a whole (only the five new tests), test_lint_mutate.py,
test_viper_tokens.py, lint_mutate.py over part_c2, mutcheck.py, lintcmp.py: the lint-owner's counts (4588, 11848, 2460 tests, 75
tests, 121 tests, 11 killed, 0 clean mutants, 0 newly refused) are NOT reproduced. The base lint (cfe85aa1) was not run on my
new files: the criterion-4 comparison rests on reading the diff. CL3's S4 (a pointer global given a tagged block's address) is
untouched by the fix and still not reproduced; settled by one hand-written file through the lint and Silicon. Not attacked: the
S2 order rule beyond CL3's three exhibits, the six new `ro-*` classes' mutants as Viper (a `ro-label-removed` mutant keeps a
`goto l_end` with no label, which Silicon would reject as ill-formed [I]; the lint's refusal is what the class tests).
Processes: every lint, Silicon and unittest run of mine has ended (pgrep empty). Nothing written into the repository or either
audit worktree (no __pycache__ under A/scripts; all files under the scratchpad).
