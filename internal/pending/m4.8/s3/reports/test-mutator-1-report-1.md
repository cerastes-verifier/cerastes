# test-mutator-1 report 1

**Verdict:** Part 1 passes on S/frozen/s19q in both modes. Both strlen tests can be rewritten with their expect lines unchanged (drafted, not applied). Part 2 is drafted and not run on a joined build.

## Part 1: 11 new files in R/s19/tests/memory (untracked)
- negative/forall_reject_offset_dead.c (L36, 46, 58): the owner's two programs and strlen of a freed string
- negative/forall_reject_offset_positions.c (9 lines: each opened position)
- negative/forall_reject_offset_spellings.c (6: 1+a, q+1, g+1, v+1, &a[0], second base)
- negative/forall_reject_strlen_positions.c (9)
- negative/forall_reject_member_array_dead.c (L37, 54, 63: lp->arr, lp->in.arr, (*sp).arr)
- forall_offset_local.c, forall_offset_strlen_older.c, forall_member_named_local.c (no existing test had s.arr of a local in a new position), each with negative/<name>_wrong.c (error permission L32, precondition L54, check L37). The wrong twins were needed because a `rejected` twin does not satisfy invariant 2 for a positive.

Runs: 26 passed + the 6 twin tests passed (first run also reported the 3 missing error twins, which the twins fix); `--check-headers` 16773 of 16773 ok. No expect line was corrected after a harness run. Every rejected program VERIFIES on frozen/s19tip, so each refusal is new and only the new rule's.
Left out because an older rule already refuses them (they would pin nothing new): p - 1, p + n, a cast of a + 1, a row m[1], an enumerator offset (C++), a pure function's own ensures.
Limit: `rejected` pins category and line, not text, so the three messages (p + c, strlen, member array) are not told apart by any test.

## The two strlen tests (awaits your word)
S/tm1/rewrite/forall_strlen_argument_or.c and rewrite/negative/forall_strlen_argument_or_false.c, 12/12 pass on s19q (verified / precondition @ L30). Changes: requires spelled `c > 0 || forall(..)`; `#include <string.h>` on a blank line; `size_t len = strlen(s);` on the `int k = 0;` line; invariant uses `len`; `(void)len`; Pins text. No line moves, no expect line changes. Apply: copy the two files over R/s19/tests/memory/ (originals untouched; by edg-backend-Q's proof they are refused by the new code).

## Part 2 (under S/tm1/, not run on a joined build)
- tests/memory[/negative]/const_mem_loop_owns_range_guard_{member,array,loaded}[_unheld].c: question 2314 with S15's form. On s19tip the member and loaded false claims VERIFY (no S21 there), so those twins discriminate; the array pair needs S15 (unheld refused there, positive never run).
- join-pair/: copy of internal/pending/m4.8/s2/join-tests.
- first.lst.
- tests/memory[/negative]/join_*.c: 7 positives with 7 wrong twins (S19+S20 lends and kept struct array; S21 literal + heap + ten calls; S20 kept member + S21 owns_block site; M4.8 member order + quantifier under ||; S15 owns(*c) + lending call; quantifier at a call + kept array; do-while(0) quantifier + kept member). Positives compiled on s19tip only, where each fails at a feature s19 lacks (literal_beside_heap: exit 3, the S21 internal check); three were edited afterwards ([[maybe_unused]]). Wrong twins never run. All lines are pre-registrations.
- Moving: tests/ goes into W/tests/ as is (the 11 "dangling twin" header complaints exist only while they stand outside tests/).

Counsel calls: none. Tools added: S/tm1/rt_s19.py (rt.py over R/s19's harness), run1.sh, reline.py. Nothing of mine is left running.
