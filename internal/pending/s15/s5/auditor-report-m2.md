# Audit M2 (S15 session 5): the loop fix of Part M, m1 `15071770aa` to m2 `6276e3ea0840`

Soundness-auditor (Opus), 2026-12-28, 19:17Z to 19:33Z. [R] = read in code or output I produced; [I] = inferred.
Binary: `frozen/m2/cerastes` (sha256 649c5932.., as in its SHA256SUMS). Source: `m2-wt/src/vir/lower.cpp` = the file in `6276e3ea0840`.
Probes `audit-m2/p/`, outputs `audit-m2/out/`, runner `audit-m2/run1.sh`. A line marked `/*X*/` must carry an error.

## Verdict
**PASS for soundness: no wrong program verifies, by reading or by run. Nothing blocking.** No `URGENT.md`.
Two gaps in the fix, both fail closed: correct programs still refused (issues 1 and 2). One new exit 3 of Part M outside the loop fix (issue 3).

## Issues
1. **Should fix. `says_kept` accepts a clause that restates only the truth value, so the row stays and a correct program ends in exit 3.**
   `lower.cpp` 13771-13777 peels `ToBool` from both sides: `(bool)p->id == (bool)cerastes_old(p->id)` counts as `L == cerastes_old(L)`.
   `p/r2_bool.c` (c23) and `p/r2_bool_cpp.cpp` (c++20): "cerastes bug: Loop invariant none < kv .. might not be preserved". [R]
   Repair: take `ToBool` out of that peel. `BoolToInt` is injective. `Convert` is safe as the encoder stands: a narrowing cast is checked to be exact (`p/r1_narrow.c`: `conversion`). [R]
2. **Should fix. A heap place through a pointer to a structure that is itself a `const` member keeps its value row.** Three conditions ask whether the leaf is
   `const` by the pointer's OWN type: `may_be_const` 32929 (`pl.is_const || !pl.ptee.is_struct()`), the heap array part 32853, the written atom 33158. With
   `struct outer { const struct in k; int m; }` and `const struct in *q = &o->k`, `q->x` is held at the half and no leaf of `struct in` is `const`.
   `p/u1_const_first.c` (`q` declared before `o`, a heap function, `o` from an `owns(*r)` result): `permission`, "an iteration of this loop ends with `q->x` holding something
   other than what it began with". `p/u1_plain_first.c` (without `const`) verifies; so does `p/u1_const_last.c` (`q` declared after `o`: `o`'s place comes first). [R]
   A user error (rc 1), not exit 3, but false and misleading. Repair: for a heap place drop the row by field alone; the same at 32853 and 33158. For those two I have no failing
   program: `p/w15_written.c` and `_x.c` stop at the same heap-place row first, and the array form fails without `const` too (`p/u1_plain_first_arr.c`). [R]
3. **Should fix or pin (Part M, not this diff; m1 is the same). Lending a READ-ONLY block of an all-`const` type through a pointer is exit 3, also without a loop.**
   `struct allc { const int a; const int b; }; static const struct allc g = {1, 2}; const struct allc *p = &g; f(p);` with `f` under `owns(*p)` and no word on the
   values: the half is all that the row asks, so the call passes, and the block's group then lacks `v == 1`. `p/v2_group_nocast.c` (no cast; loop), `p/s17_group.c`,
   `p/s18_group_arr.c` (an element of a `const` array), `p/u2_group_noloop.c` (no loop: "Postcondition of f_h might not hold"). [R] With the values restated the program
   passes that point (`p/u6_group_restated.c`: only its wrong check fails). A frozen automatic object is fine (`p/s18b_local_allc.c` verifies). [R]
   The group's value rows must NOT be dropped: other functions rely on them. It needs a user row (`permission`) before the group's rows, or a pinned limit: the orchestrator's decision.
4. Note, not Part M. `p/w11_pp.c`: a failed `permission` row for `**pp` is followed by an unframed flag read (exit 3 beside the right errors). The same without `const` (`p/w11_plain.c`). [R]
5. Note. No test or self-test case of the diff that I saw pins issues 1 to 3; each repair needs its accepted case and a wrong twin. [I, from the names and the diff]

## The four questions
**(1) Anything left out that is not a value row? No.** [R] The diff removes text at four places, each a value row: the place's invariant (35237), the heap array part's
(35458), the back-edge `emit_assert` for a heap place's VALUE (36163; it mirrors the invariant that is dropped with it, so nothing is assumed unchecked), and the written
atom's snapshot (33158; `a.vs` is read only at 33676-33685 and 33726-33732, the snapshot and the value row). `acc`, liveness, token, flag, range, entry and back-edge
permission rows stand outside every new condition. No row gives a permission through a value row, so no framing is lost. No `inhale`, `assume`, `axiom` in the added lines.
`Place::is_const` is now set for parameter, global and heap places too; its only older reader (33266) asks `pl.cell` first.
**(2) `says_kept`: can the kept row be false and assumed? No:** it is a loop invariant, proved at entry and at the back edge; `r2_bool` shows Silicon refusing it. Correct programs
ended by it: only issue 1. Read [R]: the clause must be a top-level conjunct (a guard, `||`, `!` are not looked through), both sides the same member path at the atom's
own pointer (another pointer or object: not counted), no load on the way, and each `owns` atom needs its own clause (`two(&s, &t)` with one restated: the other is forgotten, `s5_calls.c` L31).
A contract type counts by its own clauses, not its target's (`w17_mix.c`: a silent type over a restating target forgets, L15; `s5_calls.c`: a restating type keeps).
`bool`, enum, function pointer, `char`, `unsigned long long` and pointer leaves restated: kept, no exit 3 (`u5_types.c`, `s3_ptr.c`).
**(3) Rows that must be left out and are not:** issue 2 only. Held, each with its wrong check failing: a call in the condition, the step, an inner loop, a type two levels down
(`r7_where.c`); `owns(g)`, `&g`, `main` (`r6_global.c`, `v1_global_vac.c`, `v3_globals.c`, `v5_h.c`); a getter, a by-value argument (`w17_mix.c`, `s5_calls.c`); aliases of a local's and a
parameter's member, with a written `reads(*q)` (`v4_aliases.c`, `r4_local_member_ptr.c`); `reads(*b)` beside `owns(*a)`: `b->id` stays known, `a->id` does not; a C heap block with `set` through a cast (`u11_heap.c`).
**(4) No program without a `const` leaf changes: by reading, yes.** [R] `unsaid` is filled only from `StructLeaf::is_const`; every drop asks it; `leaf_fields` is `site_fields`'s old text moved;
the `program_start` text needs a mutable global structure with a `const` leaf. The comparison with the base: not run by me.

## Not determined, not run
- A predicate loop beside a lent `const` member: my probe is refused where written (`w1_pred.c`: an atom beside an instance in one contract), so the fold case was not reached. A program that
  the reader accepts would settle it. By reading, `fold` records no write and a node is held at `write`, where no value row stands. [I]
- C++ references are refused (`w9_ref.cpp`), so `owns(p)` over `item &` is not reachable. A lemma: the implementer's `lemma.c`, read, not rerun by me.
- The self-test, `run_tests.py`, the implementer's 20 Silicon cases and the regeneration: NOT rerun by me. `owns_range(p->tag, n)` over a `const` array member in a loop: not run.
