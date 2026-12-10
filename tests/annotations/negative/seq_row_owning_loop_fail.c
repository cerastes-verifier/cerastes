// expect: error out-of-bounds @ L23
// mode: c23, c++20
// twin: tests/annotations/seq_owning_loop_rows.c
// Pins: 0074 items 3 and 5: the row of `_at` in the invariant of an owning-list loop, at the invariant (index 3 of a sequence of length 3)
// Pre-registered from audit A (SF3, auditor-report-3, probe p/j2_ownlist_at.c), before any run: one error `out-of-bounds` at the marked line, in both modes; the row is the same one that the positive twin proves held
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct stack {
  CERASTES_OWNING struct node *head;
};
CERASTES_PURE cerastes_seq(int) tbl(void) CERASTES_ENSURES(r, r == cerastes_seq_of(int, 5, 6, 7))
{ return cerastes_seq_of(int, 5, 6, 7); }
CERASTES_PURE cerastes_seq(int) nonempty_only(cerastes_seq(int) s) CERASTES_REQUIRES(cerastes_seq_len(s) > 0) { return s; }
void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && cerastes_seq_at(tbl(), 3) == 0)  // <- here
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
}
