# lint-owner (a test-mutator instance), briefing 1: the lint of the new groups (role name `lint-owner`)

Read `$S/briefings/common.md` first. **Your files:** `scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`. **Share:** 1 verifier run; lints with `CERASTES_JOBS=2`.

Record 0067 (default deny) and record 0078 items 6 and 13. Until il-analyst-L's first Viper stands you work from `$S/row-shapes.md` (il-analyst-P) and `$S/interface-notes.md`.
1. `ROBlock` and its readers (`ro_group_texts`, `ro_parse_group`, `ro_row_kind`, `ro_scan_rows`, `ro_body`, `HELD_CELL_ROW_RE`'s users): a block of one cell (scalar, function pointer), then (Part G2) of several leaves with ONE liveness row, each **by its exact text**. `program_start`'s rows for a block tagged `cerastes:read-only-global` are at `write / 2` and nothing else: a row at full `acc`, a missing or a doubled liveness row, a leaf without its flag or value row, a leaf named twice is an error.
2. A read `loc(GB_K(), 0).v_*` and a member's in a body or a clause: only in a holder. The address of a block only where record 0078 item 4 lists it; the store that record 0075 item 11's RO5 lets pass (through a tied local, behind its failing row) for the new shapes too, and no other.
3. `ro_is_facts_row` with a structure's `len(member(..))` conjuncts. **First show, with one run, whether a mutable structure global beside a `const` array fails the lint today** (`internal/notes/m4.8.md`): if so it is an older false refusal that this ends, with its own test.
4. `lint_mutate.py`: a class per rule above, registered beside the `ro_*` classes; every mutant killed or listed with its reason.
Proof: the lint over the whole regeneration as the base lint says (0 new reports), `lint_mutate.py`'s new classes, the two test suites through `run_selftests.py` when the orchestrator says so. Report after Part G1.
