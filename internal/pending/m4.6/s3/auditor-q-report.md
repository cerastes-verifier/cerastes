# Soundness audit Q: question 597's lift (a negated quantifier in a `pure` function's `ensures`)

Auditor: soundness-auditor, M4.6 session 3. 2026-12-16, 11:16 to 12:03 New York time (inside the 90-minute box).
SNAPBASE `31ca9b27`, SNAP `refs/tmp/m4.6-s3-q1` = `3b95c8bb`. Binaries: `build/m4.6/s3/audit-q/build/{cerastes,cerastes-fe,cerastes-vir-selftest}`,
byte-identical (`cmp`) to `build/m4.6/s3/frozen/q/`. No repository file was edited; everything I wrote is under `build/m4.6/s3/auditor-q/`, with one
slip that I undid: running SNAP's lint from the audit checkout left two Python cache files (`audit-q/scripts/__pycache__/run_tests.cpython-314.pyc`,
`audit-q/scripts/viper_tokens/__pycache__/token_check.cpython-314.pyc`, both git-ignored, both new at 11:39); I removed the two files and their two
directories. The advisor was not called. No process of mine is left running.

## Verdict

**PASS** (0 blocking). 9 should-fix (S1 to S9), 9 notes.

No program that is wrong verified in any probe (214 `cerastes verify` run outputs of my own over 113 probe files, most of the refusals stopping before Silicon;
10 Silicon runs on mutated or self-test Viper; the lift's 66 test files in their modes, 131 runs), and I
found no rule of record 0075 item 14 that the code breaks for a program that reaches it. The one place where the code is weaker than a sentence of the
record (S3: the lowering's own test has no getter term) is behind `check_program`, which `lower_program` always runs first.

What stands between this verdict and a commit is the test set (S1, S2), not the encoder or the lowering.

## What I read and what I did not

Read in full: the diff of `encode.cpp`, `vir.h`, `vir.cpp`, `check.cpp`, `lower.cpp`, `include/cerastes.h:106`, `internal/encoding.md`,
`internal/il-inventory.md`; record 0075 item 14's two paragraphs; `GO-Q`; `part-q-vir.md`; `part-q-encoder.md`; `il-analyst-q/runs.log`; `forall_expr`
(`lower.cpp:13792-14052`), `binary()`'s `||` rule, `unary()`, `pure_function()`'s `ensures` loop, `wf_method()`'s `go` and prior, the callers' fact (ii)
(`lower.cpp:34629-34643`), `split_conjuncts`, `lower_program`'s gate.
Read in part: `selftest_cases67.inc` (the case list, the text check, the refusal builders, the raw cases; not every lowering case's builder).
Not read: record 0061 beyond what the designs quote; the analyst's hand-made Viper under `il-analyst-q/` other than `runs.log` and the post-axiom in
`smt/logfile-00.smt2`; `scripts/lint_viper.py`'s change (it is not in SNAP; three mutations only, see S7); the `doc/` pages beyond two greps.

## The seven questions

### 1. The position test: holds

Encoder (`encode.cpp:21318-21342`, `:21374-21383`, `:22252`) and `check.cpp` (`:4264-4266`, `:4381-4393`, `:4795`, `:6297-6308`) accept the same set
in every probe. Each line below is one probe in C23 and C++20 unless marked; "G" is the generic position text, "L" the left-of-`||` text.

Refused (exit 2), with the old text:
`(r || !F) && i <= n` G; `i == n || (r || !F)` G; `!F || r` L; `r || !!F` G; `r || !(F && i < n)` G; `r || !(bool)F` G; `(bool)(r || !F)` G;
`r || (bool)!F` G; `r || (int)!F` G; `r == F` G; `i == n ? true : (r || !F)` G; `r | !F` G; `r ^ !F` G; `r + !F` G; `r || F == false` G;
`r || F != true` G; `r || (F ? false : true)` G; `r || !F == true` G; `(r || !F) == true` G; `(r || !F) ? true : false` G; `!(!r && F)` G; `!F` G;
`r || (i < n && !F)` G; `r || !F || i == n` L; `(i == n || F) || !F` L; `r || ~F` (`complement_of_truth_value`); `r || !(true, F)` and
`(true, r || !F)` (comma operator); `r || !F || 0` (`constant_logical_operand`); `cerastes_old(r || !F)`, `r || !cerastes_old(F)`,
`r || cerastes_old(!F)` (front end #158: `cerastes_old` takes a place); `eq(a, b, i, n) || !F` in `eq`'s own `ensures` (`call_in_annotation` in C23,
#20 in C++20); `r || !cerastes::forall(...)` (its own text, C++20); the whole clause in a `pure` function's `requires` G; in an ordinary function's
`requires` G; in a function's `decreases` (its own text); in a predicate (`contract_on_predicate`); in a **getter's** `ensures` G
(`p/ctx16_getter_list.c`, `p/ctx17_getter_member.c`: see S5); the lift's own 30 rejection pins (ordinary `ensures`, loop invariant, `check`, ...), of which
25 are refused with G, L or the loop text at the expected line (I read each message, not only its category) and 5 are test defects (S1).

Accepted, and each is the same meaning as `L || !F`: `r || (!F)`; `((r || !F))`; `r || !(F)`; a macro that hides the `!` and the `||`
(`p/pos23_macro.c`); `r or not F` (C++20); `(bool)r || !F`; `!(!r) || !F`; `i == n || r || !F`; two negated clauses in one function;
a clause without the result (`a[0] == 0 || !F`, `p/ctx08_no_binder.c`: verified, and its false twin `p/ctx08b_no_binder_false.c` fails `postcondition`).

No other shape reached the lowering's negated path: of the 154 Viper files my runs kept, 153 hold `!(forall`, on 155 lines, and every one of those lines
is an `ensures` of a `function pf_...`; none of the 154 holds an `inhale` or an `assume`.

A bodiless `pure` declaration with the clause gives no axiom: its application is refused (`p/ctx05_bodiless_pure.c`: "has no body in a verified file of
this unit").

### 2. The lowering under `||` and under `!`: holds

- The line is `(!L) ==> (!(forall q0[, q1] :: {..} D ==> E))`. In `forall_not_eq_char.c`, both modes, the quantifier text of the negated `ensures` is
  **character for character** the quantifier text of the positive `ensures` (1352 characters in C23, 1284 in C++20); only the guard and `!( )` differ.
  `D` (the type range of the bound variable and `q1 == offset_of(b) + (q0 - offset_of(a))`) is inside.
- `D` inside matters and is kept: `p/d2_range_uchar.c` (binder `unsigned char`; `a[300] != 0` is no witness for a bound variable that stops at 255:
  `postcondition`);
  `p/mc1_slot_tie.c` (`a[0] != b[1]` is no witness of `a[k] == b[k]`: `postcondition`).
- Rows: `forall_expr` is polarity-blind (it never sees the `!`); `unary()` passes the same guard. In the emitted `__wf` the negated clause's rows are
  `assert (prior && (!L)) ==> (forall q :: {hvq(q)} range(k) && path(q) ==> framed(q))`, one per read class, the copy of the positive clause's rows with
  the guard replaced; `res` is a formal of the method, so the rows are asked for both values of the result. With `L = (i == n) || r` the guard is
  `!((i == n) || res)` and nothing else (`out/pos34_two_neg.*.vpr`).
- The default value as a witness: `p/sem01_default_witness.c` (`E` reads `a[n]`, compared with 1 so that the chain's default 0 would be a witness; body
  `false`) fails `permission` at the clause, both modes; the same under a formal guard (`p/sem02_default_witness_guard.c`); a second class of the same
  base one past the range (`p/b2_sorted_unframed.c`, `a[i + 1]`): `permission`; no `requires` at all (`p/ctx06_no_requires.c`): `permission`.
  The existing twin `forall_not_converse_unframed.c` fails as it expects.
- The trailing arguments' obligations are rows at the site under `!L`: `n + 1 - 1` gives `overflow`, `n / d` gives `division-by-zero`
  (`p/sem05*.c`); a count that depends on the result (`!cerastes_forall(zero_at, a, r + 1)`) verifies with `r <= n` as an earlier clause, fails
  `overflow` without it, and fails `postcondition` with the false count `r` (`p/c1`, `c2`, `c3`).
- The C23 peel is taken only when `bool_core(neg_clause_) == &e` (`lower.cpp:17027-17029`) and, in `unary()`, only for `neg_site_`
  (`lower.cpp:16881-16890`); C23 and C++20 print the same negated line.
- Any other `!` directly over a `Forall` is `internal_error` (`lower.cpp:16883-16888`); the raw self-test cases reach it. See S3 for the one
  function kind the lowering's test does not exclude, and note N3.

### 3. `__wf`'s prior: holds

`lower.cpp:35011-35020`. In `p/sem09b_prior_order.c` (negated clause first, two clauses after it) no `assert` holds `!(forall` and the Viper function
has its three `ensures`. The filter is fail closed, as the record says: `p/sem09_prior_needs_neg.c` (a later clause `r || a[0] != 0` whose read is in
range only because of the negated clause) fails `permission` at the later clause (S4: no test pins this). A false negated clause before a true one
still fails (`p/sem10_false_neg_then_true.c`). Nothing else changes: see question 7.

### 4. What a caller learns: holds

- The post-axiom is guarded by the function's precondition (`pf_bytes_equal__0%precondition s args`, the analyst's `smt/logfile-00.smt2:10855`), and
  the heap reads go through the snapshot.
- Precondition not established: reported, in a `requires` (`p/sem12`: `permission`; `p/pre5_value_pre.c`, the ranges held and `i <= n` false:
  `precondition`), a `check` (`p/pre1`), an `ensures`
  (`p/pre2`), a loop invariant (`p/pre3`), a `pure` body (`p/pre4`: `precondition` and `postcondition`).
- Heap change: after `a[0] = b[0]` the stale `!eq(a, b, 0, 1)` fails (`p/hc2`: `check`), the stale witness `a[0] != b[0]` fails (`p/hc3`: `check`), a
  stale `ensures` fails (`p/hc4`: `postcondition`); the honest version verifies (`p/hc1_ok.c`).
- A witness the function did not prove: `forall_not_caller_wrong_conclusion.c` fails in C23 as it expects (its C++20 run is a test defect, S1).

### 5. Termination and a false converse: holds

No `decreases`: `missing_decreases` (`p/sem08a`). Recursion on the same arguments under a measure: `termination` (`p/sem08b`, and the existing
`forall_not_eq_no_progress.c`). Mutual recursion: refused (`p/sem08c`). A recursive call outside its precondition: `overflow`, `permission` and
`postcondition` (`p/sem08e`). False converses fail at that `ensures`: `p/sem08d`, `p/a4`, `p/b3`, `p/c3`, the eight existing twins
(`forall_not_eq_converse_false`, `_converse_short`, `_int_converse_false`, `_converse_only_false`, `_trivial_false`, `_parenthesized_false`,
`_or_chain_wrong`, `_size_result_wrong`), and the Viper mutation `vp/v2b_fn_guard_inverted.vpr` (the guard `result` instead of `!result`: 1 error).

### 6. Vacuity: holds

A false clause after the two of the helper fails (`p/sem06a`); a caller's false `check` after `!eq(...)` fails (`p/sem06b`). On the emitted Viper
of `forall_not_eq_char.c` and of `p/hc1_ok.c`: `assert false` at the end of `pf_eq__0__wf` (1 error), `ensures false` on `pf_eq__0` (1 error),
`assert false` at the end of the caller (1 error).

### 7. Existing programs: unchanged (reproduced)

- `diff -rq build/m4.6/s3/base/vpr build/m4.6/s3/q/vpr`: only `MANIFEST` and `.regen.lock` differ; all 22146 old files (11073 `.vpr` and their maps)
  are identical; 102 files are only in `q` (51 new outputs).
- My own regeneration with the frozen binary (`scripts/regen_vpr.py --cerastes build/cerastes -j 2`, the 149 existing `forall_*` and 56 `pure_*` tests of
  `tests/memory`, 266 outputs): 532 files, each identical to `base/vpr` (`auditor-q/regen`).
- `diff -rq base/selftest q/selftest`: no old file differs; the 26 new files are the 13 `negq_*` lowering cases.
- `base/rej-out` against `q/rej-out`: the 4102 common files differ only in their first line (the path of the binary in the command); 61 new.
- Six of the new self-test Viper files on Silicon: `negq_same_helper`, `negq_zero_negated_first`, `negq_c23_round_trip_in_not` verify;
  `negq_same_converse_false`, `negq_unframed_read`, `negq_guard_formal_fail` give one error each.

## Should fix

**S1. Eighteen of the lift's 66 test files do not meet their `expect` lines on the frozen binary (31 of 131 runs).** `auditor-q/tests.log`.
The orchestrator's state names most of them (test-mutator-3 is on it); I list them because they decide what the SNAP's tests prove.
- `forall_argument_mismatch @ L28` (the literal `0` for a `size_t` parameter), both modes: `forall_not_loop_allsame.c`, `forall_not_memcmp_like.c`,
  `forall_not_strcmp_like.c` and their five twins (`_loop_allsame_inverted`, `_loop_allsame_no_stop`, `_memcmp_like_inverted`, `_memcmp_like_no_stop`,
  `_strcmp_like_no_zero_stop`). **So no consumer of the lift (the loop caller, the two bodies of item 14) is tested at SNAP.** With `(size_t)0`
  (my copies `p/loop1_allsame_fixed.c`, `p/fx_*.c`): `loop_allsame` verifies (47 s C23, 36 s C++20), `memcmp_like` verifies (42.5 s C23),
  `strcmp_like` verifies (48.9 s C23); `memcmp_like_inverted` fails `postcondition @ L33`, `memcmp_like_no_stop` (26 s) and
  `strcmp_like_no_zero_stop` (67 s) fail `invariant-preserved @ L28`, as their `expect` lines say (C23 only, one run each); `loop_allsame` with
  `return i != n` and with `return false` fails `postcondition @ L33`. **`loop_allsame_no_stop` does not finish** (S9).
- C++20 only, `unsupported_expression` (an array used as a value in `differ_locals`): `forall_not_caller_converse.c`, `forall_not_caller_differ.c`,
  `negative/forall_not_caller_converse_wrong.c`, `negative/forall_not_caller_wrong_conclusion.c`, `negative/forall_not_caller_no_converse.c`.
- **`negative/forall_not_caller_no_converse.c` verifies in C23 (17 s) where it expects `error check @ L26`.** The verdict is right and the expectation
  is wrong: `eq(a, b, 0, 0)` is `true` by `eq`'s own definition (`i == n || ...`), so `!eq(a, b, 0, n)` gives `n > 0` without any `ensures`. This is
  no finding against the lift. Invariant 1 applies to the `expect` line: the twin has to be replaced by one that needs the converse, not re-expected.
  For the same reason `forall_not_caller_differ.c`'s `CHECK(n > 0)` is no evidence that a caller learns anything from the negated clause.
- `negative/forall_not_reject_lemma.c`: refused by `cerastes-ghost @ L14` (a lemma's `bool` parameter) before the position is looked at.
- `negative/forall_not_reject_pure_body.c`: `unsupported_annotation @ L17` ("`cerastes_forall` in the body of a `pure` function"), not
  `spec_call_in_code`.
- `negative/forall_not_reject_trusted.c`: "nothing to verify", no diagnostic at all.
- `negative/forall_not_reject_two_clauses_one.c`: two diagnostics at L16 (`forall_argument_mismatch` and the position text).
- `negative/forall_not_reject_cxx_spelling.cpp`: `unsupported_annotation_expression @ L16` ("an expression of kind enk_temp_init"), not
  `unsupported_annotation`. (`r || !cerastes::forall(same_at, a, b, i, n)` with a plain function is refused with `cerastes::forall`'s own text,
  `p/pos25_ns.cpp`.)
- Hygiene, no failure: all 29 `.c` rejection pins write `cerastes_forall(same_at, a, b, 0, n)`, the same literal `0` for the `size_t` parameter. The
  pins hold (the position text comes first and is the only diagnostic in 25 of them, and the category is compared), but the program each one would
  be without the position refusal is itself refused (`forall_argument_mismatch`), as `_two_clauses_one` shows.
None of the eighteen is a wrong verdict of the tool; each is a test that does not test what its header says, or does not run.

**S2. `check.cpp`'s context terms have no test that isolates them.** `check.cpp:4264-4265` (`ctx == Ctx::Ensures`, `!fn_->predicate`, `!fn_->lemma`,
`!is_getter(*fn_)`) and `:4795` (`ctx == Ctx::Ensures`). `negq_rej_requires` (`selftest_cases67.inc:391`, `mk_pos(.., 1)` at `:372`) builds
`base && (L || !F)` as the `requires`: the shape is a conjunct, so it is refused for being under `&&` whatever the context. By reading the code:
with `ctx == Ctx::Ensures` deleted from both lines, a `pure` function's `requires` clause `L || !F` would pass `check_program` and end as the
lowering's internal error (`neg_clause_` is null for a `requires`), and no test would change: the source pin `forall_not_reject_requires_pure.c` is
stopped by the encoder, `negq_rej_requires` by the `&&`, `negq_raw_requires` skips the check. The same holds for `!is_getter` (no case builds a getter).
`!fn_->predicate` and `!fn_->lemma` are redundant by construction (a lemma is not `pure`; the front end refuses a contract on a predicate). Add `rc`
cases with `L || !F` as a clause of its own: a `pure` function's `requires`, and a getter's `ensures`.

**S3. The lowering's own test has no getter term.** `lower.cpp:17027-17029` takes the negated path for the root `||` of an `ensures` of any function
with `cf_->pure`; `check.cpp:4264-4265` also needs `!is_getter` (a predicate never reaches `pure_function` or `wf_method`: `lower.cpp:32342`, `:980`).
The record says "any other `Not` over a `Forall` is a refusal in `check.cpp` and an internal error in the lowering" and "sharing one predicate with the
lowering"; the shared predicate (`negated_forall`) is the shape only, and the function-kind condition is written twice, differently. No program is
affected: `lower_program` returns `check_program`'s refusals before it lowers (`lower.cpp:35797-35806`; `skip_check` is set only by
`src/viper/selftest.cpp:2069`). I rate it should-fix and not blocking for that reason; if the orchestrator reads the record's sentence as a rule the
lowering must keep by itself, it is one line (`&& !is_getter(*cf_)`) and one `ru` case.

**S4. No must-fail test for the prior rule.** The record states it ("`__wf`'s `prior` does not take a clause that holds a negated quantifier ... fail
closed"); the only check is the self-test's text check. A source pin exists in my scratch, `p/sem09_prior_needs_neg.c`:

    CERASTES_PURE bool g(const char *a, size_t n)
        CERASTES_REQUIRES(cerastes_reads_range(a, n))
        CERASTES_ENSURES(r, r || !cerastes_forall(zero_at, a, n))
        CERASTES_ENSURES(r, r || a[0] != 0)          // error permission here, both modes
    { return n == 0 || a[0] == 0; }

**S5. "No must-fail test possible" for the getter exclusion (GO-Q item 6, `part-q-vir.md` section 0 item 4) is not so.** `p/ctx16_getter_list.c` is a
getter (`requires nodes(n)`) with a second pointer parameter and `CERASTES_ENSURES(r, r || !cerastes_forall(pos_at, a, m))`: refused, one diagnostic,
the position text at the `ensures` line, both modes. The positive twin `!r || cerastes_forall(...)` (`p/ctx18_getter_positive.c`) is refused by the
getter's own `ensures` rule, so I infer that without the exclusion the program would still be refused, with that other text (same category): a pin
on the category alone would not tell the two apart, a pin that compares the text would. It is the pin the exclusion lacks.

**S6. `internal/il-inventory.md:4766` misreports two details and cites dumps that are not reproducible from the repository.** Reproduced with
`build/cerastes-fe.sh --c23|--c++20 --il_display` on the analyst's `qb.c`/`qb.cpp` and on the tests: `eok_lor` (`int` in C23, `bool` in C++20), operands
`enk_param_ref` (`param_num: 1`, `bool`) then `eok_not` of the `||`'s type, whose one operand is the `eok_call` (`bool`), no conversion between, both
modes; `!(F)` sets `is_parenthesized` on the call; `!!F` is a second `eok_not`. Not as written: (a) `!(bool)cerastes_forall(...)` is an
**`eok_bool_cast`** without `compiler_generated`, not an `eok_cast` (both modes; the encoder's rule, peel only when `compiler_generated`, is right for
either kind); (b) `eval_left_to_right` is printed on the call in C++20 only (0 occurrences in the C23 dump), the sentence reads as both modes.
(c) The evidence is "dumps `build/m4.6/s3/edg-backend/p/qb.c23.il` ... not committed": name committed files instead. The same shapes print from
`scripts/cerastes-fe.sh --c23 --il_display tests/memory/forall_not_eq_char.c` (the clause), `tests/memory/forall_not_parenthesized.c` (`!(F)`),
`tests/memory/negative/forall_not_reject_cast.c` (the `eok_bool_cast`) and `tests/memory/negative/forall_not_reject_double_negation.c`; I ran the
first three (`auditor-q/il/`).

**S7. SNAP's own lint refuses every must-verify test of the lift.** `scripts/` is unchanged in SNAP; `python3 build/m4.6/s3/audit-q/scripts/lint_viper.py`
on the helper's Viper: "`forall` outside decision 0061 item 11". The rule is in the working tree's `scripts/lint_viper.py` (not in the audited diff):
it passes the helper's Viper and refuses my three mutations (the negated quantifier in a `__wf` `assert`; without its guard; an `inhale` of it). The
commit has to carry the lint with the lowering. I did not audit the lint beyond that.

**S8. The user pages still say a quantifier may not stand under `!`.** `doc/modules/ROOT/pages/annotations.adoc:1422`, `verifying.adoc:1435`
(invariant 8: same milestone). `include/cerastes.h:106` is right and keeps its line count.

**S9. Two must-fail programs did not finish (no verdict; fail closed, but a twin that times out is a failing test).**
- The existing twin `negative/forall_not_loop_allsame_no_stop.c`, once its literal `0` is corrected (`p/fx_forall_not_loop_allsame_no_stop.c`):
  no verdict in 200 s and again none in 300 s, the driver's default limit (C23; C++20 not run). It expects `error invariant-preserved @ L28`. The
  `memcmp`-like twin with the same loop fails in 26 s, so this is the proof search, not the rule; the machine was loaded by other sessions. Whoever
  corrects the `0` should expect this twin to time out and decide what to do with it before the box check.
- `p/loop3_allsame_always_true.c` (mine: the loop caller returning `true`): no verdict in 200 s, both modes.
The other wrong callers fail in 26 to 105 s.

## Notes

N1. The negated clause is useless as a hypothesis for a later clause's well-formedness (S4's program): a listed limit by design, fail closed.
N2. Rows under `!L` are asked with the result free, so `r || !F` over an unframed read fails `permission` even when the body is `true` (the existing
    twin `forall_not_converse_unframed.c`): stricter than C's short circuit, sound.
N3. The lowering's backstop covers a `!` directly over a `Forall` (through the round trip). `!(F && g)` and the like have no backstop of their own in
    the lowering, as before the lift; `check.cpp` refuses them (`negq_rej_not_and`, `forall_not_reject_not_of_and.c`).
N4. `neg_site_` is cleared by every `binary()` (`lower.cpp:17036`), not restored. Harmless today: `unary()` reads it before it lowers the quantifier.
N5. `forall_negated_` is never cleared (as `forall_ok_`); the use-time context test is what keeps a marked node from being read elsewhere.
N6. That the frozen binary is built from SNAP's source: not determined. What I have: `cmp` with `frozen/q`, and the new internal-error text is in the
    binary. A rebuild of SNAP and a comparison of its regenerated Viper with `q/vpr` would settle it.
N7. Not determined: a predicate with the clause at VIR level (the front end refuses any contract on a predicate, and a predicate is not lowered through
    `pure_function`); the `owning` count context (`!cx_.owning_count`): no probe written.
N8. Timings on this machine, loaded by other sessions: the helper 6 to 17 s, callers 16 to 60 s, wrong callers up to 105 s.
N9. Not mine, seen while checking that I had written nothing: an untracked directory named `--help` at the root of the worktree
    (`.claude/worktrees/m4.6/--help/`, 8974 files, written 11:51:48 to 11:52:04), which looks like `cerastes-vir-selftest --help` taking `--help` as
    its output directory (the file count is `q/selftest`'s). I did not run the self-test and did not touch the directory; `git add -A` would take it.
    Also: the working tree now has changes to the two `doc/` pages of S8, which I did not read.

## Reproduced and not reproduced

Reproduced: the IL shape (S6, with the three deviations); "every old `.vpr` and `.map` identical" (two ways); "every old self-test output identical";
"4102 common rejection outputs identical" (modulo the command line in each file's first line); the post-axiom's precondition guard; "vacuity twins and
a helper whose converse is false fail at their rows" (on the real encoder's output, not the hand-made Viper); the consumers verify once their test
defect is removed (S1).
Not reproduced: the analyst's hand-made Viper timings (`runs.log`: I did not rerun them; on the real encoder's output, end to end on a loaded machine,
I measured the helper at 6 to 17 s, the `memcmp`-like body 42.5 s, the `strcmp`-like body 48.9 s, the loop caller 47 s and 36 s); "over 300 s without the converse" (not run); the self-test's
"4487 lowering cases, 1201 rejection cases, 0 problems" (I did not run `cerastes-vir-selftest`; I diffed its outputs and ran six on Silicon).

## Files

- Probes: `build/m4.6/s3/auditor-q/p/` (112 files; generators `gen_pos.py`, `gen_ctx.py`, `gen_sem.py`, `gen_sem2.py`, `gen3.py`).
- Results: `auditor-q/sem_a.log` ... `sem_h.log`, `sil.log`, `tests.log`; outputs and kept Viper in `auditor-q/out/`, `out/t/`.
- Viper mutations: `auditor-q/vp/`, `auditor-q/lint/`; self-test copies `auditor-q/st/`; IL dumps `auditor-q/il/`; regeneration `auditor-q/regen/`.
- Runners: `auditor-q/run.sh`, `runexp.py`, `sil.sh`.
