# Audit WL (S15 session 7): the lint of a loop's written atom over a `const` leaf (Commit 11L)
Verdict: **FAIL** (two blocking items, each a one-line change in the new code). Lint only, no Silicon run, nothing edited in W or lint-wt. counsel: no call.
S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s7. Lines are of S/lint-wt/scripts/lint_viper.py. Scripts and outputs: S/audit-wl/ (mut.py, m1..m7.py, clean.py).

## Blocking
B1. **13053-13055: the rewrite strips the amount from every `acc` of the loop, not only from the `const` member's.** `if amount in good:` never looks at the receiver; `good[amount]` holds the member and is not used.
   So a MUTABLE array member (or a place's array) held at `aw_av0__0` is rewritten to the `write` form, and the older rule "a written part is held at full permission" no longer refuses it.
   - Wrong program: S/audit-wl/src/half_m.c, `owns(*c)` over `const struct two { const int tag[2]; int m[2]; }`: `m` is held at half. The right text asks `write` of `m` (line 151).
     With the six rows of `m` at `aw_av0__0`/`aw_ad0__0` (S/audit-wl/half_m_mutant.vpr) the lint says "1 files clean". No row then asks `write` of `m`, so by reading, Silicon has nothing to refuse (not run).
   - g216 (`struct two` parameter): the same six rows: clean; the invariants alone: clean; the marked rows alone: clean. Controls at `write / 2` and at `amt_0`: refused (10 problems).
   - The frozen local's place rows at `aw_av0__0` (cm_aw_null_array): clean; control at another `Perm` local: refused.
   - Change: `if amount in good and _recv.startswith(good[amount]):`.
B2. **12848-12861 `_perm_rows` matches the amount by prefix**: `rest.startswith("write/2")` takes `(write / 20)`, `(write / 200)`, `((write / 2) * none)`, `((write / 2) - (write / 4))` as the const share.
   - All share rows of the loop (entry, places, back edge) at `write / 20`: clean in 5 of 5 texts (param, heap, null, local, two). No Silicon row then asks the half. A `reads` twin would still be refused (its share is symbolic), so no twin shows it.
   - The older rule has the guard for this (`CONST_GE_RE`, `(?![0-9])`). Change: compare the whole amount. The array rows compare the whole text and refuse `write / 20`.

No wrong program verifies because of these: both are texts the tool does not write today. The question "does the base verify it too" does not arise.

## Should fix
S1. **12964-12973: whether an atom owes share rows is read from the share rows themselves.** If none stands, the leaf is judged as a `reads` atom's. The report 3 says this needs three places dropped; it needs one.
   `place_half` (12913) reads only `X == Y ==>`, not the guarded `(p != null) && X == Y ==>` of parameters and heap blocks. So with the entry and back-edge rows gone (one block, lower.cpp 34787-34791) and the place rows intact,
   16 of 27 texts are clean (param, heap, null, block, decl_param, two_same, param_reads, ..); 11 are refused. With the place rows at `> none` too, 5 of 5 texts are clean (param, heap, null, local, two).
   Not blocking: where the pointer names a place, the place rows still ask the half (Silicon, by reading), and `negative/const_mem_loop_owns_param_reads.c` is a must-fail twin.
   Change: a leaf that the word names is owed the rows where the same object has another cell at `write` (tried: 12 of the 16 refused); and let `place_half` read the guarded form, for structures whose leaves are all `const` (the 4 left; not tried).
S2. **The guard and the sign of a share row are not read.**
   - Cells and arrays, entry and back edge: `false ==> row`, `row || true`, `!row` are clean (12 mutants); `v_c == null ==> row` for cells too (2).
   - Arrays: the share row taken out of the part's block into a block of its own under `if (false) {`, `if (v_c == null) {` or the negated guard is clean (6 mutants). This is question 1's hidden row:
     the `if` takes the blanked line, an empty block is left, and no older rule reads it. The marked rows beside it do have their guard pinned.
   Change: arrays: the line is `assert` + the share and nothing else, and the part's two marked rows are the next two lines, so the older rule's guard is the share's too;
   cells: `assert [G ==>] (perm(X) >= ..)` alone, with one G for the entry's share row, the back edge's and its `>= aw` row.

The changes for B1, B2, S2 (without the block of its own) and the first half of S1 are sketched in S/audit-wl/proposal.diff (run in memory only; `_g` reads an inner loop's rows as the outer's too, so write it properly).
With them the mutants of B1 and B2 and the first 14 of S2 are refused, and the same 20 files as before are flagged: B1, B2, S2 over all 311 texts, with S1's rule over 177 of them. The suites were not run on it.

## Notes
N1. Liveness (question 4): **no rule reads `aw_l`**, old or new. Over `const_mem_loop_owns_array_only` the guard over the array places' blocks dropped, one block dropped, or `t__4` named for `t__5`: all clean.
   Over plain structures the older lint is as silent (S/w4-wt's lint on two texts without `const`). By reading it fails closed: a guard too weak holds the cell twice (internal check), too strong leaves the unguarded `perm(..lv) >= aw_l` row.
N2. The older lint never read the scalar rows of a plain written atom either: `== write` dropped or under `false ==>` is clean before and after the patch. The mutable leaf at `perm` with an entry row `> none` is clean too (a `reads` text).
N3. Root words. Refused: missing, twice, another local's, a type without its word on the head, a type word that nothing on the head needs. Taken: a word for a local that no atom needs (harmless);
   **a wrong structure whose own type word replaces the right one** (`v_c__2:struct_0_item` for `struct outer`, whose first member it is). With that word the mutable `in.count` at the held amount with share rows is clean too;
   that needs two faults (the word and the rows), and report 3 says a wrong word is believed. A cheap check exists: `v_c__2 := v_a__1` stands in the body and `v_a__1`'s allocation gives its type.
   `const_root_types` also lets the leaf table's root word win silently over a differing `const` root word (`setdefault`).
N4. Chains of a loaded pointer: one arm of another structure, or a last arm that is a plain variable: refused.
N5. Clean mutants that are harmless by reading: `>= aw` rows weakened, snapshot at `write`, positivity guard, invariant guard naming another block (Silicon proves the invariants); place rows weakened (they only lose knowledge).
   The mutable scalar's invariant at `aw_av0__0` is clean (not read by any rule); its entry row still asks `write`, so the back edge fails.
N6. Array rows that are refused: the whole block's guard `false` or inverted, count 3 -> 1, the marked rows dropped, at another amount, or of another member; the share at `write / 20`, of the value only, or gone.

## Right texts (question 5)
372 sources; 311 lowered with frozen/w4 (61 end with exit 2 before a Viper text; none of them from W/tests or S/test-mutator). 305 have a written atom taken at `perm`. **291 clean, 20 flagged; all of W/tests/memory/const_mem_loop_owns_* and negative/ clean.**
- 9 of S/test-mutator/m (`g_I_tag`, `g_S_tag`, `w_I_F1..3_tag`, `w_S_F1,2,3,5_tag`): the place rows of a lent `const` array member, `acc(.., write / 2)` over `offset_of(t) <= k`. **Older**: without the loop clause, base's and old's texts of two of them get the same alarm from S/w4-wt's lint.
- 8 of p7b (`g811,g815,g816,w811,w811b,w812,w814,w818` `_w`): `ensures owns_block(r) && r->tag[0] == ..`. **Older**: same alarm on base's and old's text, also without `const` (one of them tried).
- 2 of p7b (`g822`, `w822`): `owns(*b->it)` where no head carries the word of `struct item`. **Older** for the contract rows; the patch adds two messages for the loop's atom. A test with such a loop cannot pass the lint until the lowering puts the type word on the head.
- 1 of audit-w-old (`p2/w510`, `owns(*p) && owns(p->tag)`, a wrong program): "holds the member at another amount": the second atom rightly asks `write`. New with the patch; it matters only if such a test is added.

## Reproduced
- More than 160 hand mutants over more than 30 texts (outputs: rerun m1..m7.py, 1 to 2 minutes each). The claims of report 3, item 3 on single rows (entry, back, source, amount, mutable at `== write`): reproduced on the texts tried.
- Not reproduced: its mutant totals over 60 programs, the 692 files, the two whole suites (by the brief). Not determined: the exit category of any mutant under Silicon (half_m_mutant.vpr settles B1).
