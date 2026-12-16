# lint-owner, M4.6 session 1: Step 0 (the lint cases item 18 changes)

You are a test-mutator instance that owns the Viper lint. Read first: `build/m4.6/s1/briefings/common.md` (rules for
every agent), then the plan `.claude/plans/m4-6-chars-and-strings.md` §1, §2 (items 5 to 9, 11, 12, 14, 16, 17 for
the shapes; **item 18, the lint**), §3 (Part A's proofs: "both lint commands 0 refused"), §4 (Part B's lint line,
Audit BL), §5 (Part C's); record 0067 items 1 and 17 (`internal/decisions/0067-viper-lint-row-rules-frozen.md`: the
G and R families, the freeze, the token-level check and `scripts/viper_tokens/allowed.txt`, "a new entry is a
decision"); record 0041 item 4's lint paragraph (`program_start` pinned row by row; the global facts; the entry);
record 0074 item 19 and how the lint pinned its fixed-text prelude (`SQ_PRELUDE_TEXT` in `scripts/lint_viper.py`);
`internal/pending/m4.5f3/planning/spike-str.md` "S2a" and "S2a+" (the rows a string atom and `fz` will print).

**Your files:** `scripts/lint_viper.py`, `scripts/viper_tokens/` (including `allowed.txt`, `token_check.py`,
`ViperTokens.java`), `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/test_viper_tokens.py`,
`scripts/lint_mutate.py`, their testdata (`scripts/testdata/`, the committed maps included); scratch under
`build/m4.6/s1/lint-owner/`. **Machine share: 1 verifier run** (the lint's token check starts one `java`: that is
your one). Role name for report and state files: `lint-owner`.

## 1. Step 0 (now; read-only)

List every lint case (in the three test files and the testdata) and every rule of `lint_viper.py` that asserts
something record 0075 item 18 changes, with file:line, what it asserts today and what item 18 makes it assert:
- `exists` (today refused everywhere? where and how): item 18 admits it only inside the one fixed `str_fz` block;
- the prelude rules (`SQ_PRELUDE_TEXT` and how a fixed block is compared and then blanked for the other rules) and
  where a second fixed block (`str_fz`) would go;
- `program_start`'s row-by-row pin (`GB_` rows at `write`), the global facts row, the entry's shape (no `requires`,
  calls `program_start()` once first): what changes for literal blocks (`LIT_<k>` constants, `write / (L + 1)`
  shares, value rows), read-only `GB_` rows at `write / 2` with value rows, the entry's argument rows and
  `program_start`'s parameters (item 17);
- `unique function` and `domain Block` rules (a `LIT_<k>` is a function or a constant of what form?);
- a method's formals and `requires`/`ensures` rows (a ghost formal `sl_<p>: Int` and its rows: an ordinary
  formal's?), a call's arguments (a `str_fz(...) - off` argument expression);
- the counted-block rules for a character element (`v_schar`, `v_uchar`; `test_lint_viper.py:21037` says "a
  character type is M4.6's (record 0065 item 16)").
Also: which of today's cases must keep failing (an `exists` anywhere else; a second `str_fz`; a `program_start` row
at `write` for a read-only block; a ghost formal the encoder never writes). **And name the two lint commands** the
plan's proofs mean by "both lint commands 0 refused" (in M4.5f3 they were a lint over the regenerated `vpr/` and one
over the VIR self-test's output directory: give the exact command lines and flags). Report as
`lint-owner-report-1.md`, with your plan of rules for Parts B and C (each rule as positive identification, default
deny, each with its mutation battery: the mutants that must be refused).

## 2. Later

Part A emits no new Viper shape (item 2 is 0063's initializer rows over a braced list of bytes): at Part A's proofs
you run the two lint commands over Part A's regeneration and the self-test output, and the token corpus test, when
the orchestrator says they are ready. Item 18's rules are built in Parts B and C (sessions 2 and 4); your state file
is what the next lint-owner starts from.
