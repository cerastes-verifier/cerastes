VERDICT: no unsound finding in the diff l1 -> l3. No `const` cell of an accepted program at `write` after its initialization, and no wrong program verified. One finding of B1's class (fails closed): B1's repair does not cover NESTED loops; a correct program that verifies at the base is still refused (R1). It needs a decision before Commit 1.

Audit L2 (Opus), S15 session 1, 2026-12-25, 12:35 to 12:48 New York. a5842056de against 9f58a80e9f, `src/` only (the lint's diff read in part). [R] = run or read by me; [I] = inferred. Probes `audit-l2/p/`, Viper `out/`, verdicts `out/results*.txt`, altered Viper `mut/` (made by `mk.py`). c23 unless said. Line numbers: the snapshot.

## Blocking by the session's stop rule (fails closed, not unsound)
R1. [R] Two nested loops that both carry `cerastes_reads(*c)`, where `c` may enter the inner loop on a frozen cell: base verified, l3 rc 1 ("an iteration of this loop ends without the permission to read `*c`", at the OUTER loop's back edge).
  - `p/nest1.c` (c = &x or &k in the inner loop): base rc 0, l3 rc 1, in c23 and c++20; with `int k` (`nest1n.c`) l3 rc 0. `p/nest4.c` (from a `reads` parameter onto k in the inner loop): base rc 0, l3 rc 1 (c23).
  - Cause: the inner loop's `aw` is taken at its entry (`out/nest1.c.c23.l3.run.vpr`:201), where `c` may be at k, so it is `write / 2`. After the inner loop `c` may, as far as the invariants say, be at neither x nor k, held at that `aw`; the outer back edge (:293) asks the outer `aw`, `write`.
  - Leaving out more rows is no repair: without :293-294 Silicon's own check of the outer invariant fails (`mut/nest1_norows.vpr`).
  - Way out for a user: `(c == &x || c == &k)` beside the `reads` atom in both invariants verifies (`p/nest3.c`).
  - Choose: name the limit in record 0078 item 2 and pin both programs with the way out, or another form of the inner amount. No `const_obj_*` loop test has nested `reads(*c)` loops. I did not compare the existing tests (edg-backend-d's proof over l3 does).

## Should fix
R2. [R] The snapshot's `tests/memory/const_obj_local_owning.c` (expect: verified) fails in both modes: L17 `lifetime`, L56 `leak`. The test is wrong, not the encoder: the base fails at the same lines, and so does the text without `const`. The worktree's later text of the file verifies with l3 in both modes. Commit that one.

## Notes
N1. [R] `const struct S m = m;` is refused (rc 2, both modes, l1 too) with a text that begins "internal: a statement between the declaration ...": an internal text for a user's error. Record item 2 names "used in its own initializer".
N2. [R read] `const_struct_reason` (encode.cpp:19408) refuses an array of function pointers in a `const` structure; its comment and record item 2 ("of such leaves") name it as accepted. Fails closed.
N3. [R] A call `fz_arr_int(a, N - 1)` verifies in Silicon (`mut/m5.vpr`), as counsel said; the lint refuses it ("exactly the cells of the allocation"). In lowering, the comparison for a local array reads the same field twice (`x.type.count`, lower.cpp:6262 and 6335), so it cannot fail there; for a structure's member it compares two readings. The lint and the must-fail twins over the LAST element are the real guards: keep them.
N4. Not mine: test-mutator-c's times for an array of 16 (about twice the base) are past counsel's limit of 1.5.

## The five points
1. The method. [R] Printed with its body, no trusted tag, `ensures` = the halves and the old values only (`out/arr.c.c23.l3.vpr`:50-70); the driver passes no option that leaves a method out. Wrong methods through the driver's own path (il-analyst-d's altered binary, which I reran and whose source differs from l3 only by the alteration): `claim` and `norequire` both rc 3, "internal check", never verified. The call's own row is `internal` too [R read; not forced to fail].
   `p/arr.c` (array of 4, a structure with an array member and a nested one, a `switch` body with two early `break`s): verified in c++20; its c23 Viper verified in Silicon (`mut/m0`). Altered: a store into the first, the last, and the nested structure's last element, and into a last element behind the break label: "insufficient permission", each; a quarter of the last element kept: found at both exits; an edge freeze removed (array; structure's member): the exact row fails. The exit before the freeze is at `write`.
2. The frozen owner. [R] Fail as they should, same lines in c23 and c++20: a leak on `continue`, freed by alias and by name, two owners of one block, another owner overwritten through its alias (`own_bad.c`). Also a leak on a late `break` in a `switch`, `*qq = p` over a held block (`own_sw.c`), a leak of a structure's block (`own_struct.c`), a read of a marked block before a store (`own_mark.c`; both the base's verdicts). `own_ok.c` (loop with `break` and `continue`, one branch) verifies.
   `owner_alias_rows`: the store's `write` row, and Silicon's own check of the field write, stand at both call sites (8615, 18170); only the frozen owner is left out. No row lost.
3. B1's repair. [R] The guard is a part of the invariant's own condition (`written_notauto_v`), and the invariant is unchanged, so Silicon still checks what the row checked. Verified: two pointers, a pointer reached through another, a parameter's copy, `continue`, a `return` in the loop, a guarded atom, a structure (`rd_more.c`, `rd_edge.c`, `rd_struct.c`), `mv1.c`. Fail as they should: a share lost in the loop, on a `break`, of a structure leaf; a pointer to an ended local; a wrong value; a partly lost parameter share (`rd_bad.c`, `rd_edge.c`, `rd_struct.c`). Array places are not in the guard (fails closed).
   `rd_ok.c` failed: its `nested` is R1, its L37 an overflow of my own; its `two` and `leaf` have no error.
4. C++ copies. [R] Refused: `volatile`, a derived class, a reference, `const_cast`, `static_cast<const S &>`, a store through `const_cast<S &>`, `?:`, `*p++`, `const` sources of static storage (4 forms). Accepted and right: typedef, member, element of a range, a mutable global, both directions; an uninitialized leaf is an error as at the base.
5. `frozen_type`. [R read] Positive: scalar leaves and arrays of scalars only; an array of structures is one leaf with an aggregate element, so it is refused; `owning` and `ref_to_uninit` refused.
No `inhale`, assumption, axiom or trusted row in the source diff [R]. The lint is clean on six of my Viper files [R].

## Not reached
Arrays of function pointers and of 16 or more elements; the self-test and `run_tests.py`; frozen owners through a `goto`; existing tests at l3.
