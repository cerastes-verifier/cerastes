# il-analyst-p, report 1 (S15 session 3): Part A's row texts, timed before the code

## Outcome
Every shape of Part A can be written with no `inhale`, axiom or trusted row, and none is slower than its mutable twin. Full texts, tables and wrong variants: `build/s15/s3/row-shapes.md`.
Three things need your decision:
1. [R] **Record item 2 must be amended.** A frozen matrix or array of structures needs a new proved method: recommended `fz_sarr_<tag>(r, n)`, one per element type, with a body (row-shapes, "Freeze"). `fz_arr_T` covers only one-block arrays (bool, enum, pointer). The quantified `exhale` is out: 3 matrices and 2 struct arrays ran past 180 s.
2. [R] **The exits need one share row PER LEAF** (`perm(leaf at element 0) == write / 2`), not one per array: with one leaf's freeze call missing, only that leaf's row fails.
3. [R] **A freeze with `N - 1` VERIFIES** (`lw/short-{S1,M}.vpr`). The lint must compare `N` with the allocation and the method's leaf list with the element type.

## Times (wall s; one run each, NOT medians: load went 15 -> 75 from other sessions) [R]
- Global groups, 3 objects in a function (load 15-20): int[8] 6; bool 6; enum 6; pointers 7; char rows 7; matrix 11; struct{m[2][3]} 14; struct{x,y}[4] 19; struct{es[3]} 23; struct{x,y,q,a[4]}[4]: 1 obj 18, **2 obj 111, 3 obj > 180**.
- Frozen locals (load 40-75): matrices 7 / 22 / **89** (mutable twin 8 / 28 / > 180); struct{x,y}[4] 13 / **104** (mutable 16 / 146); nested+array struct: 4 elements **> 500** (mutable also > 500: UNCLEAR whether it verifies at all), 2 elements 184 (mutable 270).
- Over 60 s: all the bold figures.

## Recommendation [I, from the figures]
Build all shapes. Values of a struct array: the encoder's per-element rows (`agg_array_start_rows`) at `write / 2`. List the struct-array cost as a limit; tests with one object of a nested/array-member element, none as a local in the normal tier. Do not build: the `exhale` freeze; one value conjunction per element; the conditional value row (`(k == i) ? v : ..`, 32 s against 111 s on two big objects, but a new lint shape and slower on small ones; in reserve).

## Wrong variants [R]
All fail at their own row (stores, kept share, wrong middle/last/zero-filled value, `assert false` with 1-3 objects, dropped freeze) except `N - 1` above. Table in row-shapes.

## Other facts [R]
- The global groups are hand-modelled on the pin's texts (no lowering exists); locals are the pin's mutable Viper with the freeze inserted by script.
- `cerastes_reads_range` of a global is refused, so a mutable global twin is a callee with pointer parameters (`il-analyst-p/ggen.py`).
- `char S[3][8] = {"ab", "cd", "ef"}` is refused today for a MUTABLE array too ("a row of an array of arrays initialized from a value"): a `const` string-row table is not in reach by Part A alone; pin it (M8) [I].
- A `reads_range` lend of a struct array takes a `min` expression exponential in the leaf count (question 1528): test lends at four leaves at most.

## Process
- Counsel calls: none.
- Not done: medians of three; lend of two big-element arrays; `const` structure locals with 3 objects; function-pointer arrays (same text as pointers [I]).
- For about a minute near 14:38Z I had 4 verifier runs against my share of 3 (two in-flight runs outlived their `xargs`); killed by process group, temp dirs removed. My batches that I stopped show exit 143. No process of mine is running.
- Files written only under `build/s15/s3/` (il-analyst-p/, row-shapes.md, this report, the state file).
