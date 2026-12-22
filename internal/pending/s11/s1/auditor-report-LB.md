# Audit LB (S11 session 1): the lint's diff of Part B

Auditor (fresh instance), 2026-12-22 04:02Z to 04:23Z (21 of the 30 minutes). Scope: `git diff 053f1695 5b5589be -- scripts`, read in
`S/audit-lb-wt` (its `scripts/lint_viper.py` is sha256 916b80cb..., the same as the working tree's). S =
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1`. Probes, scripts and logs: `S/audit-lb/`.
All lint runs in-process (`lint_vpr`, `CERASTES_JOBS=1`, no token JVM); oracle `S/base-wt/scripts/lint_viper.py`.
Five direct Silicon runs, one at a time, each under `setsid --wait timeout`; nothing of mine is running.
[R] = read in code or in output I produced; [I] = inferred.

## Verdict: the diff passes, with one should-fix in its tests. Blocking list for the diff: empty.

One finding (F1) meets the letter of the briefing's blocking test (lints clean, a must-fail `leak` twin verifies) but is
**not the diff's**: the base lint accepts the same mutant on base text. The orchestrator decides what it blocks.

- Of 59 mutants on real text, 50 are refused. The 9 clean ones: five offset-zero forms (F1; two in `m1.py`, three in
  `sil/`), and four that rewrite the invariant and the row alike (the exemption is still what the invariant carries;
  Silicon's to judge) [R].
- The diff accepts one thing the base refused: the leaf `(O != null) ==> (block_of(P) != block_of(O))` in a `kt` term, and
  only when the whole term is the text of its own loop's token invariant [R, code and mutants].
- The new rule refuses nothing in 6 shapes the corpus lacks nor in audit B's 65 probe files (91 back-edge rows) [R].

## Findings

**F1. should fix, older than S11 (not opened by this diff): the binding stops at `offset_of(P) == 0`.**
`carried_binding_problem` skips every term that is not of the `kt` family (`S/audit-lb-wt/scripts/lint_viper.py:5510`),
and `forperm_exemption_problem` (5476) takes any guards beside `offset_of(P) == 0`. So a back-edge row with the extra
disjunct `|| ((offset_of(X) == 0) && (t == loc(block_of(X), (-1))))`, X the pointer of a block the loop drops, lints clean
and the leak is gone [R]:

| Text | Twin (expect) | Input | With the disjunct: lint | With the disjunct: Silicon |
|---|---|---|---|---|
| base corpus, `S/base/vpr` | `tests/memory/negative/heap_loop_carry_and_leak.c` (`leak @ L28`) | exit 1, the row of line 168 | BASE 0 problems, NEW 0 | **exit 0, verified** (`sil/old_door.slog`) |
| Part B, `S/b1/vpr` | `tests/memory/negative/heap_loop_null_root_two_nulls_dropped.c` (`leak @ L40`) | exit 1, the row of line 339 | NEW 0 problems | **exit 0, verified** (`sil/door.slog`) |

The same disjunct written as a `kt` term is refused by the binding (`sil/kt_t.vpr`) [R]. A fifth run, the second twin as
`frozen/base` emits it with the disjunct (`sil/base_door.slog`; BASE 0 problems, NEW 0): exit 1 with one error at line 243,
base's own `permission` at the call, which Part B removes; no leak error. No emitted text has this shape; it
is what the lint would not catch if the lowering ever wrote it. The docstring of the new rule names the limit. A backlog
row: bind an offset-zero term of a back-edge row to the loop's carrier clause, as the `kt` terms now are.

**F2. should fix (the diff's tests): the one-group check on the invariant's guard has no must-fail test.**
`lint_viper.py:5514`, `_strip_wrap(m.group("g")) != m.group("g")`. Removed, the three new test classes still pass
(`weaken_lb.log`: "g need not be one group: OK") [R]. It is load-bearing: on `heap_loop_null_root_local.c.c23.vpr` with
both lines rewritten (`m7.py`)

    invariant (v_q__2 != null) && (v_o__0 != null) ==> (block_of(v_q__2) != block_of(v_o__0)) ==> acc(loc(block_of(v_q__2), (-1)).tok, kt_h2__0)
    row term  ((v_q__2 != null) && (v_o__0 != null) ==> (block_of(v_q__2) != block_of(v_o__0)) && (kt_h2__0 > none)) && (t == loc(block_of(v_q__2), (-1)))

the committed lint refuses (1 problem) and the lint without the check is clean (0 problems, whole lint) [R]. Viper reads
the invariant as carrying q's token only when both roots are non-null and apart, and the row as exempting it whenever
`v_o__0 == null` [I: precedence of `==>` below `&&`; Silicon not run on this pair]. Add this pair as a test.

**F3. note: the end anchor of `CARRIED_INVARIANT_RE` (5492) has no test either** ("invariant regex end anchor off: OK").
I found no text it lets through that carries less than the row exempts [I]; a trailing `&& true` on the invariant is
refused today [R, `m1.py`].

**F4. note: the admission is sound only with the binding.** The family reads `A && (O != null) ==> (...)` as a conjunction
(`_and_leaves` splits `&&` beside a top-level `==>`); Viper reads an implication. The row-only mutants "unparenthesised
implication" and "term unparenthesised at the top" pass the family and are refused by the binding's exact text alone [R].
So the fallback in `S/briefings/lint-owner-c.md` ("leave the binding out") must never be taken. With the implication
unparenthesised inside one group in both the invariant and the row, the lint is clean (base: refused): the exemption is
still the invariant's guard, text for text [R lint; I soundness; Silicon not run].

**F5. note: T-L.** Recomputed from the lint-owner's raw logs (`S/lint-owner-c/silicon/*.slog`, `redo/silicon/*.slog`): 26
valid first runs (19 the same error lines, 7 more) and 5 redone (4 the same, 1 more): **31 of 31, no input error line
missing** [R]. Report 3 calls `loop_escape_store` "a positive case", but its input's own run reports 1 error
(`input.vpr@522`, `t__11.d_int`) and its six mutants the same one: not determined which is right (the case's expected
verdict in `selftest_cases*.inc` settles it); either way those six say nothing about the mutated site. One clean
token-place invariant mutant checked by hand (`st__s11b_cell_beside_null_part_leak` L195): its method has no back-edge
row, so nothing binds it and Silicon reports one error more; the classification is right. The other 56 not checked singly.

## What I ran

1. **Row-only and invariant-only mutants** on `S/b1/vpr/tests/memory/heap_loop_null_root_local.c.c23.vpr` (`m1.py`),
   NEW lint: refused: the wrong root in both places (binding); own root; the alias dropped (binding; base clean); alias
   `true`; consequent `true`; `== null`; `||` for `==>` and for `&&`; consequent `==`; `P != null` dropped; `kt > none`
   dropped; another place's `kt_`; `ktv_`; `>= none`; another grouping; an extra `kt` disjunct; an extra unguarded
   disjunct; the old alias in the row only (binding; base clean); invariant narrowed, `&& false`, another amount, `none`,
   another pointer, removed, twice, nested or prefixed implication, trailing `&&`; a statement after the row; the row
   moved up. Clean: the two offset-zero forms (F1) and three consistent rewrites of both lines (Silicon's to judge).
2. **Other loops** on a probe of mine (`p/q1.c`, emitted by `frozen/b1` with the no-Silicon hook, `m2.py`): two loops and
   nested loops, a row with the other loop's `kt_`, an invariant narrowed while the row equals the other loop's guard,
   both with the `kt_` renamed: 8 of 8 refused; the consistent control clean.
3. **vlibc** (`S/audit-b/out/w8.b1.c23.vpr`, `m6.py`): `ktv_` for, beside and as the amount test, the `ktv` invariant's
   guard, another place's `kt_`: 5 of 5 refused.
4. **Correct text** (`out/q1.{c23,c++20}.vpr`): two loops, nested loops, `continue` and `break`, a loaded root, a global
   root, `main`: 0 problems, 8 `kt` rows per mode. Audit B's 65 `b1` files: 48 clean, 0 problems of the new rule, 33 of
   older rules in 17 files (the type-witness and `forall` limits and `w11`'s owner term, as in reports 1 and 2).
5. **Weakenings** (`weaken_lb.py`, the lint-owner's 11 and 8 of mine, the three new classes): 16 fail a test; the control,
   F2, F3 and one tightening pass. `has_offset_zero` in 5510 is redundant (such a term is never of the `kt` family).
6. `scripts/testdata/s11b/null_root_{local,loaded}.vpr` are byte-identical to `S/b1/vpr`'s c23 text [R].
   `VIR_CASES_MIN=4838` is the count `S/b1/st.log` states [R of that log; self-test not re-run].

## Not checked
The whole `test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py`; any whole-corpus lint; Silicon on the
pairs of F2 and F4; `do`/`for`/`goto` loops and predicate loops; the four reshaped tests' new text (not emitted anew).

## Other
- A whole-corpus lint over `S/b1/vpr` runs from `S/audit-lb-wt` (shell 3630301 from 04:02Z, python 3692432 and java 3692492
  from 04:11Z, children of the orchestrator's process, still up at 04:22Z): not started by me, not touched. `S/b1/vpr` still holds the four tests' old text, so it will show 8 problems.
- I wrote only under `S/audit-lb/` and this report and state file (`build/` is ignored); both worktrees' `git status`
  are as I found them.

## Closure (2026-12-22 04:38Z to 04:43Z): passed

Scope: `git diff 5b5589be -- scripts` in the working tree (`S/lint-owner-c/lb.diff` is byte for byte the tree's diff of the
two scripts). Scripts and logs: `S/audit-lb/closure.py`, `closure_f4.log`, `sil/prec.vpr`, `sil/prec.slog`. One Silicon
run (10 s); nothing of mine is running.

1. **No code of the lint changed** [R]. `scripts/lint_viper.py`: the syntax trees of the commit's text and the tree's are
   equal once docstrings are blanked, and differ with them; the 4 changed lines are the docstring of `null_tested_alias`
   (5427 to 5429). `scripts/test_lint_viper.py`: 15 lines added, three tests in `CarriedExemptionBindingTests`.
   `scripts/check.sh` equals the commit's. The diff's stat also lists `scripts/testdata/s11b/` as deleted: the four files
   are untracked in this tree and each is byte-identical to the commit's, so nothing is lost; they must be added with the
   commit.
2. **The F2 and F3 tests fail when their check is removed** [R]. The three classes on the tree's lint: 19 of 19 OK.
   Without the one-group check (5516): 1 failure, `test_a_guard_that_is_not_one_group_is_refused`. Without the end anchor
   of `CARRIED_INVARIANT_RE`: 1 failure, `test_a_conjunct_after_the_token_invariants_permission_is_refused`. Each fails
   that test and no other.
3. **The docstring's statement of F4 is right** [R], clause by clause:
   - "the family's reader splits `&&` beside a top-level `==>`": `_and_leaves` of
     `((v != null) && (o != null) ==> (block_of(v) != block_of(o)) && (kt_h0__0 > none)) && (t == ...)` gives the four
     leaves `v != null`, `(o != null) ==> (...)`, `kt_h0__0 > none`, `t == ...`, and `carried_term_family` says `kt`.
   - "Viper reads that text as an implication": `sil/prec.vpr`, `(a && b ==> c) == ((a && b) ==> c)` and
     `!a ==> (a && b ==> c)` verify; `(a && b ==> c) == (a && (b ==> c))` is the one error (exit 1, line 9).
   - "only the binding's comparison of the whole text refuses it": the two row-only mutants of
     `heap_loop_null_root_local.c.c23.vpr` (the implication unparenthesised inside the guard's group; the term
     unparenthesised at the top) give 1 problem each on the tree's lint, the binding's, and 0 problems on the same lint
     without the call of `lint_carried_exemptions`. The new F4 test passes on the tree's lint and fails with the binding
     off and with its exact-text comparison off.
   - Note, no change asked: "so neither goes without the other" says more than soundness needs. The admission must never
     go without the binding; the binding without the admission only refuses (fail closed).

Not run: the whole `test_lint_viper.py` on this text (the three classes only), `format.sh --check`, any corpus lint.
