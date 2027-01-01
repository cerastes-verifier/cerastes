# corpus, report 1 (final: steps 3 to 5 done; replaces the first hand-back's text)

Table: internal/pending/s10/corpus/table.md (totals at the top). No program with a run-time witness verified.

## Totals
- CH2O (296, both modes): refused 221, reported 49, reported otherwise 2, verified and right 16, VERIFIED AND WRONG 8.
- Safe C ports (59 = 57 wrong + 2 controls): reported 44, refused 9, not measured 3, TOOL FAILURE 1, controls verified 2.

## VERIFIED AND WRONG (all CH2O; translation time only, no run shows anything)
- F-corpus-01 (wrong message: gcc and clang reject the text): j083a (`int a[] = 1;`, c23), j066d (`_Atomic` function
  type), j004d (`void main`, both modes; gcc accepts it in C).
- F-corpus-02 (unsound by the letter, W3): j066a, j066c (qualified function type, c23), j089b, j089c (tentative
  definition of incomplete type, c23; j089c doubtful), j004c (`_main`, both modes).

## Verified: the program is right
- abort.c: abort() is defined (C23 7.24.4.1). j014a-d: no negative zero, two's complement (C23 6.2.6.2).
- j015a, j079d, j079e, j079i (c++20 only): overloads, legal C++; C23 mode refuses.
- j015d-link2, j039e-link2, j041b/c/d-link2, j084f-link1: right as one translation unit; the partner file is refused.
- j050a: the wrong branch is dead on LP64.

## Also found
- F-corpus-03 (fail closed): status 3, "insufficient.permission ... d_int", beside the right `lifetime` error: a call's
  borrowed pointer read after a loop, two boxes. Reduced; both modes.
- fields_f07, fields_g09: C23 verify passes 6 GB within 20 s; fields_h12: Silicon's 120 s. Not measured, no claim.
  Each is a loop over an owning structure with a borrowed pointer. Not retried with a higher MEM_ONE.
- The first report's hypothesis (an `owning` parameter freed by the callee, `&local` passed) did not hold: the free
  is `invalid-free` in the callee (ports frees_f5, f6, f9, j_h5).
- Own probes, both reported: CH2O chucky's shape with a contract on f (`unsequenced`); `==` on a freed pointer
  (`lifetime`).

## Deviations and limits
- Ports were revised after run 1 (a borrow helper's contract that failed by itself; `{0}` to `{}` for C++20; forms the
  tool does not take: calloc of a count, a constant malloc size, const arrays in initializers, nested struct
  initializers, volatile, function pointers without a contract). Run 1's copies: build/s10/corpus/ports.v1/. Each
  header says what was changed in shape, not every contract change.
- "reported" for 11 ports is a judgement that an error at another line is the same fault (tools/portnotes.json; each
  row says why).
- The refused ports were not rewritten further. CH2O's J.2 item numbers are read off the programs, not off the text
  of the standard (none on disk). CH2O refusals were counted by tag, not read.
- Mutation of verified cases, lint beyond attack.py's own, and --msan: not run.
- CH2O ran at S10_RUNS=8 before wave 1; every run after it at 1.

## Counsel
None.

## For the orchestrator
- Whether F-corpus-01 and -02 are findings at all: they are outside "undefined behaviour of an execution"; the
  reviewer should say. F-corpus-03 needs a look against internal/notes/m8.md's exit-3 entries (not matched by me).
