BLOCKING 4 (three in change 2, the negated quantifier's rule; the fourth is older than this diff, in the positive rule's reading that the new rule reuses, on an assumed clause; change 1, the string-call relaxation, has none)

# Soundness re-read QL: the Viper lint's two changes of M4.6 session 3 (q2 492f9feb to ql1 45f7271d)

W = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, Q = `W/build/m4.6/s3/auditor-ql` (all my
scratch). The lint under test is `W/scripts/lint_viper.py`, whose sha256 (4d4bab30...) is that of
`refs/tmp/m4.6-s3-ql1:scripts/lint_viper.py`. The oracle is `Q/basetree/scripts/lint_viper.py` (`git archive
31ca9b27 scripts`). Every lint run was `CERASTES_JOBS=1 PYTHONDONTWRITEBYTECODE=1`, one at a time; Silicon one at a
time with the driver's arguments (`Q/sil.sh`). Time used: 12:47 to 13:18 EST.

| question | result |
|---|---|
| change 1: a foreign call between the binding and the string call lets a wrong program verify | no (by reading, and two Silicon runs: the callee's `requires` fail at the call) |
| change 1: Audit BL's guarantees for the string call itself | still enforced (48 tests, 8 probes); one row-side loosening, harmless (note 8) |
| change 2: the negated text on another kind of line, or another spelling of the negation | refused (tests; probes n15 to n17) |
| change 2: the guard | **not identified**: blocking 1 |
| change 2: the quantifier under the `!` | **two readings wrong for a negated quantifier**: blocking 2 and 3 |
| the same reading in the old positive rule | **an assumed `ensures` that is `false` passes both lints**: blocking 4 (not this diff's) |
| the lint refuses the encoder's own output | yes, two guard shapes (should-fix 5) and three self-test programs (should-fix 6) |

## Blocking

Items 1 to 3: each is a pure function's `ensures` line that the base lint refuses and the new lint admits (whole file clean through
the CLI, with the encoder's own map, `Q/n/cli-new.log`; the base refuses each at its line, `Q/n/cli-base.log`), that
the lowering never prints, and that says less than the C clause. The Silicon files in `Q/sil/` are the same clause
with the function's body replaced by one that breaks the C clause: the faithful text fails, the admitted text
verifies.

1. **The guard is not identified as the lowering's `(!L)`: it need be neither one parenthesis nor a negation, and
   the lint's reading of an unparenthesized guard is not Viper's.** `scripts/lint_viper.py:13276` (the clause is cut
   at the top-level `==>` of the raw text) and `:13292-13299` (the guard is any text of the formals, `result`,
   `true`, `false`, numbers and operators).
   - `Q/n/n04_guard_ternary_unparenthesized.vpr:40`, `ensures result ? true : false ==> (!(forall q0: Int :: ...))`.
     The lint reads `(result ? true : false) ==> (...)`; Viper's `?:` binds loosest, so the clause is
     `result ? true : (false ==> (...))`, a tautology. Silicon: `d0_faithful_body_false.vpr` (the emitted clause, body
     `false`) "Postcondition of pf_all_nonzero__0 might not hold"; `d1_guard_ternary_body_false.vpr` "finished
     verification successfully", with Silicon's own remark that the quantifier's body is dead code.
   - `n01` `(false) ==>`, `n02` `(true) ==>`, `n03` `(result) ==>` (the `!` lost), `n06` `(p_i__1 == p_n__2) ==>`,
     `n12` `((!result) && false) ==>`: all clean. With `(false)` the clause is empty; with `(result)` it is the
     clause of `!r || !F`. This half is blocking by the briefing's rule only: a fix can pin the shape (one
     parenthesis, opened by `!`, closing at the end of the guard: 136 of the 137 negated clauses in `q/vpr`, `q2/vpr`
     and `q2/selftest` are that, the other is `negq_c23_round_trips`, item 6), never what `L` is.
   `n05` (`!result ==>`, the same meaning) and `n11` (the tail without its outer parenthesis, the same meaning) are
   also clean: the text is not held to the printer's parentheses.
2. **A top-level `?:` in the quantifier's body is read as part of the antecedent.** `scripts/lint_viper.py:13289`
   (`quantifier_problem`), `:13112-13128` (`carries_type_range` cuts the body at its first top-level `==>` and
   flattens what is before it by `&&`). `Q/n/n09_body_ternary_unparenthesized.vpr:40`,
   `... :: { loc(block_of(p_a__0), q0) } (0 <= (q0 - offset_of(p_a__0))) && ((q0 - offset_of(p_a__0)) <=
   18446744073709551615) && true ? false : true ==> (E)`: the lint sees the type range and `D ==> E`; Viper parses
   `(D && true) ? false : (true ==> E)`, false for every index of the type, so `!(forall ...)` is true and the clause
   is empty. Silicon: `d2_body_ternary_body_false.vpr` verifies. The positive rule reads the same way
   (`p09_positive_body_ternary` is clean under the base lint too, `Q/pbase/cli-base.log`); there the clause becomes
   `false`, which a function's `ensures` cannot prove; in an assumed clause it is item 4.
3. **The antecedent `D` is not pinned, and under `!` a weaker `D` is a weaker claim.**
   `scripts/lint_viper.py:13085` (`quantifier_tie_problem`: a type range whose subject is not the first binder's
   index is "not judged", and the ties of the other binders are then not read either), reached from `:13289`.
   - `Q/n/n41_two_binders_range_over_q1_tie_dropped.vpr:51`: the antecedent is only
     `((-2147483648) <= (q1 - offset_of(p_b__1))) && ((q1 - offset_of(p_b__1)) <= 2147483647)`, the tie
     `q1 == offset_of(p_b__1) + (q0 - offset_of(p_a__0))` gone. Clean. The clause now claims a pair of unrelated
     slots that differ. Silicon, body `(p_i__2 == p_n__3) || (a[i] == b[n - 1])`, the positive clause taken out:
     `e0_two_binders_faithful_wrong_body.vpr` "Postcondition of pf_all_same__0 might not hold";
     `e1_two_binders_untied_wrong_body.vpr` verifies. In C: `all_same` returns false for `a = b = {1, 2}` and its
     `ensures r || !cerastes_forall(...)` is accepted.
   - `n07` (the range over `(q0 - q0)`), `n10` (over `((q0 - offset_of(p_a__0)) * 0)`), `n42` (two binders, the
     range over `(q0 - q0)`, no tie): clean. The witness may then be an index outside the bound variable's type.
   For a positive clause the same looseness (`p07`, `p41`; `p07` clean under the base) errs to the stronger claim in
   a proven position, which is why the old rule could leave it; the record's own text ("`D` ... stays inside the
   negation, so the clause claims a witness `i` of the bound variable's type") needs `D` exact here. `n08` (the
   range of `__int128` for a `size_t` variable) is clean and cannot be otherwise: the Viper text does not hold the
   type. Refused, as they should be: no type range (`n14`), the range under `|| true` (`n13`), the tie dropped with
   the range kept (`n43`).

4. **Not this diff's, found through item 2: the same misreading on an assumed clause passes the base lint and the new
   one, and `assert false` then verifies.** `scripts/lint_viper.py:13112-13128` (`carries_type_range`), `:13041`
   (`quantifier_tie_problem`), both in the base at 31ca9b27. `Q/t/t1_trusted_ensures_body_ternary.vpr:127`
   (`W/build/m4.6/s3/q2/vpr/tests/memory/forall_trusted_decl.c.c23.vpr`, the bodyless trusted `f_fill_nonneg__1`,
   map untouched): `ensures forall q0: Int :: { loc(block_of(p_a__0), q0) } ((-2147483648) <= (q0 -
   offset_of(p_a__0))) && ((q0 - offset_of(p_a__0)) <= 2147483647) && true ? false : true ==> (E)`. Clean under both
   lints (`Q/t/cli-new.log`, `cli-base.log`). Viper reads `(range && true) ? false : (true ==> E)`, so the caller
   assumes `false` at every index of the type. Silicon, with `assert loc(block_of(t__3), offset_of(t__3)) != null`
   and `assert false` written after the call at line 80: the emitted file fails at `assert false`
   (`Q/sil/t3_trusted_faithful_assert_false.vpr`), the changed one "finished verification successfully"
   (`t2_trusted_ternary_assert_false.vpr`). It is Audit BL's item 1 in kind (a regrouped row on a clause that is
   assumed). Counted because it meets the briefing's rule; whether it holds this change or goes to its own fix is
   the orchestrator's. A candidate that would close items 2 and 4 together (not tried): the body of a user quantifier is exactly one top-level
   implication whose antecedent is one parenthesis (`one_top_implication`, as the string rows got), with no `?` at
   depth 0.

## Should fix

5. **The lint refuses the encoder's own output for two guards.** `scripts/lint_viper.py:13292-13299`. Frozen q2
   (`W/build/m4.6/s3/frozen/q2/cerastes`, `--cerastes_verify_selftest=silicon_timeout`, C++20) accepts
   `ensures r || (i < n && a[i] == 0) || !cerastes_forall(nz_at, a, i, n)` (`Q/enc/g1_guard_reads_heap.c`) and
   `r || is_zero(n) || !cerastes_forall(...)` (`g2_guard_pure_call.c`); the lint refuses line 40 of both ("the guard
   holds ... a heap read"; `Q/enc/cli-new.log`). `g3` (`(n & 1) == 0`, printed `% 2`) is clean. Fail closed for
   `check.sh` at the first test or doc example of the shape. Either the encoder refuses such an `L` or the rule
   admits it; not determined whether the two programs verify (no Silicon run).
6. **Three self-test programs are refused at ql1.** `negq_c23_round_trips.vpr:43, 44, 79`,
   `negq_guard_formal.vpr:41`, `negq_guard_formal_fail.vpr:41` in `W/build/m4.6/s3/q2/selftest`
   (`Q/corpus/q2-selftest.log`: 6 problems in 32 files); the cases are still in
   `src/viper/selftest_cases67.inc:180, 233, 241` (tree and ql1), and `scripts/check.sh:122` lints
   `build/vir-selftest/*.vpr`. The lint-owner's report 2 lists them as open decisions; they are open at ql1. Not
   determined: whether the current build prints these files as q2 did.
7. **The lint does not ask for the framing row of a quantified `ensures` in the `__wf` method** (not this diff's:
   the positive twin `p30` is clean under the base lint too). `Q/n/n30_wf_framing_row_dropped.vpr` (line 73 of
   `neg_converse_only.vpr` and its map entry removed) is clean. The record rests the negated clause on that row ("a
   negated quantifier could take such a default as a witness only where a framing row fails, and that row is
   reported"), so a lowering that dropped it would pass the lint.

## Notes

8. Change 1, the row side. `_string_call_follows` (`scripts/lint_viper.py:17458-17481`) now passes over string calls
   that do not use the ghost, so copies of a call's NEW-T and NEW-N rows may stand above an earlier call's binding
   (`Q/s/s06_...vpr` clean; the base refuses it). They are `assert`s over a temporary not yet bound: they can only
   fail.
9. Change 1, the wording. "No call that names the ghost or the pointer" protects the two locals, not the array: a
   call over another temporary bound to the same array (`clobber(b) + my_strlen(b)`) is the lowering's own text and
   is admitted, as designed. What holds the string call is Silicon's check of the callee's four `requires` rows
   (B5, unchanged) in the heap of the call, which fix the ghost uniquely. Silicon, `str_calls.vpr` cut to
   `f_call_then_len__3` (`Q/sil/x0_...` verifies): a cell below the terminator zeroed between the rows and the call
   (`x1`) fails at the call, "precondition of method f_my_strlen__0 ... != 0"; the terminator overwritten (`x2`)
   fails at the call on the terminator row. The category is then the call line's `internal`, as BL2's note 9 said.
10. Change 1, probes (`Q/s/cli-new.log`): the foreign call right below the binding (`s01`), an allocation call
   (`s02`), a `__wf` method's call (`s03`), the caller's own call (`s07`) between the rows and the call are clean;
   a second string call through aliases of the pointer and the ghost (`s05`) and a heap write (`s08`) are refused.
   Not determined whether a `__wf` method's call is refused anywhere else in a body by another rule; it has no
   `ensures`, so it can only check.
11. `n18` (`true ? false : !result ==> ...`) is clean and is the clause `false`: fail closed, the same misreading as
    blocking 1.

## Reproduced

- `test_lint_viper.py StringAtomTests NegatedQuantifierTests`: 48 tests OK, 246.8 s (`Q/tests.log`).
- New lint, CLI, the files that hold `!(forall q`, `sl_` or `str_fz_`: `q2/vpr` 286 files clean, `q/vpr` 262 clean,
  `base/vpr` 212 clean, `q2/selftest` 32 files with the 6 problems of item 6 (`Q/corpus/*.log`). A file with none of
  the three texts cannot change under this diff.
- The base lint refuses `str_calls.vpr` (11 problems) and the new one admits it.
- No `!(forall q<j>` or `!(forall s<j>` outside a line `  ensures ` in the four directories (grep): 0, 50, 74 and
  13 files hold one.

## Not reproduced

The full directories (`q/vpr`, `q2/vpr`, `q2/selftest`, `base/vpr`: only the subsets above); the whole
`test_lint_viper.py` (2354), `test_lint_mutate.py`, `test_viper_tokens.py`; the lint-owner's weakening runs
(`negmut.sh`, the five mutants of report 1); Audit BL's and BL2's 100-odd programs (their scratch directory no
longer exists; the test classes' twins ran instead); the lint-owner's 25 scratch programs.

## Disclosure

I wrote nothing in the repository: no new `.pyc` under `scripts/`, and `scripts/lint_viper.py` still has the sha256 of
ql1. During my run another session changed `scripts/test_run_tests.py` and added
`scripts/testdata/library_fixture/include/lib_byte_*.h` and `lib_restrict_*.h` (none of my commands writes there). All files of mine are under `Q/` (`gen_n.py`, `gen_s.py`, `gen_sil.py`, `gen_t.py`, `sil.sh`, `n/`, `s/`, `sil/`,
`enc/`, `t/`, `pbase/`, `corpus/`, `basetree/` with three symlinks, `tmp/`). No process of mine is running. A lint over
`q2/vpr` (pid 539830, started 12:53 by another session, relative script path) and two JVMs of others ran beside my
runs; I did not touch them.
