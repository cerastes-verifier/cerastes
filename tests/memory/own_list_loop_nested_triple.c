// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 13 as widened (item 3; n9): three nested ordinary loops, the innermost loads `s->head` and so does the outermost (after the middle loop): each nested loop's snapshot is assigned inside its enclosing loop's body right before it
// Pre-registered from record 0073 item 13 as amended for item 3 and re-read L-2 (n9), before any run; verifies in both modes (UNSURE: the middle loop loads nothing itself, so its enclosing frame must carry the amount to the innermost: the amendment's added sentence reads that as `lifetime`; the first run decides, and this positive may become a twin), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_count_nested(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= k)
{
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2 && 0 <= i && i < k && 0 <= total && total <= i)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      int m = 0;
      CERASTES_INVARIANT(0 <= m && m <= 2 && 0 <= j && j < 2 && 0 <= i && i < k && 0 <= total && total <= i)
      CERASTES_DECREASES(2 - m)
      while (m < 2) {
        if (s->head == NULL) {
          m++;
        } else {
          m++;
        }
      }
      j++;
    }
    if (s->head == NULL) {
      total++;
    }
    i++;
  }
  return total;
}
