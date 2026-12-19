# lint-owner-c4 (M4.6 session 6, a fresh test-mutator instance): Audit CL3's fixes, then Part H's lint rows

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s6`); then `$S/lint-owner-s6-report-1.md` and
`$S/lint-owner-s6-state.md` (your predecessor, who wrote the read-only rules RO1 to RO6 in `scripts/lint_viper.py`,
`ReadOnlyBlockTests`, 20 `ro-*` classes in `scripts/lint_mutate.py`, `scripts/testdata/part_c2/`); then Audit CL3's
report `$S/auditor-cl3-report.md` (its exhibits are described by their edits; the scratch copies in
`/tmp/claude-1000/s/148884288000/scratchpad/atk/` may still exist). Role `lint-owner-c4`: reports
`$S/lint-owner-c4-report-<k>.md`, state, scratch `$S/lint-owner-c4/`. **Your files:** `scripts/lint_viper.py`,
`scripts/lint_mutate.py`, `scripts/viper_tokens/`, their tests and testdata. **Machine share: 1; every lint with
`CERASTES_JOBS=1`.** Lint a directory of `.vpr` files as `check.sh` does: the self-test's as `lint_viper.py
<dir>/*.vpr`, a regeneration directory (it has a `MANIFEST`) as `lint_viper.py <dir>`.

## Phase 1: Audit CL3's items (Commit 6 waits on this)
- **B1 (blocking):** `ro_body` (about `lint_viper.py:19902`) accepts a holder whose body has no `label l_end` (or a
  renamed one), so its return rows can be dropped whole (exhibits R1, X14, X15; all verify in Silicon). Add the
  `len(labels) != 1` refusal C1's rule has (about 19265), and twins: a direct holder and a holder by its call edge,
  with the label renamed and with it removed (goto and `assert false` removed too).
- **S1:** RO5's store check reads only the receiver's leading identifier (about 19933): a store through
  `loc(block_of(t), ...)` of a temporary tied to a read-only block is accepted (exhibit W1e). Identify the store's
  root positively (every store's receiver chain), with a twin.
- **S2:** pin the position of a read-only group: a holder's groups after its facts `requires` (X8), and in
  `program_start` the read-only rows where the encoder writes them relative to the mutable arrays' group (X9, X9b).
- **S3:** a clause row (`requires`/`ensures` of a holder) that names a read-only block and is neither a group row nor
  the framed contract read is accepted in any form (P7a `requires loc(GB_A__0(), 0).v_int == 99`, P7b, P7f): refuse
  it by positive identification (the encoder writes only the group rows and the framed read there), with twins.
- **S5:** a twin per item above and, where a mutation class can express it, an `ro-*` class.
- **N1:** `ReadOnlyBlockTests` call `lint_vpr` in process, which has no token stage; the return rule leans on that
  stage (record 0067 item 17) for `goto l_end;` variants. Make the tests that pin the return rule run the token stage
  too (or the CLI), so a future change to that stage cannot silently open B1's neighbours.
- Done means: every exhibit of CL3's blocking list and S1 to S3 refused, each with its twin in the tests;
  `lint_viper.py` over `$S/c2/st/*.vpr` (4,588 files) and over `$S/c2/vpr` (the regeneration, MANIFEST) clean;
  `test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` (with `CERASTES_TOKEN_CORPUS=$S/c2/vpr:$S/c2/st`)
  pass; `lintcmp.py` against the HEAD lint over `scripts/testdata` shows nothing newly refused outside part_c2. Report
  `-report-1.md` and hand back. **Do not start phase 2 until the orchestrator resumes you** (it snapshots your lint
  for the re-read first).

## Phase 2: Part H's rows (after the orchestrator's word)
Record 0075 item 16 with "Amended before H's code"; `$S/part-h-vir.md` §7 and `$S/il-analyst-h2-report-1.md` (the rows
owed: the `schar`/`uchar` suffixes in the counted views, the pinned counted `calloc` view with its zero row) and
`$S/edg-backend-h2-report-1.md` (the exact reason tails of a counted character view: `, record 0075 item 16`, and
`, every element zero` for `calloc`); Audit H's issue 1 (`$S/auditor-h-report.md`: the zero row pinned to range
`[0, n)`, inside the `res != null` implication, only in a calloc view whose reason ends "every element zero", with
twins `k <= n`, the row outside the guard, the row in a malloc view). Part H's Viper: `$S/h/vpr/` and `$S/h/st/`
(frozen/h; frozen/h2 changes no program's Viper and adds one rejection case). Done means: those lint clean (with
the 4588 C2 self-test files and the whole regeneration), the lint's tests pass, new classes leave 0 clean mutants.
