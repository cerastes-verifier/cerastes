### Part W (2026-12-01/02): the owner's answers of 2026-12-01 and the questions the advisor settled (429 to 437)

**The owner's inline answers to the re-plan's questions** (written into the main checkout's handoff and committed as
written in `8a323319` at the start of the Part W session): 421, 422, 424, 425, 426 and 428: "Concur". **423: "Follow
alternative"**: the diagnostics that name M4.5e2 for forms `plan.md`'s table sends elsewhere are re-pointed in the Part
W session (question 429 says how). **427: "These both need to be handled so no cutting either."**: M4.5e2 has no
seam; pointer arithmetic and heap arrays are one row, planned and built together (`plan.md`'s M4.5e2 row says so since
the Part W close). The merge (§2, step 1): "Fixed" (`origin/main` holds PR #40's merge, `c9815c10`).

- **429, how question 423's alternative runs** (no soundness content: the texts of rejections only; the advisor, Part W
  session). Only string literals in `src/backend/encode.cpp` and `src/vir/check.cpp`; the session token swapped and
  nothing else; a literal that forms with two homes reach is left and listed; nothing to "M4.5e5" (427); comments and
  other stale names ("Part F", "M4.5e1e2c") not swept. Each owner classified its strings (string → theme of `plan.md`'s
  table → home) into `build/m4.5e1e2f/repoint-table.md`, checked by the orchestrator against the table before any edit
  (three encode.cpp rows moved to "two homes": 13792, 13807, 2303, which `&p[1]` and `p + 1` reach). Its own commit on
  top of Part W's. Proof: every changed line differs from its base line only in the token inside a literal; the lines
  that still name M4.5e2 are exactly the "stays", "two homes" and "no row" sets; `vprdiff` empty; `rejections.py
  --base` empty; the VIR self-test output unchanged. **Alternative, for the owner's review:** the 88 test files whose
  `Pins:` comments name M4.5e2 were NOT re-pointed (`plan.md`'s rule: the session that touches a pin re-points it);
  re-pointing them is a test-only change any later session can make.
  Audit round LW read the re-pointing as a separate subject and found it holds (each of the 49 + 14 lines differs in
  one token inside a string: 62 to M8, one to M4.5e4, question 397; no condition changed). **One reading for the owner
  to check:** two literals, `src/vir/check.cpp` 3107 and `src/backend/encode.cpp` 15359, refuse a quantifier argument
  that reads memory or holds `cerastes_old`; they now say M8, because the argument is read as `plan.md`'s "(d)
  Quantifiers, the rest: … memory-reading arguments" (question 248), not as question 260's `cerastes_old` in a loop
  invariant, which stays M4.5e2's. If question 260's design is meant to lift them, they belong to two homes and
  should say M4.5e2 again.
- **430, no witness on `function` heads** (fail closed; the advisor). No C program reaches a `pure` function with a
  structure-pointer formal: `pure_function_rules` refuses a structure leaf (`pure_function`, "a structure: M4.5f1");
  only the VIR self-test kit bypasses it. Measured over the VIR self-test output and the regeneration of every test's
  Viper: 0 groups rooted at a `function`'s formal read a type table (6 and 3 bodied functions with a `Ref` formal in units
  with a structure allocation, none with a `member(` chain). No rule of the lint reads a table inside a `function`'s
  clauses, so the refusal first ruled ("a table-reading group rooted at a `function` formal is refused") could never fire
  and was not built (the advisor withdrew it). Until M4.5f1 a `pure` function's definition check (the `pf_…` method) takes no witness either:
  a witness on its head is refused and its table-reading groups are refused for want of one (fail closed; the first
  wording of this answer said it was "read like the others", which audit round LW found false against the lint, finding
  3). The witness on function heads, and the lint's reading of function clauses against the tables, are M4.5f1's (its
  row in `plan.md` says so). *Alternative:* write it now (no existing text would change).
- **431, which roots carry an entry** (fail closed; the advisor). The typed views of `malloc`, `calloc` and `free`
  (bodiless declarations) keep their entries; a pointer leaf of a by-value structure parameter or result keeps its
  entry; a `__wf` method's ghost formals get none. In record 0064 item 17.
- **432, an entry whose type has no `alloc_struct_` method** (fail closed; the advisor). On the lowering's first
  snapshot 740 of 1,787 entries named a structure that is never a local and has no array member, so no allocation is
  emitted for it. Such an entry is refused only where its group reads a type table (measured by perturbing the
  allocations); elsewhere it is checked for form, a declared root and no duplicate. Condition: on the regeneration no
  table-reading group has such an entry (measured: 0; the message fires 0 times over 11,286 files). In record 0064
  item 17.
- **433, the lint's combination of runs** (fail closed; the advisor, three times). A unit whose structure types'
  tables collide is linted once per allocation variant. The first version cleared a witnessed group's loaded-pointer
  lines under any run, which is weaker than the lint before Part W: not accepted. The second required ONE run holding
  the root entry's type and every type the group loads; audit round LW found verified programs it refused (a row that
  only states a pointer's value counted as a load: fixed), and the re-audit LW2 found more (a range over one structure
  beside an atom over a loaded pointer to another): since colliding types never share a run, the clause refused every
  judged group with such a load. **Taken:** a witnessed group is cleared when the run of the variant holding its root
  entry's type finds no problem on any line of the group: the condition of the lint before Part W (one run, any run)
  with the run pinned, so never weaker than it. Loaded pointers' lines are read under that run (they are outside Part
  W); a length fact on a loaded pointer's term is still read at its field's type. Measured on the final lint (audit
  round LW3, finding 1): where the rows and every length fact are restated at the other type's counts, the per-fact
  reader refuses in every run and the pinned run is a second refusal (88 of 88); where the root's own unquantified
  fact is left at its entry type's count, the pinned run is the only refusal, pinned by the real-text
  `PartESrangeTests.test_one_receivers_requires_at_one_type_and_ensures_at_the_other_is_refused` and a test over
  scripted runs. No emitted text measured is decided by the pinning. The earlier twin of a row that loads a pointer of a colliding
  type lints clean under the base lint too (each fact is stated at its own term's type) and is now a listed
  admission test. *Alternative:* a per-line rule
  (each loading line clean in its loaded type's run), which the advisor declined as outside Part W.
- **434, the stale audit corpora** (no soundness content; the advisor). The kept Viper of earlier audit rounds has no
  witness, so the new lint refuses its table-reading groups; "no real file newly refused" is shown over the
  regeneration and the self-test output only, and "nothing newly clean" over all twelve stale corpora.
- **435, a slow error twin** (fail closed: an undecided test is not a pass; the advisor).
  `tests/memory/negative/lint_two_types_atoms_call.c` (`error precondition @ L49`) ran past 120 s in c23 (killed at
  2:19; c++20 never started) and was withdrawn as undecided, not edited (kept as
  `internal/pending/m4.5e1e2f/withdrawn/`). A new twin under a new name, `lint_two_types_atoms_one_call.c`
  (`error precondition @ L46`, registered before its one run), keeps both globals of both types in the unit and fails at
  a call whose callee holds one atom (`reads(gq)`, the positive's own callee, so the twin is one edit from a program
  that verifies): both modes passed in 43 s. Had it run over 120 s it would have been dropped (`atoms_post` twins
  `atoms.c`). *Alternative:* `tests/long/` with a short twin.
- **436, the bound local's count** (unsound in kind: a lint admission equal to the base lint; the advisor). The reader of
  record 0063 item 15's bound local (`v := loc(member(p, 1), 0)` in a body) took the count of its rows from the union of
  the unit's allocations, so a witnessed `struct S *p` (4 cells) with body rows at 8, another structure's count, linted
  clean. The plan's sentence "every reader of a formal-, result- or global-rooted group takes its table from the
  entry" covers it (only the witness can fix that count), so it was built in one bounded slice: a local whose binding
  chain ends at a root with an entry (or at a plain copy of such a formal) takes its count from that type's own
  `alloc_struct_` method at that path and index; every other chain keeps the union. It turned out that the count is
  read only for rows of the form that starts at 0, and no real row of that form stands over such a local (211 bound
  locals get another count, none is read): the rule changes no real file, and its proof is twins on hand-built text
  (`lint_mutate.py` mutates `requires`/`ensures` rows, not body rows). The real rows are in the pointer form, which no
  rule ties to a count: question 438, for the owner. *Alternative:* leave it to S9.
- **437, an entry on a formal that is not a structure pointer** (an admission that clears nothing the base lint refused;
  the advisor). An entry for a pointer-to-scalar or pointer-to-pointer formal is accepted (394 of 395 such mutants lint
  clean): the lint cannot know the C type, and an entry only narrows the runs and counts a group is read at. A witness on
  any other head (`alloc_*`, `zero_arr_*`, `copy_arr_*`, a `function`) is refused (0 of 96 mutants clean). In record 0064
  item 17's "What it does not do". *Alternative:* none without the C type in the file.

### Questions for the owner (after Part W, 2026-12-02)

Each says first whether the matter is fail closed or unsound. **Nothing found is a wrong program that verifies:
three audit readings (round LW, its re-audit LW2 and the third reading LW3) found none.** The lint questions concern the second line
of defence: a lint admission is Viper text the lint accepts although only a lowering bug could write it; every
admission below was accepted by the lint before Part W too. None blocks the planning of M4.5e2.

1. **439, a structure global's group in `program_start` restated consistently** (unsound in kind, in assumed text;
   equal to the lint before Part W; the lint session S9 by default). The lint ties a structure global's rows in
   `program_start` to the global's own length fact (decision 0063 item 9), but no rule compares that fact with the
   structure type's table: the auditor's `g1_one_type_global.c` (`struct P { int n; int a[3]; }`, a zero-filled
   `static struct P gp;`) with the fact and its four rows restated at 4 cells lints clean, entry intact. `program_start`'s
   `ensures` are ASSUMED, so if the lowering ever wrote such text an out-of-bounds `gp.a[3]` would verify. The same
   holds in a two-type unit, among them the group restated wholly at the other declared type's count with its entry
   intact (the re-audit's `x4_gp_at_Q2`): that is question 405's own shape on a structure global, so Part W's claim
   that 405's mutants are refused holds for every group but this one. Pinned as an admission test (`g1_gp_at_4`). *Recommended:* S9 builds the rule first among its items (the entry now names the
   type, so the fact can be read against that type's `alloc_struct_` method). *Alternative:* a short session of its
   own before M4.5e2.
2. **438, rows over a bound local that no rule ties to a count** (unsound in kind, a lint admission equal to the lint
   before Part W; S9 by default). A method body writes rows over a local bound to a member of a structure formal
   (`v := loc(member(p, 1), 0)`) in the pointer form (`offset_of(v) <= k && k < offset_of(v) + N`) or as marked `acc`
   rows, and no rule compares N with the structure type's count: restating `+ 2` as `+ 4` lints clean (pinned as an
   admission test). Audit round LW surveyed every such row in the regeneration and the VIR self-test output (4,590
   rows): `assert` and loop-`invariant` rows only, none an `inhale`, `assume` or `exhale`, so a wrong count costs a false
   alarm or an error category, never a verdict. *Recommended:* S9 (the method's own `len(member(p, k)) == N` facts and
   the local's binding give N). *Alternative:* a session of its own.
3. **440, a dropped entry that the lint does not refuse** (unsound in kind, equal to the lint before Part W; Part W's
   stated proof item "an entry dropped … refused" is NOT met for these units). In a unit with a local matrix of
   scalars (`int m2[2][2]`) beside a structure formal whose member array has the same length at the same member key,
   the count is pinned from `alloc_arr_row_int_2`, which the lint's perturbation does not move, so the group "reads no
   table" and its entry can be dropped with its rows restated at another structure's count (the re-audit's `y3`).
   Perturbing the row and matrix allocations too would make a scalar matrix's own group read a table and need an entry
   it cannot have, so the advisor sent it to you rather than try a second fix. Pinned as an admission test.
   *Recommended:* S9 (it needs the lint to tell a scalar matrix's group from a structure's without reading shapes).
   *Alternative:* the lowering writes a witness for scalar matrices too (a new comment form; a later session).
4. **441, the lint's other residue after Part W** (unsound in kind, each equal to the lint before Part W; S9 by
   default). (a) Question 380's reader keys an allocation's length facts by (member index, count) without the member
   path, so a nested structure's counts are read among the outer type's; (b) a rename between two structure types whose
   tables do not collide is seen only by facts with a count above 1; (c) a bound local reached through a copy of a copy,
   another local or a load keeps the union of the unit's counts; (d) a ghost value's row in a `__wf` method that loads
   no typed pointer is read under the run that clears its group (question 431 gives ghost formals no entry); (e) an
   entry on a ghost formal is accepted and ignored. Record 0064 item 17's "What it does not do" lists them.
   *Recommended:* add them to S9's row. *Alternative:* leave them listed only.
5. **442, verified programs the lint refuses** (fail closed: `check.sh` would be red on such a program, not wrong).
   Audit round LW's `x6_garr_contract.c` and `x7_range.c` (a global array of structures in a contract; a range over
   one) verify in both modes, and the lint refuses their Viper ("`forall` outside the shapes of decision 0059"), before
   Part W and after. Audit round LW3 found a third: `p6_garray_a_and_s.c` (`static struct A gaa[2]` with `struct A {
   int a[2]; int n; }` beside `static struct S gs` with `struct S { int n; int s[5]; }`) verifies in both modes and
   every lint refuses it ("the row after the length facts is not the value permission of the leaf (1,)"): the tables
   keyed by member index keep S's array at member 1, and the array-global reader takes A's cell at member 1 for it.
   No test holds these shapes. *Recommended:* S9, with the shapes the fourth session listed as refused.
   *Alternative:* M8.
6. **443, question 429's two choices for your review** (no soundness content). (a) The 88 test files whose `Pins:`
   comments name M4.5e2 were not re-pointed (`plan.md`'s rule: the session that touches a pin re-points it).
   (b) The quantifier-argument diagnostics at `src/vir/check.cpp` 3107 and `src/backend/encode.cpp` 15359 now say M8,
   read as `plan.md`'s "memory-reading arguments"; if question 260's design (`cerastes_old` in a loop invariant, M4.5e2)
   is meant to lift a `cerastes_old` argument too, they should say M4.5e2 again. *Recommended:* both as done.
7. **Questions 429 to 437** (above) were settled with the advisor while you were away; each says what was taken and
   its alternative. The ones that changed what was built: 433 (the lint's reading of a unit whose tables collide,
   changed twice after two audit readings), 436 (the bound local), 435 (a slow error twin withdrawn and replaced).
