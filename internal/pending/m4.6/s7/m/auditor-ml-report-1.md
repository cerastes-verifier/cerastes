# Audit ML (M4.6 session 7): Part M's lint rules (record 0075 items 17 and 18)

Auditor: soundness-auditor, read-only. Start 13:08Z, report 13:29Z (2026-12-19). No advisor call. Machine share kept
(CERASTES_JOBS=1, one Silicon at a time under `setsid -w timeout 300`, no `run_tests.py`). Nothing written under the
repository; all my files are in `X = /tmp/claude-1000/s/069860729182/scratchpad/ml` (escapes in `X/esc/`, builders
`X/b1.py` .. `X/b13.py`, runners `X/run.sh` (lint from tree2, or `TREE=tree.base`) and `X/sil.sh` (Silicon)).
S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s7`; the lint audited is
`S/lint-owner-m2/tree2/scripts/lint_viper.py` (T below).

## Verdict: BLOCKING (1 item)

About 110 hand-written escapes from real Part M files. Every one on the briefing's list is refused, except one class:
a clause added as the FIRST row of `program_start` in a program with the entry's arguments and neither globals nor
literals is read by no rule. Two such files lint clean and Silicon verifies both must-fail programs.

## Blocking

### B1. The first clause of `program_start` is unread in a Part M program with no globals and no literals

Viper (from `S/lint-owner-m2/vpr3/tests/memory/negative/main_args_count_vacuity.c.c23.vpr`, a must-fail: `assert false`
at line 99), one line added after the head, with the position-map rows of the next line copied for it:

    method program_start(p_argc__0: Int, p_argv__1: Ref)
      ensures false                                            <-- added (line 31)
      ensures ((-2147483648) <= p_argc__0) && (p_argc__0 <= 2147483647)
      ... the thirteen rows unchanged ...
      decreases _

Runs:
- `X/esc/g00_vacuity_control.vpr` (unchanged): lint tree2 CLEAN; Silicon: 1 error, `Assertion false might not hold (@99.10)`.
- `X/esc/g01_vacuity_ens_false_first.vpr`: lint tree2 **CLEAN** (`lint_viper: 1 files clean`); Silicon:
  **`Silicon finished verification successfully in 3.96s`**.
- The same hole as the harm rule E's pin names (a second share of `argv`): from
  `.../negative/main_args_array_form_store.c.c23.vpr` (must-fail, store to `argv[0]`), first row added
  `ensures forall b: Block, k: Int :: { loc(b, k) } acc(loc(b, k).v_ptr_schar, write / 2) && acc(loc(b, k).d_ptr_schar, write / 2)`:
  `X/esc/k10_store_control.vpr` lint CLEAN, Silicon 1 error (the `perm(...) != write` check at 84.10);
  `X/esc/k12_store_second_share_both.vpr` lint **CLEAN**, Silicon **verified** (4.93 s).
- Also clean in tree2: `f02` (`forall r: Ref :: acc(r.v_ptr_schar, write / 2)`), `f05` (`ensures true`), `f06`
  (`forall r: Ref :: acc(lvloc(block_of(r)).lv, write / 2)`), `x12` (`forall p_argc__0x: Int :: false`), all on
  `argv_loop.vpr` of the corpus. Without the copied map rows the only refusal is "`ensures` line has no entry in the
  position map" (`e11`, `e15`): the map rule is the one thing between this text and a clean file.
- `ensures false` as the first row is also clean on the three other corpus files with neither globals nor literals
  (`f2_argv_pass_...`, `f2_argv_offset_...`, `f2_argv_nullptr_...`): every such program, C and C++.
- Bounds of the hole (all refused): a row that names `A` or `V` (`x13`, the stray rule); two added rows (`f09`: the
  second is read by the globals' row loop); the same row in a program with globals (`f03`, `f10`: the facts-row and
  row rules) or with literals (`f07`, `f08`, `f11`: the literal rule); after `decreases _` (`e14`, `k01`..`k04`); on
  the `decreases` line (`e12`, `e13`). A literal-only program without the entry is refused on the base too (`h01`,
  `h02`, tree.base and tree2), so the hole is Part M's own: before Part M a program with neither globals nor literals
  had no `program_start` at all (T:2659 refused it).

Cause: rule P reads the last thirteen clauses and, of the clauses before them, only refuses one that names a formal
(T:20868-20871, `_argv_stray_problem`); the design (`S/design-m-lint.md` P3) leaves every other clause to
`lint_globals`' "a `program_start` row is `acc(<cell>.v_T)...`". But `_lint_globals_rows` starts its row loop at clause
1 (`at, stop = 1, len(clauses) - 1`, T:2693) because clause 0 is the global facts row, and it compares clause 0 only
`if gbs and facts_atoms is not None` (T:2840). With no `GB_` declared, clause 0 is compared with nothing.

What a fix needs (the lint-owner chooses): clause 0 read when the program has no globals (the row loop from 0 when
`not gbs`, the literal rows being masked already), or rule P refusing every clause before the run that the globals',
literals' and read-only rules have not claimed (with no `GB_` and no `LIT_`: exactly thirteen rows and `decreases _`).
With it, per invariant 2: a twin in `EntryArgsTests` with the ablation (the present twin
`test_P_no_other_row_of_program_start_names_the_formals`, `scripts/test_lint_viper.py:35691` in tree2, adds
`ensures false` only AFTER row 13 and a row that names `A` at the head), and a mutation class in
`lint_mutate.ARG_CLASSES` (none of the 49 adds a row that names neither formal nor the word; e.g. `arg-row-stray`, at the
head and between the rows, on the corpus files with no globals: `argv_loop`, `argv_pass`, `argv_offset`, `argv_nullptr`).

## Should fix

1. The text of rule P (T:20600-20601, the module text at T:346, the report's section 1 "Any other clause ... is
   refused") says the rows outside the thirteen are the other rules'; after B1's fix say which rule reads them in each
   of the four cases (globals, literals, both, neither), and test each case.
2. `_argv_run_problem` (T:20806) checks only that the last clause's keyword is `decreases`; that its text is `_` is
   `lint_globals`' check (T:2689; `e12`, `e13` are refused there). P is described as "the only check" of this method:
   one comparison in P would remove the dependence B1 came from.

## Notes

- N1 (known admission, reproduced; not Part M's). `requires false` (or `requires amt_0 == none`) in a `__wf` method
  lints clean: the entry's (`w02`, `w04`, from `ma_ensures.vpr`), a callee's (`v01`, `v02`), and on the BASE lint an
  ordinary method's with a real check: `X/esc/p01_wf_requires_false.vpr` (from
  `S/base/vpr/tests/scalar/negative/guard_dropped_ensures_later_overflow.c.c23.vpr`): tree.base CLEAN, Silicon verified
  (control `p00`: 1 error at 28.10). This is the listed "Unpinned `__wf` lines" admission (`internal/notes/s9.md:142`,
  cited at `scripts/lint_viper.py:18473`). Consequence for the briefing's question: the `amt_0: Perm` exemption of
  `lint_wf_formals` (T:8838) opens nothing that admission does not already hold; `w01`/`w03` show the amount's own
  `requires none < amt_0 && amt_0 < write` is still demanded once.
- N2 (trust boundary, not determined whether listed). A second bodyless method with `// cerastes:trusted-contract`,
  `ensures acc(lvloc(block_of(v)).lv, write / 2)`, `decreases _`, called from the entry, lints clean (`y10`): rule E pins
  the calls of `program_start`, not what another tagged contract grants. I took it as the tag's trust class (decision
  0012 item 1); what would settle it: the admission list for a bodyless method's `ensures` (`internal/notes/s9.md:227`
  says "not determined").
- N3 (older, harmless as far as tested). `var t__0: Ref := null` before the call is accepted (`x10`): `first_statement`
  skips every `var` line, an initializer included. Not determined: whether this Silicon parses a method call as a
  `var` initializer (one parse would settle it); nothing is held before `program_start`, so I see no harm.
- N4. `assert forall ... acc(..., amt_0 + amt_0)` in the entry lints clean (`y03`): a check, Silicon fails it.
- N5. The report's finding 6 (a trailing assignment after an `assert` is not refused by the base's one-statement rule):
  the token-level rule refuses it (`x06`, `b05`..`b08`: "2 statements, clauses or members start on this line"), and the
  lint refuses a file when that tool cannot run; so rule B is not the only reader there.
- N6. Deviations: the corpus directory name `part_m_args/` changes nothing (a directory run wants a MANIFEST; the files
  lint clean one by one). The relaxed closed list of `domain Block` opened nothing I could find (`a10`..`a14`, `y07`,
  `y08` refused). The `amt_0` exemptions of `lint_perm_locals` and `lint_quantified_rows`: every changed amount is
  refused (`d01`..`d07`, `y04`); what they accept are checks.

## The briefing's list, each refused in tree2 (file in `X/esc/`, first refusing rule)

- `ARGV_LIVE` in another method's `ensures` (bodyless `a01`, bodied `a03`), `requires` (`a02`), an axiom of `domain Block`
  (`a04`) and of another domain (`a05`), a function body (`a06`), a function postcondition (`a07`), a predicate (`a09`):
  rule S. A loop invariant of the entry (`a08`): rule B.
- A second declaration (`a10`), another function in `domain Block` (`a11`, same line `a12`), a postcondition or an
  interpretation on the declaration (`a13`, `a14`), `ARGV_LIVE2` in a second domain (`y07`): rule D / S.
- The disjunct with no entry (`b01`), in a non-entry method (`b02`), in another row (`b03`), in a tagged `inhale`
  (`b04`), a wrong `X` (`b09`), `ARGV_LIVE || ARGV_LIVE` (`x14`): D, S, B.
- A second call (`c01`, `c03`, in a callee `c09`), split over two lines (`c02`, `c10`: Silicon's parser refuses it too),
  moved (`c04`), under an `if` (`y06`), after a label (`y05`), other actuals (`c05`..`c07`), a space before `(` (`c08`),
  the entry called by itself or a callee (`y01`, `y02`), `requires false` on the entry (`x01`): E and the base's rules.
- `amt_0` twice (`d01`), `write` (`d02`), split (`d03`), `write / 3` (`d04`), a longer right side (`d05`), in the loop
  (`d06`), a two-target split (`d07`): A, the `Perm` local rule, the token-level rule.
- Rows: `write / 2` to `write` (`e01`), `argc + 1` (`e02`, `e03`), `<=` to `<` in rows 5 and 4 (`e04`, `e05`), the null
  row and row 12 dropped (`e06`, `e07`), swapped (`e08`), regrouped (`e09`), `&&` to `||` in row 13 (`e10`), a second
  trigger (`e19`), a tail on row 12 (`e18`), row 13 on two lines (`e17`), a blank line in the run (`k05`), the head
  split or with `returns` (`e20`, `e21`), `requires true` (`e16`): P and `lint_globals`.
- A trailing statement on a disjunct row: `inhale`, `assume`, an assignment, a `while` with the row as invariant, a
  closing brace and a method head (`b05`..`b08`, `b11`), `;` (`x08`, `x09`): the token-level rules, S, B.
- A crafted `X` (`b10`): B and Silicon's parser.

## Reproduced / not reproduced

Reproduced (tree2, pinned tools from `build/env.sh`): the eight corpus files clean; `EntryArgsTests` 28 tests OK (7.8 s);
`ArgClassTests` 6 tests OK (24.8 s); tree2 over `S/lint-owner-m2/vpr3` 86 files clean and over the 39
`S/il-analyst-m2/st/ma_*.vpr` clean.
Not reproduced: the full `test_lint_viper.py` (2518 tests, 1641 s), `test_lint_mutate.py` (94), `lintcmp.py`, the
ablation tables, the full mutant battery, the 4626 + 12100 file corpora.
The worktree's own `scripts/lint_viper.py` does not hold Part M's rules yet (no `lint_entry_args` at 13:24Z), so every
result here is about tree2; B1 has to be closed before or with the landing.

## Not got to

The store form of the use row and the globals' disjuncts as escapes of their own; programs with read-only groups and
no globals; C++ (`nullptr`) variants; the struct and matrix group parsers of `_lint_globals_rows` beside the entry
rows; each twin's ablation read one by one (only that the class passes).
