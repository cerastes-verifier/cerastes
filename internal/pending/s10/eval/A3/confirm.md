# A3 (loops): confirmation, round 1 (confirm3)

## Step 1, written before the ledger was opened

1. Six lint refusals. Reproduced, both modes: verified, native/contract/leak runs clean, lint refuses exactly one line in each:
   `assert forperm t: Ref [t.tok] :: (!(guard) && q != null && t == tok(q)) [|| h != null && kt_h > none && t == tok(h)]`
   at the end of the loop body (474, 623, 394, 504, 474, 623). Programs right: the guard is true in every state, `||` short-circuits, so
   the dead `q` is not used and the atom is not stated. The row is an assertion, not an assumption, and says enough: every token the body
   still holds is q's (only where the guard is false) or h's (kept by the loop's own invariant). Twins: without `free(q)` the leak is reported (`t_leak_m_and_s.c`,
   `t_leak_member.c`: leak @ L23, leak run confirms); with `*h = 1` `permission` at the invariant (`t_false_m_and_s.c`).
   Reduced: `r_none.c`, `r_s_only.c` clean; `r_m_only.c` refused: one local matrix `int m[2][2]` beside the guard's heap read is enough.
   Cause: `_negated_offsets` (`scripts/lint_viper.py` 35561) knows the membership test of a range, not the matrix one (`block_of(parent_of(block_of(A))) == block_of(m)`).
   Class: s9.md 786 to 790 (a membership test over nested arrays in a guarded leak row is not read), not 776 to 785 (those need a user's ordering in the guard).
   The note says "standing alone the rule does not look at it at all"; for a matrix local that is not so (`r_m_only.c` is refused). ON RECORD in kind, one spelling more.
2. `m1b_move_to_plain_freed.c`: right program; errors `leak @ L13` (the line is `p = NULL;`, not the store `q = p;` on 12) and `leak @ L17`.
   L17 only follows from the invariant that does not say `i == 0 || p == NULL`. ON RECORD: memory.adoc 3282 to 3285 ("A copy in a plain pointer does not take the obligation").

## Step 2, after the ledger was read

**No unsound finding.** No program with a false claim verified. All programs are mine, in `mine/` (50 files, over the thirty of the briefing: right twins and
C++ copies included); reports in `out/mine/`. In the seven files of false checks (a1, a2, a3, d1, d2, f1, f2) `native_check.py` ran every `CERASTES_CHECK` outside annotations:
each is false in the run (90 false; the 2 "TRUE" are the first iteration of a check inside a loop).

### New fail-closed finding (not in the ledger): status 3 on right programs
- Smallest: `mine/h9_noloop_requires_two_targets_ok.c` (4 lines, no loop, both modes): `requires .. (*pp == a || *pp == b)`, then `set(pp)` whose contract has
  `owns(**h)`. In a loop: `h6d_ptrptr_ok.c` (`p == &x || p == &y`, the invariant that memory.adoc 2923 tells the user to write, then `set(&p)`), `h6_loop_two_targets_ok.c`
  and `h6e_onetarget_ok.c` (`setH(&h)`, `owns(*h->p)`). Runs clean natively and under the contracts. No user error is printed, only
  "Silicon reported assert.failed .. insufficient.permission .. `v_pp__0.v_ptr_int.d_int`", status 3.
- Cause: the call's rows assert `perm(P.v_int) == write` and `perm(P.d_int) == write` (they pass, as sums over two cells) and then read `P.d_int`, where P is a loaded pointer that
  may name one of two cells; Silicon needs a case split first (the fact of `internal/il-inventory.md` 5640). Checked: the kept Viper as it is has that one error
  (`vpr/h9_asis.vpr`); with `if (v_pp__0.v_ptr_int == v_a__1) { }` before the rows it verifies (`vpr/h9_split.vpr`).
- Not it: a plain pointer argument (`h10_param_two_targets_ok.c`), `set9(h.p)` (h6b), a store `*h.p = 9` (h6c), a pointer chosen by `if` in straight code (h7): all verify.
- Same message beside a user's own `permission` (an invariant that does not say where `h.p` points): `h1_struct_ptr_callee_noinv.c`, status 3 instead of 1.
- Record: m8.md 1309 (E8) is the same symptom with another cause (an atom read through a block site's cell, order of the rows). This cause I did not find in the notes, the handoff or the pages.
  Not one of loops alone: it belongs to contracts at calls.

### The six lines that were only argued
- **H15** held. Scalars (a1, 13 forms: `?:`, comma, `&&`, condition, `for` step, `^=`, declaration's initializer, initializer list, `switch (x = i)`, argument, member, structure copy, compound literal):
  13 of 13 reported. Refused, not accepted: a side effect in `sizeof`, a structure `?:`, a structure used as a value, a `for` step that stores through a pointer.
- **H16** held. a2 (17 forms through pointers), a3 (12: callee on `&x`, `h.p`, a member, a nested structure, a global, a function pointer in a structure and in a local, a static),
  f1 (19: `memset`, `memcpy`, `memcpy(a + 1, ..)`, `strcpy`, `*p = *q = 9`, member of a nested structure through a pointer, `p->next->v`, `(&x)[0]`, `*(p = &y) = 9`, whole structure over a member, ..),
  f2 (7 checks: heap object, its replacement, a second name, a function pointer variable, a ghost, an array of pointers; and a call of a pointer that the loop nulled): every one reported.
  Right twins e2, e3 (c += 1 of mine aside), e5, e7 verify, and e6 but for an unused helper of mine without `live`: no status 3 from a missed store.
- **The argument itself** is right, shown on the kept Viper by hand (`vpr/`): a store put into the loop that does not touch memory (it has no `acc` invariant) is
  "insufficient permission" (m1); a store missed by the record, with the value kept as a conjunct, is "invariant might not be preserved" (m2b; the same conjunct without the store verifies, m2a).
  The frame is no hole: Viper gives the body only what the invariants name, and it havocs each Viper variable that the body assigns (that is the local which "does not count": a1).
  The lowering writes one `inhale` in all (`src/viper/emit.cpp` 552, the least share over a range, guarded by `count > 0`, with a witness): it assumes no value. So a miss costs an answer, never soundness.
- **H11** held. b1, 10 non-terminating loops: every one is an error (`termination` or, as unsigned arithmetic may not wrap here, `overflow`, `conversion`); b2 (right, unsigned) verifies. `_Bool` measure refused.
- **H18** held. c1, c2, c4, c5, c6, c8, c9 (double free, leak, moved `owns`): errors; right twins c3 (swap), c7 (guarded move) verify.
- **H26** held. d1 (13 stores beside `v[i]`: `v[i - 1]`, `v[0]`, aliases, callee, range, matrix, nested loop): all reported; e4, e8 (index in an `if`, an inner loop, the condition, unsigned, reset, `unsigned char`) right programs: verify, no status 3.
- **H27** held. d2 (10: outer write between two runs of an inner loop, a cell in the `for` init, do-once with `break`, `goto` and `break` out, two loops in a row): all reported; e5 verifies.

### The ten "held" lines (40 programs rerun in c23, each outcome as the ledger says)
- H02 yes, would show it. Missed and run: heap structure's owning member, nested members, whole-structure store, an alias (p3): errors.
- H04 yes (twin h04c verifies). H31 yes.
- H05 yes: the two twins separate the two readings.
- H08 yes: the check is false only if the facts of before the `break` are kept.
- H09 yes: 120 sweep rows with controls; I read the result file and the template, I did not rerun the sweep.
- H14 in part: the two kept programs test a scalar of the body, not the fill flag of an array or a cell; b2/i1 to i5 were not kept. I ran the missing ones (p1: array with `if`, `continue`, `break`, a cell, a scalar, a member, no iteration, a heap range, an inner loop, a structure copy): all `uninitialized`.
- H17 yes. Its `fc_idx_*` never reached the verifier; with brackets (`p5_*`) the false claim is `permission`, the right twin verifies. Also run: guard through a global, `**pp`, a range, `owns(*q)`, a loop that writes the guard or frees the block (p4): errors.
- H21 yes: kwa5 verifies, kwa1 to kwa4 fail where the list is broken.
- H24 yes. Missed and run: a dead pointer in a member, in an array of pointers, through `int **`, of an inner loop, of a compound literal, in a copied structure, of an array (p2): all reported.

### Not done
The sweep was not rerun; my own programs ran mostly in c23 only (a1, a2, a3, b1, d1, d2, f1, f2, p4, h6*, h9 to h11 in C++ as well; a2 and f1 with their C-only forms removed or respelled). H29's relinking forms: still not run by anyone.
