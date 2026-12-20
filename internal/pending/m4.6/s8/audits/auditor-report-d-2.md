# auditor-d2 report 1 (M4.6 session 8): re-read of the page fixes after Audit D, saved by the orchestrator

(From the auditor's hand-back; probes copied to build/m4.6/s8/audits/d2/: lit_back.c, cell_beside_lit.c, run with
frozen/a, C23, foreground.)

**Verdict: BLOCKING by the briefing's definition (one sentence says accepted where the code says otherwise; fails closed:
a `lifetime` error, never a wrong proof); if blocking means soundness only, PASS WITH SHOULD-FIX.**
- B4 (introduced by the fix for note 7): memory.adoc "A literal read back from memory or returned by a function can be
  passed and compared, but not read there": the caller is reported at the call (`lifetime`, lit_back.c:16, 22, 23;
  `p == q` gives `pointer-comparison`); pins tests/memory/lit_returned_unread.c, negative/lit_returned_read.c
  (`lifetime @ L18`); record item 10 (e) says only `lifetime`. The read-back-from-memory half not determined.
- Audit D's B1, B2, B3 and N1: fixed, no new overclaim. S4 (strcmp timing) true (question 617; driver 300 s; exit 3);
  S6 texts true (lower.cpp 23722-23735, 19301-19316, 18081-18086); note 6 true by the header (template over const T*).
Should fix: S-a annotations.adoc "subtracted from (`p - i`)" garbled (`p - i` is a refused argument at a call);
S-b question 657's limit is on no page and wider than record item 9's parenthesis (probe cell_beside_lit.c: a function
that reads a literal and lends an owns(*p) place of its own parameter to a callee that gives it back: internal check,
exit 3, no loop, int and const char * cells; lit_back.c:39 for a function that only calls a literal holder); S-c a
const array "may be subscripted" with no limit (C: constant-expression index K[1 + 1], T[N - 1] and *(K + 1) rejected;
pins const_array_reject_fold_*); S-d "one literal both lent and held" under "each rejected" is a verification error
(`permission` at return, lit_keeping_callee_holder.c; text lower.cpp:24311).
Notes: the owned atom's "same length" also needs the ensures atom; S6 partly taken (the string call's permission text
and "does not give back the share" texts); S3 partly taken (reads atom on a const array, stored/returned pointer to one,
no initializer; item 7's performance limit for a user function with two strings over the same arrays); Audit D's note 5
not taken (the upcase caller outside the tag); the slimmed examples show what the pages say (read).
Orchestrator's action: B4, S-a, S-b (page + record As built), S-c, S-d and note 1 fixed; no further round (doc wording,
fail closed, third round on the pages); the rest to the handoff.
