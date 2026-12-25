# edg-backend report 2: the Commit Q text, unwand.py, cmpspike.py, the lane, Part K's driver draft (2026-12-25, 00:07Z to 00:16Z)

Outcome: all four items stand. Commit Q was not landed when this was written (HEAD 97d618213d), so no baseline yet. [R] = read or run by me; [I] = inferred. `S` = `build/s14/s1`.

## 1. `internal/encoding.md` (Commit Q's; uncommitted in W) [R: `git diff internal/encoding.md`]
Record 0073 item 17 as built: the (C2, payloads) row stands at every depth, 1 too; `h.depth > 1` and "With `d` = 1 there is no such row" are gone; the block template, the sentence "with `d` = 1 the Viper is that of the fold
of one node" and "Who checks what" (the lint requires the rows in every fold block now) follow lower.cpp's and lint_viper.py's diffs.

## 2. `S/tools/unwand.py [--planning] <base> <new>` (two regeneration trees or two files)
Takes out record 0077's K1 lines by positive shape and requires the rest, and the renumbered map, to equal the base byte for byte; prints per method and walk what it removed and at which source lines.
- Accepts (the docstring names each): the `PW_` predicate (exact body) and its blank line; `var w_[hpc]_N: Ref`; `w_*_N := null`; `w_h_N := X` + `package W(X, w_h_N)`; `invariant W(X, w_h_N)`; `w_p_N := X`; `w_c_N := X`;
  `if (X != w_p_N)` blocks (asserts over `w_p_N`, `fold acc(PL(null))`, guarded nested blocks, one `package` with the exact four-line script); before a jump the fold on demand over X and its two rows; the give-back with exactly
  its six children; the `forperm` over the wand (own back edge, or `:: false`), the wrapper's, the K1 row.
- Wholeness, so that a dropped or altered INSERTED row is reported too: the folds on demand of one walk are one text but for the pointer; the step's rows are that fold's rows; entry, invariant, begin, ghosts, exit and a give-back
  per walk; the leak rows beside every list leak row at the walk's back edge, the function's ends and the enclosing back edges. A removed line's map entries: `step` rows `leak` with the passed-node text, give-back rows
  `permission` with "cannot put the list back together...", end rows `leak`, fold/apply/package `internal`.
- `--planning` (kw.py's files; not the rule): unnumbered ghosts, its two end rows, no step rows and no enclosing back edge rows (spikes.md points 1, 2, 4, 8, 9).
- Tried [R] `S/tools/unwand_test.py`: the 11 K1 programs explained exactly; 21 altered copies and, on a rule-form a1_last built from the planning's file, 7 more: all 28 reported (dropped and altered give-back and step rows,
  a dropped package script line, a dropped end row of each kind, a dropped and altered base row, ...).
- Not tried [R]: the map side (the planning files have no maps) and the real lowering's Viper (not built). The shapes where the lowering may differ and the tool will then refuse: where the step's rows stand (one `if` with the
  package or one of their own: both accepted), whether they are exactly the fold's rows (table T-P), a comment line above `PW_`.

## 3. `S/tools/cmpspike.py (--cerastes BIN | --enc DIR) [name ...]`
Encoder's Viper (regeneration hook, no Silicon) against `vpr/<name>.kw.vpr`, ghost names apart; each difference labelled with spikes.md's point (1, 3/9, 4/10, 7, 8; 2 and 10's resets and 6's names are counted or renamed)
or UNEXPLAINED; a missing give-back, K1 row, wand row or wrapper row, or a give-back body kw has not, is never explained by a place. K2 (`b*`, point 5) is left out by default: Part F.
- Tried [R]: kw against kw 0 differences on 11; the rule-form a1_last: 1 difference, point 1; an altered give-back row: UNEXPLAINED; base0's binary on a1_last (no kept walk yet): UNEXPLAINED.
- [R] base0's binary reproduces `base/a1_last.base.vpr` byte for byte.

## 4. The lane: `S/tools/lane.sh [--direct] <commit> <list | dir> <jobs> [log]`
S13's `oldpc.sh` with this session's names. `~/cerastes-lanes/s14` is a copy of `base` (read only) without its `build/` but the tools and stamps, brought to 97d618213d by bundles (EDG's pin c8a18a5c too) and built there in 84 s
(silicon.jar kept). Smoke test [R]: `tests/memory/own_list_loop_dispose.c` at -j 1: 10 passed, 0 failed, 19 s, boot ID b6e70ab3-... unchanged, no java/z3 left. Log `S/edg-backend/lane/smoke.log`.
- It ships a commit object (`S/tools/snap.sh <name>` makes one of the working tree), takes the lane's lock, backs off (exit 75) if a java, z3 or container is there, caps at 24 GB (`cerastes-s14.slice`). Jobs 1 to 10; the
  session's shares are yours (test-mutator 8, il-analyst-L 2). A change of the EDG pin would need a bundle it does not make (none planned).
- Created there, to remove at the close: `~/cerastes-lanes/{s14 (6.5 GB), s14-in, s14.lock}`, the runtime slice `cerastes-s14.slice`. No containers.

## 5. Part K's driver draft: `S/edg-backend/partk-driver.patch` (`git apply --check` passes; not applied)
- One line: `vir::place_give_backs(program);` before `vir::check_program(program)` in `verify_encode` (encode.cpp:50858). It needs il-analyst-v's `vir.h`.
- `src/driver/silicon_output.cpp` and `report.cpp` need NO change for K1 [R: silicon_output.cpp:40-41, 68 already read "Packaging wand might fail.", "Applying wand might fail.", "Magic wand instance not found."; run_tests.py:1069
  holds the same two]: every K1 `package`, `apply`, `fold`, `unfold` line is `internal`, and report.cpp takes an `internal` row before it looks at the reason. The emitter must write map rows for the script's lines.
- Part F will need one [R: report.cpp:156-171]: K2's script `fold` has two rows on one line, told apart by Silicon's reason; today two different entries for one line and id are a driver failure, and the marked-reason
  syntax admits only `assert.failed[insufficient.permission]` (report.cpp:80). The harness's map reader and the lint's `KIND_IDS` follow.

## Not run
No baseline, no regeneration, no lint, no self-tests. No Silicon here; on the old computer the one smoke test above.

## Counsel calls
None.

## Processes
Only the watchdog (pid 2887993) is running.
