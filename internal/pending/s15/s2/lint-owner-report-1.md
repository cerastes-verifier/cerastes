# lint-owner report 1 (S15 session 2, Part G1)

## Outcome
Part G1's lint rules are built and accept Part G1's final Viper (frozen g1a). One suite still runs: `test_lint_mutate.py` whole, detached, log `S/lint-owner/test_lint_mutate.log` (process group 3732104, script `S/lint-owner/fullmut.sh`; its last line will be `rc=<n> <time>`). `W` is the worktree, `S=$W/build/s15/s2`, `L=$S/lint-owner`.

## Files (final; sha256 for the audit's snapshot)
- `scripts/lint_viper.py` dc0364ec5f963ebc76f71b3e6b7a3101c79f96bd34a45a7a98522c1676b5ac2e
- `scripts/lint_mutate.py` ff3b3b4eaeaf5a41174eb953523a130849134f6c2816d0884d4a760114ee38a6
- `scripts/test_lint_viper.py` 9ca04476d8f0885f0f5ccdd707a442cb3f1691db0141526023f1d9dafe7b4a3b
- `scripts/test_lint_mutate.py` 270de920f78c127dc15cab035ffde96ef5db7b4d5152b33c4b4f67163956adfa
- NEW, untracked: `scripts/testdata/part_g1/` (9 fixtures with maps; needs adding to the commit).
- My copies from before the first edit: `L/bak/`.

## Point 3, the one run first [R]
A mutable structure global beside a `const` array: refused today. Frozen base binary, base lint: `the global facts row of program_start says len(GB_table__1()) == ? where the group of GB_table__1 has 2 cells` (`L/p3/sg_beside_ca.vpr:31`). The new lint is clean on it; fixture `emitted_struct_beside_const`, test `test_a_structure_global_beside_a_const_array`.

## What the new rules accept (positive identification) [R]
- **Scalar block** (`ROBlock.cell`): head `acc(loc(GB(),0).v_T, write / 2)`; then exactly flag permission, flag, `loc(GB(),0).v_T == <literal>` (bool: true/false; in the range of T), liveness row. T: the integer fields, `bool`, `enum_*`, `fn_*`, `i<N>`/`u<N>`. Return and call rows: the two `assert acc` rows and `assert perm(lvloc..) >= (write / 2)`.
- **A clause** (holders only): reads `L.v_T`, `L.d_T`; a loop's invariant also `L != null`/`== null`. No `acc`/`perm`/`old`/`forperm` whose argument names the block.
- **A statement** (`L = loc(GB_K(), 0)`): the reads; `perm(L.v_T)`, `perm(L.d_T)`, `perm(lvloc(block_of(L)).lv)`; `loc(block_of(L), offset_of(L))`, `len(block_of(L))`, `offset_of(L)`; the null test; in an `assert` or a call the alias tests of a two-pointer lend (`L == p`, the `lvloc` pair; `p` a name or a global's slot); `L` as a whole call argument, or as the whole value of a local that is not `res`; any line `if (C) { }` with an empty body. Refused: store into the block, `L` stored into a field, returned, in arithmetic, `acc`/`inhale`/`exhale`.
- **Methods that hold no group** (bodyless, `__wf`, the entry's contract) name no scalar block.
- **RO7, the coordinator's rule** (`ro_once_problems`): in each clause list each block's liveness cell stands exactly once where the list holds its group, else never, and no permission row of a block stands twice. It reads no group shape (a member block's `lvloc` counts as the block's), so it holds for arrays and for G2's several leaves unchanged.
- **Facts row**: each global's `len` and `lvloc` both, a structure's `len(member(..))` and slot facts beside them; outside `program_start` exactly `program_start`'s atoms.
- **Held-group rows** for the snapshot and lend rules (`held_cell_row`): a scalar block's value row is one cell, `[0, 1)`. Without this the lint refused correct loops and lends.
- **Lend and hold**: the second text (`one `const` object`). **A global's value** may not be a scalar block's address (Part P relaxes it).
- **RO5's one store** needs no change: it works through a tied local for the new shape too (fixture `emitted_ro_cell_store`).

## Proof
- **New lint over the base's regeneration and self-test files: 22,755 files, no report on any file** [R: `L/base-lint-new.txt`, `L/basecmp.steps`]. Its rc is 1 for one directory notice: `base/st: .vpr files but no MANIFEST`. So 0 new reports; the base lint was not run beside it (nothing to compare).
- **Frozen g1a** [R]: the 37 new self-test files (`cstl_*` 19, `rosg1_*` 18; no other self-test file differs from the base's) clean; 124 files of `tests/**/const_stat_*` and the two doc examples clean, none missing.
- **`test_lint_viper.py` whole: 3,178 tests, 1 failure** [R: `L/test_lint_viper.log`]: `HeldLendTests.test_the_rules_are_functions_that_a_weakening_would_have_to_change`. It is my artifact: it reads `inspect.getsource`, and I edited `lint_viper.py` while the suite ran, so the line numbers were off. On the final files it passes, with `HeldLendTests` and the four read-only classes: 97 OK. The whole suite has NOT run again on the final files.
- **`test_lint_mutate.py` whole: running** (see Outcome). Before it, `RoCellClassTests` + `RoClassTests`: 12 OK.
- **Mutation** (`lint_mutate.py`, `--scope contracts`):
  - New classes `ro-cell-*` (21) and `ro-lv-*` (3, your row dropped / doubled / group doubled): every mutant refused over `testdata/part_g1/`, and `ro-lv-*` over `testdata/part_c2/` (the arrays) [R: `L/mut2.txt`, `L/mut3.txt`; in `mut2` the held/lend/cell classes are sampled at 40 a file].
  - `ro-held/lend-*`, `ro-cast-*`, the old `ro-*` on the new fixtures: 0 clean, except `ro-value-changed`: **2 listed survivors** (`emitted_ro_cell_mixed.vpr:49,50`): `program_start`'s values of an array that no method holds. Trusted as a global's initial value (decision 0041 item 3); the class counts a facts row as naming the block. Not new [R: `L/mut4.txt`].

## Changes of older behaviour you should know (audit's attention)
1. **Two holder calls in one expression (`f() + f()`) were refused by the lint, for arrays too** [R: base binary + base lint on `L/shapes/a2.c`, 3 problems]. `const_stat_scalar_chain.c` has the shape, so `check.sh` would be red. Fixed for every block: the rows before calls are a queue, each call takes its own from the front in order. The old comment already said this was intended.
2. A facts row outside `program_start` must now be exactly `program_start`'s atoms (before: any `len && lvloc` pairs).
3. `lint_mutate.py`: `ro-clause-value-added` and `ro-value-changed` (at `program_start`) leave scalar blocks alone (their own classes cover them; a clause reading `L.v_T` is legitimate).

## Older false refusals seen, NOT fixed (all fail closed; yours to place)
- **Arrays: a contract that reads `K[0]` beside another pointer's atom** (`requires(reads(*p) && *p == K[0])`): "a permission row ... is not its group", and its body rows (7 problems on the base: `L/shapes/a1.c`). **This matters for G2**: `reads(*p) && *p == g.x` is the common contract, so a structure block must take the scalar's subject check, not the array's blanket test.
- Arrays: the empty case split `if (t == loc(GB_K(), 0)) { }` (known, m4.7 s4). Accepted for scalar blocks only.

## Seen about others' work [R]
- The encoder refuses `*&K` in a contract, an invariant and a `check` ("the address of a `const` object", with edg-backend's g1 binary), so the lint's clause reads are exercised only by the self-test cases.

## Part G2: the shape of the parser (not built)
- `ROBlock` takes `leaves` (member path, cell or array, field, count, values); group = each leaf's rows (scalar 4; array 3 quantified + one per element) then the one liveness row; `ro_head_name` gets the two member heads; `ro_group_texts` stays the one text.
- Return/call rows: every leaf's two `acc` rows, then one liveness (`ro_row_kind`, and the V/D/L shape in `ro_body` becomes (VD)* L).
- `held_cell_row`: per leaf, as the lowering's `HeldGroup` per leaf prints (to be read from its Viper).
- `_lint_globals_rows`: a structure block is an `srows` entry, not `arows` (member lengths are already in the facts parser).
- Clauses and statements: the scalar's forms over `loc(member(..), 0)` chains, the array forms over `loc(member(..), 0)` as `ga_`.
- RO7 needs nothing.

## Notes
- Three fixtures (`emitted_ro_cell_types`, `_mixed`, `_pointer_global`) are from edg-backend's `cerastes-g1`, whose block order differs from g1a's; both lint clean. Not refreshed (your snapshot).
- `scripts/format.sh --check`: 175 files conform.
- Counsel calls: none.
- Processes: only the detached `test_lint_mutate.py` run is left (above).
