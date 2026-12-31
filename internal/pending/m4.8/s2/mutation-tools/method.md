# Lane M: reading the corpus mutation run (2212). Method, for counsel before the whole reading (test-mutator-M-4, 2026-12-30)

## 1. Size (phase 1 at 58,829 of 95,825; 5,746 tests in; base `6a648313a2`)
- Committed tool, `--owed`: 60,150 valid mutants, 6,463 (class, whole folded row) groups. **Unkilled: 3,823 of the covering classes, and 249 unexplained of the
  strengthening ones.** 129 mutants not measured; no group is without a measured one. All 3,823 count as new (no `--new-vs`).
- Still to come: 503 tests and `tests/long`. **901 of the 4,072 open groups (holding 17,805 of 25,773 survived mutants) are also mutated by one of the 503**, so the number
  falls; new groups come too. Phase 2 cannot cover anything.
- By class: assert-dropped 2,596, bound-widened 542, clause-dropped 341, conjunct-dropped 234, amount-raised 115, exhale-dropped 89, bound-strengthened 78, guard-true 55,
  freeze/walk/chain/moved 22. By the map's category: permission 1,979, overflow 382, uninitialized 321, precondition 296, invariant 178, postcondition 166,
  out-of-bounds 142, lifetime 125, exhale (no map row) 101, other 382.
- By what the lowering writes (by the row's text, `classify.py`): guarded `G ==> C` 1,033; pointer-clause chain at a call or return 543; invariant row 509; range
  permission or fact (quantified) 494; overflow range 225; `.lv` cell held 204; held for write/read 201; user clause value 118; exhales 94; the rest 651.
- **2,212 open groups are rows that no must-fail test aims at** (no `expect:` of that category at that C line in any test that holds them); 1,540 are aimed and have a second
  row of the same report in the method; 226 aimed and alone (mostly one side of a bound). 2,405 groups are held by one test only.
- "The same row under other names or constants": a kill exists for 129 open groups if value types are folded, 355 if places too, 731 if every operand, 1,482 if the guard
  is also dropped (of 4,072). These folds are wildcards: none is proposed.
- Only the two S19 flips kill: **0 groups**. Groups held only by tests S19 to S21 change: **0**.

## 2. The finding that decides the method
Pilot (`peel.py`, `peel.log`): 40 open groups of assert-/clause-dropped that no remaining test mutates, up to 3 tests each. Drop the rows that report, run again, repeat.
- 6 of 40 came to report behind a named row (shadowed or backstop). **34 never reported**: in the tests tried the row holds (29 of them end "verified").
- So the double mutant explains about 15 % (95 %: 7 to 29 %). Most open groups are checks that no test makes fail. **By 2212's letter and the whole-row group, about 3,000
  groups would stay unexplained.** A twin for each is not work of this row. This needs a ruling before the whole reading (section 4).

## 3. The classes; each with its hand-shown example and its test by script (each names both rows; no wildcard)
| class | shown once | test for a group |
|---|---|---|
| shadowed pair: R and F report the same (category, C line) | `array_ptr_heap_free.c`: V56 reports `invalid-free@L17`; dropped, V60 reports the same; both dropped, the user error is gone, an `internal` one remains (`shown/pairs.out`) | peel the group's test; R reports after F is dropped; script records (F, R). For a weakened R: with F dropped, apply R's mutant: killed |
| backstop behind a named row: another category | `ptr_spec_elem_atom_other_element_wrong.c`: V65 `permission@L12`; dropped, V66 reports `uninitialized@L12`; both dropped, no user error (Silicon's own `assignment.failed` stands behind) | the same peel; the categories differ |
| redundant with a named row R0 | `shown/redundant.vpr`: after `!(perm(x.v) != write \|\| perm(x.d) != write)`, `perm(x.v) > none` holds for every amount (and `assert false` there is reported) | a table of (R0 shape, R shape) pairs, each with such a lemma: same place text, R0 earlier in the same method, between them no exhale, call, fold, unfold, package or assignment to the place |
| a row C cannot reach | `assert 0 <= 4` (a literal subscript checked in bounds: 20 tests) | the row has no variable and no heap read, and it and its mutant are true by evaluation. Other forms only by an exact listed text, each with its reason |
Cost of the peel over every test: about 25 s a test at one job (pilot: 58 tests), about 45 slot-hours, under 1 h at 64 jobs; no build. The redundant and cannot-reach tests run no Silicon but the lemmas.
Shares of the last two classes: NOT MEASURED.

## 4. What "a kill elsewhere" is (for the orchestrator; the owner's 2212)
- (a) The tool's group, the whole folded row (as written): sound, and the close blocks on some thousands of groups.
- (b) **Recommended: the emission site.** A private, uncommitted patch of the lowering (as lane F's measure patch) puts `std::source_location` on the emit helpers (`emit_assert`
  122 calls, `emit_ending_assert` 36, `range_check` 22, `named_const_check` 13, exhales and clauses) and writes it beside the map; regenerate the base (no Silicon). Unit:
  (site, class, category). "Killed elsewhere" then means: this line of the lowering, dropped in another program, is noticed. That is what the check is for (a lowering that
  drops a row), and it is no text wildcard: rows of two emitters never merge. Sites with no kill get a twin or a reason, at most about 200 of them (NOT MEASURED).
  Limit to state: a site that emits for several shapes is covered by one of them.
- (c) Folds of the text: not proposed.

## 5. "Read with the run" (`named.py`, `named.txt`; k = killed, s = survived; "to run" = in the 503 tests)
| entry | stands for it | so far | to run |
|---|---|---|---|
| 1116: scope exit of a plain or structure local at a `return` outside loops | exhale-dropped, `exhale acc(..)` before `goto l_end` | 29 k, 1,674 s (1,113 tests) | 596 |
| (control: the same exit in a loop or before another jump) | | 106 k, 1,883 s | 743 |
| array of structures at a `break` | exhale-dropped `forall` over `member(loc(block_of` before `l_brk` | 2 k, 6 s (the 2 guard tests of S12); any array at `break`/`continue`: 2 k, 14 s; no `continue` kill | 0 |
| null tests of an assumed clause (439 b) | none: an assumed clause is no row a test expects an error at, so `--rows expected` mutates none | 0 mutants | 0 |
| a lost read chain | none: no class removes an arm of a `?:` chain | not tested by this run | - |
| unbound `offset_of == 0` terms | none: no class ADDS a disjunct; the leak rows that have the term: assert-dropped 10 k 74 s, conjunct 7 k 65 s | | 46 |
| four lines of 0038 in a loop with a cell | rows naming `kv_` | 73 k, 939 s (159 tests): clause 38 k 67 s, assert 14 k 488 s, bound 9 k 127 s, conjunct 12 k 250 s | 1,161 |
| T5, the unit-dependent error lists (14 of the files are in the corpus) | their own mutants | 9 run, each with kills and survivors (3 to 6 k, 3 to 33 s); 4 not yet run; 1 has no mutant (a verified test) | |
| P/N lane: the four guarded return rows | `assert G ==> perm(..) == write` | **killed elsewhere: 28 k** of 1,298 (e.g. `heap_borrow_keeper.c` V74) | 1,243 |
Entries 439 (b), read chain and `offset_of` stay as the lint gaps the notes describe: this run does not bring them back and does not clear them.

**Read again at phase 1's end (2026-12-31; 95,825 mutants, 300 without a verdict; a kill is now `lost` or `verified` only, item 20, so the numbers are not
those of the table above, which counted a `new` error too).** By unit (origin, class, category, message; base lines of `lower.cpp`). No wrong program verifies
on the unchanged tool.

| entry | reading | killed by (one of them) | open |
|---|---|---|---|
| 1116: scope exit of a local at a `return` outside loops | **killed** for a scalar (7380: 25 kills of the unit), a structure (7351, 7359, 7370) and an array of one dimension (7226, 7139) | `doc/.../error-messages/lifetime_error.c` V56 (scalar), `memory/negative/const_obj_local_ended_member_wrong.c` V80 (structure), `array_literal_decay_after_block.c` V73 and `array_struct_decay_after_block.c` V86 (arrays) | **open** for an array of matrices (7168) and of rows (7201); also the exits at the labels `l_user_*`, `l_default` |
| array of structures at a `break` | **killed** (7139 `goto l_brk`: 2 kills of 8 mutants, the first member's value only) | `memory/negative/array_loop_break_exit_read.c` V74, `loop_return_frame_array_break_read.c` V75 | the other atoms (`forms.tsv`); an array of scalars at `break` / `continue` (7226 `goto l_brk`, `goto l_cont`) |
| 0038, back-edge `perm < kv` | **killed** (36967) | `memory/negative/global_pointer_loop_keeps.c` V144 | |
| 0038, the flag line `kd > none && ds ==> d` | **killed** (37011) | `memory/negative/heap_loop_replace_false_alarm.c` V177 | |
| 0038, the `kv > none` rows (framing rows, 37098) | **open** (4 units, 51 survivors, no kill) | | 37098 |
| 0038, the value-kept line (37020) | **open** (59 mutants in 33 tests, no kill) | | 37020 |
| T5: 14 programs of `unit-switch.md` in the corpus | each of the 13 must-fail ones has its own kills (2 to 5) **and** survivors (4 to 104): none is clean, none is without a kill; the survivors are units of the open list | each program itself | `heap_array_loop_struct_member_ptr_unit.c` is a verified test: no mutant |

Also: rows naming a `kv_` amount in loops: 87 units, 30 killed, 2 explained, 55 open (the range row 37028, not one of the four, among them). The entries 439 (b),
read chain and `offset_of`: unchanged (the run does not test them).

## 6. `tests/long`, the targeted run (limit 1800 s)
`long_groups.py` names them in `long-targets.tsv`: **287 groups** of the covering classes with no kill in any result (one mutant each, of 4,627 that stand in such groups), in 25 tests;
215 of the 287 are also mutated by a test phase 1 has not reached, so **run the script again when phase 1 has ended** and run what is left. Runner: not written.
The strengthening classes are left out (their kills cover nothing).

## 7. Order after the ruling
Phase 1 ends -> fetch, `--owed`, `classify.py`, `long_groups.py` -> targeted long run -> peel over the open groups' tests (clang4) -> site patch and table (if (b)) ->
redundant/cannot-reach tables -> twins -> `internal/pending/m4.8/mutation/survivors.md`.
