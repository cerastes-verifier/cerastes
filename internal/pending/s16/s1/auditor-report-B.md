# Audit B report (S16 session 1, lane B): record 0065 item 19d, the null test on the other root in the receiver disjointness

Snapshot `1947c2a8` against `ef31bb09` (`git diff ef31bb09 1947c2a8 -- src tests doc` in `S/audit-b1-wt`); binaries `S/frozen/b1`
and `S/frozen/base`. W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16, S = W/build/s16/s1, D = S/audit-b (my
probes, scripts, logs, Viper). [R] = read in code or in output I produced in this audit; [I] = inferred. Line numbers:
`S/audit-b1-wt/src/vir/lower.cpp` at the snapshot. Auditor: fresh instance, time box 60 minutes, one verifier run at a time
under `flock S/lane-b.slot`. The advisor was not called. `frozen/b1` is the snapshot's code: lane B's `lower.cpp`
is byte-identical to the snapshot's and older than the binary, `SHA256SUMS` checks [R].

## Verdict: passed with should-fix. Blocking: none.

**The question that decides.** No wrong program verified and no cell is held by two places: 33 wrong programs (leak, write
through the null root, stale value read after the loop, false check in the body and after the loop, use after free through an
alias, write under `reads`) were all reported on `b1`, in C and, for 7 of them, in C++; 11 correct programs beside them
verify, and one more got no result inside Silicon's 300 s on a loaded machine (finding 3). Of the 11, `p21ok` is shown to
be new (`base`: `permission` L19), four verify on `base` too (`p07ok`, `p08ok`, `p13nok`, `p23ok`), and six have no `base`
run (`p02`, `p09ok`, `p19`, `p20`, `p22ok`, `vac3ok`). The premise of 19d holds at both sites by the code [R] and in the text of every changed Viper file [R]. What 19d
changes on an outcome is one thing only: with O null the asking place is on. Where O is not null the conjunct is the old one.

## Findings

1. **should fix (document; fail closed, no soundness content).** Record 0065 item 19d, "The Viper it may change",
   `internal/decisions/0065-*.md:1207-1209`: "125 programs ... 57 self-test cases ... the other 116 text only" are the numbers
   of the list cut before the code, not of what the build changed. Reproduced [R]: `recvtest_pairs.py --list` over
   `S/base/vpr` and `S/il-analyst-b/vpr` gives 106 programs (204 files, 2,380 lines, 3,714 conjuncts), 0 failing, 0 outside
   the list, 19 unchanged; over the self-test trees 51 changed, 10 new, 6 unchanged (415 lines, 459 conjuncts). The 9 programs
   of the residual form are right: recounted from the NEW text with `D/forms_check.py` (X a plain name, Y a member of O) they
   are F1 and the 8 older ones [R]. So "116 text only" is 97. The record's "As built" clause should carry 106 / 51 / 97.
2. **should fix (test infrastructure).** `scripts/check.sh:164` still says `VIR_CASES_MIN=4838`; the self-test of this
   snapshot has 4,848 cases (`S/base/st` holds 4,838 `.vpr`, `S/il-analyst-b/st` 4,848 [R: file counts; I did not run the
   self-test tool]). With the floor left at 4,838 the ten `s16b_*` cases can drop out of the build without `check.sh`
   noticing. Report 2 names it as edg-backend's; it is not in the snapshot.
3. **should fix (one run to make; fail closed; not determined).** `D/p13rok_whole_cell_residual.c`, a CORRECT program of the
   shape 19d gives back, got no result on `b1`: "Silicon did not finish within 300 seconds (--timeout)", exit 3. The
   shape: `struct pair *o` that may be null, declared first; an `int` array `p = malloc(n * sizeof(int))`; `int *r =
   get()` (a callee's cell, so 19a's one-cell place of `r` is on and asks about `o`'s members); a user invariant `i == 0
   || *r == i - 1`; `check(*r == n - 1)` after the loop. Its wrong twin `p13r_whole_cell_residual_wrong.c` (`check(*r ==
   0)`) was reported at the check on `b1`. On `base`: the false alarm, with an answer inside the limit: `permission` at the write of `*r` (L29) and exit 3 for an unmapped `not.wellformed` of the invariant that reads `*r` (the outcome `loop_null_struct_param_local.c` had on the base). The machine was at load 20 to 27 (two other sessions
   and the lane's own set). I have no clean run time for this shape on either binary (my runner's seconds include the wait
   for the slot), so this is not shown to be 19d's cost and not shown not to be. It is outside the suite, so §4's rule does not name it. **What settles it:**
   `base` and `b1` back to back on a quiet machine with `--timeout=900`; if `b1` verifies, a test of this shape would pin
   19a's cell place as the asking place, which none of the lane's 16 new tests does [R]; whether an older 19a test does was not read (the suite's 19a tests may have no root that may be
   null before the pointer).
4. **note (dead conditions; no soundness content).** `lower.cpp:25966-25967`: of the helper's four conditions only
   `key_is_global(o.param)` is reachable. `o.heap ||` is redundant (a heap place's key is below `kHeapPlaceBase`, so
   `key_is_global` is already false: `vir.h:1723`); `!o.cell` cannot be asked (`add_place`'s `earlier` holds only
   `add_place`'s places, 26234; the heap site skips cells, 26569); `same_expr(pl.lroot, o.lroot)` cannot hold (`add_place`
   asks only `o.param != k`, and the roots of two keys are different expressions, `p_`, `eb_N`, `lb_N__L`, `GB_`; the
   heap site skips its own root, 26569, and no `add_place` root is a local's name or `hb_` ghost) [R for the three sites; I
   for "two keys never share a root expression"]. Each of the three is the old, stronger conjunct where it would fire, so
   none can make a wrong program verify; each is a surviving mutant for the mutation lane. **Briefing item 4, keep or drop
   the same-root clause:** it is neutral either way, because a place whose root R is the other's already holds `R != null`
   first in its own guard (or R is a global's address), and `R != null && (R != null ==> C)` is `R != null && C`. It is the
   record's "two places of one root" and `recvtest_pairs.py` refuses a test on the place's own root, so I would keep it;
   an internal error in its place would say the same thing and be testable by its absence. The bare conjunct for a
   global O is right in every case: a global's place has no guard of its own (26208), it is always on, and
   `loc(GB_g(), 0) != null` is the axiom `loc_nonnull`.
5. **note (a text pin that does not name the root).** `src/viper/selftest_cases78.inc:224` and `:245`: the pins of the
   Local and Loaded shapes are `" != null) ==> (v_x__"` with `" != loc(member(v_p__"` (or `eb_`) anywhere on the line, so a
   line that tested the wrong root (`(v_x__2 != null) ==> (v_x__2 != loc(member(v_p__1, ...`) would satisfy them. Such a
   build is still caught, by Silicon on the same case (the test on the place's own root is the old conjunct: the stripped
   case fails, finding 10) and by `recvtest_pairs.py`. The Param and Global pins name the root exactly (`:229`, `:236`);
   the names are stable in the emitted text (`v_p__1`, `eb_1` [R: `S/il-analyst-b/st/s16b_local_beside_null_{local,loaded}.vpr`]).
6. **note (twins the new tests do not have).** The 9 negatives are: a false check after the loop (5), a false check in the
   body (2), a write through the null local, an alias used after `free`. None is a leak beside the null root, a write
   through the null PARAMETER, or a write under `reads`. All three are reported by `b1` [R: `p05a`, `p05b` leak at the
   return; `p14` `null-dereference` at the write; `p21w` `permission`]. Invariant 2 is met without them.
7. **note (older, the same on the base; not 19d's).** `D/p17b_loaded_member_assigned_wrong.c` (a loaded root `h->q`, null
   or not at the entry, assigned in the loop, then written through) ends with exit status 3 on `b1` AND on `base`, the two
   outputs identical [R: `diff`]: four mapped errors (`lifetime` L28, `permission` L32, `check` L37, `leak` L38) and
   "Silicon reported assignment.failed at line 347 of the program, which the position map does not explain" (the store
   that follows the failed mapped permission row of the same statement). Fail closed, the false check is reported. It is
   the family of lane C's defect (an internal status beside mapped rows), outside its form; for `internal/notes/m8.md`.
8. **note (`recvtest_pairs.py` identifies the form, not where the conjunct comes from).** It refused every bad edit I
   made [R: 15 hand edits through `compare`]: the place's own root, a third variable, `== null`, a dropped conjunct, a
   conjunct replaced by `true`, a double test, a member named as the root, a temporary named as the root, a tested global.
   It accepts a tested conjunct wherever two references stand as an operand of `&&` or as a whole antecedent, so a tested
   local-CELL conjunct (`v_x__2 := alloc_int()`, site 26766, which the record leaves alone) or a tested reference
   comparison of a user invariant would pass it. Neither is in this build: the helper has two call sites (26225, 26575)
   and the classifier's 90 local-cell conjuncts are all bare. Two of the list's over-counts read [R]:
   `tests/memory/init_loop_unreached_second.c` (`p_q__0 != v_x__2`, `v_x__2 := alloc_int()` at line 86, compared with null
   only in an assert at 143) and `tests/memory/written_struct_two.c` in C++ (`v_s1__1 := alloc_struct_0_S()`, and
   `v_q__3 != v_t__4` inside the user's `q != t`; base and new file identical by `cmp`). Both are right to stay unchanged.
9. **note (time).** Back to back inside one hold of the slot, on a loaded machine: `heap_loop_null_root_two_nulls.c` C 15.1 s -> 20.3 s; `heap_loop_param_atoms.c` C 70.5 s -> 93.1 s; `negative/written_atom_member_gives_away.c` C 25.6 s -> 29.2 s (the same two rows); `heap_loop_null_root_alias.c` C++ 12.3 s -> 13.6 s; the new `loop_null_struct_param_two.c` C 17.7 s (`permission` L24) -> 23.5 s (verified). Inside §4's rule (new <= 1.5 x
   base + 10 s); the programs with several roots pay about a third. The lane's own set (`S/test-mutator-b/set/times.txt`,
   another agent's, 30 rows when I read it) had every verdict `ok` on both sides and every rule `ok`.
10. **note (reproduced control).** Silicon directly on the analyst's stripped files and on the built ones: `strip/s16b_param_beside_null_param.vpr` 1 error (the write's permission row, line 127), the built one verifies (4.5 s), its vacuity twin reports `assert false` (line 138); `strip/s16b_local_beside_null_loaded.vpr` 1 error (the permission row, line 192), the built one verifies (20.3 s). And the exact error lists of pinned false alarms of the changed set on `b1` against their `expect:` lines (`D/run_fa.sh`): 9 of 9 runs the same list, each with exit status 1 (the comparison reads only `file:line: error: category` lines, so the status matters) (`heap_loop_replace_false_alarm.c`, `heap_loop_swap_false_alarm.c`, `owning_field_loop_alias_no_invariant.c`, `struct_array_loop_owner_member_reassign_false_alarm.c`, `vlibc_alloc_loop_replace_false_alarm.c`; `D/log/fa1.summary`).
11. **note (stale text, for the close).** `internal/notes/m8.md:786-794` still lists 763 as an open false alarm with the
    removed test's path; `tests/memory/heap_loop_null_root_receiver_declared_after.c:4` names it too in the snapshot (the
    mutator's state says it has since rewritten that comment).

No `inhale`, `assume`, axiom or domain is added: V-B's rule fixes the number of lines and every changed line is its base
line with tests set in front of conjuncts [R]; `grep` finds no `inhale` or `assume` in the Viper of my probes; the lint
is clean on the 6 files I gave it (3 probes, 3 changed suite files) [R]. Nothing is silently accepted: the two forms my
probes used that the tool does not have (`int &`, a constant count in `malloc`/`calloc`) were rejected with their
diagnostics [R].

## The briefing's items

**1. The premise at each site, for each kind of root [R].** `places` has three creators and no other: `add_place`
(26235), the local cell (26374), the heap place (26634). `gv` is set at 26210 (`rootref != null`, unless the key is a
global) and 26553 (`gnull`, `hb != null`), and every other write is `and_` (26225, 26559, 26575, 26598, 26766, 28225,
28251, 28303). `lroot` is the same expression object as the one in the guard: `rootref` (26202, 26210) and `hb` (26544,
26553), `hb` being the entry ghost `hb_<var>__<loop>` when the loop assigns the variable (26484-26490). The helper tests
`o.lroot` and wraps exactly where the other place's guard has the test: `o.heap`, or an `add_place` place whose key is
not a global, the same predicate (`key_is_global`) that decides at 26208 whether the guard gets it.
In the emitted text (`D/premise_check.py`, read only): for every distinct (O, X, Y) of a tested receiver conjunct, the
method has a value-place line `invariant G ==> (acc(Y.v_.., kv_..) && acc(Y.d_.., kd_..))`, O is the root of Y, and the
FIRST conjunct of G is `O != null`: 534 of 534 in the 204 changed suite files, 80 of 80 in the 61 self-test files (51
changed, 10 new), 143 of 143 in my probes' Viper; 0 without. The tested roots seen: `p_` (parameters), `v_` (pointer
locals), `hb_v_` (entry ghosts), `eb_` and `lb_` (loaded roots, a global pointer's included: `p10`), `p_h__0_m0` (a
by-value structure's leaf: `p12`). The count agrees with the tool's: tested receiver conjuncts, new minus base, 3,714.
Why a false premise could not verify a wrong program anyway [R: 28957-28962, 28980-28986]: a place's amounts `kv`, `kd`
are `perm(..)` at the entry whatever its guard, and the invariant asks `gv ==> acc(recv, kv)`, which Silicon proves at the
entry and at the back edge; two places on over one cell ask for twice what is held. Every reader of `gv` is an antecedent of
a proved row (27381, 27561, 28985, 29017, 29772, 29818-29830, 31437, 31586); none is an assumption.
O null at the entry and assigned in the loop: a parameter the function assigns has no place (26017), its copy is a heap
place with the ghost; a pointer local is the ghost (`p01`, `p02`, `vac3`: `hb_v_p__1__0 := v_p__1` before the loop, the
guards name the ghost); a loaded root is the entry snapshot (`p11`, `p11b`, `p17b`). Results in the table.

**2. One cell under two places, both roots non-null [R].** `p07`, `p07b`, `p08` and the suite's `alias_freed`: reported as
before; `p07ok`, `p08ok` (the same without the false check): both verify on `b1` and on `base`. A nested member: `p09` (the guard has one tested
conjunct per leaf, `loc(member(loc(member(p_o__0, 1), 0), 1), 0)` included). A structure whose member is the other
place's object: `p01`/`p02` (`x = &q->b`, `p = q` in the loop), `p07`, `p13n` (`r = &s->b` beside a null array pointer).

**3. What 19d newly verifies, and its wrong neighbours.** Table below. `p06b` shows the change in one line: `base`
reports `permission` at the write of `*x` (L28) beside the three errors of the loop that allocates into `p`; `b1` reports
those three and not that one [R: `diff` of the two logs].

**4.** Finding 4.

**5.** Findings 1 and 8; the tool's own 14 tests pass [R].

**6. "Text only", by reading [R for the axioms and the forms; I for Z3 finding the proof as before].** The axioms in the
emitted prelude: `loc_inv` (`block_of(loc(b, i)) == b`), `loc_nonnull` (`loc(b, i) != null`), `member_inv`
(`parent_of(member(r, k)) == r && index_of(..) == k`). With O null: member-member, `loc(member(R, k), 0) !=
loc(member(null, j), 0)`, follows from `R != null` (two `loc` are equal only for equal blocks, two `member` only for equal
parents); member-plain and global-plain, `loc(..) != null`, is `loc_nonnull`; plain-plain, `X != null`, is the place's own
first conjunct. `D/forms_check.py` over the 204 files: 326 value-place lines carry a 19d conjunct, X is that place's own
receiver in all of them and the place's own guard begins with its root's null test (or X is a global's address) in all
of them, 0 odd; forms member-member 228, plain-plain 214, member-plain 36, global-plain 4, plain-member (the residual
form) 28, in 9 programs. A sixth form is in the new tests only: a global's cell beside a member of a null O
(`loc(GB_g(), 0) != loc(member(p_o, 0), 0)`), which is NOT text only (nothing tells a global's block from
`member(null, k)`): it is the false alarm `g1`, now gone, pinned by `loop_null_struct_param_global.c` and its twin.

**7. C++ and vacuity.** C++20: `p01`, `p03`, `p05b`, `p07`, `p09`, `p17`, `vac1`, each the same error at the same line as in C. Vacuity (a false check in the body on the path where O is null) on three shapes
the suite's twins do not have: a loaded root (`vac1`), a global beside a null parameter (`vac2`), an entry ghost (`vac3`,
with `vac3ok`, the true check, verifying): each reported at its line.

## Reproduced, and not

Reproduced [R]: the diff (+18, -2 in `lower.cpp`); `format.sh --check` (142 files conform); `run_tests.py
--check-headers` on the audit worktree (11019 of 11019 headers ok, 0 orphan goldens, 1 skipped; the tree clean after it);
`recvtest_pairs.py` on both trees and its 14 tests; the 9 residual programs; two over-counts; F1's body (the old file
less the `// <- here` marker and its header); the fail-before control on the stripped files; lint on 6 files.
Read, not run by me: the new tests on `b1` (the mutator's `S/test-mutator-b/after/summary.txt`: 16 of 16 files passed);
the 8 older residual programs (`S/il-analyst-b/res.log`: 38 passed); the lane's Silicon set (finding 9).

## Probes (all on `S/frozen/b1`; `base` where it tells something)

"an error" = the program is wrong in more than one way or the tool does not have the shape: any report is right, "verified" would be the finding.

| Probe (D/) | Program | Must be | b1, C | b1, C++ | base, C |
|---|---|---|---|---|---|
| `p01_local_assigned_to_struct_wrong` | local `p` null at entry, `p = q` in the loop (the structure of `x`'s cell), `p->b = 7; *x = i`; after it `check(q->b == 7)` | an error | check L27 | check L27 | check L27 |
| `p02_local_assigned_to_struct_ok` | the same without the check | verified | verified |  |  |
| `p03_param_stale_x_wrong` | parameters `o` (may be null), `x`; `*x = 5` before, `*x = 7` in the loop; `o == NULL` then `check(*x == 5)` | check | check L26 | check L26 |  |
| `p04_param_stale_member_wrong` | the same on `o->a` (5 before, 7 in the loop, `check(o->a == 5)` where `o != NULL`) | check | check L28 |  |  |
| `p05a_heap_leak_x` | F1 without `free(x)` | leak | leak L34 |  |  |
| `p05b_heap_leak_p` | F1 without `free(p)` | leak | leak L34 | leak L34 |  |
| `p05c_heap_stale_x_wrong` | F1 with `p == NULL` then `check(*x == 0)` after the loop | check | check L34 |  |  |
| `p06_null_then_new_block_wrong` | local `p` null at entry, `p = calloc` in the loop; `check(*x == 0)` after it | an error | lifetime L22, leak L27, check L28, invalid-free L30, permission L30 |  |  |
| `p06b_null_then_new_block_leak` | the same, `p->a = i`, no `free(p)` | an error | lifetime L22, permission L26, leak L30 |  | lifetime L22, permission L26, permission L28, leak L30 |
| `p07_member_is_object_wrong` | `p` may be null; `x = &p->b` where it is not; loop writes `p->a`, `*x`; `check(p->b == 0)` | check | check L34 | check L34 |  |
| `p07ok_member_is_object` | the same without the check | verified | verified |  | verified |
| `p07b_member_is_object_uaf` | the same, `free(p)` then `*x = 0` | an error | lifetime L34 |  |  |
| `p08_two_paths_one_cell_wrong` | `q = p; x = &p->b; y = &q->b`, all written in the loop; `check(p->b == 2)` | check | check L29 |  |  |
| `p08ok_two_paths_one_cell` | the same without the check | verified | verified |  | verified |
| `p09_nested_member_wrong` | `struct outer *o` (may be null) with a nested structure, `x`; invariant `i == 0 || *x == i - 1`; `check(*x == n)` | check | check L33 | check L33 |  |
| `p09ok_nested_member` | the same, `check(*x == n - 1)` | verified | verified |  |  |
| `p10_global_pointer_root_wrong` | global `struct pair *gp` (may be null), local `x`; `check(*x == -1)` after the loop writes it | check | check L31 |  |  |
| `p11_loaded_assigned_wrong` | `*pp` (may be null) assigned `s` in the loop, `(*pp)->a = 7`; `check(s->a == 5)` | check | check L23 |  |  |
| `p11b_loaded_null_assigned_struct_wrong` | `*pp` null or not, assigned `t` in the loop (`x = &t->b`); `check(t->b == 7)` | an error | lifetime L23, permission L27, check L32, leak L33 |  |  |
| `p12_byvalue_leaf_wrong` | by-value `struct holder h`, `h.q` may be null, `x`; `check(*x == 5)` after the loop writes 7 | check | check L30 |  |  |
| `p13n_whole_null_array_wrong` | `int *a` (array, may be null) first, `r = &s->b`; `check(s->a == 1 && *r == 1)` after `*r = 9` | check | check L34 |  |  |
| `p13nok_whole_null_array` | the same, `*r == 9` | verified | verified |  | verified |
| `p13r_whole_cell_residual_wrong` | 19a's cell place asks: `o` (may be null), an `int` array `p`, `r = get()`; `check(*r == 0)` | check | check L36 |  |  |
| `p13rok_whole_cell_residual` | the same, `check(*r == n - 1)` | verified | NO RESULT in 300 s (exit 3, Silicon's time limit) |  | permission L29, and exit 3 (an unmapped Silicon error) |
| `p14_param_null_write` | parameter shape, `o->a = i` with no null test | null-dereference | null-dereference L18 |  |  |
| `p15_member_of_null_address` | `p = NULL; x = &p->b`; loop writes `*x` | an error | null-dereference L13 |  |  |
| `p15b_member_of_maybe_null_address` | `x = &o->b`, `o` may be null | an error | null-dereference L14 |  |  |
| `p17_loaded_member_stale_wrong` | `h->q` (may be null), local `x`; `h->q == NULL` then `check(*x == -1)` | check | check L35 | check L35 |  |
| `p17b_loaded_member_assigned_wrong` | `h->q` null or not, assigned `t` in the loop (`x = &t->b`); `check(t->b == 7)` | an error | lifetime L28, permission L32, check L37, leak L38, and exit 3 (an unmapped Silicon error) |  | lifetime L28, permission L32, check L37, leak L38, and exit 3 (an unmapped Silicon error) |
| `p18_three_roots_wrong` | `o`, `r` (each may be null); `o == NULL && r != NULL` then `check(r->a == 5)` after the loop writes 7 | check | check L30 |  |  |
| `p19_written_atoms_ok` | F1 with the written invariant `(p == NULL || owns(*p)) && owns(*x)` | verified | verified |  |  |
| `p19w_written_atoms_wrong` | the same, `check(*x == 0)` | check | check L34 |  |  |
| `p20_param_written_atoms_ok` | the parameter shape with the same written invariant | verified | verified |  |  |
| `p20w_param_written_atoms_wrong` | the same, `check(*x == 5)` | check | check L26 |  |  |
| `p21ok_reads_beside_null_root` | `reads(*o)` (may be null), `reads(*x)`; callers `f(o, &o->a, 3)` and `f(NULL, x, 3)` | verified | verified |  | permission L19 |
| `p21w_reads_write_wrong` | the same, `*x = 1` in the loop | permission | permission L27 |  |  |
| `p22w_owner_beside_cell_wrong` | an `owning` local `p` (may be null, not assigned in the loop: a heap place) beside `x`; `check(*x == 0)` | check | check L33 |  |  |
| `p22ok_owner_beside_cell` | the same without the check | verified | verified |  |  |
| `p23w_owner_assigned_wrong` | an `owning` local `p`, null at entry, given a block in the loop, beside `x`; `check(*x == 0)` | an error | check L31 |  |  |
| `p23ok_owner_assigned` | the same without the check | verified | verified |  | verified |
| `p23l_owner_assigned_leak` | the same without `free(x)` | leak | leak L32 |  |  |
| `vac1_loaded_body` | loaded root null: `check(*b == i + 1)` in the body after `*b = i` | check | check L28 | check L28 |  |
| `vac2_global_body` | global beside a null parameter: `check(g == i + 1)` in the body after `g = i` | check | check L26 |  |  |
| `vac3_ghost_root_body` | entry ghost null, `p = q` in the loop: `check(*x == i + 1)` in the body | check | check L29 |  |  |
| `vac3ok_ghost_root` | the same, `check(*x == i)` | verified | verified |  |  |
| `pc1_reference_wrong` | C++ only: `int &x` beside a null `o` | rejected or an error |  | rejected (unsupported_type) |  |
| `p13_whole_cell_place_wrong` | (a `calloc` of a constant count) | rejected or an error | rejected (unsupported_expression) | rejected (unsupported_expression) |  |
| `p13m_whole_cell_place_wrong` | (a `malloc` of a constant count) | rejected or an error | rejected (unsupported_expression) |  |  |
| `p13ok_whole_cell_place` | (a `malloc` of a constant count) | rejected or verified | rejected (unsupported_expression) |  |  |


## Not checked, or not determined

- **Silicon over all 106 changed programs in both modes and the 51 changed self-test cases, and §4's rule over all of them:**
  not run by me. I ran the exact error lists of 5 pinned false alarms of the changed set on `b1` and timed 5 pairs; the
  lane's own set was running when I wrote this.
- The two long-tier pinned false alarms of the changed set (`tests/long/memory/negative/owning_global_leaf_replace_member_
  false_alarm.c`, `..._struct_false_alarm.c`, `timeout: 1080`): not run.
- The self-test tool (4,848 cases, 0 problems; 1,418 rejection cases): not run (it writes a directory); I counted the
  files of the analyst's run and ran Silicon on 5 of them.
- The lint over all 204 + 61 files: 6 files only. The mutation lane over the helper, `check.sh`, `build_docs.sh`,
  `rejections.py --base`: not run. The native runs of the new positives: read in the mutator's log, not run.
- `internal/encoding.md`'s clause for 19d: not in the diff I was given (`src tests doc`).
- **Not determined: whether two keys can ever share one root expression** (finding 4's third condition). By reading they
  cannot; a counter in the helper over one regeneration, or an internal error in place of the clause, would settle it.
- C++ only forms: a reference parameter is rejected (`unsupported_type`); a member function's `this` beside a pointer
  parameter was not probed (its key is a parameter's, the same `add_place` line).
- A by-value structure's leaf as O of the residual form (the leaf's place asks about `x` in `p12`, the text-only form; the
  reverse needs a pointer local after it): the same `add_place` guard line, not run.
- Timings were taken while two other sessions and the lane's own set used the machine: read them as "inside the rule",
  not as measurements.

## What I wrote

Only under `S/audit-b/` (probes `*.c`, `run.sh`, `run_fa.sh`, `run_sil.sh`, `time_pair.sh`, `time_inner.sh`,
`premise_check.py`, `forms_check.py`, `table.py`, `assemble.py`, the report's parts, `log/`, `vpr/`, `sil/`), `S/auditor-b-state.md` and this report. No
file of the repository, of a lane worktree or of another agent was written; `git status` of the audit worktree is clean.
Every verifier and Silicon run went through `flock S/lane-b.slot`, one at a time. One run ended at Silicon's own 300 s limit
(`p13rok` on `b1`; the driver ended it, and `ps` showed no Silicon or Z3 without a live parent afterwards). I stopped two of
my own waiting shells so that seven queued `base` runs never started (no verifier run was killed): the `base` column of
`p02`, `p06`, `p09ok`, `p11b`, `vac3ok` is therefore empty. No process of mine is left.

