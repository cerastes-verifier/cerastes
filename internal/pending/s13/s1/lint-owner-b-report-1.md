# lint-owner-b report 1 (S13 session 1): the lint of Part V, FL-1 tighter, and Re-read 2's R2-1

## Outcome
The lint accepts record 0073 item 18's `if` over a chain and refuses changes of it; the plain block site is tighter (advisor report 2, Q3); a lemma's entry snapshot is admitted (R2-1). [R] = run or read this session.

Patch: `lint-owner-b/lint-v.patch`, against `refs/tmp/s13-s1-f2` (the same `scripts/` as Commit 1, `ef2ed86763`); `git apply --check` on the worktree: APPLIES [R]. Its sha256 starts `db29ceaf`. The files are `lint-owner-b/v/scripts/`. I did not write in `$W/scripts`.

| Check | Result |
|---|---|
| `test_lint_viper.py` whole, final files | **2938 OK** (rc 0, 1658 s; `lint-owner-b/test_lint_viper.log`) |
| `test_lint_mutate.py` whole, final files | **141 OK** (rc 0, 970 s; `lint-owner-b/test_lint_mutate.log`) |
| `test_viper_tokens.py` (its files are unchanged since) | 121 OK (1 skipped) |
| the lint with R2-6 (stricter than this patch) over `v3/vpr` whole (15743 files) | clean (`r26-v3-lint.txt`); my own run of this patch over it was stopped, superseded |
| every `.vpr` of `v3/vpr` and `v3/st` that holds a lemma (241, the 4 pair files among them) | clean; the one message is the copy directory's missing MANIFEST |
| the lint before R2-1 over `v2/vpr` (15739 files) and `v2/st` (5235) | clean (`st`: the missing MANIFEST only) |
| the lint before R2-1 over `v1/vpr` (made before B1) | 108 messages, all in the 6 files of 3 payload programs that lack a root row; Commit 1's lint names the same files |
| `lint_mutate.py`, the two chain classes over the 6 `chain_*` fixtures | 207 + 64 mutants, 0 accepted |
| `run_selftests.py`, `check.sh`, any verifier run in Silicon | not run |

A first whole run of `test_lint_viper.py`, before R2-1, ended 2933 OK; a first run of `test_lint_mutate.py` I stopped (its own process group) when R2-1 came in.

## What the lint does now
- **The chain's block** (`chain_unfold_problem`, `lint_viper.py`): entered for an `if` whose last conjunct is `perm(PL(<path of one or more links>)) >= write`. It requires: the root a C variable `v_<name>__<n>` of the method; every step a link of the node before it (field type and predicate body); the predicate that of the last cell's pointee; the head's text built from the path; the body the one `unfold` over the same path; in the run of blocks in front, the chain one step shorter, not this chain again, and the root's own block not behind it; in a loop, the root's own block in front (which `lint_list_loops` judges: held or declared). The map entry was already read (`link_path`).
- **Holder or node** (your item 2): the text does not say for a local; only a formal's structure is written (`cerastes:struct-types`). So the lint does not try: inside a loop it requires the root's own block, which a holder never has.
- **Before a `switch`** (item 3): no rule reads what stands behind an inserted `unfold`; the corpus lints clean.
- **Plain block site:** `names_struct_pointer_cell` (was `names_node_link_cell`): any `v_ptr_struct_*` cell of the root. No corpus file is lost. The record's clause now reads true: "only where no member of its structure is a pointer to a structure".
- **R2-1, L3:** `lemma_entry_snapshot_ok`: `eb_<N> := <value>` with `var eb_<N>: Ref` at the method's top, the value what `ref_read_ok` admits for an ordinary method's snapshot, and nothing in front in the body but `var` lines, parameter copies and other snapshots (so it is in all 1352 assignments of v3 [R]). `lint_ghost_refs` still requires one assignment outside loops. No mutant class (not a one-line one).
- **Lemmas and chains (question 1212):** L5 already refuses any line of a lemma that names a `PL_` predicate, so no chain block can stand in one.

## Tests and testdata
`ChainUnfoldTests` (12), `ChainClassTests` (3), `LemmaEntrySnapshotTests` (5), one new test of the plain site; the FL-1 test's table now asks for any structure. Mutant classes `chain-head-conjunct`, `chain-unfold-other-path`. New: `testdata/predicates/chain_{holder,node,tree,loop,switch,mutual}.{c,vpr,vpr.map}` (the emitter's, `lint-owner-b/regen.sh`, the frozen v1 binaries) and `lemma_entry_snapshot.vpr(+.map)` (v3's, the pair's C23 file unedited).

## Not checked by the lint
- A chain block dropped whole (presence: `viper_mutate.py`'s), and a node variable's own block dropped outside a loop (its chain then reads as a holder's).
- The member index of the first step where no block of the root stands in front (a holder's structure is not in the text); another variable of the method as the root (Re-read 2, R2-3).

## Processes
All mine are stopped. I stopped one run of my own (`test_lint_mutate.py`, process group 3298690, cwd under `lint-owner-b/v`). Nothing of another session's was touched.
