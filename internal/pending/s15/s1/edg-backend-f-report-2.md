# edg-backend-f, report 2 (S15 session 1): the lint over Commit 2's programs is NOT clean: STOP

**The lint as committed (383163a5db) refuses 14 kept files of 8 must-fail tests, 28 lines, all one rule: RO5** (`scripts/lint_viper.py:24486`, "a store through a read-only block's address"). **The emissions are correct; the rule is too strict since Part C. `check.sh`'s lint stage would be red** [I: it lints the kept Viper of these tests]. I changed nothing (the lint is not mine).

## What was run [R]
- `W/build` rebuilt first (driver comment; 0 warnings; `edg-backend-f/build3.sha256`, noted in `part-c-ready.md`).
- 242 files (every test and doc example new or changed against `1855e26f1b`, and `const_obj_*`), regenerated through the hook: 387 files expected, 387 written; then `lint_viper.py`: 28 problems (`edg-backend-f/lint2/{files.txt,run.sh,lint.log}`).
- The files: `const_conv_{array_cast_away_wrong.c, array_const_cast_wrong.cpp, find_write_readonly.c, fnptr_cast_wrong.c, owns_block_loop_static.c, readonly_cast_write.c, write_static_table.c}` and `fnptr_kconst_reject_const_cast.cpp`.
- Each flagged store stands behind its `assert !((perm(t.v_T) != write) || (perm(t.d_T) != write))` row, map tag `permission` at the C++ line (`lint2/rows.py`); the 14 runs for real give `permission` at the expected line (`lint2/flag-run.sh`; `owns_block_loop_static` fails first at its invariant, L15).

## Why it is a correct emission
Record 0078 item 3: "the address of a read-only block ... behind such a written cast is its address", and item 1: a store needs `write`, so no path writes it. Before Part C no cast could drop `const`, so no store could have a receiver tied to a `const` array's block, and RO5 ("no function writes a `const` array") held of every emission. It now holds only of verified programs. (String literals are not tagged blocks: the `lit_write_*` tests were never concerned.)

## The decision (yours; lint-owner's file)
RO5 lets a tainted store pass only where the lines before it are its own full-permission row on the same receiver, mapped `permission` (positive identification: that row cannot pass while the block is held at `write / 2`, so the store is one Silicon must refuse or never reaches; it also covers a verified `p = c ? K : a; if (!c) *(int *)p = 1;`). A store with no such row stays refused, as now. Needs the lint's tests and a mutant, and record item 13 one sentence.

## Note: a second refusal, older than Part C
The first pass (40 lines) also refused `const_conv_owns_range_offset{,_frozen}` as then written, `cerastes_owns_range(p + 1, n - 1)`: "a range whose count ... is not a literal or a formal of the callee" (record 0065 item 8). The same three lines come from a non-`const` variant built by the pre-Part-C binary (`frozen/merged`; `lint2/probe/nc1`). test-mutator-e's later edit (count `n`) is lint-clean. A limit of the lint on a form no kept test has; not fixed, not pinned.

## Counsel Q2
The seven pins (8 runs) are byte-equal in `merged/rej-out` and `proof-c1/rej-out`; the line is in `proof-c1.md`.
