# Audit A (S12 session 1): the lowering of a `return` inside a loop. Report 1, 2026-12-23 (12:00 to 12:30 New York)

**Verdict: pass. No blocking finding. I found no wrong program that verifies through the change.**
Audited: `audit-A1-wt` HEAD 5417c800 (`src/vir/lower.cpp` +25 -4), binaries `frozen/new1` against `frozen/base`; then, on the
orchestrator's message, `src/viper/selftest_cases90.inc` with `il-analyst/st5/`. [R] read or run by me, [I] inferred.
Scratch: `auditor-A/` (`p/` probes, `out/` logs and texts, `vac/` the sweep, `un*/` the unland mutants, `shape.py`).

## Findings
1. **should fix (test strength; nothing unsound) — `s12_shape` pins the shape of a landing, not its rows.** [R, on a Python
   port of the function, `auditor-A/shape.py`; the port accepts all 8 unmutated texts it was given; the C++ was not run on
   mutants.] Over 8 emitted cases (`s12_block_in_frame`, `_depth_two`, `_predicate_loop`, `_array_of_structs_scope`,
   `_return_a_call`, `_reads_output`, `_struct_local_array_member`, `_literal_holder`):
   - one row dropped from a landing: **74 of 90 mutants pass**; two adjacent rows exchanged: **77 of 79 pass**. In
     `s12_block_in_frame` 9 of the 11 rows can go unnoticed, `assert perm(lvloc(block_of(p_q__0)).lv) == write` among them
     (`"lvloc("` is met by the row before it; `".v_int"` by the range row). The vacuity twins do not see these either: they
     report the `ensures(false)` row whatever else the landing holds.
   - a label or jump in the wrong place: **all 40 refused** (the jump straight to `l_end`; no `goto l_end` before landing 1;
     the last landing without its `goto l_end`; a landing cut short by an early `goto l_end`; the jump outside the loop).
   - an early cut (the line before the jump, `res := ...`, moved into the landing): passes in 7 of 8; only
     `s12_return_a_call` names `res := t__` among its in-loop lines. The lint's 9a (4) is then the only gate (not checked
     here: Audit L).
   - `inhale false` first in a landing: passes `s12_shape` (it refuses only `goto`, `label`, `while`); the vacuity twin
     loses its error at that `return` [I] and the lint refuses it [I].
   What holds the rows in this commit is T-U (finding 2), a proof of this change only. Afterwards a dropped or reordered
   row of a landing is caught only by a must-fail test whose error stands on that row. Suggested: give `S12Landing` the
   landing's exact number of lines (or its full list), and put `res :=` in `in_loop` of every case with a result.
2. **note — `unland.py` refuses every effective mutant I made.** [R] 36 mutants of 3 landed texts of `regen1` (a row
   dropped, first and last; duplicated; two exchanged; one weakened; one changed; the landing emptied; a row left in
   the loop; `inhale false`, `assume false`; no `goto l_end` before the landing; no `goto l_end` at its end): all refused
   but one that was byte-identical to its original (my substitution matched nothing). 7 more on `loop_return_frame_three`
   (jumps exchanged, a second jump to one landing, a landing removed, a jump straight to `l_end`): refused; the bodies of
   two landings exchanged: accepted, because the three bodies are the same text (the `.vpr` is unchanged; as 9a (5) says of
   the lint). With different bodies (`loop_return_frame_array_structs`): refused.
3. **note — no new must-fail has the block freed or handed over inside the loop**, the case 7a's argument is about ("never
   come back for something the loop wrote, freed, handed over or reallocated"). The corpus has it for cells
   (`loop_return_owns_consumed`, `loop_return_param_cell_consumed`, `jump_return_loop_cell_consumed`); for a block site
   only `freed_before` (before the loop). My probes below (w03, w04, w12, e03, e10, e11) all fail on new1 at the `return`.
   `p/w04.c` (freed in an earlier iteration under `freed == 1 || owns_block(q)`) and `p/e03.c` (`return take(p);`) are
   offered as tests.
4. **note — silver `LoopDetector.scala` 337** reads `Kind.asInstanceOf` for the edges past `out` of an edge that leaves and
   enters loops at once [R; the submodule is unmodified]. A landing's edge enters no loop (`in` = 0), so every edge made
   for it is `Kind.Out`. Not S12's. *Not determined:* whether cerastes ever emits an edge that leaves one loop and enters
   the next directly, and what Silicon does then; a two-loop text with nothing between the loops would settle it.

## 7a against Silicon's source [R]
- `Executor.scala` 96 to 104: on a `Kind.Out` edge the heap is merged with the head of `invariantContexts`, which is
  popped; 258 to 305: the loop head pushes what the invariant's exhale left.
- `LoopDetector.scala` 296 to 345: an edge that leaves `out` loops and enters none becomes `out` edges, all `Kind.Out`.
  `CfgGenerator.scala` 318 to 415: a block's loops are the syntactic `while`s around it (joined with the natural loops),
  so the block of `label l_ret__<k>`, at the method's top level, is in no loop and the body's `goto` is the out-edge.
  `SilverCfg.writtenVars` follows the edge kinds: a landing's assignments are outside the loop's set, as T-A says.
- `StateConsolidator.scala` 134 to 147 and 303 to 317: the merge adds amounts and equates two snapshots only under
  "both amounts positive". The mode-2 consolidator (483) inherits `merge`. The driver passes no `--moreJoins`
  (`src/driver/silicon.cpp` 79 to 90), so every path has its own stack.
- No `inhale` and no `assume` statement in any text of `il-analyst/regen1` (grep: 0 files): a body's permissions come from
  its invariant, callee postconditions and folds, so body plus frame cannot exceed what the function held.

## Vacuity [R]
`assert false` first in every landing of the real lowering's texts (`regen1`), Silicon as the driver runs it, one run at a
time: 61 landings (the 57 c23 texts of V-1 and 4 c++20 ones), **53 reported**. The 8 others, each read: `array_for_init`
(both modes) and its twin `array_for_init_post`, `array_loop_nested` (both modes) and `array_loop_nested_post`: the
`return`'s guard is false by construction; `ptr_spec_range_offset_loop_invariant_wrong`: the path fails at the loop's
entry; `measure_loop_return_not_decreasing`: `i` never changes, `i >= 50` is false. The other 52 c++20 texts: not run.

## Probes in C (c23; `auditor-A/p/`, logs `out/<name>.<new|base>.c23.log`) [R]
Wrong programs, all **rejected by new1 at the `return` inside the loop** (base in brackets where run):
| Probe | What is wrong | new1 |
|---|---|---|
| w01 | assigned parameter, `*p == 6` promised, 5 at the `return` | postcondition (base: the false `permission`) |
| w02, e04, w09 | the loop wrote `*p` / `a[0]` (plain, `for`+`switch`, a range), old value promised | postcondition (base the same) |
| w03 | `free(q)` in the loop under a written `owns_block(q)` | permission |
| w04, w12 | freed in an earlier iteration (conditional invariant; depth 2) | permission |
| w05 | `return p` with `owns_block(p) && owns_block(r)` | permission (one object) |
| w06 | `keep(p); return p;` | lifetime |
| w08 | written `reads(*t)`, `*p == 6` promised | postcondition |
| w10 | `main`: a block allocated in the loop and dropped (two landings) | leak |
| w11, e09 | predicate loop, mode 2: `s->head` left dangling; the rest of the list dropped | permission; leak |
| e03 | `return take(p);` (the callee keeps the block) | permission |
| e06 | depth 3, `return 3` against `r <= 2` | postcondition (base: the false `permission`) |
| e08 | `z` freed on one branch before the loop | permission for `z` |
| e10 | freed and reallocated in the loop | invalid-free, permission, leak |
| e11 | `do ... while`, `free(q); return i;` | permission |
| w13 | a pointer to a dead local with `owns(*r)` | permission |
| w14 | a loop whose body always returns | postcondition |
Correct programs: `r06` (depth 3) base `permission`, new1 verified; `r08` verified on both. Refused by the front end
(exit 2): a lambda and a reference parameter (C++), a range atom written in an invariant, an `ensures owns_block` of a
parameter with no partner in a contract without a body (so a trusted contract cannot add a block the frame holds).
The Silicon set (`test-mutator/silset.tsv`, read, not rerun): 6 of 113 differ, the three pins in both modes; I read the
three programs: each is correct. `moved/vpr` equals `regen1` for all 113 (`cmp`).

## T-A against the tree [R unless marked]
- `loop_stack_`/`cur_loop_` are read at `lower.cpp` 10732 to 10749 and 10848 (`instance_call_rows`, the call path), 11615
  (`lb_name`), 26330 (`leaf_place_key`) and 22815 (`ret()`); the identifiers inside the 113 landings are formals, cells'
  locals, `res`, `held_*`, `amt_*`, `exm_*`, quantified variables: no loop snapshot, no `old[label]`.
- `loop()` pushes at 28243 and pops at 28258 (its one early exit) and 30489; `do_once` returns before the push.
- One body is lowered per method (34460); the epilogue (34486 to 34497) writes `goto l_end`, then label, rows, `goto l_end`
  per landing, before `label l_end` and the leak row; `check_cycles` and `check_poison` (998, 1002) run over the finished
  methods. The two cut edges: `check.cpp` 9643 to 9657 and `lower.cpp` 15889 to 15892 read as cited.
- The new tests: the 16 twins each differ from their positive by one cause (diffs read); the 15 positives read, each correct.

## Not checked
The lint (Audit L). C++ mode beyond what is refused; every probe ran in c23. The 38 `s12_*` cases through Silicon (the
il-analyst's run; I read two emitted texts and the checker). A lend under record 0075 item 9's rule (T) inside a loop with a
`return` beside a held group: reasoned only [I: the loop takes the whole of a place or none of it, so the frame holds no
share the rows could count]. A `return` in a lemma's loop; loops made with `goto`. A write through a written
`reads(*t)` invariant atom (the loop's Viper state holds the whole amount, `aw_v0 := perm(..)`: older than S12).
No process of mine is left; one verifier run at a time throughout.
