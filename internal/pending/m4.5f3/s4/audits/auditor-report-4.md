# auditor report 4 (M4.5f3 session 4, Audit LL): the lint's Part L rules

**Verdict: NOT CLEAN. 1 blocking (a one-regex fix), 2 should-fix, 7 notes.** I found no admitted shape that *assumes* anything.
The blocking item is a lemma call written at column 0: G5 never reads it, so a cell read in its argument is admitted
without the two rows G5 demands of the same call when it is indented. Every other attack the briefing lists was
refused: on a lemma's body, its marker, its measure, its `requires`, the call's arguments (indented) and both widenings.

Tags: [R] read in code or output I produced this session; [I] inferred. Times UTC, 17:06 to 17:27 on 2026-12-14.

**Read:** `scripts/lint_viper.py`, working tree, sha256 `c45b56cfe055f3016fe19ecf91f5984b33ceaf54b122580351a0195273741564`
(the same at the start and the end of the audit [R]); `scripts/test_lint_viper.py` sha256 `63124c9f...5960aa6`;
`git diff 3e70c9cc -- scripts/lint_viper.py` (553 lines, all of it); both lint-owner reports; record 0074 items 16 to 19.
I did not read the diff of `scripts/test_lint_viper.py` beyond the head of `LemmaTests`.

**Method:** 152 mutated copies of six emitted files of `build/m4.5f3/s4/l2/vpr/tests` (`lemma_sum_cat_call`,
`lemma_nodes_count_values`, `lemma_loop_sum_dispose`, `lemma_arg_through_instance`, `lemma_unfold_steps`,
`lemma_locals_three_types`; mode c23), each with its map re-keyed, in `build/m4.5f3/s4/audit-ll/att`, `att2`, `att3`,
`att4`, `att5` (generators `mk.py` to `mk4.py`, outputs `run1.out` to `run4.out`, summary tool `summ.py`). The lint ran
with the token check on, one JVM at a time, nine invocations in all. The six unmodified bases are clean (controls);
a copy without its map is refused (`att5`).

## Issues

1. **BLOCKING. A lemma call at column 0 is not read by G5.** `scripts/lint_viper.py:16918` (`LEMMA_CALL_RE` starts
   `^\s+`) and its dispatch `:17729`. A call statement with no indentation is valid Viper, the older rules admit it, and
   G5 (`lemma_call_problems`) is never called for it. [R]
   - `att4/G1_indented_cell_no_rows`: `  f_keep_values__2(v_n__0, sq_one(loc(block_of(v_n__0), offset_of(v_n__0) + 0).v_int))`
     is refused twice at its line, for the rows `assert perm(CELL.v_int) > none` and `assert CELL.d_int`.
     `att4/G4` (the permission row only) is refused for the `d_int` row. `att4/G2` (both rows) is clean.
   - `att4/G3_col0_cell_no_rows`: the same call at column 0, no row above: **clean**.
   - Also clean at column 0, refused when indented: `old(v_a__1)` as an argument (`att/A20c`, indented `att/A19`), the
     same inside a lemma's own body (`att2/A22`), a cell read as the pointer argument (`att3/D11x`, indented
     `att3/D11x2`), the formal `p_n__0` as the pointer argument (`att3/D11u`, indented `att/D04b`).
   - Why blocking by the briefing's wording: the `d_` row (an uninitialized read) has no Silicon check behind it, and G5
     makes it the lint's rule for a lemma call's argument. That the encoder writes the pair there is [I] (the docstring
     of `ghost_cell_reads`, `:17390`; no emitted example has a cell read in a lemma argument).
   - What it is not: nothing is assumed. A guarded unit `(perm(P(a)) > none) ? pg(a) : d` with no held row is still
     refused at column 0, by the older getter and predicate rules (`att/D03b`); a quantifier argument is refused by the
     older `forall` rule (`att2/A21`); a mixed row above a column-0 call is refused (fail closed, `att2/D11e`).
   - The spaced form `f_sum_cat__1 (old(v_a__1), v_b__2)` is not read by G5 either: it is refused by the token check
     alone (Silicon's deprecation warning for a space before the parenthesis), by no lint rule (`att/A20b`).
   - No emitted call is at column 0: 138 lemma calls in the 115 emitted files with a lemma, 0 at column 0 [R, census].
   - Fix: dispatch G5 on `CallStatement` (`^\s*`, as L3 does at `:17117`) with the callee in `lemmas`; G5's own "is
     exactly `callee(<arguments>)` on its line" (`:17615`) then refuses the unindented and the spaced form. Add both twins to
     `LemmaTests`. L3's own readers are fail closed at column 0 already (`att/A08c`, `att/A09d` refused).

2. **SHOULD FIX. G5's temporary pointer argument is not tied to the assignment above the call.**
   `scripts/lint_viper.py:17628`: `t__<k>` is accepted when *any* earlier line of the body reads
   `t__<k> := null|v_<local>`. [R] Clean: `att2/D05r` (`t__9 := v_n__0`, then `t__9 := loc(member(v_n__0, 0), 0).v_ptr_struct_0_node`,
   then the call with `t__9`) and `att2/D05s` (the assignment inside `if (false) { ... }`, so `t__9` is arbitrary at the
   call). The comment above the line says "right above". Nothing is assumed (Silicon checks the callee's `requires`
   for whatever is passed); the pointer-variable rule of item 16 (d) is not identified. The emitted shape has the
   assignment 14 lines above the call with `assert` lines and `t__1`, `t__2` assignments between
   (`scripts/testdata/part_l/ctest_unfold_steps.vpr:175-189`), so the tightening is "the only assignment to that
   temporary in the method, in the call's own block".

3. **SHOULD FIX. L3 admits `exhale` in a lemma's body.** `scripts/lint_viper.py:17103-17119` names `while`, `:=` and
   calls; `exhale` is the one other statement keyword of the token list and is not read. Clean in a lemma's body:
   `exhale true` (`att/A10d`), `exhale acc(loc(member(v_n__0, 1), 0).v_int)`, `exhale acc(lvloc(block_of(v_n__0)).lv)`
   and the local's end shape (`att2/B12_exhale_cell`, `_lv`, `_local_shape`). [R] The encoder writes none there: the 121
   emitted lemma bodies hold only `assert`, `var`, `:=`, `label`, `goto`, `if`, calls, `fold`, `unfold` [R, census].
   Nothing assumed and no leak hidden: an `exhale` of a `tok` place and of a predicate instance is refused by older
   rules, in a lemma as elsewhere (`att2/B12_exhale_tok`, `_inst`). It is the one statement kind positive
   identification leaves open in a lemma.

4. **Note. A forged marker makes an ordinary method a lemma; a missing one makes a lemma ordinary.** `att/A11`
   (`// C/C++ lemma `use_cat`` on `f_use_cat__3`) is clean: the method then obeys L3 in full, so nothing is gained.
   The reverse (a lemma with no sequence formal printed with `// C/C++ function`) cannot be seen by any lint: the
   lint-owner's stated limit, confirmed. [R for A11, I for the reverse]

5. **Note. The marker is accepted indented.** `att/A15c` (`  // C/C++ lemma `sum_cat``) is clean: `LEMMA_MARKER_RE`
   (`:16911`) is matched on the comment with its indentation removed. Harmless; the header says "exactly".

6. **Note. Measures no encoder writes are admitted on a lemma, all checked by Silicon.** Clean: `decreases
   sq_len((p_a__0))` (`att/A05e`, around L4's bare-name pattern), `decreases 0 - sq_len(p_a__0)` (`A05f`), `decreases
   p_a__0` (`A05g`), two items (`A05b`). These are the older measure rules'; none skips the termination check.

7. **Note. The guard copy is excused whatever stands before `sq_in(`.** `att/C03` (`!sq_in(X, lo, hi) ? pf(X) : 0`) and
   `att/C04` (`true || sq_in(X, lo, hi) ? pf(X) : 0`) are clean with the eight rows. `pure_guard_copy` (`:8480`) looks
   only at the name before the parenthesis. No row is lost: the twin inside `pf_(X')` has the same text and is counted
   (`att/C02`: a differing argument needs the ninth row; `att/C05`: two more pairs need two more rows), and Silicon
   checks `pf_`'s own `requires`.

8. **Note. The framing row's prior may hold a domain function.** `att/B10` (`offset_of(v_n__0) <= <unit>`) is clean.
   Heap-free, in an `assert`: harmless.

9. **Note, older rules, not this diff's.** (a) A `__wf` framing row with the prior `false` is clean (`att2/C06`:
   `assert false ==> (p_n__0 == p_n__0)`): the definition-check rule counts conclusions, so widening 1 relaxes a
   count that a vacuous row already satisfied. That the base lint behaves the same is [I] (the diff does not touch
   the count). (b) `requires false` on a lemma's `__wf` method is clean once it has a map entry (`att3/A16d`): the
   S9 admission the docstring of `lint_wf_sequence_ranges` names, now reaching a lemma's `__wf` too.

10. **Note. G5's integer and sequence arguments may name a temporary.** `att3/D12`: `t__5 := loc(member(v_n__0, 1), 0).v_int`
    with no row, then the indented call with `sq_one(t__5)`: clean. The rows of an ordinary temporary's read are R
    rules (record 0067 item 3), so this is not G5's to close; it is why issue 1 adds no value an indented file could
    not already pass, only a rule that can be stepped around.

## Refused, as the briefing asked (all [R], `run1.out` to `run4.out`)

- **A lemma's body:** a field write, a parameter write, an assignment at column 0 (`A08`, `A08b`, `A08c`); a call of a
  non-lemma in four spellings, of a `__wf` method, of the trusted `alloc_int` (`A09` to `A09e`, `F01`); `while` (`A07`);
  a backward `goto`, by the older rule of decision 0014 (`A06`, `A06b`); a sequence local assigned twice, in line and
  across a branch (`A10`, `A10b`); `inhale` with a tag, `assume` (`A28`, `A29`).
- **The measure:** no `decreases`, `_`, `*`, `if false` on one line and on two, a second `decreases *`, the length of
  a local (`A01` to `A04b`, `A05c`, `A05d`).
- **The marker and the head:** two markers, a marker on the `__wf` method, on a bodiless method, on `alloc_int`,
  another name, a blank or a comment line between, no marker or the function's comment over a sequence formal
  (`A12` to `A15b`, `A15d`, `A18e`, `F02`; `A15c` is note 5); `returns` on the head and on the next line, a `Bool` formal, `Seq[Seq[Int]]`, an
  amount before the `p_` formals (`A18` to `A18d`, `E01`).
- **`requires sq_in`:** a non-standard range, the lemma's own range dropped while `__wf` keeps it, a second range on
  `__wf` (`A16`, `A16b`, `A16c`).
- **The call, indented:** `old`, a quantifier, `Seq(1)`, `let`, a wrong count, an integer for a sequence (`A19` to
  `A19f`); a tab, two lines, inside an `if` line (`A20d` to `A20f`); a space before the parenthesis by the token check
  only (`A20`, `A20b`: issue 1).
- **The guarded unit in a call's argument:** no held row; an `unfold`, a blank line or a label between the row and the
  call; the held row under `false ==>`, of another argument, at column 0, with `|| true`, with `>= none`, inside an
  `if` above, followed by an `exhale`; the guard `>= none`, `|| true`, negated, another default, another instance
  (`D01`, `D02` to `D03d`, `D06` to `D09g`; `D01b`, the held row kept, is the clean control).
- **The mixed row:** away from a lemma call, with `old`, with another permission, with a bare getter, with the guard
  `v != v` (`D10` to `D10e`).
- **Widening 2:** no held row, another instance in the conclusion, a quantifier (`forall`, `exists`), `old`, a cell
  read, a unit of another instance with no held row, `let`, an `hva_` ghost function in the prior; the row in a `__wf`
  method (`B01` to `B09`, `B11`).
- **Widening 1:** a row deleted, the `pf_` argument differing, two extra pairs with no extra row (`C01`, `C02`, `C05`).

## Reproduced, and not

Reproduced [R]:
- `lint_viper.py scripts/testdata/part_l/*.vpr`: `29 files clean`.
- `lint_viper.py build/m4.5f3/s4/l2/selftest/lemma_*.vpr`: `25 files clean`; each carries the marker.
- `lint_viper.py` over the 90 `lemma_*.vpr` of `build/m4.5f3/s4/l2/vpr`: `90 files clean`; 94 markers, no file without one.
- The 25 `part_l/lemma_*` pairs are byte-identical to `l2/selftest` and the four `ctest_*` pairs to
  `l2/vpr/tests/memory/*.c.c23.vpr` and their maps (`cmp`, no difference).
- `test_lint_viper.py LemmaTests LemmaWideningTests`: 36 tests OK, 13.6 s. The helpers assert a message fragment at a
  line (`refused`) or an empty problem list (`clean`); the file count is pinned at 29: not vacuous.
- The lint-owner's "UNTESTED" path (a cell read in a lemma call's argument with the rows of an assignment's) works
  on one instance: `att4/G1`, `G2`, `G4`.

Beyond the reports [R]: `l2/vpr` predates 17 lemma tests of the working tree that leave Viper (`lemma_file_scope_ghost.c`,
`lemma_own_header.c`, `lemma_raw_spelling.c`, `lemma_owning_field_member.c`, `lemma_unfolded_leak.c` and twelve
more). The later snapshot `build/m4.5f3/s4/l2b-full2/vpr` holds them: its 124 `lemma_*.vpr` are clean under the
working-tree lint.

Not reproduced (time box): the full `l2/vpr` (10493) and `l2/selftest` (4435) runs; `test_lint_viper.py` in full
(2249); `test_lint_mutate.py` (59); `test_viper_tokens.py` (118); the `lintcmp` differentials; both mutation batteries.

Not determined:
- Whether the encoder writes the read row pair for a cell read in a lemma call's argument (issue 1's [I]). One C test
  with `CERASTES_GHOST(lem(a[0]))` over an address-taken array, and its `.vpr`, would settle it.
- Whether the base lint admits `att2/C06`'s vacuous `__wf` row (issue 9 (a)). Running `git show
  3e70c9cc:scripts/lint_viper.py` on the same edit of a non-lemma file with a getter contract would settle it.

Processes: none of mine is running (checked with `ps` at the end). Files written: `build/m4.5f3/s4/audit-ll/` and this report.

Paths (relative ones above are under the worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`):
- this report: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s4/auditor-report-4.md`
- probes, generators and lint outputs: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s4/audit-ll/`
- the lint read: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/scripts/lint_viper.py`
