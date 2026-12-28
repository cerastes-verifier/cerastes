Verdict: NOTHING BLOCKING. Two should-fix on the sound side (F1, F2: a `__wf` row that Silicon trusts can still be wrong and lint clean; Silicon then verifies a division by zero), one should-fix that fails closed (F3), four notes. The merge of the two lints loses nothing that I could find.

# Audit AL2 (Opus): the fixes after Audit AL (refs/tmp/s15-s3-5b) and the merged lint (refs/tmp/s15-s3-m2)
Lint run: a private copy of the merged file, sha256 5d944224.. (= the ref's and the checkout's). Here = `$S/audit-al2`: harness `h.py`, edits `a1`..`a7.py`, edited texts `e/`, own programs `c/` and `f/` (hook of `frozen/join/cerastes`), differential `diff.py`, tried fix `fix.py`. Line numbers: the merged `scripts/lint_viper.py`. [R] = output I produced; [I] = inferred. 10 Silicon runs, one at a time through `memrun`.

## Blocking
None.

## Should fix
**F1. A keep row `(C) ==> (h_post == h_pre)` is read for its form only (`ro_keep_condition`, `ro_range_guard`, `ro_guard_condition`): C can hold always, and it can speak of another cell than h's.** [R]
Program `c/o1.c`: `const int T[3]` beside `owns_range(p, n)`; the body writes `p[i]`; `ensures 100 / (p[i] - old(p[i]) + 1) >= -100`, a division by zero that the `__wf` shows. One row edited (line 140, the keep row of `T[i]`), the ghosts of the owned `p[i]` in it:

| text | condition | lint | Silicon |
|---|---|---|---|
| `e/o1` | the real text | clean | fails (3 errors), as it must |
| `e/o1-keep-self` | `(((block_of(E) == block_of(E)) && (offset_of(E) <= offset_of(E))) && (offset_of(E) < (offset_of(E) + 1)))`: holds always | clean | **verifies** |
| `e/o1-keep-retarget` | the table's own cover, unchanged: another cell's | clean | **verifies** |
| `e/o1-keep-pcover` | the exact cover of `p`'s range, whose atom is `owns_range`: no such row may exist | clean | **verifies** |

 - Also clean, not run in Silicon: `(p == loc(block_of(p), offset_of(p) + 0))` (`ro_tie_sides` excludes it, the keep rule does not), `(E == E with the index 0 + i)`, a cover `(bounds && (E == E respelled))`, a cover whose test is any text with `parent_of(` (`e/o1-keep-{eq-respell,eq-respell2,cover-self,parent}`). `true`, `!=`, `|| true` and `== null` are refused.
 - The docstring claims more than is checked ("a condition under which the lowering says that an element keeps its value"). "Another cell" was Audit AL's listed admission; it is cheap to close now, because the function already collects each ghost's place (`places`).
 - Fix, tried as a scan (`fix.py`): the condition's own place E is the ghost's in `places` (without a tie: it stands in the body); never `block_of(E) == block_of(E)` nor `offset_of(E) <= offset_of(E)`. 0 reports on the 149 emitted files of `m1/vpr` with a tag and an element ghost, and on part_a and my programs. It refuses `self`, `self-range`, `retarget`, `eq-respell`, `parent`.
   Still open after it: `eq-respell2` and `cover-self` (needs: the other side of `(A == B)` is a name; a cover's P is not E), and `pcover` (needs the atom: as fact (d) of `wf_fact_verdict`, a `reads` atom with its `ensures` partner, same count).
 - No mutation class covers a keep row's condition; `ro-arr-tie-index` reads ties of one state only.

**F2. Where the two rows meet: `hvq_<m>__<X>_pre(i) == hv_e<k>_pre` may name the ghost of the const TABLE's element** (`RO_GHOST_QUANTIFIED_RE`; `wf_fact_verdict` compares state and leaf steps, not the place). [R]
Program `c/o4.c`: `forall` over `reads_range(p, n)` says `0 <= p[k]`; `T = {-1, 2, 3}`; `requires .. 100 / (T[i] + 1) < 1000`. `e/o4`: clean, Silicon fails (1 error), as it must. `e/o4-hvq-table`, the tie's `hv_e0` printed as `hv_e1` (`T[i]`'s ghost): clean, **verifies**.
 - The same with a leaf (`e/w1-hvq-table`) and with a wrong index (`e/o3-hvq-index`) is clean. A wrong leaf, wrong steps and a crossed state are refused.
 - No loss of the merge: M4.5e3, 5b and the merged lint all admit a tie to the wrong ghost in a file without a table (`c/q1`, one ghost changed: 0 reports in each).
 - Fix, in the same scan: where `places` has the ghost, its place is `loc(block_of(X), i)` with the name's member steps. 0 reports on the same 149 files; refuses all three.

**F3. False refusal (fail closed): S2's form beside the holder rule's.** `r == 100 / T[i]` with `reads_range(p, n)` in the contract (`c/k7`; `% T[i].x`: `c/k8`; `T[i] / U[i]`: `c/k5`) is refused, 1 to 2 rows each. The argument is `C ? A.v : (K ? A.v : 0)` without parentheses of its own: `RO_ARG_READ_TAIL_RE` wants `: 0`, and `ro_drop_other_cover` wants the outer parentheses. Same in 5b [R]. An ordinary program; no file of the tree has it, so the first test turns `check.sh` red. Fix [I, not tried]: take the argument in parentheses in `ro_drop_other_cover` too, the tail also `: (<a group>)`.

## Notes
- N1. More false refusals beside a pointer's atom, all fail closed, all the same in 5b, none in the tree: a table read beside a range at an OFFSET, `reads_range(p + 1, n - 1)` (`f/{d,m,s,v}-off`, `f/b0`: `ro_other_cover` reads `offset_of(p)` alone); a whole clause `B[i]` of a `const bool` table beside a range, printed as two rows `COVER ==> B.v_bool`, `!COVER ==> false` (`f/b1`, `f/b-rng`); `K.v[i] < K.n` beside a range, the tie of `hv_g` with a pointer's element (`f/v-rng`: the older `ro_struct_wf_row`); `*p` beside a table (`f/{d,l,u}-one`: Audit AL's N1).
- N2. An integer range is that of ANY cell field of the file; with an enumeration's field also `0..1`, `-8..7`. `e/k10-bit`: `const int T` given `0..1` in a file with an enumeration is clean, and the two `__wf` errors of a division by zero disappear in Silicon (3 errors, then 1). Without another field it is refused (`e/div1-uchar`). A ghost whose place is known could be held to its block's field.
- N3. The bounds demand (an `assert`) of a `__wf` is read by no rule for a `const int` array: `(true)`, a grown bound, another index, the row dropped are clean (`a1.py`, `dem-*`). A mutable array is the same (`c/m1`), so it is older and not the holder rule's. For structures and matrices a changed table bound is refused, `(true)` and a dropped row are clean.
- N4. In the joined texts these edits are clean, and I did not attribute them: a call row's bound or body, a `requires` clause's own text, the trigger set of one framing row (`a6.py`, `*-callrow-*`, `*-req-bound`, `*-frame-trigger`). A value of `program_start` with no holder is clean, as listed.

## Held [R]
1. **S1's table on the merged lint:** `div1-tie-own`, `divm-tie-own`, `divm-tie-ne`, `div1-range5` are refused; the unedited texts are clean. **S3:** `w2-ptr-gc-3` refused. Audit AL's own programs are clean but for the listed `p10`, `p6`. One ghost, one place: a changed index, leaf or ghost of a tie is refused in `c/w1` (six ties, both arrays).
2. **The holder rule, the read** (`a1.py`, ensures alone and with the body's row): refused are K dropped, K grown, C `true`, another cell in front or in both, a flag, `+ 1`, a value in front, another zero, another field, no frame. Clean and harmless: C dropped, C's count changed, C twice (each still reads the one cell, whose permission Silicon asks for), and another index throughout (another contract). Of the briefing's list, no other block's element, index outside the guard, value or share gets in.
3. **S2's argument form** (`a5.py`, 57 edits of `c/g1`): refused are another array's cover or cell, a grown bound, another index, `true`, `|| true`, a negation, another zero, a nested or second read, arithmetic around it. Clean: a whole other valid read, a literal (another contract).
4. **Both rows together:** `forall_const_table*` (4 files) and the 9 programs of `orch/join`: 0 reports. Share, holder value, count, start count, leaf table, trigger, fact range, framing count edited: refused.
5. **The merge.** `lint_read_only` masks no row with a user quantifier, an `hvq_` or a pointer's name (`mask.py`, 3 texts), and its rewritten source stays inside it. Differential of random token edits: 5b against merged, 308 + 650 edits (the second run stopped at its time limit): 0 refused by 5b alone. M4.5e3 against merged, 949 edits: 21 refused by M4.5e3 alone, all in `c/o3`, whose unedited text it refuses too.
   `_offset_row_facts` (read): the merge adds a key `count_raw`, read by the offset loop rules alone; no `ro_*` rule calls it.

## Not reached
The unit suites and the mutation classes (not run by me); the two suites' logs; the S15 row alone in `check.sh`'s order; C++ `enum class` ranges.
