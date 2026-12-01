# edg-backend report 12 (third instance): Task 11, the element-address text at three dimensions

Result: FIXED and proved. Six-line change in src/backend/encode.cpp; every existing program's .vpr and .map identical;
all texts of the defect now print the access as written. Nothing committed. Lane `edg` untouched.

## Diagnosis confirmed
The subscript element-address builder (function with `b_.elem_addr(base_expr, ix, l)`, "Audit round E2a, finding 10"
block): for a base with `av == nullptr && !named_array` whose text starts with `&` and contains `][`, a literal-0 index
copied the base's text (dropping the new index) and otherwise a trailing `[0]` was replaced by the new index. Written
for two dimensions, where the trailing `[0]` is the front end's folded decay of a row of a global. For `a[i][0][0]` of a
row parameter `int a[][2][3]` the base is the row address `&a[i][0]` built by this same function (the `row_of_decay`
branch, `named_array` false because a pointer root is not a named array), so the real `[0]` was taken for a decay.
The auditor's probe (audit-A3/y1/y03_messages.c) reproduced it in its saved output (old texts quoted in the briefing).

## Fix (snapshot refs/tmp/e1e2e-edg5, a3fb899afb, src/backend only; 5 insertions, 1 deletion vs edg4)
- new `bool row_base {false};` beside `named_local`;
- set `row_base = true;` in the `row_of_decay` branch right after `subscript_address(rn)`;
- the folded-decay block's condition is now `av == nullptr && !named_array && !row_base`, with a comment.
The folded-decay text only arises from a front-end address constant, which reaches the builder through the pointer-value
branch, never through the row branch. The worktree's src/backend/encode.cpp equals edg5 (uncommitted).

## Proof (lane `il`, build/e1e2e-j5; ship tree refs/tmp/e1e2e-j5 = 696e2b0fea = j3 + il124's src/vir and src/viper + edg5)
Lane il status after ship and build: clean (HEAD 696e2b0fe).
- Mac compile (lockf build.lock, cmake --build build/cmake): OK. `scripts/format.sh --check`: 94 files conform.
- Box build `build il --fast`: 12 s, OK.
- `regen_vpr.py` (-j 16): 7577 expected, 7577 written, 0 missing, 28 s.
- `vprdiff.py` vs base regen (lane il build/e1e2e-a3e4/base-regen): "compared 7577 entries (7439 in both): 7439 identical,
  0 differences; 138 entries only in new; 0 allowed, 0 unexpected". EVERY EXISTING PROGRAM'S .vpr AND .map IDENTICAL.
- `vprdiff.py` vs j3's regeneration (copied read-only, host-side, from lane edg build/e1e2e-j3/regen to
  il/build/e1e2e-j5/j3-regen; 7577 files): "compared 7577 entries (7577 in both): 7577 identical, 0 differences".
  So no program's .vpr or .map differs from j3 at all, the three-dimension ones included: the defect lives in
  diagnostic text only, which neither file carries.
- `rejections.py --base` (a3e4's rejected-base.txt): 2713 runs, 4071 lines; the only MISMATCH with a header is the two
  runs of matrix_reject_slice4_staging.c (the known pin: the worktree's staged test file; same as j3's record). The
  record build/e1e2e-j5/rej.txt is byte-identical to j3's (lane edg build/e1e2e-j3/rej.txt, 4071 lines; `cmp`).
- vir selftest: not run (src/vir and src/viper are il124's, unchanged by this fix; the fix is in src/backend only).

## Probes, both modes (build/m4.5e1e2e/edg5/, shipped to il/build/e1e2e-j5/probe/; c23 and c++20 outputs identical)
y03_messages.c (the auditor's), new texts:
- `a[i][0][0] = 4` (line 8): "writes `a[i][0][0]`, whose first index may be outside the object `a` points into" /
  "... whose second index may be outside `a[i]`" / "... whose third index may be outside `a[i][0]`" /
  "permission: writes `a[i][0][0]` without owning it: ..."
- `a[0][0][l] = 4` (17): "writes `a[0][0][l]`, whose third index may be outside `a[0][0]`" and the permission text with `a[0][0][l]`
- `a[0][j][0] = 4` (26): "writes `a[0][j][0]`, whose second index may be outside `a[0]`" and the permission text with `a[0][j][0]`
Controls, unchanged from the auditor's old output line for line: depth-2 row parameter `b[i][0]` (35) and `b[0][l]` (44),
local cube `c[i][0][0]` (52: "writes `c[i][0][0]`, whose first index may be outside `c`"), one-dimensional `p[0]` (63).
y04_forms.c (new, the other texts of the finding): `int *q = &a[i][0][0]` -> "forms `&a[i][0][0]` beyond one past the
end of `a[i][0]`", "... whose first index may be outside the object `a` points into", "... second index ... `a[i]`";
`&a[0][j][0]` -> "forms `&a[0][j][0]`, whose second index may be outside `a[0]`"; `&a[0][0][l]` -> "forms `&a[0][0][l]`
beyond one past the end of `a[0][0]`"; loop invariants -> "this loop invariant reads `a[n][0][0]`" / `a[0][n][0]` /
`a[0][0][n]`, "which this loop does not hold". (`&a[n][0]` of the finding is now `&a[n][0][0]`, the access as written.)
y05_global.c (the folded-decay case the block exists for, C global `int g[2][3]`, `g[1][i] = 4`): "writes `g[1][i]`,
whose second index may be outside `g[1]`" in both modes: unchanged (the block still applies to it).
Times: y03 and y04 both modes 52 s together on the loaded box, y05 20 s (each includes the first-use JVM start; upper bounds).

## Files, refs, state
- Changed: src/backend/encode.cpp (worktree, uncommitted; equals refs/tmp/e1e2e-edg5).
- Refs: refs/tmp/e1e2e-edg5 (encoder only), refs/tmp/e1e2e-j5 (ship tree for Task 12's base: j3 + il124 vir/viper + edg5).
  (a malformed first attempt refs/tmp/e1e2e-j4 was deleted.)
- Scripts/probes (throwaway, under build/m4.5e1e2e/): j5proof.sh, edg5/{y03_messages.c,y04_forms.c,y05_global.c,run.sh,run2.sh}.
- Lane il: clean j5 build. Lane edg: only read. Lanes work, audit, base: not touched.
- State file build/m4.5e1e2e/edg-backend-state.md has an "Instance 3" section.
- Note for the orchestrator: lane il's build/e1e2e-j5 holds j3-regen and j3-rej.txt copies (host-side cp from lane edg).

## Not done / open
- Task 12 waits for the orchestrator's message. The j3 proof's own report (edg-backend-report-11.md) did not exist yet when I
  started; I used the j3 regen and rej.txt already on disk in lane edg (regen complete: 7577 of 7577; rej.txt 4071 lines).
- The encoding.md paragraph for three dimensions (Task 12) is not started.
