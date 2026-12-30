# Audit of F4's repair (record 0087 item 3), refs/tmp/s21-s1-f4b = d41b622516 against 6ae35522f3

## Verdict: BLOCK (the plan's stop: right programs that the base verifies are refused)
- **Wrong program that verifies: none found.** 18 wrong programs run on both builds, all refused (exit 1) by both.
- **Right programs that the base verifies and f4b refuses: 10**, in two shapes, all with a false `uninitialized`.
- **New exit 3: none** in any run.

The moved-in blocks and the stores inside expressions (B1, B2 of report 9) are repaired as far as I probed. What is left is another
cause: the site that is **null** when the iteration ends.

## Blocking
**B1. The loop puts no block into the site; it only frees it and sets it to null.** `src/vir/lower.cpp:5562-5574`
(`new_blocks_have_no_value`). `loop_may_fill` and `loop_gets_unfilled_block` ask by pointer **type**, not by site. An unfilled scratch
block in another structure therefore turns off the flag of `s`. If `s.data` is null at the entry (or may be: `malloc` can fail), the
flag starts false, and the loop's head no longer knows that a non-null `s.data` has a value. `p/a13_consume_once.c`, with `s` filled
before the loop:

    while (i < 3) {
      if (s.data != NULL) { s.n = *s.data; free(s.data); s.data = NULL; }   // f4b: uninitialized @ L23
      struct buf u = { NULL, 0 };
      u.data = (int *)malloc(sizeof(int)); u.n = i; free(u.data); u.data = NULL;
      i = i + 1;
    }

Also a01 (freed on one turn, read after the loop), a03, a07, a12, a15 (nested loops), a16 (`char`), a17 (a global owner).

**B2. The loop puts an unfilled block into the site and sets the site back to null before the iteration ends.** Same place.
`p/a09_temp_one_struct.c`: `free(s.data); s.data = malloc(..); s.n = i; free(s.data); s.data = NULL;`, then
`if (s.data != NULL) r = *s.data;` after the loop. Also a10 (with a `break`).

Cause, confirmed: over every pair of .vpr files that differ (C23 and C++20), the only changed lines are 56 `wef_.. := true` turned into
`:= false`. c2 verifies a01 and a09, so the flips are this change's; the first F4 refuses a01 too. Nine of the ten (not a17) ran
without a report under ASan+UBSan and under MSan (clang, C23).

Workaround: `s.data == NULL` in the invariant makes a03 and a09 verify on f4b. For a01 and a13 I found none
(`s.data == NULL || *s.data == 1` is a `permission` error on both builds).

**Repair.**
1. Ask per site: start false only where the loop can put a block into **this** site (a store other than null to its path or to a
   structure around it, or a callee or alias that can reach it; unknown means the base's value). For the eight programs of B1 this
   gives the base's .vpr back, because the `s` flags are their only difference. It also gains two: a08 and a14 (`t` gets unfilled
   blocks, `s` is only dropped) are refused by the base and by f4b, and verified when I set the flag of `s` to true by hand in f4b's
   .vpr and ran Silicon on it.
2. B2 needs a second condition: keep the base's value where each such store is followed, in the same statement list, by
   `<site> = NULL` with no other store to the site between. Not built, not run.

For the decision: a rule by syntax will always leave some right program refused (a null store under a condition that is always true,
for example). With the stop as worded, "one such program parks the item", no rule of this kind passes. Either park F4, or the owner
says which shapes may flip and they are pinned as false alarms.

## Should fix
- **S1. The analyst's report** says "What stays refused though the base verifies it: None found". Not true: the ten above.
- **S2. Tests.** None of the new tests has a site that the loop only drops, or sets back to null. Add a13, a01 and a09, with w13 and w01
  as must-fail twins.

## The rule's sentence (question 4)
The four conditions describe the code. The sentence leaves three things unsaid:
- "every block the loop can put into the site" is, in the code, every block **of the site's pointer type that the loop gets anywhere**.
  Where the loop puts none into the site the sentence is true of nothing, and the flag still starts false (B1).
- What is lost where the site is null at the end of each iteration (B2).
- Two things are not counted: an object's address (`&t`), and a callee's cell reached through a global (`owns(*gp)`). I found no program
  that needs either; the second only by reading.

**Record 0087 item 3, if repaired:** "A fill flag starts as in record 0056, except that it starts false where the loop can put a block
into this site, every block it can put there comes without a value, and the site may still hold one when an iteration ends. The
pointee is no structure and no array; a called function gives a block of the pointer type without a value; nothing in the loop
stores the pointee's type through a pointer value, in a statement or inside an expression; no callee gives a block with values, owns
a cell of the type through a parameter or takes the owner; no pointer to such a block comes from outside the loop. A flag only goes
from true to false, so no wrong program is accepted; what can be lost is the proof of a later read, and with it a right program."

**Memory page.** If parked: keep the committed sentence about copying a structure; it is still true. If repaired: "a loop that puts a
block without a value into an owning member beside an integer member can be reported as `uninitialized` at the end of an iteration, if
it also passes the structure to a function or copies one from outside the loop; and a loop that takes a structure from a function
(`s = make();`), when the block it gave is read after the loop". The first half rests on the analyst's list; I did not run it.

## Soundness, by reading
`wef_` and `wea_` are used only in the invariant (`flags_kept_entry`) and the back-edge row (`flags_kept_row`), under one guard. A false
start weakens both alike, and a read, a call and a return each assert the cell's own flag. The diff adds no inhale, assume or axiom.

## Runs (memrun, 2 at a time, --timeout=280)
V verified, U `uninitialized`, L `leak`, P `permission`. Programs `auditor-f4b/p`, logs `auditor-f4b/out`, .vpr comparison `auditor-f4b/vpr`.

| program | mode | base | f4b |
|---|---|---|---|
| a01, a09, a13 | C23 and C++20 | V | **U** |
| a03, a07, a10, a12, a15, a16, a17 | C23 | V | **U** |
| a08, a14 (right) | C23 | U | U, at another line |
| a02, a11 (right) | C23 | L | L and U |
| a03, a09 with `s.data == NULL` in the invariant | C23 | V | V |
| a01, a13 with a value in the invariant | C23 | P | P |
| w01 to w03, w05 to w09, w14, w17, w18, w20 to w22 (wrong) | C23 | U | U |
| w10, w15, w19 / w13 (wrong) | C23 | U and L / P | L / U and P |
| test struct_copy_int | C23 | U @ L34 | V |

The wrong ones cover: a read after the loop, in the next iteration, in a second loop, after a copy; a callee by pointer and by structure;
nested loops; `goto`, `break`, `continue`; a global owner given back; a block returned; leak; a second free.

**.vpr identical, so the base's outcome, not run:** a04, a05, a06, a18; e02 to e05; `char` blocks filled by `memset`, `strcpy`, `memcpy`;
m01 member of a member, m02 retargeted pointer, m03 comma, m04 and m14 callee result, m05 function pointer, m06 global moved in,
m08 `++`, m09 typedef and `const`, m13 two owners with one filled; the wrong w04, w11, w12, w16.
**Rejected by both:** pointer casts (`char *`, `void *`, integer, `unsigned *`, structure), `memset` and `memcpy` on `int` blocks or
structures, byte routines on `signed char` and `unsigned char`, `realloc`, C++ references, arrays of owners.

## Not run
C++20 verifier runs of the other findings and of the wrong programs (their .vpr differ there too, a12, a15, a16 and a17 not compared);
unions; predicates with `fold` and `unfold`; the 19 other new tests, the self-test, the regeneration and the 12 old programs (the
analyst's claims, not reproduced); lint and mutation.
