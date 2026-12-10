// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 3 and 5, 9: the row of `_at` in the invariant of a loop that holds a predicate instance (a predicate loop) is proved (twin: negative/seq_row_predicate_loop_fail.c)
// Pre-registered from audit A (SF3, auditor-report-3, probe p/j1_predloop_ok.c), before any run: verifies in both modes
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>
struct node {
  struct node *next;
  int value;
};
CERASTES_PURE cerastes_seq(int) tbl(void) CERASTES_ENSURES(r, r == cerastes_seq_of(int, 5, 6, 7))
{ return cerastes_seq_of(int, 5, 6, 7); }
CERASTES_PURE cerastes_seq(int) nonempty_only(cerastes_seq(int) s) CERASTES_REQUIRES(cerastes_seq_len(s) > 0) { return s; }
CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}
int tally(int *p, int k)
    CERASTES_REQUIRES(cerastes_owns_block(p) && 0 <= k)
    CERASTES_ENSURES(r, cerastes_owns_block(p) && r == *p)
{
  struct node *n = NULL;
  CERASTES_FOLD(nodes(NULL));
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= k && cerastes_seq_at(tbl(), 2) == 7)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (n == NULL) {
      i++;
    } else {
      i++;
    }
  }
  CERASTES_UNFOLD(nodes(n));
  return *p;
}
