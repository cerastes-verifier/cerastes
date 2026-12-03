# Owner questions re-asked in full (drafts for handoff §8; the owner asked on 2026-12-02 that questions be written
# out with their options)

## 453 — the shape of `calloc`'s zero facts for the programs that work today (fail closed either way; Part H1, session 4)

**What it is about.** When a program calls `calloc`, cerastes gives the new block a fact that every value in it is
zero. Today it writes that fact as one line per value ("cell 0 is zero, cell 1 is zero, …"), and because each line
costs Silicon work, it caps it at 24 values: `calloc` of a structure holding more than 24 values (for example a
structure with a 100-element array member) is rejected today (question 354; `struct_array_heap_calloc_over_cap.c`).

**What M4.5e2 builds regardless of your answer.** Heap arrays (`calloc(n, sizeof(int))` with any `n`) and
structures above the cap get a single *quantified* zero line instead: "for every slot k from 0 to n, the value is
zero". So after M4.5e2, `calloc` can represent more than 24 values in every case you can write. Your answer
("if the alternative is that path, take it") was conditional on that, and the condition is already met by the
default.

**The actual choice** is only about the `calloc` calls that work today (one scalar, or a structure of at most 24
values):
1. **Keep their one-line-per-value form** (the planner's default). Their emitted Viper does not change; the lint
   pins two shapes (per-value and quantified).
2. **Use the quantified line for every `calloc`.** One shape everywhere (simpler code and lint), but the Viper of
   every existing `calloc` program changes: a flip of its own (its own commit, every affected test re-run, any
   changed outcome back to you). Quantified permissions are the harder case for Silicon's default algorithm (see
   454), so small structures may get slower.
3. **Decide by measurement (recommended):** spike S53 (c), which already runs before H1, also times both shapes on
   the existing `calloc` tests; take (2) if no test is more than 10% slower with it, otherwise (1). The result and
   the choice are reported to you; a flip under (2) is its own commit as above.

## 454 — one form of `free` for every heap program, or only where a type is allocated as an array (fail closed either way; Part H1, session 4)

**What it is about.** Today every heap block holds exactly one object, so `free(p)` checks and gives up exactly one
cell, written as plain (unquantified) permission rows. Once `malloc(n * sizeof(T))` exists, `free(p)` must check
and give up all `n` cells of the block, which needs *quantified* rows ("for every slot k below the block's
length …"), and a one-object block is just the case `n == 1`.

**The two forms.**
1. **Per type (the planner's default).** Only a type that the translation unit allocates as an array somewhere
   (a counted `malloc`/`calloc`, a `realloc`, an aligned allocation, or a counted `owns_block`) gets the quantified
   `free` rows and quantified loop places; every other heap program keeps its Viper byte for byte.
2. **Uniform.** Every heap program uses the quantified form for every type; the Viper of every existing heap
   program changes (a flip of its own: own commit, every affected test re-run, any changed outcome back to you).
   One shape: less code in the lowering and the lint.

**What the paper says** (Eilers, Schwerhoff, Müller, "Verification Algorithms for Automated Separation Logic
Verifiers", CAV 2024; read from the PDF you linked). It compares five verification algorithms implemented in
Viper. Silicon's default (symbolic execution over a partial heap, "SE-PS") "shows the best completeness and
performance" overall. Two findings bear on this choice: "the heavy use of heap-dependent functions framed by
quantified resources is problematic for partial heap algorithms" (Silicon's default was incomplete on 15 of 16
examples of that group), and for programs with "comparably few quantifiers, no quantified resources … SE-PS
performs the best in terms of both completeness and performance". Quantified permissions such as `forall k ::
acc(loc(b, k).v_int)` are exactly those "quantified resources". The paper also recommends running a *portfolio*
of algorithms (for example Silicon and Viper's other back end, Carbon) in parallel; that is a much larger change
(a second back end and its pins) and is not proposed here.

**What the paper does and does not settle.** Its negative finding is about heap-dependent *functions framed by*
quantified permissions, on an older Viper (23.07) and Z3 (4.8.7); cerastes pins Z3 4.16.0 and a newer Silicon, and
the `free` rows in question are not functions. So the paper suggests form (1) would be the faster, but it cannot
stand in for a measurement on cerastes' own Viper. Your answer asks for the most efficient encoding even at the cost
of rework.

**Options.**
1. Per type, as the default (expected to be the faster by the paper).
2. Uniform, accepting the flip.
3. **Decide by measurement (recommended):** spike S53 (a), before H1, times both forms on the existing heap tests
   and on new heap-array programs; the faster form is built (if that is (2), the flip is its own commit as above),
   and the numbers are reported to you. A portfolio of back ends is recorded as an M8/M9 entry for you to schedule,
   not built.

## 462 — pulling the sorting ports into M4.5e2 (no soundness content)

**What it is about.** You asked to pull sorting into M4.5e2 if it can be done by the end of the milestone. The
plan has one sort in M4.5e2 (an array insertion sort written for cerastes, Part D) and lists VeriFast's
`examples/quicksort.c` and `examples/mergesort_and_binarysearch.c` as candidates for M4.8's comparison with
VeriFast.

**What those VeriFast examples prove, and what they need** (read in `~/Documents/verifast` at `0fb63506`): both
prove that the result is sorted AND that it is a permutation of the input, using ghost lists (`list<int>`), multiset
counting (`count_eq`, `mplus`) and about twenty lemmas; `quicksort.c`'s `partition` returns its range split into
three parts of one array (`a[lo..result]`, `a[result]`, `a[result + 1..hi + 1]`). In cerastes terms that needs
ghost sequences and lemmas (M4.5f3) and two or more range atoms on one parameter (M4.8, your answer to question
466). Neither is in M4.5e2.

**What M4.5e2 can do by its end (a sketch, not yet tried):** sorts that prove *sortedness* (and, for quicksort, that every element stays
within the bounds it started in, which is what the recursion needs without a permutation proof), written for
cerastes with `cerastes_forall`, ranges based at an offset (`owns_range(a + lo, n)`, Part C) and, for merge sort,
a temporary array on the heap (Part H1).

**Options.**
1. **(Recommended)** M4.5e2's close adds a sortedness-only quicksort and merge sort written for cerastes (tests,
   each with a wrong twin), beside the insertion sort; the full VeriFast ports with the permutation proof stay in
   M4.8's comparison set, after M4.5f3.
2. As planned: the insertion sort only in M4.5e2; both ports in M4.8.
3. Pull the split of one range into several (question 466's M4.8 deferral) into M4.5e2 too, so `partition`'s
   contract reads like VeriFast's; about one more session, and the permutation proof still waits for M4.5f3.

## 460 — the fact a "walking pointer" needs in a loop, and whether existing loops change (fail closed either way; Part D, session 3)

**What it is about.** A common C loop walks a pointer instead of an index:

```c
void zero(int *a, int n)            // requires owns_range(a, n)
{
    int *q = a;
    // invariant: a <= q && q <= a + n
    while (q < a + n) { *q = 0; q++; }
}
```

To verify `*q = 0`, Silicon must find the permission for the cell `q` points to among the loop's permissions,
which are held as "every slot k of `a`'s block from `a` to `a + n`". Spike S51 (c) (this session, files
`tests/viper-smoke/memory/s51_c_*.vpr`) measured what that takes. Silicon needs two facts about `q`: (1) `q` is a
well-formed pointer, that is `q` *is* the slot `loc(block_of(q), offset_of(q))` of its block (in the model every
pointer value is such a slot or null, but Silicon does not know that about an arbitrary `Ref` unless told), and
(2) `q` is in `a`'s block within `[a, a + n)`. The user's invariant `a <= q && q <= a + n` together with the loop
condition gives (2). Nothing in the program gives (1).

**What gives fact (1).** Two places verified the loop in S51 (c), each in about 8 seconds:
- an **automatic loop invariant** `WF(q)` (the well-formedness fact) that cerastes adds for a pointer the loop
  assigns; or
- making a pointer ordering in an annotation (`a <= q`) also *mean* "both are well-formed slots" (record 0065
  item 7 would then say so).
Without either, `*q` is reported (`permission`) although the program is correct: a false alarm, never a wrong
"verified".

**Where cerastes stands today.** Heap programs already get an automatic `WF` invariant for every pointer a loop
assigns (record 0047 item 10); programs without heap blocks get none, because until now no loop could move a
pointer inside an array (there was no `q++` or `q = q + 1`). Existing loops that assign pointers (for example
`q = p` or `q = &x`) verify today without it.

**The choice.**
1. **(Recommended)** Add the automatic `WF(q)` invariant only for a pointer that the loop assigns with the new
   forms (`q++`, `q += i`, `q = q + 1`, `q = &q[1]`, ...). No existing program's Viper changes. Two kinds of loop
   then differ in what they carry (heap loops: every assigned pointer; other loops: only stepped ones), which the
   lint and the record have to state.
2. **Add it for every pointer every loop assigns, in every program.** One rule, simpler to state and audit, but
   the Viper of every existing program with such a loop changes (a flip of its own: own commit, every affected
   test re-run, any changed outcome back to you), and each such loop carries one more invariant (a small cost per
   loop). The planner had sent this to M4.8.
3. **Put the fact in the meaning of an ordering in annotations** (`a <= q` also says both are well-formed). No
   automatic invariant at all. A loop whose invariant places `q` by an equality with an arithmetic term (`q == a +
   i`) gets the fact anyway, from the model's axiom that a slot's block and offset name it (`loc_inv`, record 0028
   item 2); a loop that places `q` only by a difference (`q - a == i`) would need the difference's meaning to say
   it too. The cost: the meaning of an ordering in annotations grows, and every annotation ordering carries it.

Fail closed either way: each option only decides which correct loops verify without help from the user, and
none can make a wrong program verify (the `WF` fact is true of every pointer the encoder forms).
