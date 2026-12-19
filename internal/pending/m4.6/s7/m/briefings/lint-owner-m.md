# lint-owner-m (M4.6 session 7): Part M's lint rows (record 0075 item 18 for item 17), design phase

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s7`). Role `lint-owner-m`: report
`$S/lint-owner-m-report-<k>.md`, state `$S/lint-owner-m-state.md`, scratch `$S/lint-owner-m/`. **Machine share: 1
verifier run (`CERASTES_JOBS=1` for every lint).** **Phase 1 is design only, and you edit no file outside
`$S/lint-owner-m/` and your report:** another lint-owner (`lint-owner-g`) is changing `scripts/lint_viper.py` now
(question 654: the grouping hole); your code phase starts on its committed result, after the go file `$S/go-m-lint.md`.
Your files then: `scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`,
`scripts/test_lint_mutate.py`, `scripts/testdata/`, `scripts/viper_tokens/` and its test.

**Why.** The lint (record 0067) identifies, positively and row by row, every trusted row the encoder writes; a wrong
trusted row is an assumption that would let a wrong program verify, and the lint is the only check of it. Part M adds
trusted text: `program_start` gains the entry's two formals and its argument rows (record 0075 item 17), a new
uninterpreted `function ARGV_LIVE(b: Block): Bool` in `domain Block` (no axiom, no body), one `ensures` row of
`program_start` that states `ARGV_LIVE` of every `argv[k]` below `argc`, and the disjunct `|| ARGV_LIVE(block_of(t))`
in the load row of a loaded pointer. Item 17's soundness argument rests on three facts the lint must pin: **`ARGV_LIVE`
has no axiom and no body; the only row that states it is `program_start`'s (no other method's `ensures` may state it);
the disjunct appears only in a program with the entry, only in the load row.** A soundness auditor reads item 17's
argument, il-analyst-m's design and your design before any code is written.

**Read:** record 0075 items 17 and 18 (`internal/decisions/0075-chars-and-strings.md`, about lines 715 to 760); S61
(e)'s fixtures `internal/pending/m4.6/s1/s61/fixtures/s61_e_*.vpr` (the spike's text of every row; il-analyst-m's
design, `$S/design-m-vir.md`, gives the encoder's exact text when it appears: align with it); `scripts/lint_viper.py`'s
rules for `program_start` (its rows are pinned per global, together and in declaration order: Audit CL3's S2,
`internal/notes/m4.6.md` "Session 6": "the entry's argument rows need their own place in that rule"), for the load row,
for `domain Block`'s functions (how `LIT_<k>` is pinned: Part C1), for fixed prelude blocks and for loop invariants that
carry a held group; the lint audit reports of session 6 (`internal/pending/m4.6/s6/c2/`, `.../h/auditor-hl*.md`) for
the shapes of holes auditors found.

**Design** (`$S/design-m-lint.md`; then report 1 and hand back), each rule as positive identification:
1. The `ARGV_LIVE` declaration: exactly where and in which text; refused when the program has no entry with
   parameters (how the lint knows: `program_start`'s formals, the entry's signature); refused anywhere else; **any axiom
   that names `ARGV_LIVE`** (in any domain) refused; a second declaration refused.
2. `program_start`'s formals and argument rows: their place relative to the globals' rows and the literals' rows, each
   row's exact text, in order; the `ARGV_LIVE` row; nothing more, nothing missing.
3. The load row's disjunct: exactly the text at each site il-analyst-m lists; refused in a program without the entry;
   refused in any other row.
4. `ARGV_LIVE` carried: the entry's loop invariants that carry `argv`'s rows (S61 fixture line 81) and only those; no
   other method's `requires` or `ensures` (say whether a non-entry method can ever carry it in il-analyst-m's design:
   it must not).
5. The entry method's formals and its call `program_start(argc, argv)` with the right actuals.
6. The mutation classes (for `lint_mutate.py`) and twins (for `test_lint_viper.py`) that will show each rule refuses
   what it must, and how the base lint's behaviour on the same mutants shows the classes are not vacuous; the hand-made
   escapes an auditor will try (the fact in another method's `ensures`, an axiom, the disjunct in a program without the
   entry, a regrouped row, a second `program_start` call) each answered by a rule.
