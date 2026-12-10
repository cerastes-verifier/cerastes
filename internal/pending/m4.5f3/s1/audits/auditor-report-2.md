# Audit AL (M4.5f3 session 1): the lint's sequence rules — soundness-auditor report

(Saved by the orchestrator from the auditor's hand-back, 2026-12-10 ~20:12 UTC; agent abbd1ab0702a5916b. Probes and
outputs copied from `/tmp/claude-1000/s/926707302153/scratchpad/audit-al/` into `build/m4.5f3/s1/audit-al/`.)

Snapshot `e6a704bcd532721f3b8299a48a5fe2aeb9588e3d` in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit-al`. Start 19:30:30 UTC, end 20:11 UTC, one round. Marks: [R] reproduced by a run of mine, [I] inferred from reading.

## Verdict: 0 blocking, 3 should-fix, 6 notes

I found no program the new lint accepts from which a wrong C verdict follows and which the base lint would have refused. The base lint refuses every file that holds the block, but only for sequence reasons: the same 33 problems as on the clean control `x00_cleanv` [R]. The differential over integer programs shows no regression.

All probes are `<name>.vpr` plus `.vpr.map` under `probes/` (203 files). "New" always means text rules plus the token check.

## Should-fix

**S1. Sequence membership `in` is accepted outside the block** — `scripts/lint_viper.py:16624` (`seq_surface_problem`), gate at `:16801`.
- Probes: `x06_in_everywhere` (`(5 in s)` in a `pf_` body, `n in sq_cat(...)` in a method `ensures`, `assert n in sq_one(n)`), `a07`–`a10`, `a22` (loop invariant), `a23` (method `requires`), and `p06_getter_body_in` (a real emitted getter program plus the block).
- Verdicts [R]: new ACCEPT on all; Silicon VERIFIED on `x06`, `a08`, `p06`. `a11` (`in` inside a `__wf` fact) and `p05` (in a getter `ensures`) are refused by other rules.
- Why it matters: record 0074 item 11 says a sequence outside the block is only `Seq[Int]` in a declaration and applications of the eight. `in` was already a token (for `let` and `unfolding`), so nothing reads this new use.
- Wrong C verdict: none found. Membership is total with no obligation, and the only lint regex that reads ` in ` is `PG_BODY_RE`, anchored at the line start [R: grep] [I].
- A fix that costs nothing on today's output: outside the masked block, require the count of `in` words to equal `let` plus `unfolding` words. That holds on all 9974 base-corpus files (16712 `in` words, 0 mismatches) and on the 51 S60 fixtures (the only extras are the block's two) [R].
- `SequenceTests` has no membership twin.

**S2. `lint_wf_sequence_ranges` reads only the whole-clause literal shape** — `scripts/lint_viper.py:16590`, `fullmatch` at `:16606`.
- Exhibit `x01` [R]: `pf_rev__1__wf` with `requires sq_in(s, 0, 0) && true` and an overflow-shaped row over `sq_at(s, 0)`: new ACCEPT, Silicon VERIFIED. The controls `x02` (no such `requires`) and `x05` (the function's own range) FAIL at that row.
- Exhibit `x03` [R]: `m__1__wf` with `requires sq_in(sq_one(n), 0, 5)`: ACCEPT, VERIFIED; control `x04` FAILS.
- Also accepted [R]: `d04`, `d06`, `d07`, `d08`, `d12`, `d13`, `d14` (in `pf__wf`), `d28` (in `m__wf`), `d10`/`d29` (`requires false`).
- Wrong C verdict: yes, if the encoder ever wrote such a line, because the definition check's rows would be proved under a false range.
- Not a regression: the base lint accepts the same class on a real emitted file. `i01`–`i04` add `requires false` and `requires p_x__0 == 0` to both `__wf` methods of `pure_clamp_plus_one.c.c23.vpr`: base ACCEPT, new ACCEPT, Silicon VERIFIED [R]. This is the lint-owner's finding 1, already recorded at `internal/notes/s9.md:142`, which the report does not cite.
- What to change: the docstring (diff lines 14–15) reads as an enforced limit; it is a shape pin. Either refuse any ghost-free `__wf` `requires` that mentions a `Seq[Int]` formal or an `sq_` application unless it is the function's own line, or say in the docstring and the s9 note that the rule sits under the known unpinned-`__wf` limit.
- Whole-clause forms are refused as claimed (`d01`, `d02`, `d03`, `d05`, `d09`) [R].

**S3. Test evidence: one vacuous test and two claims not backed on disk.**
- Vacuous test: `scripts/test_lint_viper.py:27994` skips at `:27999` when a fixture is missing. At AL the S60 fixtures are untracked and `build/vpr` is absent, so the test compares nothing in the audit worktree [R]. The two named fixtures should be required; only the `build/vpr` glob should be optional.
- Comment ahead of the code: `scripts/lint_viper.py:16462` says the test compares the constant "with what the emitter prints"; nothing does yet.
- "31 mutants all killed": the on-disk `build/m4.5f3/s1/lint-owner/srcmut.out` (before the last lint edit) shows 2 SURVIVED and 3 SKIP [R: log]. I did not rerun the harness because it writes under `build/`.
- "9974 files clean": `corpus1.out` finished 45 s after the last lint edit, so that run used the lint text before it [I]. My 199-file sample is clean.
- Weak assertions: `test_lint_viper.py:28076` asserts only "some problem"; the `stmt-ok` let-binder case at `:28236`/`:28255` asserts nothing.

## Notes

- N1. Guard, default and rows of a `pf_` application are not pinned (lint-owner finding 2). Reproduced on the base lint for integers: `i07` (guard `false`), `i08` (default 3000000000), `i09` (stronger guard), `i10` (body arithmetic with no row) are all base ACCEPT [R]. Sequence faces: `s07` (guard `false`, default `sq_one(300)`) and `s08` (`sq_len` returned with a narrow result tag and no conversion row) are ACCEPT. So record 0074 item 6's conversion row and the `sq_empty()` default rest on the encoder and A3's must-fail tests.
- N2. Sequence getters are refused today. `p02`/`p04` fail on the getter default pin, `p03` on arity [R].
- N3. The `__wf` head shape is tied by name only (`scripts/lint_viper.py:16515`). `o01`/`o02`, an orphan `pf_ghost__7__wf(s: Seq[Int])` with no function, are ACCEPT. It cannot be called (`o04` refused) and only adds checks. Base accepts the integer orphan too (`i11`).
- N4. Unguarded fact (i) rests on Silicon's proof of the callee's `ensures`. `y01` (callee claims `sq_in(result, 0, 255)` with a matching fact) is ACCEPT by the lint and FAILS in Silicon on the postcondition. `y04` shows the termination check is live for a `sq_len(s)` measure. `f05`/`f06` (fact without the callee's line) are refused [R].
- N5. Some refusals come only from the token check, as designed in record 0067 item 17: `a16`/`a17` (`||s||`), `a18` (`s + + s`), `c25` (NBSP in the head), `z01`/`z02`/`z04`. Silicon gives a parse error on each and the token check refuses [R].
- N6. Three bytecode caches were written into the audit worktree (gitignored; safe to delete).

## What held on the attack list (new lint refuses) [R]

Index, slices, update, range, literals (`a01`–`a04`, `a12`–`a15`); `|s|`, `++` (`a05`, `a06`); other element types and spellings (`b00`–`b09`); `Seq[Int]` as field, predicate formal, binder, method result, ghost local, ordinary formal, `hvq_` ghost, plain function, wrapped head, domain function (`b20`–`b31`, `b33`); second block, one-token edits, split block, comment, indent, tab, FF/VT/U+2028, block in a domain (`c01`–`c10`, `c17`, `c24`, `c26`–`c28`); `sq_` declared elsewhere or shadowed (`c11`–`c14`, `c21`–`c23`, `o14`); no block but a use (`c18`); wrong facts in `m__wf` (`d20`–`d27`, `d31`, `d32`, `d35`–`d39`, `d41`, `d42`); `pf_` rules on a sequence function (`f01`–`f04`, `f10`); ghost signature, axiom, `assume`, tagged `inhale` (`g01`–`g05`, `g07`, `g06`); layout of the two declaration shapes (`e03`–`e08`). Legitimate shapes are accepted: `d11`, `d30`, `d33`, `d34`, `d40`. The lint constant equals record 0074 item 11's code block, `build/m4.5f3/s1/s60/prelude.vpr`, and the block in all 46 S60 fixtures that hold one [R].

## Claims reproduced

`SequenceTests` 33 OK; `test_viper_tokens.py` 118 OK, 1 skipped, table counts 42/32; `test_lint_mutate.py` 59 OK; whole `scripts/test_lint_viper.py` at AL 2092 tests OK in 736 s (the first full green run); a 199-file random sample of `base/vpr` with the token check clean; `lint_mutate.py --new AL --base fff1fa2f --scope contracts` on 90 base files, 833 mutants, 0 regressions; `s60_a_wf.vpr` and `s60_a_prelude_fns.vpr` refused by the getter rules only; `test_lint_viper.py` pure addition (688 insertions, no expectation edited) [R].

## Not reproduced / not determined

The source-mutation battery (S3); the full 9974-file and 4332-file corpus runs (a sample only); whether A3's real text meets the one-line head and whole-clause assumptions (no emitted text was read; lint-owner instance 3's corpus lint and `CERASTES_TOKEN_CORPUS` run settle it).

## Process

Every lint, Silicon and test run gated on no `run_tests.py`/`viper_mutate.py`, at most 4 concurrent; one 2-process `lint_mutate.py` run was in flight when a `run_tests.py` started at about 19:47 and was stopped by its PIDs at 19:47:50 and rerun later. No process left running. The advisor was not called. A first base count of 34 problems came from a base copy lacking `internal/decisions`; fixed at 19:42, the count is 33.
