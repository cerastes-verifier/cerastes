// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18: `s->head->value` read before an ordinary loop, the mend of the listed limit for a chain from a holder inside a loop
// Registered in S13 from Audit U (U-3), before any run of this program; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int sum_head(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL && 0 <= k)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  int first = s->head->value;
  int v = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    v = first;
    i = i + 1;
  }
  return v;
}
