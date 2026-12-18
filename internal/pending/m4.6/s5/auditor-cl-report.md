# Audit CL: the lint's rules for Part C1 (one bounded round)

Auditor: soundness-auditor, M4.6 session 5. Round: 02:29Z to 02:57Z, 2026-12-18.
Lint under audit: the snapshot `build/m4.6/s5/audit-cl/scripts/lint_viper.py` (commit d84676d9, ref `refs/tmp/m4.6-s5-cl`). Every `file:line` below is in that file unless another is named.
Marks: [R] = read in code or in output I produced this round; [I] = inferred.

## Verdict

**BLOCKING 2** (plus one case I could not classify, listed as item 3).

No accepted variant lets Silicon verify a wrong program. Both blocking items are text the encoder never writes that the lint accepts, and each matches the briefing's criterion by its wording. Criterion (b) (a share above `write / (L + 1)`) and criterion (d) (regression against the base lint): nothing found.

## Blocking

1. **A holder's return rows can be dropped whole; the lint says nothing.** Criterion (c), "drops one from a holder's ... return rows while keeping its `requires`".
   - Where: `_lit_return_rows`, lint_viper.py:19222-19250, called at :19425. It checks each run of return rows it finds (:19242) and where the run stands. It never checks that a holder has a run, or one per `goto` / `label l_end`. [R]
   - Accepted variants [R] (`v/<name>.vpr` in my scratch directory, edits of `edg-backend-c3/vpr/tests/memory/`):
     - `c02_drop_return_rows`: `lit_shared_callers.c.c23.vpr`, lines 80-82 of `f_a__0` deleted.
     - `c14_drop_all_return_rows_sum`: same file, lines 179-184 of `f_sum__2` deleted (two literals).
     - `c20_two_returns_drop_first`: `lit_recursion.c.c23.vpr`, the first return's run (lines 73-75) deleted, the second kept.
   - Still refused [R]: one row of a run dropped (`c04`), one literal's three rows dropped from a two-literal run (`c03`), a run moved to the top of the body (`c13`).
   - Consequence: Silicon verifies `c02` ("finished verification successfully in 17.00s") [R]. The `ensures` group stays and Silicon still checks it, so a holder that really loses its share still fails. It then fails at the `ensures` row, whose map entry is `postcondition.violated`, category `internal` (map line 64 of `lit_shared_callers.c.c23.vpr.map`) [R], not at the mapped `permission` row [I].
   - Test gap: `lit-return-row-dropped` drops one row at a time (`scripts/lint_mutate.py`:907-908); so does `test_a_holders_return_rows_are_the_groups_own` (`scripts/test_lint_viper.py`:33917-33962). No case drops a whole run. [R]

2. **A value row may name another literal in its `offset_of`.** Criterion (a), "a wrong byte value row".
   - Where: `LIT_VALUE_ROW_RE` (:18965) captures the block's literal id and the cell index only; the id inside `offset_of(LIT_<m>())` is matched by `[0-9]+` and never compared. The check at :19090 compares the two captured groups. The three permission rows and the liveness row are compared as whole text, so only value rows are affected. [R]
   - Accepted variants [R]:
     - `a04_ps_value_mixed_id`: `program_start` line 37 as `loc(block_of(LIT_1()), offset_of(LIT_2()) + 0).v_schar == 97`.
     - `a12_req_value_mixed_id`: the same row in the `requires` of `f_a__0` (line 58), a method that does not hold `LIT_2`.
     - `a12b_ens_value_mixed_id`: the same row in its `ensures` (line 67).
     - `m05_ps_value_mixed_and_holder`: `LIT_2`'s group at `LIT_1`'s offset, in `program_start` (line 45) and `f_b__1` (line 95).
   - Consequence: Silicon refuses `a04` and `a12`, two errors each: "Contract might not be well-formed. There might be insufficient permission to access loc(block_of(LIT_1()), offset_of(LIT_2()) + 0).v_schar", then the failing call [R]. I found no accepted text that gives Silicon the permission for such a cell: the facts rows relate no two literals' offsets, and contracts are checked for well-formedness on their own [I]. `a12b` and `m05` were not run through Silicon.
   - Test gap: `lit-literal-swapped` replaces every `LIT_k()` of a row (`scripts/lint_mutate.py`, the `text.replace(f"LIT_{k}()", ...)` lines near :895 and :948); no mutant changes one occurrence. [R]

## Not determined

3. **A method is accepted as holding a literal that only its own return rows name.** Whether this meets criterion (c), "gives a function a literal group it does not hold", depends on whether return rows count as "the body names" (record 0075 item 10 (b) computes holders from the VIR, where no return row exists). Settling it needs the orchestrator's reading of (c).
   - Where: :19347 collects the literals of every body line, return rows included; the return rows are then required for exactly that set (:19425). The two rules justify each other. [R]
   - Accepted [R]: `c05_give_group_not_held` (`f_a__0` given `LIT_2`'s facts row, group in `requires` and `ensures`, and return rows; no other line of its body names `LIT_2`). Silicon verifies it (17.09s) [R].
   - Refused [R]: the same without the return rows (`c31`, "here [1]"); the return rows alone (`c32`, "here [1, 2]", which shows they count as naming).
   - Also accepted [R]: `c30`, the same with a hand-written `assert LIT_2() != null`. No lint can tell that one from a function that really uses the literal.
   - Consequence: none found. The share is the fixed one, held once, and the lint then requires every caller to hold it too. [I]

## Should fix

4. **`main` without its `program_start()` call is accepted as an ordinary holder.** `e01_main_as_holder`: line 198 deleted, the facts rows and groups added to `f_main__3`'s `requires`, the groups to its `ensures`, the return rows before `goto l_end`. Accepted [R]. The entry is recognised only by the call (:19282, :19371). The rows assumed are `program_start`'s, at the same share, once, so no extra permission [I]. Not run through Silicon. With the call deleted and nothing added (`e02`) it is refused [R].
5. **`ensures false` lets a holder give no group back.** `c21_ens_false_mapped` / `c34`: `f_a__0`'s `ensures` group replaced by `ensures false` (with a map entry). Accepted [R] (:19396). This is the encoder's `noreturn` form, and Silicon refuses it here: "Postcondition of f_a__0 might not hold. Assertion false might not hold." [R]
6. **The test base is hand-written.** `LiteralBlockTests` edits `scripts/testdata/part_c1/lit_base.vpr` and `lit_globals.vpr`, which its docstring calls "hand-written, not the encoder's output" (`scripts/test_lint_viper.py`:33211-33215) [R]. The emitted files do lint clean (see below), so the rules are not vacuous against real output, but the twins are not edits of it.

## Notes

- A loop of a holder with no group at all is accepted (`l30`); the rule says "or none" [R]. Not run through Silicon.
- Read, not demonstrated: the call-argument rule at :19157 accepts `LIT_k()` before any `)` or `,`, so `f(lvloc(block_of(LIT_1())))` would pass that rule. My two probes (`r30`, `r31`) were refused by a string-row rule first, so they show nothing about it. A callee's `requires` is Silicon's to check either way. [I]
- Read, not demonstrated: a `LIT_` declaration counts in any accepted domain, not only `domain Block` (:19261-19264). `m04` was refused because its second domain was not accepted. [I]

## What I ran

**Variants.** 94 hand edits of emitted files (and of the fixture `lit_globals.vpr`), each with its position map renumbered, linted from `build/m4.6/s5/audit-cl` with `CERASTES_JOBS=1`, token check on. 81 refused, 13 accepted (the ones named above). The 4 unmodified bases lint clean. [R]

Refused, by criterion [R]:
- (b) `program_start` at `write / 1` and `write / 2`; a second group; the liveness or value-permission row twice; an extra row first, last, or `ensures false` (literal-only and with globals); a global's row twice; a holder's `requires` at `write / 1`, with a second group, with the liveness row twice, with a non-`LIT_` quantified permission; a loop's group twice or at `write / 1`; a row continued on the next line; two clauses on one line; `program_start()` called twice in `main` or called in a holder; `program_start` with `requires false` or a body; six edits of the capped dividend (`write / 1`, flipped comparison, swapped arms, another arm, divisor 1, a sum).
- (c) the `ensures` group dropped; a callee's literal dropped from its caller everywhere; the `ensures` group twice.
- (a) `unique`; an axiom in `domain Block` or in another domain; a wrong byte in a holder; bytes 128, -129, `097`; a non-zero last byte; a facts row over two literals; a cell stated twice; a row past the terminator; a facts count that differs from the group's; a group-start row over another block; a trailing conjunct.
- Body: `inhale`, `assume`, a one-line `if` with an `inhale`, `var` with initializer, `quasihavoc`, a store, an `if` comparing two literals; a wrong constant ghost length.

Three of these do not show what the literal rules do, because another rule refused them first: `b14` (`requires false` in a holder: my line had no map entry), `r30`, `r31`.

**Silicon** (one run at a time, `--numberOfParallelVerifiers 1`, under `setsid timeout`): `a04`, `a12`, `c02`, `c21`, `c05`, results as quoted above. [R]

**Emitted corpus.** All 236 `.vpr` files under `edg-backend-c3/vpr` that declare a `LIT_` function: "lint_viper: 236 files clean" (`litcorpus.out`). [R]

**`LiteralBlockTests`** on the snapshot: "Ran 33 tests in 69.254s OK" (`litblocktests.out`). [R]

**Criterion (d).** Base lint = `scripts/lint_viper.py` at the snapshot's parent (96cf3b3e), loaded from a copy in my scratch directory. Both lints called in-process (`lint_vpr`, no token check):
- the 427 `.vpr` fixtures of `scripts/testdata` at 96cf3b3e: the same problem count for every file; 51 refused by both; [R]
- 700 in-place mutants of every third fixture (ten textual tweaks: a share, `<=`, `==`, `&&`, `==>`, `assert` to `inhale`, `requires`/`ensures` swapped, `none` to `write`, a weakened invariant): the same count for every mutant; 406 refused by both; none refused by the base and accepted by the snapshot. [R]
- My first run of the base copy was wrong (it could not find `internal/decisions` from its new place and reported six problems per file); the figures above are from the rerun with that directory set.
- By reading the diff: in a file with no `LIT_` word the only changed behaviour is the wider set of ghost temporaries at :17731-17733, which holds more rows to the string rules and reports a problem on every path that is not a literal's. [I]

## Not run

- The whole of `scripts/test_lint_viper.py`, `test_lint_mutate.py`, and `lint_mutate.py`'s `lit-*` battery.
- Silicon on `c14`, `c20`, `a12b`, `m05`, `e01`, `l30`.
- The end of a `str_fz` search over a literal (`lit_search_end_problem`): not probed.
- Criterion (d) with the token check, and with `lint_mutate`'s own mutant classes.
- The main worktree's copy of the lint (it may have moved since the snapshot).

## Files and processes

Scratch: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s5/auditor-cl/`: `h.py` (the harness), `b1.py` to `b4.py` (the variants), `v/` (the 98 files and maps), `difflint.py`, `difflint2.py`, `fx-*.tsv`, `mut-*.tsv`, `litcorpus.out`, `litblocktests.out`, `basemods/` (the base lint copy).
No repository file edited. Python may have written `__pycache__` under `audit-cl/scripts` in my first lint runs (`git status` there shows nothing). No process of mine is running.
