# Audit LC (M4.5f3 session 5): the lint's rule G6 (rows above a lemma call against the callee's `requires`)

Snapshot read: audit worktree at `045a02e0` (`git diff bc7b702e 045a02e0 -- scripts/`). Time: 21:34 to 21:52 EST, 2026-12-14. Tags: [R] run or read by me this session, [I] inferred.
All paths below are under `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/`; `LC` = `m4.5f3/build/m4.5f3/s5/audit-lc`.

## Verdict

**Not ready to land as built: 0 blocking, 6 should-fix, 6 notes.**

* **Nothing admitted turns a failing program into a verified one** [I: every admitted probe is an `assert` row or a clause on a lemma's head; Silicon's own `call.precondition` check stays. Not run through Silicon]. I read "blocking" as that direction and found none. Several admitted probes do change a verdict the other way (a verifying program gets a `precondition` error: `assert false`, `assert 1 == 2`); I class them should-fix, as session 4 classed note 7's witnesses.
* **The rule refuses the encoder's own output for programs that verify, in three shapes** (issues 1 to 3). The base lint (`bc7b702e`) accepts all of them. One is the ordinary range contract in C: `CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))` on a lemma. No corpus file has these shapes (the 136 lemma files lint clean), which is why the lint-owner's proofs were green.
* **Audit MR's witnesses B, D and E are still admitted for whole classes the record's new paragraph does not declare** (issues 3 to 6): every value clause of an atom-bearing callee in C++ mode, a callee with a `pure` application, a user clause shaped like a standard range in C++ mode, a callee with no clause, and any extra row in an atom-bearing callee's run.

## Should fix

**1. False refusal: a callee with a range atom, C mode. The rows are over the arguments' values, the call passes the range's temporaries.**
`m4.5f3-audit/scripts/lint_viper.py:17751` (`fmap` from the call's argument text) and `:17876`; encoder `m4.5f3-audit/src/vir/lower.cpp:18506` (row lowered over the argument values) against `:18529` (the call passes `bound_args`).
Witness `LC/c/c14_range_count.c` (c23): lemma `rng3(const int *a, int n)` with `CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))` and the matching `ensures`, called as `CERASTES_GHOST(rng3(a, n))`. Encoder output `LC/enc/c14_range_count.c23.vpr`:

    33:   requires ((0 <= p_n__1) ? 1 : 0) != 0
    108:  t__0 := v_a__0
    109:  t__1 := v_n__1
    122:  assert ((0 <= v_n__1) ? 1 : 0) != 0
    123:  f_rng3__0(t__0, t__1, t__2)

Snapshot lint: `c14_range_count.c23.vpr:123: the rows above the call of lemma f_rng3__0 ...: the callee's requires row assert ((0 <= t__1) ? 1 : 0) != 0 stands in the run` [R]. Base lint: clean [R]. `cerastes verify --std=c23`: verified, exit 0 [R: `LC/ver/c14_range_count.c23.out`].
Second witness `LC/c/c15_range_ptr_clause.c` (a clause naming the pointer, `a != NULL && n >= 0`, beside `cerastes_reads_range(a, 2)`): the encoder writes `assert (((((v_a__0 != null) ? 1 : 0) != 0) && (((v_n__1 >= 0) ? 1 : 0) != 0)) ? 1 : 0) != 0` then `f_rng__0(t__0, v_n__1, t__2)`; the lint wants the row over `t__0`. Base clean, verified [R].
The c++20 twins of both are clean only because issue 4 drops their clauses from the comparison.
Fix direction [I]: take the row's argument from what the temporary was assigned from (`lemma_temp_assigned_above` already reads `t__k := <local>` for pointers).

**2. False refusal: a range atom whose count holds a condition, C mode.**
`lint_viper.py:17781` keeps every clause with `? 1 : 0)` as a value row; an atom's own pure lines hold it when the count does.
Witness `LC/c/c16_range_cond_count.c` (c23): `cerastes_reads_range(a, n > 0 ? n : 0)`. `LC/enc/c16_range_cond_count.c23.vpr`:

    35:   requires 0 <= ((((p_n__1 > 0) ? 1 : 0) != 0) ? p_n__1 : 0)
    36:   requires (offset_of(p_a__0) + ((((p_n__1 > 0) ? 1 : 0) != 0) ? p_n__1 : 0)) <= len(block_of(p_a__0))
    108:  t__1 := (((v_n__1 > 0) ? 1 : 0) != 0) ? v_n__1 : 0
    121:  f_cnt__0(t__0, v_n__1, t__2)

The call states these as the protocol's rows over `t__1`; the lint wants both clauses restated. Base clean, verified [R].

**3. A user clause shaped like a standard range is read as the head's own clause (C++ mode): one false refusal and one hole.**
`lint_viper.py:17765` to `17767`. In C++ a user's `0 <= n && n <= 255` lowers to `requires (0 <= p_n__0) && (p_n__0 <= 255)`, the head's shape with a standard range.
Witness `LC/c/c13_byte_range.c` (c++20; verified, exit 0 [R]), `LC/enc/c13_byte_range.c++20.vpr`:

    18:   requires p_n__0 != 7
    19:   requires (0 <= p_n__0) && (p_n__0 <= 255)
    50:   assert (0 <= v_k__0) && (v_k__0 <= 255)
    51:   f_byte_only__0(v_k__0)
    52:   assert v_k__0 != 7
    53:   assert (0 <= v_k__0) && (v_k__0 <= 255)
    54:   f_byte_last__1(v_k__0)

* False refusal: lines 53 and 54 are refused (the lint wants `assert v_k__0 != 7` last). Base clean [R].
* Hole: with that call removed, row 50 as `assert true`, as `assert (0 <= v_k__0) && (v_k__0 <= 5)`, or deleted is admitted (`LC/probes/97_`, `98_`, `99_c13p_*.vpr`), and so is `byte_first`'s range row with bound 5 (`99b_`) [R].
* Hand-made twin on the C fixture: `requires (0 <= p_v__0) && (p_v__0 <= 255)` added to `f_lem__0` in `ctest_cellarg_param.vpr` is admitted with no row (`LC/probes/32_cp_second_standard_range_clause.vpr`) [R]. The existing twin tests only the non-standard range (0, 5).
Fix direction [I]: the head's own range is one clause per integer formal at the head's start, not any clause of that shape.

**4. An atom-bearing callee's value clause that lowers to a bare comparison is not compared: all of C++ mode.**
`lint_viper.py:17781`. The lint-owner's limit 3 says "[I] none is expected" in the corpus (`m4.5f3/build/m4.5f3/s5/lint-owner-report-1.md:82`). The corpus has it: `base/vpr/tests/memory/negative/lemma_instance_dropped.c.c++20.vpr` line 38 `requires 1 == 1`, row 63 `assert 1 == 1`, call 64 (also `lemma_unfolded_leak.c.c++20.vpr`); these are the two c++20 corpus files with such a clause, and 26 of the corpus's 52 calls of atom-bearing callees are in c++20 files, where any such clause would go uncompared [R: `LC/survey.py`].
Admitted [R]: on that corpus file, row 63 as `assert 1 == 2`, deleted, `assert true` (`LC/probes/51_`, `52_`, `53_id_*.vpr`); on `LC/enc/c2_range_value.c++20.vpr`, the row `assert (v_a__0 != null) && (v_n__1 >= 0)` as `assert true`, deleted, `>= 5` (`71_` to `73_`).
Hand-made: `requires none < write` added to the value-only callee `f_first__0` of `lemma_calls_earlier.vpr` switches the comparison off; its row `assert sq_len(v_x__0) == 2` deleted or `== 3` is admitted (`21_`, `22_ce_*.vpr`; `lint_viper.py:17706`, `:17775`).
The record's "Not compared" list (`m4.5f3/internal/decisions/0074-ghost-sequences-and-ghost-code.md:645` to `648`) does not name this limit.

**5. A callee with a `pure` application in one clause counts as atom-bearing.**
Witness `LC/c/c8_pf_clause.c` (clauses `0 <= n && n <= 1000`, `dbl(n) >= 0`, `n != 7`; no atom). Admitted [R]: c23, row 39 `assert (...) ? pf_dbl__0(v_k__0) : 0) >= 0` as `>= 5` or deleted (`81_`, `82_c8c_*.vpr`); c++20, row 40 `assert v_k__0 != 8`, row 38 `assert true`, rows 38 and 40 deleted (`85_` to `87_c8p_*.vpr`). In c23 the row `!= 8` is refused (`83_`). The record lists the application under the callee's definition but not under "Not compared".

**6. Extra rows, and the row's map entry.**
* Atom-bearing callee: any extra `assert` in the run is admitted, right above the call included: `assert false` with the callee's `precondition` entry before `f_locals_of_three_types__0(...)` (`44_lt_*.vpr`), a wrong `? 1 : 0` row there (`45_`), `assert false` before `f_lp__1(v_k__0)` (`84_`) [R].
* Callee with no value clause: `assert ((v_k__0 >= 5) ? 1 : 0) != 0` or `assert false`, each with the entry "the precondition of `nothing` may not hold", right above `f_nothing__0(v_k__0)` is admitted (`91_`, `92_c9_*.vpr`) [R]. The record's "belongs to a clause the callee does not have is refused" holds only for a value-only callee with at least one row.
* G6 compares text only: the callee's own row with a `check` entry and message "m" is admitted (`09_ct_*.vpr`); a wrong row carrying the callee's `precondition` entry above the tail is admitted (`11_ct_*.vpr`, declared limit 1) [R].
Fix direction [I]: the map entry tells a callee's row from a `check`'s or an argument's own check. Requiring that the rows of the run carrying the callee's two precondition messages be exactly the expected rows would lift limit 1 and close this issue.

## Notes

7. `lint_viper.py:17771`: a clause that starts with a structure pointer's well-formedness and holds `len(member(` is skipped whole. `requires (<line 36>) && (1 == 2)` on `f_cell_keep__0` is admitted with no row (`LC/probes/54_id_*.vpr`) [R]. Fail closed.
8. The `sq_in` row of an atom-bearing callee may stand anywhere in the run: moved 12 rows up, admitted (`43_lt_*.vpr`) [R].
9. Anchoring (attack 3) [R]: positive. A lemma is its marker line plus `LEMMA_HEAD_RE` plus the name; any other spelling of its call is refused (`12_ct_*.vpr`); a method with a result cannot carry the marker [I: read from `LEMMA_HEAD_RE`, not probed]. Out of it: with line 15 as ``// C/C++ function `dbl_is_twice` `` the whole file is clean with the wrong row `<= 999` (`08_ct_*.vpr`): rows above an ordinary call are not compared (record 0067 item 3, older than this diff).
10. An integer argument through a temporary (`var t__9: Int`, `t__9 := v_k__0`, row and call over `t__9`) is admitted (`02_ct_*.vpr`) [R]. G5's grammar; G6 is consistent with it.
11. A `check` row textually equal to the callee's row stands for it (`10_ct_*.vpr`) [R]; declared, and the map entry could tell.
12. Older than this diff, for the plan: base and snapshot both refuse the encoder's output for a lemma over `cerastes_reads(*p)` (`LC/enc/c11_cell_value.*.vpr`, 13 problems at line 84 from G5's cell-read rule: the amount argument holds `perm(v_p__0.v_int)`) [R]. Not checked whether that program verifies.

Record text (item 19's new paragraph, lines 633 to 649) that does not hold as written: "Each argument is printed as the emitter prints it there" (issue 1); "the clauses its expressions lower to (`((...) ? 1 : 0) != 0`)" is C only (issue 4); the "Not compared" list lacks issues 3 to 6.

Tests: the 12 twins exist and have refused cases, so the rule has must-fail tests. No control fixture has a range callee with temporaries, a C++ atom-bearing callee with a value clause, a `pure`-application callee or a standard-range user clause; those are the four shapes where the rule misbehaves.

## Refused as it should be [R]

Formal left in (`01_`), extra conjunct (`03_`), implication around the row (`04_`), outer parentheses (`05_`), second of two calls without rows (`07_`), callee row before the last cell row (`31_`), actuals swapped in a clause (`61_`), `sq_in` rows swapped (`62_`), one argument twice with rows of two (`64_`), first `sq_in` row duplicated for the second (`65_`). Clean as it should be: two calls in a row (`06_`), the consistent swap of two sequence arguments (`63_`), whitespace only (`13_`).
Encoder shapes with no test that lint clean in both modes: `LC/c/c5_args.c`/`c5b_args.c` (arguments `-1`, `-k`, `k > 0 ? k : 0`, `k + 1`, `k / 2`, a `sizeof` cast, `!k`, `~k`, `k == 3`, a formal as `c_div`'s argument), `c7_narrow.c`, `c17_seq_args.c`, `c9_no_requires.c`; and all 6 doc examples of the session worktree that hold a lemma (10 files, `LC/docenc/`).

## Reproduced and not

Reproduced [R]:
* CLI lint with the token check over the 136 lemma files of `base/vpr`: `lint_viper: 136 files clean`, exit 0 (`LC/cli-corpus-lemma-files.out`).
* `LemmaCallRowTests`: 12 tests, OK.
* Witnesses B, C, D, E refused and A clean, through the twins.
* Every probe verdict above both in-process (`lint_vpr`) and by the CLI with the token check (`LC/cli-probes.out`, `LC/cli-probes-2.out`, `LC/cli-probes-3.out`); the two agree on every file. The doc examples in `LC/docenc/` were linted in-process only.

Not reproduced: the 24 mutants; the full `test_lint_viper.py` (2293); `lintcmp` over 14982 files; the CLI over the other 10405 corpus files and `base/selftest`.

Not determined:
* A `NULL` pointer argument to a callee whose quantifier subscripts that pointer with no range atom: the lowering assigns `t__k := null` between the `sq_in` rows and the clause rows (`lower.cpp`, the block after the `sq_in` rows in `call()`), which would cut the run. A C probe `lem(NULL, s)` settles it.
* The survey counts: I get 160 lemma calls in `base/vpr` (52 of atom-bearing callees); the report's 187 includes `testdata/part_l`, which I did not recount.

## Housekeeping

* One stray write, removed: a background command with a mis-scoped `cd` created `m4.5f3/ver/` at the session worktree's root at 21:44:06 with two 84-byte files (`exit 127`). I deleted exactly those two files and the directory; `git status` shows nothing of it.
* Processes: none of mine left (checked with `pgrep`/`ps`). The audit worktree is untouched at `045a02e0`. The advisor was not called.
* Probes and scripts: `LC/probes/` (58 files with maps), `LC/probes.py`, `LC/lintp.py`, `LC/lintp_base.py` (the base lint from `lint-owner/base-tree`), `LC/survey.py`, `LC/c/` (C sources), `LC/enc/` (encoder output, frozen base driver, no Silicon), `LC/ver/` (seven Silicon runs, one at a time; three of the first four, `c2`, `c3` and `c12`, failed on faults of my own probe programs, a range not returned and a dangling `b`, and are superseded by `c14` to `c16`).
