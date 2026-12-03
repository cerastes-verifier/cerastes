# lint-owner report 1 (M4.5e2 session 1, Step 0), 2026-12-02 17:30 UTC

## Deviations, first
1. **The first reading is of il-analyst-1's working drafts, not of landed files**, taken about 25 minutes after the
   reference (not the hour the task allows): nothing was under `tests/viper-smoke/memory/s51_*.vpr` (checked 17:20). I hand
   back now rather than idle; the reading is repeatable on the landed files with one command (section 2).
2. The three lint self-tests at Step 0 (`test_lint_viper.py`, `test_lint_mutate.py`, `test_lintcmp.py`) are not in the plan's
   section 4 table for Step 0: outside the budget (ran once, 150 s, 6 jobs, to know the lane's counts).
3. The base-lane copy and the `scp` of my scratch files into lane `lint` went by raw `ssh`/`scp` (same key and host as
   `box_lane.sh`), not by `box_lane.sh`; every run went through `box_lane.sh run lint`. Only untracked files under
   `lint/build/` were added; `git status --short` is empty in the lane.
4. Wording: "ran" = executed in the lane; "read" = I opened the text. A clean lint run is an observation about those files, not
   a proof that no rule could read a row.

No file of mine is changed (scripts/lint_viper.py, test_lint_viper.py, testdata, lint_mutate.py, lintcmp.py: untouched).
Lane `lint` (`~/cerastes-e1e2/lint`) at b9a35f5c, `git status --short` empty at the start; the only things I put in the lane
are untracked files under `build/` (e2-base copy, e2-ref, lint-owner, fx, fx_b, fx_cd).

## 1. The reference (ran, lane lint, 6 jobs)
- Baseline copied from the base lane (`cp -a` of `~/cerastes-e1e2/base/build/e2-base/{regen,vir}`; a read of base) to
  `~/cerastes-e1e2/lint/build/e2-base/`. regen: 7,643 `.vpr` (+ `.map`), run 20261202T165029Z-43fe65ca; vir: 3,644 `.vpr`.
- `python3 scripts/lintcmp.py --base . --jobs 6 --out build/e2-ref/ref build/e2-base/regen build/e2-base/vir`
  (69 s): **regen 7,643 files, 0 problem lines; vir 3,644 files, 0 problem lines; total 11,287 files, 0 problem lines,
  0 files newly refused** (base against itself). Reference files (all empty, as the current lint finds nothing):
  `~/cerastes-e1e2/lint/build/e2-ref/ref.{0,1}.{base,new,NEW,GONE}`. Corpus 0 = regen, corpus 1 = vir.
- `python3 scripts/lint_viper.py build/e2-base/regen`: "7643 files clean (run 20261202T165029Z-43fe65ca)" (ran, 413 s with the
  vir run below it in one command). The same command over `build/e2-base/vir` as a directory says "`.vpr` files but no
  MANIFEST" (the self-test's directory has none; `check.sh` passes `build/vir-selftest/*.vpr`): not a lint finding, and
  lintcmp's per-file run of the same 3,644 files is clean. Nothing else was run on vir.
- The lint's own self-tests at b9a35f5c (ran in the lane): `test_lint_viper.py` 1,482 tests OK (146 s), `test_lint_mutate.py`
  33 OK, `test_lintcmp.py` 12 OK: the counts Part W closed with.
- The Step 0 reference is therefore: **0 problem lines over 11,287 files at b9a35f5c.** A later lint that prints any line over
  these two corpora refuses a file the current lint accepts.

## 2. First reading of S51's shapes (il-analyst-1's fixtures)
**Not the landed files**: nothing is under `tests/viper-smoke/memory/s51_*.vpr` yet (17:20). I read il-analyst-1's working
drafts, `build/m4.5e2/s51/{fx,fx_b,fx_cd}` (39 files at 17:17: S51 (a) `s51_a_*` 23, (b) `s51_b*` 9, (c)/(d) `s51_c_*`,
`s51_d_*` 7), copied to the lane. They are hand-edited Viper without position maps, so I wrote
`build/m4.5e2/lint-owner/read_fixtures.py` (a tool of mine, never a test file): it gives each check line a synthetic map entry
(the first error id its kind allows; `assert.failed[insufficient.permission]` for the marked range rows the lint asks it of) and
runs `lint_vpr`. `--quiet-fixture-noise` drops three kinds of problem that are the fixtures' hand style, not the rows under
reading: no `decreases` on `method m`, a `wildcard` amount (the fixtures' ghost-amount style), the element flag written through
`loc(...)` and not a temporary. Without that filter the 39 files draw 54 lines (ran): 30 "no `decreases`", 8 "`wildcard`", 16 "element flag through `loc(...)`",
nothing else (the first, unmapped-reason run drew 22 more, "marked range row whose map entry has no expected reason": my
synthetic map's gap, which the tool now fills); with the filter: **0 problems in all 39 files.**

What the 39 files hold that is new, and what the current lint says of it:
| shape (record 0065) | in | lint |
|---|---|---|
| item 4, `p - q` rows: `lifetime` x2, `pointer-comparison` (`(p != null && q != null) && block_of(p) == block_of(q)`), `overflow` (`!((o < MIN) \|\| (MAX < o))`), value `offset_of(p) - offset_of(q)` | `s51_a_diff*` | drew no problem line (ran) |
| item 5, ordering: `lifetime` x2, the one-object row, value the comparison of the offsets | `s51_a_order*` | drew no problem line (ran) |
| item 2, `out-of-bounds` with a `Sub` offset (`offset_of(p) - i`), `Add` on a named array (bound row only), C++ `null + 0` conditional value | `s51_a_add*`, `s51_a_sub*`, `s51_b_*` | drew no problem line (ran); I read `lint_body_index_rows` (it reads quantified rows over a bound index, not a scalar `loc(...)`), so I expect it silent on the `Sub` form: inferred, not tested beyond these files |
| item 6/13 (S51 (b), (c), (d)): loop with a stepped pointer, a walking-pointer invariant with and without the `WF` conjunct, a stepped parameter | `s51_b1..b3`, `s51_c_*`, `s51_d_*` | drew no problem line (ran) on the loop rows (range place, flags, ghost amounts) |

**The noise filter was by message kind, so I read the flagged lines** (read, in the drafts; compared with the kept real text
`build/m4.5e2/s51/kept/array_address_scalar_ok.vpr` and `range_loop_search.vpr`, which are emitter output):
- the 16 "element flag through `loc(...)`" lines are `loc(block_of(q1), offset_of(q1)).v_int := 11` / `.d_int := true` in `s51_b2_writes_*`
  (lines 61, 70, 79, 97) and `loc(block_of(a), offset_of(a) + k).v_int := ...` in `s51_a_deref_ok`/`s51_a_deref_one_past_fail` (47-56).
  They are stores and flag writes, whose subject is the address's value, not the store: the emitter writes them through a
  `Ref` temporary (`t__0 := loc(...)` then `t__0.v_int := 5`, kept file lines 97, 102, ...). A store through a pointer formed by
  `p + 1` is the existing store path of a pointer variable, so it is not a new shape; the drafts' direct `loc(...).v_int :=`
  is the fixture's shortcut. **Not a refusal of a new shape**, but unconfirmed until real emitted text of `*q1 = 11` after
  `q1 = p + 1` is read (Task 2).
- the 8 `wildcard` lines are `requires acc(lvloc(block_of(p)).lv, wildcard)` (the draft's amount style; the kept real contract
  has a `Perm` formal `amt_0` with the bounds, as `gen_cd.py` copies it). Same reasoning.
- the 30 "no `decreases`" lines are the drafts' `method m` with no `decreases` clause (emitted methods have one).

**Limit of this reading:** every synthetic map entry is category `internal`, message `fixture`. So **any rule keyed on a map
message or category was dormant**: by `grep` of `lint_viper.py` those are the `not_invalidating` row (a message mark, line 4818),
the loop-leak row (`LOOP_LEAK_ROW_MESSAGE`, 11712), the `forperm` leak row (category `leak`, 11743), the `pure` functions'
`internal`/`termination` entries (10883-10901) and the marked range rows' expected reason (in the id). **No rule is keyed on the
`permission` row's text**, so Flips P's added clause cannot trip a lint rule by its message (read: no grep match for the
message text; the lint reads the map's id, category and these marks only). Task 2 reads the real maps, where these rules are live.

Reading, in plain terms: the current lint **drew no problem line on any new code-position row** (ran, on drafts with synthetic
maps). I did not find an allow-list over a body's plain `assert` text (read: the rule list at `lint_vpr`, lines 11640-11705); the
rows of record 0059 item 4 are the same case today. From the plan (read, not from a snapshot): Part A adds no trusted text
(`PtrDiff` has no method; `ElemAddr`'s new form is one more spelling of an address in a body). So for items 2 to 5 my column's
work is probably not "admit shape X" but whether some row group should be pinned; Task 2 decides that on real text. **The
hand fixtures do not predict the C-level text** (plan method item 4).

Repeat on the landed files: `python3 build/lint-owner/read_fixtures.py scripts <dir> [--quiet-fixture-noise]` in lane `lint`
(the tool is in `build/m4.5e2/lint-owner/`, copy in the lane's `build/lint-owner/`); the drafts' checksums are in
`build/m4.5e2/lint-owner/s51-drafts.sha1` (39 lines), to diff the landed files against the drafts.

## 3. State and what I need
- Reference done; no rule written; nothing admitted; no amount, guard, kept-flag or offset-zero rule touched.
- The frozen base lint for Task 2's `lintcmp --base`: `~/cerastes-e1e2/lint/build/lint-base-b9a35f5c/` (`git archive b9a35f5c
  scripts internal/decisions`, `lint_viper.py` md5 aa1469078ea236105ae3cf3144f5f195 = the lane's current one). The reference files are empty,
  so the base lint itself is the reference; a ship replaces the lane's `scripts/`, the frozen copy stays.
- To start Task 2 I need the lowering snapshot ref name(s) (`refs/tmp/e2-il<nn>`) and the end-to-end probe's kept `.vpr` paths.
  Until then I hold my files and nothing else.
- No question for the orchestrator.
