# il-analyst-l-b, report 1: Part G2's lowering, the audit's case splits, the structure values in `__wf` (2026-12-26)

**Outcome:** built in `$S/g2-wt` (`src/vir/lower.cpp`, `src/viper/selftest_cases106.inc`); `$W/src` untouched. All three parts below; my self-test files verify or fail at their own rows; every self-test file of the base is byte for byte. No `g2.patch` (the tree's diff). Counsel calls: none.

## 1. Part G2 [R: `git -C $S/g2-wt diff`, line numbers of the tree now]
- **Group** (`read_only_group` :14666, `read_only_struct_group` :14801, `read_only_leaves` :14764): per leaf of the object view, two permissions at `write / 2`, flag, value (an array member: `array_start_rows` at the share), then ONE liveness row for the block, last; `perms` returned apart. **Positive identification:** cell leaf = `bool` / integer / enumeration / function pointer with `Value`, or a data pointer `Null`, or `Addr` of a global that is not read-only; array leaf = integers or characters (not enum), listed prefix known, rest zero; no owner, no marker, no array of arrays or structures, at least one leaf. Anything else: `internal_error`. `program_start` differs from il-analyst-p's hand text only in the bracketing of the facts row [R `diff`].
- **HeldGroup** :15029: one entry per leaf (its member block, count, suffix); `lv` only in a block's first entry. Readers: `own_live_perm` skips a null `lv` (the only reader of `lv`); `own_cell_perm` matches each leaf's block; `older_text`, `own_value_cells`, `own_param` read `sfx` / emptiness only.
- **Return and call rows:** every leaf's two permission rows, then one liveness row.
- **Reads by name:** contract (member, and element of an array member, `out-of-bounds` text names `K.a`), pre/post agreement (member; element of an array member), loop annotation (member and element: the named read, else a `permission` row that can only fail).
- **Unchanged and why:** `held_keys` already skips every read-only block; the copy's messages (their rows can only fail if a share is lost); the lend-and-hold row (says "the address of `K`").

## 2. Audit G1 should-fix 1: case splits on read-only cells
`held_cells` :25694: for each held read-only global that is no array, a scalar block's cell, a structure's cell leaves of the pointee's field, or its nested slots for a structure pointee. Used in `result_splits` (:25897, functions other than the entry, whose loop over all globals already has them) and in a loop for every pointer variable it assigns (:33181, the entry included). Empty `if`s; a function holding no read-only cell gets no new line.

| probe | before (binary of the G2 tree without the splits) | after, c / c++ |
|---|---|---|
| `e01_twoptr.c` | exit 3, 9.8 s | verified, 4.9 / 4.1 s |
| `e15_maxloop.c` | exit 3, 10.0 s | verified, 5.2 / 4.2 s |
| `e16_result_nonmain.c` | exit 3, 10.5 s | verified, 4.9 / 4.0 s |

**A holder of three structures of ten `int` leaves** prints 30 splits per result call site and per assigned pointer 30 at the body's start and 30 behind the loop (60 lines per loop and pointer). Candidates are already only the cells of the pointer's own type; with all leaves `int` that filter removes nothing. It is not bad enough to narrow: the same program's Viper (51 KB) takes 62.0 s, with the 56 unneeded lines removed by hand 59.5 s (one run each, Silicon alone). The time is the 30 leaves' group itself; its mutable twin (`reads(k1) && ...`) did not finish in 300 s.
Seen: without the splits the three scalar shapes fail; the member-leaf shapes verify even without them (`nosplit/`). Built for members as asked.

## 3. Structure values in `__wf` (edg-backend-b's "Contract values"). **For Audit G: `lower.cpp` :40329**
In `wf_method`'s facts, for the ghost of a read of a CELL LEAF of a read-only structure the function holds (`held_globals(f)`, `read_only_leaf` of that path): `ghost == the leaf's value` (literal, `null`, `loc(GB_h(), 0)`), pre and post states; it replaces the agreement row for these leaves. Array elements: not stated (so `ensures(r == x * K.v[1])` is still `overflow` [R `e2e/elem_ens.c`]). Scalar blocks and `const` arrays: text unchanged.
**Why it cannot be false:** the block's group holds `write / 2` of the cell and nobody gets the rest, so the cell has that value in every state of every execution; the same row stands in the holder's `requires` and `ensures`. **Vacuity:** only where a clause contradicts the value, where the method's own precondition is already unsatisfiable (`requires`: no caller can call it) or its postcondition fails; a mutable global with two contradicting `requires` does the same. I saw no way for it to be false or to hide a fault of a program that runs.

## Evidence [R: outputs of this session in `il-analyst-l-b/`]
- `cerastes-vir-selftest`: 5597 lowering, 1792 rejection cases, 0 problems; against the frozen base's files (`il-analyst-l/stbase`): 10994 files, 0 missing, 0 differ; 100 new (`cstg` 36, `rosg2` 27, `cstl` 19, `rosg1` 18).
- Silicon over the 100 new files at the final code: 100 of 100 as their `expect:` lines say (`sil-all.sum`).
- `cerastes verify` (`e2e/`): `lend`, `loop`, `ctr`, `wf`, `struct1` verified; `lend_wrong` `check`, `loop_wrong` `invariant-entry`, `ctr_wrong` `out-of-bounds`, `wf_zero` `division-by-zero`, `wf_over` `overflow`. `contra_req` (a `requires` that contradicts the value) fails `precondition` at the call, `contra_ens` `postcondition`; `elem_ens` (an element in `ensures`) is `overflow`.
- Liveness once: `cstg_loop_vacuity` (four leaves) fails both `check(false)`, in the holder and in `main`.

**Times** (Silicon alone, JVM included, 2 at once, median of three (min-max), load 20-54, so wide; `time.log`):

| structures (two scalars, a nested one, `int[8]`, `char[8]`) in one holder and `main` with a loop | 1 | 2 | 3 |
|---|---|---|---|
| this lowering's program | 17.7 (6.6-22.4) | 46.4 (16.8-47.0) | **106.9** (68.8-149.3) |
| il-analyst-p's hand text (cut down: no `__wf`) | 16.6 (5.7-18.5) | 37.1 (13.4-37.3) | 85.9 (49.0-117.9) |

Three such structures are over 60 s (68.8 s in the quietest round).

## For the orchestrator
1. **Older limit, severe, not mine to change: lending a whole structure to `reads(*s)` is exponential in its leaves.** The amount is a nested `ite` that writes its left operand twice (`min_perm`). The FROZEN BASE emits 162 MB of Viper for a mutable local `struct` of 8 `int`s passed to `reads(*p)` (`p/blow.c`); Silicon runs out of memory on 32 MB. `const` structures (frozen locals, and now static ones) meet it. Fail closed (exit 3 / timeout). Binding the minima to locals would change existing programs' Viper: a row (M8) or a decision, and a page sentence.
2. **The lint does not know the structure group yet** (`struct1.vpr`: "a row that names a read-only block and is not its group"). New shapes for lint-owner: the per-leaf group with one `lv`; per-leaf return and call rows; the `__wf` rows `requires hv_.. == value`; the splits `if (v == loc(member(loc(GB_..(), 0), k), 0)) { }` and over `loc(GB_..(), 0)`; named reads in loop annotations.
3. **Self-test file:** I appended il-analyst-v-b's `rosg2*` cases, removed `rosg1rej_k1_struct`, and changed one of v-b's cases (`rosg2_arg`: `get_s`'s atom is on the member, item 1). `define_rosg2_cases` and `define_cstg_cases` are called at the end of `define_rosg1_cases` (I did not edit `selftest.cpp`, which is not in my list). Counts for `check.sh`'s floors and `test_run_tests.py`: 5597 / 1792.
4. **For edg-backend (seen, not mine):** `ensures(cfg.p != 0)` over a `const` structure with a pointer member is refused in C ("a member of the `const` structure ... in a constant expression before its initializer is read, or one that is no single value", `e2e/wf.c` as first written).
5. **Not built (completeness only, fail closed):** an element's value in `__wf`; `group_rooted` does not know `&K` or a member array's decay (record 0075 item 9's S16 exemption). A member `char` array as a string argument is refused by the encoder (M8), so point 7's "string parameter" has no program.

Not run: `run_tests.py`, `check.sh`, `viper_mutate.py`, the lint beyond item 2. No process of mine is left.
