# lint-owner report 4 (M4.5e2 session 2, Task 4: the lint over Part X's flipped regeneration), 2026-12-03 16:12 UTC

**Result: no problem line anywhere, no file newly refused. The flip's lint half passes with Part W's lint unchanged
(`scripts/lint_viper.py` md5 aa1469078ea236105ae3cf3144f5f195).**

## Ran (lane lint, 6 jobs, load 12 to 22 from another tenant; nothing run in lane work)
- Copied inside the box (`cp -a`) from lane work `build/e2s2-x25/{regen,vir}` to lane lint `build/e2s2-lintref/x25/{regen,vir}`: regen 7,808 `.vpr` (+ `.map`, MANIFEST), vir 3,738 `.vpr` (the self-test, 3,738 cases).
- (1) `python3 scripts/lintcmp.py --base build/lint-base-ac8e9027 --jobs 6 --out build/e2s2-lintref/x25 .../x25/regen .../x25/vir` (73 s):
  regen 7,808 files, 0 problem lines; vir 3,738 files, 0; **TOTAL 11,546 files, 0 problem lines, 0 newly refused, 0 gone.** The reference (frozen base lint over the baseline, report 1) is 0 over 11,533 files.
  Files: lane `build/e2s2-lintref/x25.{0,1}.{base,new,NEW,GONE}` (all empty).
- (2) `python3 scripts/lint_viper.py build/e2s2-lintref/x25/regen` with its MANIFEST (336 s): **"7808 files clean (run 20261203T155854Z-495c38d7)"**; output `build/e2s2-lintref/plain-x25.txt`.
- The plain lint over the vir directory is not run (a directory with no MANIFEST is refused by design); lintcmp judged its 3,738 files one by one.

## Census of the new rows in the real programs (ran `build/m4.5e2/lint/census4.py`; rows found by their map entries, message ", which may point outside the structures this function holds")
826 regenerated entries, **1,729 rows** (the flip proof's count), 4 bindings. Subject of the row (the pointer the row is about), by shape, with whether the row holds a quantifier:
| subject | quantified | plain | note |
|---|---|---|---|
| a variable (`V`) | 96 | 1,320 | |
| `loc(block_of(V), offset_of(V) + E)` (E a literal or variable) | 0 | 159 | the element address, inline |
| `res` (a return's value) | 2 | 90 | |
| `loc(member(V, 0), 0)` / `loc(member(V, 0), 1)` | 0 | 14 / 12 | a member cell |
| `loc(GB_g__0(), 0)` and other globals' cells (`GB_gs__0`, `GB_gt__0` via a member) | 0 | 10 + 2 + 2 | |
| `null` | 0 | 10 | |
| `loc(member(loc(block_of(V), offset_of(V) + E), 1), 0)` | 0 | 8 | member of an element |
| a bound local (`b__<n>`) | 4 | 0 | the four bindings |
**Every quantified row (102) has a variable (96), `res` (2) or a bound local (4) as its subject**: no quantified row has an element address, a member or a global cell as its subject (a script check found 0). The four
bindings are all `b__<n> := loc(block_of(V), offset_of(V) + V)` (a VARIABLE index; the self-test showed only literals 0 and 1 and the global `loc(GB_gu__0(), 0)`), in `tests/memory/matrix_depth3_member_pointer.c.c23.vpr`.
The quantified rows with a variable subject are admitted by `struct_wf_member_array_row` (formula pinned); plain rows by no rule (admissions pinned in `PartXRowTests`, 8 tests, report 3).

## State
No change to any file of mine in this task. Lane lint is at `refs/tmp/e2-lint20` (e2-il25 plus the PartXRowTests files), `git status --short` empty. `build/m4.5e2/lint-owner-state.md` is exact for a fresh instance that takes Part C.
Tokens: about 255,000 (estimate).
