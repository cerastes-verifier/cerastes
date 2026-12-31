# il-analyst-D (D3), report 3: rule D on the code of rules A to C (S20 session 1)

`S` = `build/s20/s1`, `A` = `S/il-analyst-D`.

## Outcome
Rule D is on c2a: `A/rule-d-final.patch` (against c2a), ref `refs/tmp/s20-s1-d3a` (2489752451), `S/frozen/d3a`, worktree `S/e-wt` [R].
The critic read found no defect. Verdicts change only by the two approved flips; no probe and no test ended in exit 3 from the rule [R].

## For the orchestrator
1. Apply in `$W` with `A/rule-d-final-onW.patch` (`git apply --check` passes on the current worktree). `rule-d-final.patch` does not apply there:
   `selftest.cpp` has cases121's line beside mine. The pair cases121 + cases122 was not compiled together; `grep` shows no name in common [R].
2. Trigger: rule D passes only `by_read = true` (its two `ap_quant`/`rp_quant` calls) and builds no trigger. A read-alone form changes `by_read`'s one place;
   then d3a, the 23 programs and the 16 cases must be built and run again. I ran no timing of D's line after your message.
3. Files: `src/vir/lower.cpp` (+408), `src/viper/selftest_cases122.inc` (293), `selftest.cpp` (+2), `selftest_cases35.inc` (the flip: description, `k.fail` gone).
   The test flip `negative/array_struct_loop_keep_false_alarm.c` (it verifies now) is not in the patch.

## The critic read (item 2)
- Unknown kinds refuse: `loop_writes_nothing` lists the pure `Expr` kinds, `index_walk_stmt` ends in `w.ok = false`; the `Stmt` fields it does not walk
  are annotations [R code].
- Calls: `index_walk_call` takes what `writes_in_expr` records; `loop_call_access` copies `local` and `path` only, never `index`, so a call target that
  is not missed refuses [R code]. Probes: `set(&v[i])` no pair; `set(&v[i].y)` pair for `x`, verifies.
- Address of `i`: the variable's function-wide flag. `&i` after the loop, `nop(&i)` before it: no pair. C++ `int &r = i` is refused (`unsupported_type`).
- Assignments (probes `A/p3x`, `A/p4x`, `A/p5x`, C23 and C++20, lane d3): pair and verified for `f(i = i + 1)`, `v[i].x = 5, i++`, `?:` arms, `&& ++i`, `++i`,
  `i += 2`, `2 + i`, `switch`, `for` with `continue`, `do .. while (++i < 3)`, `long`/`size_t`/`unsigned char` index, bool, pointer and nested leaves, `v[i] = s`.
  No pair (the `check` fails, as before) for `v[i++].x = 5`, `v[i - 1]` after `(i++, 0)`, `i--` in one arm, `i -= -1`, `i *= 2`, `i += one`, `s.v[i].x`,
  a member array's cells, a write through `struct P *` or `int *`, `(v[0].x = 9)` and `v[0].x++` as values.
- `while (i++ < n)` / `while (++i < n)` from 0 keep nothing below the first element written: as the record says.
- `goto` back is refused (`unsupported_statement`); forward out of the loop verifies.
- Nests: three loops verify; an inner loop whose CONDITION assigns `i` carries `i0 <= i` and verifies. A wrong twin (inner loop writes `v[0].x`) fails at its `check`.
- The walk refuses any `ArrayZero`/`ArrayCopy` of structure or array elements, also of another object: not reachable as far as read (`writes_in` would
  call `elem_cell_suffix` on it), and unrelated matrix and structure-array member copies in a loop still give the pair in the text [R].

## The proof (item 3)
- Self-test binary: 6232 lowering cases, 2012 rejections, 0 problems.
- Self-test files c2a against d3 (`A/d3-st-diff.txt`): 20 old `.vpr` (and maps) differ by `li_` lines and shifted `@ L` numbers, `e1e2b_loop_keep_false_alarm`
  also by its header; new: the 16 `loop_below_*`. Nothing else.
- Corpus c2a against d3 (`A/d3-cmp-vpr.txt`, `A/d3-vpr-diff.txt`): 39986 files, 46 `.vpr` and 46 maps differ, `li_` lines and `@ L` numbers alone.
  23 programs: report 2's 18, and 5 that c2a added: `loop_keep_{global_elem,held_global_local,named_objects}`, `negative/loop_keep_{global_elem,held_global_local}_wrong`.
  Refusal runs: not run.
- Lane: the 16 cases and the 20 old files by direct Silicon, each as its `expect` header (`A/st-d3-lane.tsv`; the 20 on c2a too). The 18 programs, both modes:
  d3 as c2a except `array_struct_loop_keep_false_alarm`, which verifies (`A/changed-{c2a,d3}.tsv`). The 5 others: as their `expect` lines (`A/new5-d3.tsv`).
- Times (taken before your message, load 138 to 141 of 172, the two-set form): 18 programs both modes 479 s on c2a, 522 s on d3; the three slowest of d3,
  run again, were faster on d3 than on c2a, so the difference reads as noise [I]. The cases take 9 to 13 s.

## Side finding (the base, not this row)
`A/p6x/matrix_copy_other.c` (a loop that also copies a structure with an `int m[2][2]` and one with a `struct P a[2]`) does not finish in 240 s on c2a or on d3:
not measured on either, not followed further.

## Counsel calls
None.

## Left behind
No process of mine is running (every lane run reported done). `S/e-wt` (its `build/env.sh` still names `frozen/e0`: take d3a's binaries by path),
`S/frozen/{e0,d3,d3a}` (d3 = d3a), `S/d3`, the lane's copies of d3 and e-wt's tests and include.
