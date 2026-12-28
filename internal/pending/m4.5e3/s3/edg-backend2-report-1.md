# edg-backend2 report 1 (M4.5e3 session 3): the full V-0 on b1 and on o2

W = the worktree m4.5e3, S = W/build/m4.5e3/s3. Base commit f7956220ce. Every run below is front end and lowering only (the `silicon_timeout` hook, the self-test without a prover, rejections): **no prover verdict is claimed**.

## Snapshot o2 (refs/tmp/e3-o2 = 4a326cad20: Commit 3 with Audit B's repair, plus Part A2): clean

Worktree S/o2-wt, binaries S/frozen/o2 (SHA256SUMS; env.sh written with CERASTES_ROOT = W). Outputs in S/o2-v0 (vpr, st, rej-out, cmpvpr.txt, cmprej.txt, v0.log).

| what | against | result |
|---|---|---|
| Viper and maps, 36,672 base files | S/base/vpr | 0 differ (Viper: 0 byte differences; maps differ only by checkout paths) |
| new files | | 72 Viper + 72 maps; 18,408 runs written, 0 missing |
| self-test files (5940 lowering, 1860 rejection cases, 0 problems) | S/base/st | 11,734 identical, 146 only new |
| rejections with raw texts, 6757 runs | S/base/rej-out | 6755 compared, 10 differ, only base 2, only new 2 |

The 10 are `old_loop_forall_reject_{cell,offset,pointer_element,scalar,trailing_index}.c` in c23 and c++20: same exit status 2, same tag (`cerastes-unsupported_annotation`), same line (18, 18, 17, 18, 18), and one text, old and new:

- **Old:** `` `cerastes_old` in the function of a quantifier in a loop invariant reads only the entry value of one element `a[k]` of a pointer parameter, `k` the quantifier's variable (a by-value parameter, a cell `*p`, `a[k + c]`, an index from another argument, a member, a structure element, a pointer's own entry value: record 0065 item 14; M8) ``
- **New:** `` `cerastes_old` in the function of a quantifier in a loop invariant reads only the entry value of one element `a[k]` of a pointer parameter, or of a `bool` or integer member of one (`a[k].m`), `k` the quantifier's variable (a by-value parameter, a cell `*p` or `a->m`, `a[k + c]`, an index from another argument, a whole structure element, a pointer element or member, an array member's element, a pointer's own entry value: record 0065 item 14, record 0082 item 9; M8) ``

(both followed by `is not supported by "cerastes verify" (decision 0037)`). The six other `old_loop_forall_reject_*` have identical raw text.

Only base: `forall_struct_reject_code.c` (two modes; deleted by the session, the flip of question 1980: frozen o2 takes the old file up to Silicon in both modes). Only new: `forall_struct_loop_reject.c` (two modes).

**o2 against b1** (not asked again for o2; done because b1's files were at hand): of b1's 108 new-test files (54 Viper, 54 maps), 14 Viper files differ, the maps none. They are `forall_struct_const_local`, `forall_struct_loop_fill`, `forall_struct_loop_leaves`, their three `_wrong` twins and `forall_struct_loop_outside`, both modes. All 176 differences are insertions: 88 of parentheses and 88 of the framing conjunct after the bound, that is il-analyst-l2's "NAMED ARRAY FRAMED" repair. The other 94 files are identical.

## Snapshot b1 (fc6b3a5aa2 = Commit 3 before Audit B's repair): clean, superseded by o2

S/b1-wt, S/frozen/b1, S/b1-v0. 36,672 base files 0 differ (only new 54 + 54; 18,390 runs, 0 missing); self-test 5918/1849, 11,734 identical, 102 only new; rejections 6755 compared 0 differ, only base 2 (`forall_struct_reject_code.c`), only new 2 (`forall_struct_loop_reject.c`). Floors 5918/1849 set in scripts/check.sh for b1.

## Snapshot o1: no result

The run was stopped on your word after 6 of 12 chunks (S/o1-v0 is partial). Only its self-test comparison had finished (5940/1860, 11,734 identical, 146 only new).

## internal/encoding.md: split

W's file holds the F1b part only, now with the named array's framing after the bound. The A2 part is S/edg-backend2/encoding-a2.patch (the A2 bullet and one sentence in the record 0065 item 14 section; `git apply --check` passes on W's file). The text before the split is S/edg-backend2/encoding.full.md.

## Open for Commit 4

scripts/check.sh's floors stay at 5918 and 1849; with A2's cases the self-test states 5940 and 1860.

No counsel call. Nothing of mine is left running.
