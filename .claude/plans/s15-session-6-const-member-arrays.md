# S15 session 6: `const` members in arrays of structures, and `cerastes_owns(*c)` over such a structure in a loop; then the row closes (three parts, taken in order until the orchestrator's context is compacted): plan

Planned 2026-12-29 on `s15` = `main` = `ff9789120b` (the code of `647a0f9f3f`; on top of it the owner's session rules of
the same day), beside the C++ library row's session 3 (live since 14:04Z); approved by the owner the same day.

## Context

**Why.** Question 1546 (a) (the owner, 2026-12-28): the two forms that session 5's Part M left get a commit and an audit
of their own. A structure with a `const` member works today as a local, a parameter, a global and, in C, on the heap. It
stops working when a user puts it into an array (`struct item stock[10];`: refused where it is declared or named) or
writes `cerastes_owns(*c)` over it in a loop invariant (a false `permission`). Session 5 built the model (record 0078 item
10) and carries a leaf's flag (`is_const` on `Cell`, `ArrLeaf`, `ElemLeaf`, `ElemEntry`, `RLeaf`); the amounts of an
ELEMENT's leaves are still one share for all, behind nets. **A user gets:** arrays of such structures as locals, globals,
`static` locals and members; `cerastes_owns_range`, `cerastes_reads_range` and element atoms over them; in C a block of
several from `malloc`; a write to a `const` member of any element reported, through whatever pointer; a loop invariant
that says `cerastes_owns(*c)`. Then the row S15 closes (5 sessions used of the planned 5, likely 6).

**The owner's answers at this planning (2026-12-29, the question dialog):**
- **1551** One session takes both parts (against the recommended two sessions): Part E, then Part W, then the row's close.
  By his rule of the same day (`ff9789120b`; `plan.md`, "Stop by context, never by the clock") there is no limit in hours:
  the session goes on to the next part while its orchestrator's context has not been compacted; what is left after a
  compaction is a session 7 from this plan (§4, "Split points").
- **1552 (a)** A contract that nothing checks (a function without a body, a contract type) that asks `cerastes_owns_range`
  over such elements is refused where the atom is written, the ways out in its message and on the page; pinned, M8.

**Settled by the planner, for the owner's review** (each fails closed or has no soundness content):
- **1553** The eight pins of the two forms are retired with the commit that lands their form (§2, "Flips"); no outcome is
  predicted here (session 4's lesson: a pin's new outcome is measured before it is asked).
- **1554** Part W is `cerastes_owns(*c)` alone, as 1546 named it. A loop clause's `owns_range`, element atom, and
  whole-object `owns` over a structure that holds an array of structures are refused today for every element type
  (records 0065 items 1 and 14, 0064 item 15; M8; pinned) and stay so.
- **1555** Part W: a loop's written `owns` takes of a `const` leaf what the function holds at the entry, at least the half,
  not a fixed half: no loop that verifies today is refused (`const_mem_loop_owns_block.c`).
- **1556** Two `owns_range` atoms over an element type whose every leaf is `const` state nothing new: a range atom's
  `__wf` gives its shape line alone, a caller's rows are asserted. T-R tries the pair; a false alarm there is pinned (M8).
- **1557** Not built, both stay in `m8.md`: a quantified restatement of an element's `const` member (1552's (b)); Audit J's
  S1 (a misleading text for `first(p->m, 4) == 5` in the `ensures` of a function without a body).
- **1558** `cerastes_forall` and a `pure` application over a range of such elements are accepted only where table T-F shows
  the rows of elements without a `const` member; any other form is pinned (M8, record 0082).
- **1559** Fable (1401), twice: the advisor's read of §3 (Parts E and W in one text); Audit E.

**What the planning read in the code** (`647a0f9f3f`; no spike was run: plan mode):
- **The nets are in place, so each form opens only with its amount.** Encoder: `array_vtype` (`encode.cpp` 1405),
  `make_range_atom` (34947), the counted view (50519). Checker: `const_atom_rule` (`check.cpp` 6092, three branches), the
  `has_const_element_array` branch of `frozen_rules` (6425). Lowering: `refuse_const_elements` (`lower.cpp` 6408), nine callers.
- **The builders take a share already** (`range_perm`, `acc_share`, `agg_array_start_rows`, `array_start_rows`,
  `elem_leaf_perm`); a caller's marked range row is `assert forall .. acc(.., amount)`, which holds for a heap owner's
  `write`: no `>=` form is needed there. A loop's read range place is one for each leaf since M4.5e1f
  (`internal/notes/s15.md`, "From M4.5e1f session 2").
- **One silent site that no list has:** `has_new_pointer_cells` (`encode.cpp` 24703) answers false for an array that is not
  `const` as a whole, so a `T *const` member of an element would be read by the old reader of pointer constants (question
  2018: a wrong verification) once the gate goes.
- **Tried by hand in session 5** (`internal/pending/s15/s5/row-shapes.md` (c), `hand/d_all.vpr`): a local array frozen by
  `fz_carr_item` verifies, each wrong twin fails at its own row. **Not tried:** globals, atoms, ranges, loops. Step 0 tries them.
- **A cold read** (`counsel`, Opus, before the approval; it read the code and ran nothing) found three blocking faults of
  the first text, all repaired here: the builders of a loop's array places and their value rows stand inside `loop()`,
  which the first text forbade; Part W had named array forms that no element type has in a loop clause (1554); and 1552's
  rule, put where 1549's is, would never have run for a range (`reject_unchecked_const_reads` returns before it when no
  whole-object atom is held, and `const_atoms_of` files a range atom as one that licenses the read). It confirmed the two
  claims above and added four sites to §1.
- **Size:** Part E is of Part M's size (thirteen sites of the lowering then, about fifteen now, the encoder's and the
  checker's rules, the lint); Part W is about a third of it.

## 0. Start

- **The owner's command:** `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15 && claude --agent orchestrator
  --model opus --effort xhigh`, first message `S15 session 6, from Step 0 (.claude/plans/s15-session-6-const-member-arrays.md)`.
- **It builds on** `ff9789120b` (documents on `647a0f9f3f`: S15's sessions 1 to 5, M4.5e3, M5b "keep what was written", the
  C++ library row's sessions 1 and 2, M4.5e1f): `git -C <worktree> merge-base --is-ancestor ff9789120b s15` must hold (the
  planning's close fast-forwards `s15`); if it does not, the session says so and ends. Pins: EDG `9613577df0`, Silicon
  `6b540aa45e`, vlibc `8034236ed6` (local until pushed: the remote `local` in `third_party/vlibc`, handoff §1).
  `scripts/bootstrap.sh --build-only`: the worktree's `build/` is of `b6ab059196`.
- **Worktree** `.claude/worktrees/s15`, branch `s15`. Session directory `S = build/s15/s6`; builds under `flock
  build/s15/build.lock`; kept reports `internal/pending/s15/s6/`. **Never `cd`:** `git -C`, absolute paths. Nothing large
  under `/tmp` (a memory disk). `build/s15/s1` to `s4` (0.6 GB) are deleted at Step 0.
- **Tools:** edg-backend copies `internal/pending/s15/s5/tools/` to `S/tools/` and re-points them (`baseline.sh`,
  `proof.sh`, `cmpreg.py`, `cmprefusals.py`, `cmptexts.py`, `snap.sh`, `mkwt.sh`, `memrun` with the slice
  `cerastes-s15.slice`); the watchdog (handoff §4). No baseline is on disk: Step 0 makes one.
- **Machines** (handoff §4 binds). This workstation, while the C++ library row's session 3 is live: at most 8 verifier runs,
  never more than 20 minus `pgrep -c java`, each through `memrun` (24 GB for the session, 12 GB a run). clang4: a lane of
  our own, for a suite that is faster there. The old computer: not used.
- **Read at start** (99 KB, measured): this plan; `internal/handoff.md` (§4 binds); record 0078 item 10 (lines 128 to 143)
  and item 13 (163); `internal/notes/s15.md`, "What session 5 found", "From the planning of
  session 6" and "From M4.5e1f session 2". **To the briefings
  only:** `internal/pending/s15/s6/planning/cold-read.md`; `internal/pending/s15/s5/t-m.md`, `row-shapes.md`, `hand/`, `interface-notes.md`; decision 0064 items 2, 6, 7, 9;
  records 0060 items 4 and 8, 0040 item 5, 0081 item 6, 0067 items 1, 3, 17; `internal/notes/s9.md`, "Added by S15 session
  5"; `m4.8.md`, "From S15 sessions 4 and 5"; `internal/notes/process.md`, "From M4.5e1f session 2".
- **Merges:** `main` is merged (never rebased) only at the close, or into the tree of the batch's full check. Three
  documents conflict: `internal/handoff.md` (take `main`'s text, put back S15's passages), `internal/status.md` (keep
  every entry), `plan.md` (each side's row).

## 1. The functions, and the C++ library row's session 3 beside us

**Its functions** (its plan's §3 and §4, its live diff): in `encode.cpp` `library_class_in`, `reject_library_size`,
`bound_form`, `reject_computed_sizeof_operand` (lines 23306 to 23560, 29352, 33186), then the scan of template arguments
in a contract (question 2043); `config_macros.cpp`, `two_readings.cpp`, `annotation_checks.cpp` (the names of rule 6);
`scripts/stdlib_values.py`, `check.sh`'s static stage, `verifying.adoc`. **We edit none of these.** Where both add (both
sides' lines stay at the merge): `src/viper/selftest.cpp`'s include list (we take `selftest_cases117.inc` and `118`; if its
branch has taken one by Step 0, the next free ones), `scripts/check.sh`'s two floors (left alone: the join sets the sums),
`scripts/test_lint_viper.py`'s end, `internal/questions.md`, `internal/notes/m8.md`, `plan.md`, the handoff.

**Ours** (lines of `647a0f9f3f`; "net" = the refusal that goes only with the amount):

| File, owner | Part E | Part W |
|---|---|---|
| `encode.cpp`, edg-backend | `array_vtype` 1405 (net: a positive list in its place); `declaration()` near 54709 (the freeze decision for an array local; C's array without an initializer); `has_new_pointer_cells` 24703; `make_range_atom` 34947 (net); the counted view near 50519 (net; C only, C++ stays); for 1552 the rule of a contract that nothing checks: `whole_const_atom` 16325, `const_atoms_of`, `reject_unchecked_const_reads` (its early return at 16824), `reject_unrestated_const_leaves` 16853: an `Owns` or `OwnsRange` atom is tested by its pointee's type ahead of that return, and licenses no read; the implicit range atom of a counted `owning` parameter (11077) goes through the same rule | none |
| `check.cpp`, `vir.cpp`, il-analyst-V | `const_atom_rule` 6092 (three nets); `global_rule` 3491 (net: a global that holds such an array); `frozen_rules` 6396 to 6440 and `frozen_type_problem` 6193 (`frozen_members` on an array of such structures; default deny stays); the checker's copy of 1552's rule (the two tests at 5909 and 6051, as in the encoder); `Function::mark_frozen` (`vir.cpp` 697) | none |
| `lower.cpp`, il-analyst-L | `refuse_const_elements` 6408 and its callers: `program_start_method` 2486, 2520 with `agg_array_start_rows` 2543; `freeze_rows` 6649; `array_scope_exit` 7012; `scope_exit` 7183; `atom` 15632; `call_atoms` 23134 with `leaf_marked_rows` 23320, its `owned_first` call at 23357 to 23361 (the rows of `owns_range` over structures, at `write` today) and the amounts near 24142; `atom_returns` 29717; `range_places` 31974. Besides: a method `fz_carr_<E>` beside `agg_freeze_method` 1754, its registration (1227 to 1251) and name (4208); `range_atom_value` 15104 (`RangeLeaf` gets the flag); `range_returns` 29936; `ap_perm` 31452; `unsaid_const_fields` 13802 (it skips range atoms and element leaves today); inside `loop()` only the builders of the array places (34814, 34919, 34961, 35010: the element leaf's flag) and the value rows of an array and a range place (36036, 36080); the loop's `unsaid` (33070 to 33180, 33591); `src/viper/selftest_cases117.inc` | none |
| `lower.cpp`, il-analyst-W (a worktree of its own, then a patch) | none | `written_atoms` 33635; the share block 33917; `written_notauto_v` 34206 (read first); `written_amounts` 34311, `read_amount`, `written_values`; `written_rows` 34352 (the `hold` row at 34404); `written_checks` 34429; for a `const` array member of scalars (`WArr`) `written_array_splits` 33988, `_checks` 34052, `_invariants` 34137; `selftest_cases118.inc` |
| `lint_viper.py`, `lint_mutate.py`, their tests, lint-owner | `freeze_method_text` to `lint_freeze_methods` (12190 to 12575), `lint_const_leaves` 12576, `lint_freezes` and its helpers (13151 to 13760), `program_start_shapes` 4448, the rule that ties a `const` leaf's call rows to its global (`lint_gcall.c`); mutant classes beside `fz_sarr_mutants` and `cm-*` | `written_part_*` (23316 to 23400) and the rows of a loop's written atom |
| `tests/`, doc examples, `viper_mutate.py`, test-mutator | `const_mem_arr_*`; `FREEZE_ARRAY_RE`, `freeze_shapes`, `freeze_mutants` (686 to 760) learn `fz_sarr_`, `fz_carr_` and an exit row under a `forall` | `const_mem_loop_owns_*` |
| `memory.adoc` (`[[const-members]]`, 2364 to 2415), `internal/encoding.md` | the orchestrator; edg-backend | the same |

`emit.cpp`, `lowered.*`, `src/driver/`, `include/`, `scripts/run_tests.py`, M4.5e1f's `loop_range_least` and
`least_statement` (both work by leaf already) and the rest of `loop()`: not touched (a change there is a stop).

## 2. Scope, with each form's consumer

Every form's consumer is the owner's row (1501: everything the row names; 1546 (a)).

| Part | Form | Commit |
|---|---|---|
| E | An array, not `const` as a whole, of structures with a `const` member: a local; a global and a `static` local; a member of a structure (a local, a parameter's copy, a global, a pointee, in C a heap block). `owns_range`, `reads_range` and element atoms over such elements, also over the elements of a `const` array; the whole-array atom of such a global; a whole-object atom over a structure that holds such an array. In C a view of several from `malloc`, `calloc`, `realloc`, with `owns_block(p, n)` and `free`. A loop's automatic places of all these. `cerastes_forall` and `pure` over such a range by 1558 | 10, lint 10L |
| W | A loop clause's `cerastes_owns(*c)` over a structure with a `const` leaf, its `const` array members of scalars included: `c` on a local, on a parameter's object, on a heap block; on an element of an array of such structures only if table T-W shows the same loop without `const` verifying on the base | 11, lint 11L |
| close | Record 0078 "As built", `plan.md` row 8, `internal/notes/done.md`, the page's last sentences | 12 |

**Flips** (pre-approved by this plan; all in `tests/memory/negative/`). **Commit 10:** `const_mem_reject_array_local.c`,
`_global.c`, `_member.c`, `_owns_range.c`, `_reads_range.c`, `_heap.c`. **Commit 11:** `const_mem_loop_owns_local.c`,
`const_mem_loop_owns_param.c`. Each is retired with its commit: if its program gives `verified` on the part's final build
in every mode it lists, it moves to `tests/memory/` under a `const_mem_arr_*` (or `const_mem_loop_owns_*`) name with a
must-fail twin; otherwise the file is deleted and the part's new tests hold the form. Its outcome is listed in the status
entry. (By reading, not measured: seven give `verified`; `_global`'s `f` has no contract and holds nothing of `g`, a
`permission` at its line 19, so that file is deleted.) **Any other existing `expect:` line that the first build
changes** (table T-F finds them by the raw refusal texts) is one question to the owner with the measured outcome, before
the commit; the 15-minute rule does not cover it.

**Existing programs whose Viper changes, by rule** (any other is a stop). Part E: none (every program that declares or
names a new form is refused today). Part W: exactly the programs with a loop clause `owns` over a type with a `const`
leaf (`const_mem_loop_owns_block.c` and what T-W lists); none changes its verdict.

**Pages.** `memory.adoc`, `[[const-members]]`: the sentence "Not supported yet" (2412) loses its first two items; a
paragraph on arrays of such structures (a table of items, a range lent to a function, a block from `malloc`) and one on the
loop invariant, every example a test; the paragraph on a function without a body (2404 to 2407) gains 1552's sentence.
`tutorial/constants.adoc`: one sentence where it names the limit, if it does. No new page.

**Not built** (each keeps a refusal, pinned where no pin exists; M8): 1557's two; 1554's loop clauses (`owns_range`, an
element atom, a structure that holds an array of structures: older refusals, for every element type); a matrix of such
structures; an element with an `owning` or marked member; an array compound literal of such elements; `memset` and
`memcpy` over them; every C++ heap form (M5's `new`); a `const` array member as a quantifier's argument (record 0082
item 6); what item 10's "Limits" keeps.

## 3. Rule text: the amendment of record 0078 item 10 (filed as Commit R6, before code)

Step 0's tables may change a row of it, never a principle (that is a question). It replaces item 10's paragraph "An
array of structures with a `const` leaf" and the loop sentence of its "Limits"; it amends decisions 0064 items 2, 6, 7
and 9 (the amounts of an element's leaves), 0063 item 7, records 0060 items 4 and 8 and 0040 item 5.

- *Which arrays (Part E).* An array, not `const` as a whole, whose element is a structure with a `const` leaf (item 10's
  test, at any depth), where decision 0064 accepts the array without the `const` (one dimension, an array declarator, its
  depth limits) and every `const` leaf of the element is one that item 7's `fz_sarr_<E>` gives up (a cell; an array member
  of cells; a row). As a local, a `static` local, a global, a member of a structure in every storage that takes the
  structure; as the pointee of `owns_range`, `reads_range` and the element atoms; in C as a counted view of a heap block.
  A positive list: every other form stays refused where it is declared or named.
- *One rule for every amount.* Wherever a row, a clause or an `exhale` states an amount of a leaf of an element, it is
  that leaf's own: the const share for a `const` leaf (under a `const` member of the element, or of a structure above the
  array), and what the site states today for every other leaf. No site states one amount for all leaves of such an
  element. The sites are §1's; each loses its net only together with its amount.
- *Automatic storage.* Such a local, and such a member array of a structure local or of a parameter's copy, is frozen in
  its `const` leaves where its initialization ends: item 2 word for word (the freezing statement, the `internal` rows,
  the jumps, the `switch` body, its own initializer), with one call `fz_carr_<E>(r, n)`: for each `const` leaf of `E`, in
  the allocation's order, the six clauses of `fz_arr_<t>` over that leaf's cells of every element in `[0, n)`; no clause
  for another leaf; a body (empty), nothing trusted; made once for an element type and only where a freeze calls it.
  (`Var::frozen` with `frozen_members`, which now takes an array of such structures; C's `struct item a[2];` without an
  initializer is frozen at its declaration, its flags false.) `fz_sarr_<E>` stays the freeze of an array, or a member
  array, that is `const` as a whole. An exit states each leaf's all-cells row at the leaf's own amount (`== write / 2`
  for a `const` leaf: the row that sees a freeze with a short count) and gives that amount up.
- *Static storage.* `program_start` gives the const share of every element's `const` leaves and `write` of the others;
  the values as record 0044 item 8 and decision 0064 item 9 have them (an external C++ object's stay unknown, the
  `const` leaves too). The whole-array atom of such a global states each leaf's own amount.
- *Atoms.* `owns_range(p, n)`, `owns(p[i])`, the whole-array `owns(g)` and a whole-object `owns` over a structure that
  holds such an array state `acc(L, write / 2)`, quantified as today, for a `const` leaf's value and flag cells, and
  today's text for the rest; in both clause lists alike. A caller's marked rows assert each leaf's own amount (an
  asserted `acc(.., write / 2)` holds for a heap owner's `write`); a return's rows and its sums take the leaf's own
  amount. `reads_range` and `reads` keep their text (an amount, the least over the cells). `owns_block(p, n)` and `free`
  ask `write` of every leaf. An atom on a member of an element (`owns(p[i].id)`) stays refused, as for every element.
- *The heap (C).* A view of several such structures holds every leaf at `write`, as a view of one does (1507); a member
  is written through a cast. In C++ every such view, `free`, `owns_block` and `owning` stay refused.
- *A contract that nothing checks* (1552 (a)). Its `requires` holds no `owns` over a `const` leaf that lies under an
  index: `owns_range` or an element `owns` over such elements, the whole-array `owns` of such a global, the range of a
  counted `owning` parameter, a whole-object `owns` over a structure that holds such an array (as over one with a
  `const` array member, item 10). Refused at the atom (`unsupported_annotation`; the text names `cerastes_reads_range`,
  `cerastes_owns_block(p, n)` and a body), decided by the pointee's type for an `Owns` and an `OwnsRange` atom alike,
  default deny, in the encoder and in the checker; such an atom licenses no read of the leaf in the `ensures`.
  `reads_range` there is the contract's own word that nothing is written, as `reads` is. Why: 1547 and 1549, for
  every element.
- *Two atoms of one contract.* Item 10's rule is unchanged for cells and array parts. A range atom gives no fact that
  two parts differ (its `__wf` is its shape line) and a caller's rows are asserted, so nothing is stated for a pair of
  range atoms (1556).
- *Loops, automatic places.* A loop's places of such an array state each leaf's own amount; an `owns` range's `const`
  leaf stays at its half (record 0081 item 6 snapshots read places only). An array place keeps the values of a `const`
  leaf, as a structure local's place does (the leaf is held below `write`: a loop that writes `a[i].count` still knows
  `a[k].id`), unless a call of the loop may take that leaf's half and does not restate it (item 10's "Limits", for
  range atoms and element leaves too: `unsaid_const_fields`). If T-R's text for that row does not hold, it is left out
  and the page says that such a loop states the values in its invariant.
- *A loop's written atom (Part W).* A loop clause's `owns(*c)` over a structure with a `const` leaf: of such a leaf the
  atom takes what the function holds there at the loop's entry, which must be at least the const share (the entry's row,
  `permission`, with `>=`; the row that says the place is held asks the same); it asks that amount at every back edge
  and gives it back at the exit; every other leaf as today. A `const` array member of scalars takes the amount of its
  first slot, and its marked row asks that amount. So the half of a local or of a parameter's `owns(*p)` serves, and the
  owner of a heap block keeps `write` in the body (1555). The value: kept, unless a call of the loop took the half and
  did not restate it. Until Commit 11 such a clause is `permission` at the entry, as today.
- *Why it is sound.* Item 10's argument for each element: the allocation and `program_start` alone create permission of
  such a cell; `fz_carr` takes the whole of every `const` leaf of every element and leaves the half, before another
  statement can use the array; a call or a loop returns to a holder at most what it took. So no object of static or
  automatic storage ever has more than the half of a `const` leaf of an element anywhere.
- *The nets* (item 13; default deny). No row of Silicon's sees a whole amount at three places: `program_start`; a freeze
  and an exit that both miss a leaf; the pointer constants of an element (`has_new_pointer_cells`). The lint reads the
  `const` leaves of `E` from the type's word (`cerastes:const-leaves`), never from the amounts: `fz_carr_<E>` by its
  exact text made from that word, its call only as a freeze and with the allocation's count, `program_start` at no more
  than `write / 2` of such a leaf, an exit's and a loop's row at the leaf's amount. Each silent site has a must-fail test
  whose only refusing row is that site's.

## 4. The session

**Three parts, in this order, each ending in a split point:** Part E (Commits R6, 10, 10L), Part W (Commits 11, 11L), the
row's close (Commit 12).

**Step 0** (nothing of §3 is filed before its tables).
- *edg-backend:* the build, `S/tools/`, the frozen base (its README last), the baseline (regeneration with maps, the
  self-test's files, every refusal with its raw text), the watchdog.
- *test-mutator:* **table T-F**: the eight pins and every other test whose raw refusal text names one of the three
  gates; the forms of §2 as drafts with their wrong twins; M4.5e3's quantifier tests with `const` on one member (1558);
  a counted `owning` parameter over such elements, with a body and without.
- *il-analyst-L:* **table T-R**, by hand texts or by a prototype frozen as a binary (its choice; 45 minutes): a global
  array, a member array, `owns_range` and `reads_range` at a call, a return and a loop, a heap view; each right text
  verifies, each wrong twin (a store into a `const` leaf of an element, an amount left at `write` at one site, a short
  freeze, `check(false)`) fails at its own row; a loop that writes `a[i].count` and then reads `a[k].id`, and the same
  with a call that takes the half; the pair of 1556; time of two arrays in one function.
- *il-analyst-W:* **table T-W**: the two loop pins and `const_mem_loop_owns_block.c` with the amounts of 1555; the atom
  on an automatic place, and a pointer that moves between two objects; an entry at `write` with a back edge at the half
  (`permission`); two `owns` atoms over a type whose every leaf is `const`; a `const` array member; a call that takes
  the half without restating; **on the base, without `const`:** `c = &a[i]` with `owns(*c)` (if that does not verify, the
  walking pointer is not Part W's and keeps its pin).
- *il-analyst-V:* `S/interface-notes.md` in 20 minutes (`frozen_members` on an array; which rule keeps which net).
- *The orchestrator:* the amendment from §3 and the tables; counsel's read if a table changed a row; **the advisor's
  read** (Fable call 1); **Commit R6** (the record, the tables as evidence).

**Part E (Commit 10).**
- *edg-backend, il-analyst-V, il-analyst-L:* §1's column, each from its briefing; il-analyst-L compares with T-R's texts.
  Every net goes in the commit that brings its amount, and a form off §3's positive list keeps a refusal with a pin.
- *lint-owner* (from the start, on the lint alone): the gap `lint_gcall.c` first, then `fz_carr_<E>`, the element leaves
  in `program_start`, exits and loop rows; the classes of `lint_mutate.py`.
- *test-mutator:* positives `const_mem_arr_*`, one for each form of §2 and each storage, both modes where the form
  has both; twins, one for each row of §3: a store through a cast into a `const` member of an element (local, global,
  member, under `owns_range`, in a loop, the last element), a callee that keeps a share (`lifetime` at the exit), a wrong
  value, a `T *const` member of an element, two ranges that meet, the contract of 1552 in each of its five forms and
  with each way out, a loop whose call takes the half (the value forgotten), vacuity twins; the two drafts of
  `internal/pending/s15/s5/later/`; `later/count/e2.c` once the lint takes it. One such array for each function; lend
  members by name or structures of four members at most (1528).
- *The orchestrator:* the page's paragraphs with their examples, early: **the pages' audit runs before the code is final.**
- *Proofs* (at most twice: when the code first stands, and on the final source): the regeneration is the base's byte for
  byte; the refusals differ in tag and line by the six flips, in text only where §1 rewords a net; the self-test's
  files but for `117`; M5b's `internal/pending/m5b-keep-written/b2/const-members/rerun.sh` on the final build (20 s).
- **Audit E (Fable, `xhigh`, 120 minutes; Fable call 2)** on the first snapshot that builds: a `const` leaf of an element
  above the half anywhere after its freeze or after `program_start`; a site of §1 that states one amount for all
  leaves; a freeze that is skipped, short, or met twice; the pointer constants of an element; 1552's rule by the type and
  not by the spelling (an element atom, a typedef, a nested structure, a contract type, a counted `owning` parameter)
  and no read licensed; 1556's pairs; a value that an array place keeps across a call that took the half; 1558's
  quantifiers; the heap in C++; slow wrong programs, as an item of its own.
- **Audit EP (Opus, 30 minutes):** the pages against the built tool. **Audit EL (Opus, 45 minutes):** the lint.
- A fix gets an Opus re-read of its diff (30 minutes). Then **Commit 10**, then **Commit 10L** when its suites pass.
  The mutation lane (`viper_mutate.py`, a private `--vpr-dir`) runs after the audits, in the background.

**Split points: after Commit 10L and after Commit 11L** (a part's tool commit is never left without its lint commit).
The session goes on to the next part while the orchestrator's context has not been compacted; after a compaction it
closes at the next split point and starts no new part (no limit in hours). It then closes as every session does (status,
handoff, notes, the full check recorded as owed), and **session 7** is `S15 session 7
(.claude/plans/s15-session-6-const-member-arrays.md)`: this section from the first part that is not committed, on the
tree that the handoff names; il-analyst-W's patch and table T-W are kept in `internal/pending/s15/s6/` for it.

**Part W (Commit 11).** il-analyst-W writes its functions from Step 0 on in a worktree of its own (`S/w-wt`, made by
`mkwt.sh`), as `part-w.diff` against the base: nothing of it needs Part E, and no encoder or checker rule changes. The
patch is applied in the main worktree after Commit 10. *test-mutator:* `const_mem_loop_owns_*`: a local, a parameter under
`owns(*p)`, a heap block whose body writes the member through a cast, a `const` array member, a pointer that walks an
array of such structures (by T-W); twins: a store into the member in the body of a local's loop, the entry without the
half, a back edge that lost it, a call in the body that takes the half without restating (the value forgotten), vacuity.
*lint-owner:* the rows of a written atom. *Proofs:* the regeneration differs in T-W's programs alone, each given back by
an inverse tool with its test (after `internal/pending/m4.5e1f/s1/tools/unleast.py`), maps included; the refusals differ
by the two flips alone.
**Audit W (Opus, 60 minutes):** a loop that holds or returns more of a `const` leaf than it took; a value kept across a
call that took the half; a body that writes a `const` leaf of a local; a cell that two atoms, or an atom and an array
place, claim twice. **Audit WL (Opus, 30 minutes).** Commit 11, then 11L.

**The row's close (Commit 12; only when Part W is committed).** Record 0078 "As built" (session 6); `plan.md` row 8
done; `internal/notes/done.md`; `internal/notes/s15.md` cut to what M8 and M4.8 need; `m8.md`, `m4.8.md`, `s9.md` blocks
"From S15 session 6"; the status entry (sessions used against planned: 6 of 5 (likely 6), or 7); the handoff within its
budget. **No full check of our own** (the owner, 2026-12-29): the session closes when its targeted tests, its whole-tree
proof and the lint's suites are green on its last code commit, and records the check as owed in the handoff's §1 (branch
`s15`, that commit); `main` takes the code when the batch's check is green. If no other session is live at the close, this
session hosts that check (`.claude/agents/orchestrator.md`; the scripts of `internal/pending/m4.5e1f/s2/check/`, copied and
re-pointed), unless the owner says otherwise. The cleanup on every machine.

## 5. Ensemble (1401: Fable twice)

- **The orchestrator** (Opus, `xhigh`): the amendment, the pages, every briefing at spawn, every commit,
  `S/orchestrator-state.md`. It neither re-plans nor divides the work otherwise.
- **`advisor`** (Fable): one read, of §3's amendment with the tables. Refused for the limit: Opus reads it, and the same
  read is owed, named in the handoff with its commits.
- **`counsel`** (Opus): the orchestrator's checkpoints (before Commits 10 and 11, at the split point, before the close)
  and question batches; the Sonnet agents' own, at most three calls an agent a part. A change of rule text, of scope or
  of an `expect:` line goes to the orchestrator; an unsound question to the owner at once.
- **`soundness-auditor`**, a fresh instance each round: Fable for Audit E; `model: opus` for EP, EL, W, WL and every
  re-read. Auditors write their report to a scratch file and hand back its path, the verdict and the blocking list.
- **Sonnet agents, one owner for each file:** edg-backend (build, tools, lanes, `src/backend`, `internal/encoding.md`);
  il-analyst-V (`src/vir/vir.*`, `check.cpp`); il-analyst-L (`lower.cpp` in the main worktree,
  `selftest_cases117.inc`); il-analyst-W (`lower.cpp` in `S/w-wt` only, `selftest_cases118.inc`; it never edits the main
  worktree); test-mutator (`tests/`, doc examples, `viper_mutate.py`, the mutation lane); lint-owner, a test-mutator
  instance (`lint_viper.py`, `lint_mutate.py`, their tests).
- Standing rules (handoff §4, `.claude/agents/`): reports also to `S/<role>-report-<k>.md`; an agent is replaced at about
  300,000 tokens from its state file; no wait over four minutes in one call; independent steps in one call; one
  `run_tests.py` runner; a briefing says which runs are not wanted. Shares of the 8 local runs: test-mutator 3, an
  auditor 2, il-analyst-L and il-analyst-W 1 each, the others 1.

## 6. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline | Step 0 | recorded |
| tables T-F, T-R, T-W | Step 0 | their rows; a wrong twin that verifies stops the part |
| the whole-tree proof (regeneration, refusals with raw texts, self-test files) | twice for each of Commits 10 and 11 | as §4 says |
| new and changed tests through `run_tests.py`, once each, timed, both modes | with their part, on a build no queued fix replaces | as written; a new test over 120 s alone is made smaller or goes to `tests/long/` |
| `test_lint_viper.py`, `test_lint_mutate.py` through `run_selftests.py`; the lint over the part's Viper, `CERASTES_JOBS=1` | before 10L and 11L | pass |
| an auditor's probes | its time box and share | reported |
| `viper_mutate.py` over the new must-fail tests | after each part's audits, background | every row of §3 killed by a named test, or listed with its reason |
| `scripts/run_contracts.py` at levels 1 and 2 over the new verified programs with a `main` | each of Commits 10 and 11 | none stops |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc`, every lint over the page | each commit with a page | clean |
| `scripts/format.sh --check`, `run_tests.py --check-headers` on the cut tree | each commit | clean |

No other run. `scripts/check.sh` is not run by this session for itself: one full check for the batch (§4, the close).

## 7. Questions, stop rules, acceptance, verification

Question numbers 1560 to 1599 (the planning used 1551 to 1559). A question goes to counsel first; one that blocks a
commit or a part goes to the owner at once by the handoff's §4 (a push, the text, a 15-minute timer; never the question
dialog). **Stop and ask:** an `expect:` line or a golden outside §2's flips; a regeneration difference outside §2's rule;
a wrong program that verifies and has no fix inside its part; an existing program newly refused or with another
verdict; an `inhale`, an axiom, a trusted row or a method without a body; an `exhale` outside items 2's and §3's
shapes; a `const` leaf of an element that reaches Viper above the half outside a C heap block; an edit in a function of
the C++ library row's (§1), in `loop_range_least`, `least_statement` or in `loop()` outside §1's sites; a loop clause's
array form accepted (1554); an EDG or vlibc change; a Silicon option. A finding that fails closed and is still open
after three rounds is pinned with a home and committed; a wrong verification that the base has too gets two rounds, then
a stated gap. A form the work turns up that is not in §2 is pinned at once (M8) and listed as a deviation.

**Acceptance.** Commit R6 with the advisor's read before code. **Commit 10:** every form of §2's row E verifies in the
modes it has; each row of §3 has a must-fail test; the six pins are retired by §2's rule; a contract of 1552 is
refused and each way out verifies; the proofs hold; Audits E, EP passed; **10L:** the lint takes every new text, refuses
its mutants, and `e2.c` is a test. **Commit 11:** the two loop pins are retired by §2's rule; no loop that verified is
refused; Audit W passed; **11L.** **Commit 12:** the pages say what is built and what §2 leaves out; record 0078 "As
built"; the row closed in `plan.md` and `done.md`. **Every session end:** the targeted tests, the whole-tree proof and the
lint's suites green on the last code commit; the full check recorded as owed in the handoff's §1, never reported as
passed; the Fable calls by name in the status entry; the cleanup for each machine.

**End to end.** `build/cerastes verify --keep-vpr` on a program with `struct item a[2] = {{1, 2}, {3, 4}};` says
`verified`, and its Viper has one call `fz_carr_<E>(.., 2)` and exits with `write / 2` on the `id` leaf alone; the same
program with `*(int *)&a[1].id = 9;` reports `permission` at that line; `tests/memory/negative/const_mem_loop_owns_param.c`'s
program verifies; a program without such an array keeps its Viper byte for byte; `python3 scripts/run_tests.py
tests/memory` over `const_mem_*` passes in both modes.

## 8. What the planning session left (on `s15`, documents only; nothing pushed)

- `s15` fast-forwarded to `main` = `ff9789120b`; this file; `internal/pending/s15/s6/planning/cold-read.md` (the cold
  read, whole, with what the plan did with each finding).
- `internal/handoff.md` rewritten within its budget (191 lines, 39.9 KB): the state, S15's passage in §3 (the command, the
  parts, the flips' rule, the check owed), the question numbers, §4's "Tests" by the rule of 2026-12-29. **S15's passages
  there** (to put back after a conflict with `main`): the title's first clause, "Live sessions" and "Git" in §1, step 5 of
  §2, "S15 `const` objects, session 6" in §3, the first sentence of §8.
- `internal/questions.md`, "The planning of S15's session 6 (2026-12-29)": 1551 and 1552 in full with the owner's answers,
  1553 to 1559 for his review; their lines in `internal/notes/owner-review.md`.
- `internal/notes/s15.md`: "From the planning of session 6" (what this plan does not say).
- `plan.md`: row 8; cut from 51 KB to 44.7 KB (the Done table, rows 7 and 11 to 13, M5b "keep what was written" and three
  scope rows moved word for word to `internal/notes/done.md`).
- The status entry, with the start-up reading measured.
