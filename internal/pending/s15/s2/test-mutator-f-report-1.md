# test-mutator-f, report 1: the mutation run after Commit 4

## Outcome
[R] Every row kind of record 0078 items 4 to 6 has a named test, a draft, or a stated reason: the table is `$S/rows.md`. No decision needed; nothing changed in the tree; no soundness finding.
Gaps in `tests/` (a kill only by a draft or a self-test case): an array member's rows in a loop invariant (no test has that shape); the lend's cell split (only `self: cstg_lendp_call`);
both lend splits beside a `const` scalar; an array member's loop snapshot term (only `self: cstg_beside`). Three drafts with twins, `$S/test-mutator-f/drafts/`, for the next session.

## 1. `viper_mutate.py` on the twins the earlier runs did not have [R]
40 files added under `tests/memory/negative/` since 9604346b7e beyond test-mutator-c's list: 11 are `rejected` (skipped), 29 are `error` twins. Frozen `mg`; the c23 Viper (c++20 for
`.cpp`), then the c++20 Viper of the `.c` ones (the two differ textually, so both were run). Logs `logs/vm-new-{c,x}.log`, `new-{c,x}.jsonl`.
780 mutants: 237 killed, 543 survivors, 0 invalid, no base differed. Freeze classes: all killed (none survives).
Survivors: 288 rows naming no block; 117 exit / pre-call `assert`s of a block's group (rows.md, note A); 92 `__wf` obligations over a block's value (the contract's own checks, true in the
program; the value row that feeds them is killed); 24 scope-exit `exhale`s (older lowering); 22 read rows and contract checks over a block's cells (true by construction for a holder).
By `--owed` shape (`logs/owed-all.md`, this run with b's and c's results): 1726 mutants, 128 tests, 216 of 326 (class, shape) groups unkilled, 157 of them not in G1's Viper; none of them is a
row kind that rows.md leaves open (classified by the families above [I], not group by group).

## 2. Row kinds [R]
`kinds.py` (runner, at most 6 Silicon with the above), passes `logs/kinds-pass{1,2,3}.jsonl`; self-test cases `st_mutants.py` (`logs/st-mut.log`); drafts `draft_mutants.py`; `lint_check.py`.
A "none of N" means the first N candidates tried (12, 24, 40 or 80 by pass), not every test.

## Found, not fixed
- [R] A correct-looking lend program ends in exit 3 beside `permission` when a callee gives back `reads(r->k1)` instead of `reads(p->k1)` and a `const` scalar is held (`r == p`): the
  program is in fact wrong (without the `const` object: `permission`, exit 1). This is the known listed shape (il-analyst-l-c report 1, section 8), not a new one. Nothing to pin.
- [I] `terms.value@lend` and the exit `assert`s have no test by argument only (rows.md notes A, B, C): "argued, not proved".

## Processes, counsel
Nothing of mine is running (`pgrep -f test-mutator-f`: none). counsel calls: none. Scratch Viper removed (`test-mutator-f/regen.sh` recreates it in 20 s; `kinds.py` reads `test-mutator-f/vpr`,
`st_mutants.py` reads `test-mutator-f/st`, the `cstg_*`/`cstl_*` files of the frozen self-test binary).
`git status` of `$W` shows ` M internal/notes/process.md`: not mine.
