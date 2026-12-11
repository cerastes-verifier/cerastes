# Audit B3, report 7 (M4.5f3 session 2): the lint's fixes after Audit B2 (scoped re-read)

Audited: `scripts/lint_viper.py` at `refs/tmp/f3-b3l2` = `4f20915f`, byte-identical to the session worktree's file (sha256 `bf845111ee24`);
before the fix `b7dd6690` (`61acce28662e`), base `7deedf9e` (`12c35576df28`) [R: `sha256sum`, `git show`]. Probes and outputs:
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s2/audit-b3/` (`AB3/` below). [R] = read or run by me; [I] = inferred.
"Final" = the fixed lint, "b3l" = the lint before the fix, "base" = `7deedf9e`.

## Verdict

- **Blocking: none.** No fix weakens a refusal in a way that changes a verdict; issue 1's weakening is closed.
- **Should fix: 2, both fail closed or cosmetic, neither changes a verdict of the tool.**
  1. **New, made by the fix of issue 1:** the guard-copy exception is too narrow. The final lint refuses the encoder's real output for a
     correct, verifying program (a `pure` function of two sequence arguments applied to getter applications); b3l accepted it.
  2. Issue 3's grammar admits a condition that compares constants only (`(0 < 1) ? a : b`), a shape the encoder never writes; `true ?` is refused.
- **Notes: 7.**
- Answers: (1) yes, per occurrence again, the exception positive, but see should-fix 1; (2) yes; (3) 95 of 95 `corp/` files clean, none still
  refused, one shape slips (should-fix 2); (4) one base refusal weakened elsewhere, positively the encoder's output (note 1); nothing else.

## Question 1: the `__wf` framing rows (`scripts/lint_viper.py:8619-8632`)

- **The eight deletions are refused** [R: `AB3/rerun_m.out`]: `w1d.drop2` and the seven of `wd.out` (`w1b` x2, `w1c`, `w2`, `w3`, `w4` x2), each
  with "has no row `prior ==> ...`"; b3l accepted all eight. `w1d.drop2` through the whole lint, token check included: 1 problem, the base
  lint's message [R: `AB3/full/w1d_drop2.vpr`].
- **All 151 saved mutants of Audit B2** (`audit-b2/lint/m/`) through b3l and final [R]: 126 refused by both, 15 clean in both (B2's notes 3, 4, 6
  and the identities), 10 newly refused (the eight above, `V04`, `V04b`), **0 newly accepted**.
- **Differential on the base's Viper** [R: `AB3/bd3.py`, `bd3.out`; B2's mutations plus four kinds of mine]: 164 base programs, 11032 mutants,
  each one the final lint accepts given to the base lint. Framing rows: 1244 deletions of a row `prior ==> (a == b)` and the 11 rows with the
  guard `false` (the kind B2's pattern skipped): every deletion refused. An integer application made the first argument of `sq_in(..) ? pf_(..)`,
  or written twice (3164 mutants): 0 accepted. Leak bounds, `forperm` chains, guards, defaults: 0 accepted that the base refuses. The only
  mutants the final lint accepts and the base refuses are 20 of one family, note 1. (5 base programs skipped: the F3 pair programs, whose base
  form b3l refuses identically.)
- **The exception is identified positively** [R: `AB3/i13.out`, on `seqb_stack_reverse.vpr:114`]: refused, the argument copy without `old`, a
  third occurrence in the then-branch or the else-branch, a range that is no literal, the guard doubled (`sq_in(X) && sq_in(X)`), the nested
  form, the twin as a prefix only, and one row dropped with the first occurrence dressed as a guard copy. `sq_in` is no name a user can write
  (`include/cerastes.h`, `src/backend/encode.cpp`: 0 occurrences) [R], so the shape is the encoder's own. Rows 315 and 316 deleted: refused.

## Issues

1. **should fix (fail closed, new): the exception does not fit every real file** (`scripts/lint_viper.py:8626-8630`: the copy must be
   followed by `, lo, hi) ? pf_(` and the same text right after `pf_...(`). For `seq_both(node_values(r), node_values(r)) == 1` the encoder
   writes `(sq_in(X, lo, hi) && sq_in(X, lo, hi)) ? pf_seq_both__3(X, X) : 0` and two rows `prior ==> (res == res)`; the lint counts four
   occurrences. [R: `AB3/v/i1_two_seq_args.c`: `verified`, exit 0; lint: base 13 problems (no sequence rules), **b3l 0, final 1**: "the contract
   applies a getter under the guard `res==res`, and `f_nodes_nil__2__wf` has no row"; the whole lint the same, `AB3/full/i1_two_seq_args.vpr`.]
   This settles B2's "not determined". No file of `b3/vpr` has the shape (0 lines with `sq_in(..) && sq_in(`), so the gate is green [R: `grep`].
   A sequence argument that is not the first (`pf(k, X)`) fails the same test [I: from the regex; not run, my two verifier runs were spent].
   Suggested: a guard copy is the first argument of an `sq_in(` conjunct of the condition of `? pf_(args)`, with the same text as one whole
   argument of that call. Twin: this file with a row deleted (refused), unedited (clean).
2. **should fix (small): a comparison of constants as a condition** (`scripts/lint_viper.py:7978-7979`: `boolean` takes any two integer
   expressions; arithmetic at `:7955` must read a leaf, a comparison need not). Lint-clean as whole files [R: `AB3/i13.out`, `AB3/m/i3_F1`,
   `i3_F2`, `i3_N1`]: `sq_one((0 < 1) ? c_div(U, 2) : 3)`, `sq_one((1 == 1) ? ... : 0)`, `(0 < 1) ? sq_cat(..) : sq_take(..)`; `true ?` in the
   same places is refused. No test pins it [R: `grep` of `scripts/test_lint_viper.py`]. That the front end folds such a condition is the
   lint-owner's stated ground for `0 + 1` [I]. No guard is bypassed: every leaf still needs its unit.

## Question 2: the value clause (`scripts/lint_viper.py:5363-5366`)

Yes [R: `AB3/i2.py`, 32 clauses, 0 unexpected]. A length is accepted against `5`, `0`, `2147483647`, either side; refused against `(-1)`, `-1`,
`-0`, another length, an integer getter (either order), `1 + 1`, `0x10`, `sq_len(sq_empty())`. Integer getters against a negative constant and
sequence clauses are unchanged. `V04` and `V04b` are refused at the predicate's line 73 with the new text [R]. The hunk adds a refusal only.

## Question 3: the getter's value (`scripts/lint_viper.py:7820-7868`, `7916-8011`)

- **`corp/`: 95 of 95 clean, none still refused** [R: `AB3/corp3.out`, `lint_vpr` of the final lint].
- **The unit table** [R: 41 direct probes, 0 unexpected]: accepted only in the named call, at the named position, with the call's default and
  `,` or `)` after it; refused, `sq_take(1, U)`, `sq_at(0, U)`, `sq_in(U, ..)`, `foo(1, U)`, `c_shl(U, 2)`, `xc_div(U, 2)`, a third argument, a
  missing one, a `bool` unit, an integer unit in `sq_take`, a unit after an operator, `[` as the opening bracket.
- **The grammar** [R: 90 direct values, 21 whole-file mutants; 4 accepted that I expected refused (should-fix 2, note 5), 1 refused that I
  expected accepted: a conditional whose else-branch is an unparenthesized unit, where the encoder's own nested form,
  `seqg_g10_nested_cond.vpr`, is clean]: refused, `[..]`, `++`, `Seq(..)`, `|..|`, `/`, `%`, `\`, unary minus, `==>`,
  `<==>`, `c_shl`, `c_and`, `sq_len` and `sq_at` inside a sequence value, `old`, `perm`, `acc`, `let`, a quantifier, `pf_`, a leaf of another
  object, a scalar pointee over a struct predicate, a bare leaf or another default over a nullable predicate, a `bool` leaf as an integer and
  the reverse, a count that is no literal or negative. Slips: should-fix 2, and note 5.

## Question 4: any other refusal weakened

Read hunk by hunk [R: `AB3/lint-fix.diff`, 208 lines]: the value clause only refuses more; the framing count only refuses more than b3l, and the
exception fires for a sequence application only (`:8564` refuses any other application written bare before a `,`) [R: 0 of 3164]; the unit table replaces "any call's last argument after a comma" by named calls. One
admission reaches a construct older than Part B: note 1. The test file: one assertion changed (the declared deviation, `+ 1` to `+ p_p__0`,
still a refusal), two tests renamed, the rest added [R: `git diff`, the `-` lines].

## Notes

1. **A base refusal weakened, positively the encoder's output.** In an integer getter's value the final lint accepts a unit written bare as an
   argument of `c_div`, `c_rem`, `c_udiv`, `c_urem`; the base and b3l refuse it [R: 20 of 20 differential mutants; 40 others of the family
   refused: `c_div(U)`, three arguments, `c_shl`, `foo`, `U + 1`, the sequence calls]. The b3 encoder writes exactly this:
   `AB3/v/i4_int_getter_div.c.c23.vpr:58`, `... ? 0 : c_div((p_n__0 != null) ? loc(member(p_n__0, 1), 0).v_int : 0, 2)`; base 1 problem, b3l 1,
   final clean, whole lint clean [R]. So the base lint refused real output there. The second argument bare is the same printer rule [I].
2. **Older than the diff, fail closed:** an integer application as a bare argument of `c_div` in a contract is refused by all three lints
   (`scripts/lint_viper.py:8564`). Real output, `audit-b2/w/w6_int_same_prior_twice.c.c23.vpr:56`, for `nodes_count(p) / 2` [R]. Same family
   as issue 3; the first such test turns `check.sh` red.
3. **Older than the diff: the lint requires no definedness row of a `__wf` method.** In the ten `seqg_*` fixtures every `assert` row of the
   getter's `__wf` can be deleted, 29 of 29, among them `2 != 0`, the overflow row of `+ 1` and the bounds rows of `sq_at`, `sq_take`,
   `sq_drop` [R: `AB3/i13.out`]. The base lint is the same: 500 such deletions accepted by both (278 in `f__wf`, mostly overflow rows, 222 in getters'
   and `pure` functions' `__wf`) [R: `AB3/bd3rows.py`]. So the operations issue 3 admits rest on rows only the encoder guarantees. Not run through Silicon.
4. The exception's name test is `endswith("sq_in(")`, with no word boundary: with `xsq_in(` or `hva_sq_in(` as the guard's call the whole
   lint, token check included, says "1 files clean" [R: `AB3/full/I1b_xsq_in.vpr`]; b3l's `lint_vpr` too. The count is unharmed (same guard, same
   state) [I], and `b3/vpr` has no other name ending in `sq_in` (3348 of 3348 are `sq_in(`) [R]. That an undeclared call passes the whole lint
   is older than the fix; Silicon would refuse the file [I].
5. Cosmetic, older: a literal is tested on text without whitespace, so `c_div(U, 2 2)` and `sq_len(g(l)) < 1 2` pass the lint [R]; neither
   parses as Viper [I].
6. Accepted and harmless [R]: `!!b`, arithmetic without the printer's parentheses, a unit guarded twice, `c_div(U, 0)` (the encoder's text
   for a division by a literal zero; its row is in `__wf`, see note 3).
7. Row 317 of `seqb_stack_reverse.vpr` (the explicit `sq_in` row) can still be deleted: B2's note 6, unchanged [R].

## Reproduced, and not

- **Reproduced [R]:** the identity of the three lints; the eight deletions; the 151 saved mutants; the differential (11032 mutants); the 95
  `corp/` files; issue 2 by 32 clauses; issue 3 by 131 direct probes and 21 whole-file mutants; four files through the whole lint.
- **Verifier runs: 2** (the frozen b3 binary `c4c6acb656cd`, no `run_tests.py` active at either): `i4_int_getter_div.c` (one `overflow` error
  of my own probe at line 22, beside the point) and `i1_two_seq_args.c` (verified).
- **Read, not rerun:** the lint-owner's final gate, all dated after the lint's last change: `b3/vpr` 10304 files clean, `b3/selftest2` 4384
  clean, `test_lint_viper.py` 2174 OK, `test_lint_mutate.py` 59 OK, `test_viper_tokens.py` 118 OK; its 55 source mutants.
- **Not determined:** whether `pf(k, X)` (a sequence argument that is not the first) is refused as issue 1 predicts; one run of such a
  program through the encoder and the lint settles it. Whether any real shape beyond the ten of `corp/` is still refused at the value line.
- **Not read:** the 15 new fixtures line by line (each with its map is byte-identical to Audit B2's real file, `corp/` or `w/`, 30 of 30
  [R: `cmp`]); `tests/`, `doc/`, `src/`.

Nothing of mine is running. I wrote only under `AB3/` and this file; no file of the repository changed.
