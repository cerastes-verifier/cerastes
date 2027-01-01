# 0004 — A read behind a loop over owning members ends in status 3 beside the right `lifetime` error

- **Kind:** fail closed
- **Found:** 2026-12-31, by S10's evaluation, the corpus lane (the port of Safe C's `holes/fields/h05.c`), at cerastes `16b59a7724`
  (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0088 item 2 (an internal check that fails beside the user's error is a note and status 1: it covers `internal` rows only, this
  one is a user row); the family E8 of `internal/notes/m8.md` (1309, 1400)

## Summary
A pointer read out of an owning member before a loop is read after it. The loop's invariant does not say that the pointer is still the member, so
a `lifetime` error is due and is reported; beside it a second row fails for a reason that the driver does not expect
("insufficient.permission" for an `uninitialized` row), and the run ends with status 3, "cerastes bug".

## Reproducer
`internal/pending/s10/corpus/findings/F-corpus-03.c` (35 lines; smaller without the call: `findings/confirmed/r2_no_get.c`; a variant that is really wrong:
`findings/confirmed/r4_one_box.c`).
**Actual:** `error: lifetime` at line 33 and status 3, in both modes.  **Expected:** `lifetime` at line 33 alone, status 1.

## Confirmation
Reproduced in both modes and reduced by a fresh auditor: `internal/pending/s10/corpus/confirm.md`. The orchestrator's run gave status 3 in C23; its C++20 run passed the 6 GB limit (not measured). It also saw a possible false alarm beside it: with `p == t->a.p`
added to the invariant (`findings/confirmed/r1_invariant.c`) the tool reports `permission` at line 27, on a program that is right by its reading; not settled.

## Analysis
The emitted `assert (v_p != null) ==> v_p.d_int` reads a field that the method may not hold there; `src/driver/report.cpp` 319 to 334 accepts only
"assertion.false" for such a row. Why the permission row in the line before it is not the one that is reported was not determined.

## Suggested fix
To be written by the fix part (S10's plan, §4).

## Impact
To be written by the fix part (S10's plan, §4).
