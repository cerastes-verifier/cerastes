# Audit F4d (record 0087 item 3), refs/tmp/s21-s2-f4d against base 6a648313a2

## Verdict: BLOCK. One cause, a one-line repair, nothing else found.
- **Right programs the base verifies and f4d refuses, outside 2310 (a): `do` loops that read the member and are left after the store.** Fails closed.
- **Wrong program that verifies: none.** **New exit 3: none.** No inhale, assume or axiom is added.
- `while`, `for`: the analyst's argument holds; every loss found is of the allowed class.

## Blocking
**B1. A `do` loop's last iteration gets past the store and never meets the row.** `lower.cpp:37349` (`if (is_do)`) puts `if (!cond) goto l_brk` before the back-edge rows
(`flags_kept_row`, 37523). So a loop left after the store meets no failing row, and the true flag carries earlier writes.
`ends_unfilled` (5771) does not look at `loop.form`. Smallest case, `p/d03_do_simple.c`; every iteration (the only one) gets past the store:

    int i = 0;                        // invariant i == 0, decreases 1 - i
    do {
      if (s.data != NULL) { s.n = *s.data; free(s.data); }   // f4d: uninitialized, L18
      s.data = (int *)malloc(sizeof(int));
      i = i + 1;
    } while (i < 1);

| program (all clean under gcc ASan+UBSan and clang MSan) | base | f4d |
|---|---|---|
| d01 the store runs only in the last of three turns (C23, C++20) | verified | uninitialized L19 |
| d02 `do { .. more = false; store } while (more);`, block used after the loop | verified | uninitialized L27 |
| d03 above (C23, C++20) | verified | uninitialized L18 |
| d05 such a `do` inside a `while` | verified | uninitialized L21 |
| d06 member filled before the loop (C23, C++20) | verified | uninitialized L21 |
| d07 the pin's structure copy in a `do` | verified | uninitialized L18 |

**Repair (by reading, not built):** in `ends_unfilled`, first condition: `loop.form != LoopForm::While || ...` returns false. In all these pairs the only changed Viper line is
`wef_.. := true/false`, so a `do` loop gets the base's Viper back. The analyst's p05 (right, `do`) then stays a false alarm. No test of the tree has a
`do` loop here: add d01 and d03 (verified), and p05 as a `_false_alarm` pin. Only `do` loops can move.

## Why nothing else in `while` and `for` (question 1)
The row stands after body, `continue` label and step, whatever the condition says next. `malloc`'s contract leaves the new block's flag unknown, so the row fails for a true
flag and for an unknown one: also where the member held an unwritten block at the entry (h01, h02, y03: refused by both). e01 is the allowed class. Read and probed:
- `harmless`, `harmless_call`: all operands are walked; jumps, `if`, inner loops, ghost statements, array copies and pointer stores are refused. A callee without a body, trusted, noreturn, calling
  anything, or with any atom or instance is refused; one that never returns cannot be written (measure required, `__builtin_unreachable`/`trap` refused).
- `by_name`, `overlaps`: unions, references, lambdas, member functions, statement expressions are rejected by the front end (both builds). Static local, member of a member,
  two members, two variables, by-value parameter: the right site each time.
- `stores_unfilled_block`: a source declared outside the list, a static one, or one written in between keeps today's value.

Fuzz (`gen.py`, 420 random loops, C23; native oracle ASan/UBSan/MSan with failing `malloc`, counting iterations past the store), those whose Viper differs:

| | base verified | f4d |
|---|---|---|
| `while`/`for`, right (173) | 12, all with **0** iterations past the store | 5 of the 12 refused: the allowed class |
| `do`, right (26) | 2 | both verified |
| wrong (132) | not run | all 132 refused, exit 1 |

## Question 2 (wrong programs, C23)
Both builds refuse, exit 1, mapped: w01 read after a `do`, w02 read in its next turn, w03, x02 invariant reads the block, x04 a second loop reads it, x06 double free. w04 (leak) and x05 (the condition
reads it) have the base's Viper; run on the base only, refused. By reading: `wef_` occurs only in the invariant and its row, under one guard; a false start weakens both alike.

## Should fix (question 4)
- **S1. The argument** (comment above `ends_unfilled`, and the record's): "a program that verifies never gets past the store" is true of `while` and `for` only. Say why: the row ends
  each of their iterations, a `do` loop leaves before it.
- **S2. Record, condition 2:** "between: nothing but harmless statements" must add **"and none writes any member of the source structure"**. `t.data = malloc(..); t.n = i; free(s.data); s = t;`
  (y01) keeps the false alarm; `t.n = i;` before the call (y04) verifies.
- **S3. Memory page.** The working tree has already dropped "a loop that copies a whole structure holding an owning member beside an integer member, reported as `uninitialized`". With f4d it is still true
  of right loops: the copy under an `if` (e11), an `if` after it (y05), y01, a member that holds an unwritten block at the entry (y03; x03, nested loops), and `do` after the repair. Keep it, narrowed:
  "... unless a `while` or `for` loop makes the copy in every iteration from a block it has just taken from `malloc`, with only plain assignments after it". If F4 is parked, restore the
  old sentence. The other sentence (`s = make();`, read after the loop) is right: e10, `uninitialized` on the base, same Viper on f4d.

## Reproduced
The 13 changed or new tests on f4d, both modes: 13/13 (`runs/audit-new`). The lane's binaries have the frozen ones' checksums.
Gained as claimed (base `uninitialized`, f4d verified): e04 static, e06 two variables, e08 a user's invariant, e09 a `check`, x08, x09, y04.

## Not run
The repair; C++20 except d01, d03, d06 (the Viper of the other d, e, w, x programs was compared there, not d07, y*, the fuzz); the 106-test list, regeneration and self-test (the analyst's claims, not reproduced);
lint, mutation; the join with F3; `vlibc_malloc`; predicate loops with `fold`; the wrong fuzz programs on the base (none verified on f4d, so no answer is owed).

Files: `p/`, `fz/`, `out/`, `results.txt`, `fz.txt`.
