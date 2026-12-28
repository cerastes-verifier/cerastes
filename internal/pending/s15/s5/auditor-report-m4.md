# Audit M4 (S15 session 5): the repair of Audit M3's hole; m3 `2816e5394a48` to m4 `22c7689392ff`

Soundness-auditor (Opus), 2026-12-28, 20:09Z to 20:16Z. [R] = read in code or output I produced; [I] = inferred.
Binary `frozen/m4/cerastes` (sha256 9797f4eb.., as in SHA256SUMS). Probes `audit-m4/p/`, outputs `audit-m4/out/`, runner `run1.sh` (at most 2 at a time).

## Verdict
**FAIL, one blocking hole: a clause over a `const` member of ENUMERATION type that loses bits in two casts is accepted, and a wrong program verifies** (`URGENT.md`). `ToBool` is closed. Everything else I tried is refused or right.

## Issues
1. **Blocking. `(unsigned char)(unsigned)a->number == (unsigned char)(unsigned)cerastes_old(a->number)`, `number` a `const enum color`.** `whole_conversion` (`encode.cpp` 15879, `check.cpp` 5791) judges one node at a time.
   `enum -> unsigned` holds the representation and passes; `unsigned -> unsigned char` has no enumeration as its source, so it passes on the promise of its `conversion` row, and that row is proved from the enumeration's range fact (0 to 1).
   - Verified, and the gcc 15.2 binary exits 4 at -O0 and -O2 with a C function that writes 257 over 1; the binary prints that the clause is true [R]: `w1_uchar_unsigned.c`, `w2_uchar_long.c` (through `long`), `w3_other_enum.c` (into `enum small : unsigned char` through `long`), each with `lib_w.c`.
   - Verified, not linked [R]: `w4_type.c` (contract type), `w5_guarded.c`, `w6_nested.c` (leaf of a `const` structure). `x3_twocast.cpp`: C++ accepts the clause.
   - **What weighs against it:** record 0018 item 12 (C) already assumes that code outside the unit keeps an enumeration in its value range; a mutable enumeration member behind such a call is believed in range (`r1_mut_range.c` verified) [R]. A C function that writes 257 breaks that assumption too. I still call it blocking, because the repair refuses the single cast for exactly this reason.
   - **The repair you chose closes it, by reading [I]:** each `Convert` value preserving from its operand's representation to its target's. It refuses w1 to w6 and keeps en1, x2, l4, l5. No clause then leans on a row. Its cost: l1, l2, l3, l6 (and M3's t3, t4, t6, i4) change from a `conversion` error to a refusal; `(unsigned)` of an `int` member is refused although it is one to one.
   - No `const_mem_*` test in the working tree mentions `conversion`, so none should flip on that outcome [R, grep].
   - It needs a refusal pin with two casts and a self-test case beside `const_mem_rej_contract_truth`; today's cases have `ToBool` only [R, diff].

## What held [R]
- **`bool` members:** `==`, `(int)`, `(bool)` verify and are right (b1 to b3); `!L == !old(L)` refused (b4); an enumeration over `bool` is refused at its declaration (b5).
- **Enumerations:** plain `==` verifies in C and C++ (en1, x2); one lossy cast refused (en2, en5, en6); `conversion` where the range does not fit (en8, en9). An overloaded `operator==`: refused (x1, x6).
- **Integers:** lossy casts are `conversion` (l1 `long` to `int`, l2, l3 into an enumeration, l6 to `unsigned long`); `char` and a widening cast are right (l4, l5).
- **Other shapes, all refused:** chains (c1, c2), `%`, `&`, `*` (c3 to c5), `_Generic` (c6, c7), `!(L != old)` (c8), `>=` (c9), a disjunct (c10, g11), comma (c11), `?:` around the read (c12), `<=>` (x5), `pure` applications (g13, g15; g14 at the function).
- **Pointers:** the truth form, `uintptr_t`, `void *`, a `char` view, the pointee's value: refused (q1 to q4, q7). Function pointer: `==` right (q5), truth form refused (q6).
- **Guards, refused:** one that reads a global (g1), a `pure` call (g2), a second condition (g3, g9), another constant (g4), the negation (g5), the other arm of `?:` (g6), a constant `sizeof` test (c14, c15), an `old` value (g10). `g8` (a guard that implies the atom's) is refused although right: a safe loss.
  Accepted and right: the same guard (g12), `(bool)n` against `n` (g7); both runs end in a `leak` error that is my probe's (no `free`), not the rule's.
- **Predicate instance** in a contract without a body: refused (y1). `double` and bit-field members: refused (z1, z2), so no `-0.0 == 0.0`.
- **The new skip `ensures_dropped`** (read only): `ensures_at` gets at most one entry per `ensures`, every `continue` before it reports or calls `drop_clause`, and `check.cpp`'s `const_restated_rule` still runs. No silent pass found.
- **No `inhale`, `assume` or `axiom`** in the added `src/` lines.

## Not determined, not run
- The repair itself (snapshot m5). `w4` to `w6` as binaries. An `owning` parameter with the two casts (same two functions [I]).
- The self-test, `run_tests.py` and the comparison with the base: not run. The lint's new `ro_result_split` is in the diff of `scripts/`, outside this briefing: not judged.
