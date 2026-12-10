// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 3 and 5: the row of `_at` in the invariant of an owning-list loop (a loop over `CERASTES_OWNING` links with an ordinary invariant) is proved (twin: negative/seq_row_owning_loop_fail.c)
// Pre-registered from audit A (SF3, auditor-report-3, probe p/j2_ownlist_ok.c), before any run: verifies in both modes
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
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && cerastes_seq_at(tbl(), 2) == 7)
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
}
