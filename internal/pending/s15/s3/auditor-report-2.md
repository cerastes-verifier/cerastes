Verdict: NOTHING BLOCKING. Three should-fix: S1 a tie of two element ghosts in a `__wf` with a condition that always holds passes the lint, and Silicon then verifies a division by zero (yardstick of GL2 S1 and GL3 S1: `requires false` there is clean too); S2 the lint refuses a correct ordinary contract, `r == 100 / T[i].a`; S3 the pointee of a `const` structure's pointer ARRAY MEMBER is not compared.

# Audit AL (Opus): the lint of Part A, snapshot refs/tmp/s15-s3-c5l, base e43d993730
Here = `$S/audit-al`. Lint read and run: sha256 46acfe56.. (= the snapshot's; the same file as in the suites' log). Harness `h.py`, edits `a*.py`, `b*.py`, edited texts `e/`, own programs `c/`. Line numbers: the snapshot's `scripts/lint_viper.py`. Everything is output I produced [R] unless marked [I] or "log read". About 1,700 edited texts linted; 6 Silicon runs, one at a time through `memrun`.

## Blocking
None.

## Should fix
**S1. `ro_element_ghost_problems` (:26613), `ro_unit_wf_row` (:26561), `ro_struct_wf_row` (:25600): the condition of a tie is not read exactly, nor are the bounds of a range.**
Program `c/div1.c`: `static const int A[3] = {1,2,3}`, `ensures 100 / (A[0] - A[1] + 1) >= 0` (a division by zero). Only the `__wf` shows it.

| text | edit (one row) | lint | Silicon |
|---|---|---|---|
| `c/div1.c.vpr` | none | clean | fails (3 errors), as it must |
| `e/div1-tie-own` | `(A[0] == A[1]) ==> (e0 == e1)` with the index 1 printed as 0 | **clean** | **verifies** |
| `e/divm-tie-own` | the same in a matrix (`c/divm.c`) | **clean** | **verifies** |
| `e/divm-tie-ne` | `==` printed as `!=` (units only; refused for a `const int` array) | **clean** | **verifies** |
| `e/div1-range5` | both ranges `(5 <= e) && (e <= 5)`: a value, spelled as a range | **clean** | **verifies** |

 - Also clean: `(true) ==> (e0 == e1)`, `(true) ==> (e0_post == e0_pre)`, `(e0 != e1) ==> (e0 == e1)`, an empty range `5..4`, the own address respelled (`(1 - 1)`, `(1 - 0)`, `res - res + i`), a true tie or keep row with the ghosts of OTHER cells (this last one is the listed admission).
 - Base lint: refuses `div1`, edited or not (F1's false refusal), so F1's end is what lets `div1-tie-own` through.
 - The same range over a structure's ghost `hv_g` is refused: the exact rule is there (`ro_ghost_implication` :25679, `ro_wf_place` :25661) and was not carried over to `hv_e`.
 - Fix, tried as a scan (`fix.py`): state "same" needs `(X == Y)`, `X != Y` as text, each side `ro_wf_place` or `loc(block_of(p), offset_of(p) +- i)` of a name. 0 ties reported in the 230 tagged files with an element ghost (base corpus, 124 new self-tests, 207 corpus texts, my programs); it refuses every wrong tie in the table. Integer bounds: one of `VIEW_INT_RANGES`, else the range of an enumeration of the file (enumerations need their own reading: 0..1 is real text). Keep rows: `ro_guard_condition`, the folded `GB() == GB()` form, or a unit's cover.
 - The docstring of `ro_element_ghost_problems` ("anything else is an error") and lint-owner-b's "a value of an element's ghost is a report" claim more than is checked until then.

**S2. A false refusal (fail closed): a framed read that is a whole ARGUMENT** (`ro_unit_framed_in` :26376; the older `ro_strip_reads` :27387 likewise).
 - The lowering prints `c_div(100, COVER ? A.v_int : 0)`, with no parentheses of its own; the reader wants `(COVER ? A.v_int : 0)`.
 - Refused: `r == 100 / T[i].a`, `100 % M[i][1]`, `100 & M[i][1]`, `100 / A.m[i][0]` (`c/d1 d2 d8 d5`), and `c/p11`. `100u << M[i][1]` is clean. For `const int A[2]` (`c/d3`) base refuses too.
 - No file of the tree has the shape (0 reports there), so nothing is red; the first test that has it turns `check.sh` red.
 - Fix, tried in memory (`fix2.py`): accept the unparenthesised form between `(` or `, ` and `)` or `,`. All five Part A files become clean; `d3` needs the same in `ro_strip_reads`.

**S3. The pointee of a pointer array member of a `const` structure** (:3040, `addrs`). The new line reads `b.units` only; an array leaf of a structure (`int *q[2]`, a `ROLeaf` with a count) goes into `sarrs` with an empty list. `e/w2-ptr-gc-3`: `U.q[0]`, a `v_ptr_int` cell, holds `loc(GB_gc__0(), 0)`, a `char` global: clean. The same edit in an array of pointers and in an element's pointer leaf is refused. A read through it still fails on permissions [I]. Fix: add the leaves with a count to `addrs`.

## Notes
- N1. Two false refusals older than this diff (base refuses them too), fail closed: `*p` lent beside elements of a `const int` array in one contract (`c/p10`, 8 reports; base 12); a matrix local in a braced `case` block with two later `return`s, "not exhaled before this `goto l_end`" (`c/p6`, also without any `const`: `c/q6d`).
- N2. A copy out of a table entry: the array member may come from another element than the text's own (`e/cp-elem`, index 1 -> 0: clean). As for every value, only a test sees it.
- N3. A holder's `requires` with `offset_of(<cell>) < 0` or `len(block_of(<cell>)) == 77` is clean, in all five shapes. A contradiction there makes the method vacuous, as `requires false` does (clean too, and a legal contract).
- N4. A matrix's row length grown in every row is clean (`s4-GB_G__1-grow`, a mutable one): the listed admission. An array of structures, and a matrix member of a structure, grown everywhere are refused.
- N5. One weakening of `lint-owner-c/weak.py` fails no test: `lens-anywhere` (`not seen_owner`), in its own log (`logs/weak-final.txt`, rc 0), and I found no mention of it in its state file. I moved a mutable matrix's length row behind the first group: clean, and harmless (a pure fact).
- N6. A dropped `goto` of a `switch` or loop exit is clean (`sw-s1-goto84-drop`): the lint reads no control flow; older than this diff [I].
- N7. My private lint copy had no `internal/decisions`; I linked it (`audit-al/lint/internal`), else every file is refused.

## Held (each edit refused)
1. **Lengths:** another length or path in all rows, in the holder only, a second and a third row, spelled into another clause, dropped from `program_start` (dropped from or doubled in a holder: clean, a fact less or the same one); the count of elements in the groups, the facts, both; grown consistently with the entry right, dropped, naming another type, bogus: `const` arrays of structures, matrix and `bool` members, mutable arrays of structures. A row stated twice in a holder is clean and harmless.
2. **Share (the "lint only" rows of `rows-a.md`):** no amount, `write / 3`, `wildcard`, `1 / 2`, dropped, doubled: the first, middle and last row of each clause list of five shapes; liveness per leaf, in a conjunction, respelled.
3. **Values:** `program_start` or the holder alone, the zero rest's value and start, out of range, a `bool` 2, a pointer at offset 1, at a read-only or undeclared global. (The same wrong value everywhere is clean, as it must be.)
4. **`__wf`:** `e == v` in 6 spellings, `e0 == e1` with no condition, a tie across states, an `assume`/`inhale` in the body, a renamed method. **A holder's `requires`:** 20 further spellings of a value, a flag, a share or an address, refused in all five shapes.
5. **Freeze:** the call with N-1, N+1, an expression, doubled, dropped, on one path, on another local, of another method; the method without any one row, short in either binder, from 1, whole, trusted, without a body, `ensures false`, a second one; allocation and method both short; the exit row dropped, short in either binder, from 1, `>=`, `write`, on flags, `|| true`, on the first cell only; every `exhale` dropped, doubled, raised; `switch` bodies, `break`, `continue`, members, parameter copies. The ten wrong hand texts of `orch/lastcell` each add their report.
6. **Escapes:** no tag, a misspelled tag, a renamed `program_start`, holders under four other names with a raised share, a store, an `inhale`, an `assume`.
7. **The copy rows** (`ro_copy_flag_rows`): 18 of 22 edits refused; the other four: N2, a wrong destination member and an index out of bounds (Silicon's rows [I]), an `assert false`. The admitted line is an `assert`, so it adds no fact. **Own-amount terms** beside a lend: 132 edits, all refused.
8. **`lint_facts_row_untagged_lengths`** (:22276): right; a wrong length with the entry right, dropped or bogus is refused. Its exit "no structure allocation" is safe where I looked: the lowering printed `alloc_struct_..` for each structure type of my programs, with or without a local.
9. **0 reports:** my run over the 124 new self-test files, the 207 corpus texts and `orch/{exitrow,copylint}` (336 files): 0. `pa1/vpr` equals `base/vpr` byte for byte (17,884 files; the 25 not in it are the vlibc fixtures the orchestrator compared apart). Log read, not rerun: base 17,909 clean, base/st only the MANIFEST notice; the two suites' 72 shards (3,561 tests), rc 0, on this file.
10. My own programs of the new shapes that were emitted: clean but for S2 and N1.

## Not reached
The mutation classes `ro-arr-*` and `freeze-*` run by me, the unit suites run by me, quantified ghosts `hvq_` over a `const` array, `requires` of a method without a body. No process of mine is left.
