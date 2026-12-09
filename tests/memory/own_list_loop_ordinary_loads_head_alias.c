// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 13 and S59 (l) `item13_alias_local`: the loop loads `s->head` and also uses the local copy `n = s->head` taken before it: `n` and the place's `eb` are one reference (the alias guards), `n` gets no place of its own
// Pre-registered from record 0073 item 13, before any run; verifies in both modes (UNSURE: the use of `n` in the loop)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_count_both(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= k)
{
  struct node *n = s->head;
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (s->head == NULL) {
      if (n == NULL) {
        total++;
      }
    }
    i++;
  }
  return total;
}
