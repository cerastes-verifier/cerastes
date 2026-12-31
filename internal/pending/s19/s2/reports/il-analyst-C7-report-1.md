# il-analyst-C7, report 1 (S19 session 2): C11, a local array of structures with eight members

## Outcome
**There is no repair by naming or binding.** Three changes that keep the meaning of what is lent and asked do give all three
programs a verdict (pass 13 s, wrong 65 s, unwritten 187 s), but each changes the shape of the text, one of them on every
write of every program. None is in S19's column of the plan's table. My advice: build nothing in S19; page and M8. Nothing built.

## What grows
Text grows linearly with m (members; 2 elements): 2m quantified `acc` in `alloc_arr_struct`, 4m field writes, one write row per member
and element reading `perm(t.v_int)` and `perm(t.d_int)` (4m reads), 2m exit `assert forall` + 2m `exhale forall`, and with the
check 4m+1 quantified asserts. Every member shares the two fields `v_int`/`d_int` (decision 0032), so each field holds m
quantified chunks plus a singleton chunk per write (up to 2m). Silicon's `perm()` on a quantified field summarizes all chunks of
the field (`rules/HeapSupporter.scala`, `evalCurrentPerm` ~323: `heapSummarisingMaps`, then `assume PermAtMost`). That those
definitions stay in Z3's context for later queries is my reading of it, fitted by the measurements, not observed in an SMT log.
`writes_only` (no check): m=2 7 s, 4 12 s, 6 31 s, 8 289 s (il7-1). Without the write rows: 20 s (`wo_noperm`).

## Measurements (Silicon wall s, lane, one run each, box load 78 to 117 of 172; ">400" = not measured, time limit)
"acc" = write row `assert !((perm(t.v) != write) || (perm(t.d) != write))` -> `assert acc(t.v) && acc(t.d)`.
"mg" = the m per-member quantifiers of one field (alloc and exit) -> one `forall k, m :: ... 0 <= m < 8`.
"split" = the check's one `assert forall` over 8 conjuncts -> 8 asserts, one conjunct and one trigger each.

| program | as emitted | acc | mg | acc+mg | acc+split | mg+split | acc+mg+split |
|---|---|---|---|---|---|---|---|
| w8_writes_only | 289 | 26 | 23 | 9 | - | - | - |
| w8_pass (exit 0) | >300 (table T-C) | 52 | 36 | 14 | - | - | **13** |
| w8_wrong (exit 1) | >300 (T-C) | >400 | >400 | 364 | 140 | 230 | **65** |
| w8_unwritten (exit 1) | >300 (T-C) | >400 | 251 | 186 | - | 262 | **187** |

- acc+mg+split, errors are the right rows: wrong fails at the value of member 7 (`ws_split_mg.vpr@183`), unwritten at `d_int` of
  member 7 (`u_split_mg.vpr@168`). Four members under all three: pass 8, wrong 15, unwritten 24 (table T-C: 20, 148, 71).
- **Naming control** (`w8_writes_only_pn`: the two `perm` amounts first assigned to `Perm` locals, the analogue of record 0086
  item 1): 289 s, the same as emitted. Silicon gives a local the term itself.
- Alloc merged only, exits per member: writes_only 77, pass 128.
- Not the cause: flag facts of alloc (`wo_nod` 261), bounds rows (`wo_nobounds` 218), one trigger on the check (>400), exit
  asserts in a failing program (>400). A failing quantified assert is slow by itself: cut off right after the failing row,
  wrong and unwritten are still >400 (`wr_trunc`, `un_trunc`); with the two elements written out and no quantifier, wrong
  fails in 35 s (`ws_unroll`).

## What each change would take
1. **acc** (writes only and pass get a verdict in 26 and 52 s; wrong and unwritten do not). `may_write`, `lower.cpp:4711`, not
   in S19's column. Same meaning (held >= write, and no field amount exceeds write). Only the `share == nullptr` form: under
   `share` (record 0078) `>=` would ask less than `==`. The row must be marked `insufficient.permission` (`report.cpp`,
   `marked_id_ok`). It changes every write of every program: the row's text is on 3629 lines of 686 files under `tests/` and
   `selftest*.inc`, and `lint_viper.py` reads it literally (lines 10898, 11242, 29872, 32393, 32409). A tool commit of its own.
2. **mg**: `agg_array_alloc_method` (`lower.cpp:1356`), the exit rows (~7105), probably the held rows (~6619), the lint's pin of
   the trusted contract (`aggregate_array_problem`, `lint_viper.py:12090`). Only for leaves of one cell type at one amount (0078
   gives `const` leaves another). Same set of permissions, but a new shape of a trusted contract: a rule change with a record.
3. **split**: the site of a `check`'s quantified assert (`forall_expr`, `lower.cpp:18475`, or its caller: not traced). Same
   meaning; two failing conjuncts would give two equal errors on one line (dedup not checked).
Not measured: any of this through the tool; C++20; a member of another type, a `const` member, a loop (the invariant forms).

## Evidence and commands
Variants and generators: `build/s19/s2/c11/` (`gen.py`, `gen2.py`, `merge.py`; split and naming variants inline). Emitted with the
frozen `a2`: `s1/frozen/a2/cerastes verify c11/<p>.c --timeout=1 --keep-vpr=c11/<p>.vpr` (through `memrun`). Runs `il7-1..8`:
`build/s19/s2/lane-runs/il7-<n>/table.tsv` and `out/<i>.log`; repeat with
`build/s19/s2/tools/lane_run.sh run <name> <cmds> -i <file>.vpr -t 400 -j 3`, cmds line `<label>\tsilicon <file>.vpr`.
No source file written; no il7 process left on the lane.
