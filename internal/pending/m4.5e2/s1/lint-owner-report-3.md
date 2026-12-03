# lint-owner report 3 (M4.5e2 session 1, Part A's joined proof), 2026-12-02 19:35 UTC

## Headline
1. **The lint over e2-j1 refuses 3 of the 3,695 VIR self-test cases, and the previous (frozen base) lint refuses the same 3**: `e2a_a2c_copy_source_by_difference`,
   `e2a_a2c_copy_source_by_difference_wrong_fail`, `e2a_a2c_copy_two_sums_one_element` (new A2c cases of il-analyst-3). `check.sh` lints `build/vir-selftest/*.vpr`, so **as they stand
   these three cases would fail the one full check**. Decision needed, section 2. Regeneration (7,696 files, 53 new tests): 0 problem lines.
2. **The box lost my lane's `build/` and lane work/edg/audit directories at about 19:27 UTC (box clock 20:27), after "J1 COPIED"**: `~/cerastes-e1e2/` now holds only `base`, `il`, `lint`;
   lane `lint` has no `build/` (my J1 copy, the frozen base lint, binaries, outputs: all gone). I did not delete them (my only `rm` was of my own superseded copies, before the copy). The containers
   `cerastes-e1e2-{work,edg,audit}` are still up on mounts of directories that no longer exist. Consequence: the plain `lint_viper.py` run over the regeneration did not complete (it ran at
   19:27-19:28 over a copy being deleted: 7,133 "cannot read" lines, not a finding), and the proof must be redone if you want it; see section 4.

## 1. What ran (lane lint, at refs/tmp/e2-j1 = d8c681bdff, `git status --short` empty; my `scripts/lint_viper.py` md5 aa1469078ea236105ae3cf3144f5f195 = the frozen base's, so base and new are the same lint)
- Disk: removed my superseded copies first (e2-base 332M, e2-il07-vir 81M, fx*, e2-a01, e2a-new, e2-il07-lc.*), then `cp -a` of work's `e2-j1-regen` (254M) and `e2-j1-vir` (81M) into lane lint's
  `build/e2-j1/` (334M; 19:19 UTC, "J1 COPIED" written in my state file). I chose the copy over ship-and-regenerate: shipping would have regenerated the same 254M and needed work's binaries.
- `lintcmp.py --base build/lint-base-b9a35f5c --new . --jobs 6 --out build/e2-j1-lc` over both corpora (146 s):
  | corpus | files | base problem lines | new | new-not-in-base | gone | newly refused files | newly clean files |
  |---|---|---|---|---|---|---|---|
  | e2-j1-regen | 7,696 | 0 | 0 | 0 | 0 | 0 | 0 |
  | e2-j1-vir | 3,695 | 3 | 3 | 0 | 0 | 0 | 0 |
  TOTAL 11,391 files: no file newly refused, 0 lines newly refused, 0 newly clean. (The two lints are the same file; this is the lint's verdict, as in report 2. The vir corpus holds the
  Part A cases 30 (`e2a_a3`, `e2a_a4`) and 21 more (`e2a_a2c_*`).)
- `test_lint_viper.py` at e2-j1: **1,490 tests OK** (149.8 s; 1,482 + my 8), `test_lint_mutate.py` OK, `test_lintcmp.py` OK (ran).
- Plain `lint_viper.py` over the regeneration: **not obtained** (the directory was removed under it, above). What stands in its place is lintcmp's per-file verdict, 0 lines over all 7,696
  files, from the same `lint_vpr` the plain run calls; the plain run adds the MANIFEST/run-id tie, which I did not see for e2-j1.

## 2. The three refused cases (ran; the lint's text read)
All three refuse at ONE line each (`.vpr` line 140, in `e2a_a2c_copy_source_by_difference`): the third of the three pure `assert forall k :: ... loc(block_of(t__5), k).d_int` rows of a
guarded array-member copy (`if (t__3 != t__5) { assert block_of(t__3) != block_of(t__5); copy_arr_int(t__3, t__5, 3, t__7) }`), message "`forall` outside the shapes of decision 0059 ...: the local
`t__5` is bound to `loc(member(t__6,1), 0)`, whose block is neither `GB_g()` of a declared array global nor `member(<chain>, k)` over the canonical chain rooted at a Viper variable".
The source here is `v[1] = *((v + 1) - 1)` over `struct P v[2]` (the case's own header line): the source slot is
`t__6 := loc(block_of(loc(block_of(v_v__0), offset_of(v_v__0) + 1)), offset_of(loc(block_of(v_v__0), offset_of(v_v__0) + 1)) - 1)`, a slot whose base is a NESTED `loc(...)` expression and whose
offset is MINUS. The lint's slot-root rule (`ELEMENT_SLOT_RHS_RE` in `lint_marked...`/the chain reader near lint_viper.py line 7955, decision 0064 items 3, 12 and 17) reads
`t := loc(block_of(Y), offset_of(Y) + <literal or variable>)` with Y a variable root, so neither the `-` nor the nested base is a chain root.
- **I tried the one change that would be the lowering's**: in scratch copies (not in the tree) I rewrote `t__6` to `loc(block_of(t__4), offset_of(t__4) - 1)` (the nested expression is exactly `t__4`'s value):
  **still refused, same message** (the rule rejects the `-`). So the lowering alone cannot fix it by a temporary; the sign is the lint's.
- **Fail closed or unsound?** The lint refusing an accepted program is fail closed. The shape is an accepted program (a structure with an array member, copied through a `Sub`-formed element) whose Viper
  the lint refuses; no C test in the regeneration holds it (0 lines over 7,696 files), only these three VIR cases.
- **Why I did not build a rule, per the boundary.** The refused line is a source-flags row of the element copy whose amount is `t__7` (the minimum of two amounts) and whose kept-flag-shaped rows
  the record 0064 audit round L3 (finding 3) took a slot-root admission back for. Admitting a `-` and a nested base in the slot root changes which block the copy's amount and flag rows are tied to, so
  it sits beside the amount/kept-flag rules the boundary names. I stopped and report instead of loosening.
- **Options (your call):**
  (a) *Recommended, nothing in the lint:* the three cases leave `check.sh`'s self-test directory (they are il-analyst-3's A2c guards; the lowering behaviour stays and a C program with the shape is listed
      as "accepted, Viper refused by the lint", with no test holding it) or become cases that stop at check; or the lowering takes the source's `Sub` slot as a fresh element-slot local
      `t := loc(block_of(Y), offset_of(Y) + <k>)` where the expression allows (not possible for a `- 1` from `+ 1` without a new slot: the slot is a different one).
  (b) *A rule, with its three proofs and an audit read:* `ELEMENT_SLOT_RHS_RE` accepts `- <literal or variable>` and a base that is one level of `loc(block_of(Y), offset_of(Y) + c)` with Y a root. Sound for what the
      slot root is used for (the member counts come from the allocation's member key, not from the slot's sign), but it is a change to the chain/slot rule on the copy's amount and flag rows, so I would
      want your instruction and an audit read of it, not my judgement.
  Until you choose, the lint is unchanged.

## 3. The Part A rules after the joined proof
Unchanged from report 2: no rule written, nothing admitted. The joined proof adds 53 new tests' Viper (regen), all clean. Admissions as named in report 2 (a row missing altogether; map message,
category and offset sign unjudged) stand. **No new admission from this step** and the option (b) above is the only candidate rule.

## 4. State and what I need
- Lane lint is a checkout of e2-j1 with no `build/`. To redo the plain-lint run over the regeneration (or the Flips P check, or the lint_step map update) I need a build and an output in a lane:
  either lane `work`'s outputs regenerated by edg-backend, or a rebuild in lane lint (`build lint`, about 20 to 40 minutes at 6 jobs, 2 GB+ of disk; the box account's quota is what removed the directories, so
  tell me first). I also lost the frozen base lint copy; it is `git archive b9a35f5c scripts internal/decisions` and `scripts/lint_viper.py` is identical in e2-j1, so a fresh `archive` restores it in seconds.
- Flips P: not started (e2-il12 expected). The lint_step maps' update needs a built encoder (above).
- Questions: (1) options (a)/(b) of section 2; (2) did you delete the lanes' directories (I only find them gone); (3) a rebuild in lane lint or a regeneration by edg-backend.

## Addendum (19:55 UTC): which C program reaches the refused copy shape (read, not run)
See the state file's last section. In short: the lint refuses only the SOURCE slot of a guarded array-member copy when it is `loc(block_of(Y), offset_of(Y) - k)` (the `-`) or has a nested base; the
destination by a difference is clean. The nested base is VIR-only (`stable()` in src/backend/encode.cpp hoists a non-trivial element base into a `copy_base` temporary). A C program reaches the `-`
with a whole-structure copy of a structure that has an array member of scalars whose source is `*(q - k)`, with permission to that slot: a contract cannot name `q - k` before Part C, so in practice a local
or global array of such structures and a pointer into it, e.g. `struct P v[2] = {0}; struct P *p = &v[1]; v[1] = *(p - 1);` (C and C++). No test holds it.
