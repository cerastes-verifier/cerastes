// expect: rejected cerastes-unsupported_statement @ L32
// mode: c23, c++20
// twin: tests/memory/own_list_loop_outer_place_inner_copy.c
// Pins: 0073 item 13 (D6; the carried twin): the inner loop FREES the head through the outer loop's copy `h`: a loop that uses a local copy of a list's head beyond comparing it is refused at the loop, `unsupported_statement`, at the inner `while` (session 2's Audit L, auditor-report-7: "copy + free(n) ...: refused `unsupported_statement` at the loop"; re-read L-2, auditor-report-9 note 4: "`free(h)`/`h->value` in the inner loop refused at the loop"); the twin positive's inner loop only compares the copy
// Pre-registered from the carried item of the handoff (section 3) and record 0073 item 13, before any run, with the expectation taken from evidence (Audits L and the re-read L-2, both binaries, as above), not from a run: one rejection at the inner loop's line (UNSURE: whether the line is the `while` keyword's, as the audits' "at the loop" reads)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int f(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= k)
{
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    struct node *h = s->head;
    int j = 0;
    int seen = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2 && 0 <= seen && seen <= 1 && 0 <= i && i < k && 0 <= total && total <= i)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {  // <- here
      free(h);
      j++;
    }
    if (seen == 1) {
      total++;
    }
    i++;
  }
  return total;
}
