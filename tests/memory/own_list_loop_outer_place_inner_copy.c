// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 13 (D6; carried from session 2, the re-read L-2's probe m7_inner_uses_copy.c): the OUTER loop loads `s->head` of a `requires` block site into a local copy `h` and keeps its liveness-only place; the INNER loop only COMPARES the copy (`h == NULL`), it loads nothing and frees nothing: the place stays the outer loop's and the program verifies, soundly
// Pre-registered from the carried item of the handoff (section 3) and record 0073 item 13, before any run; verifies in both modes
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
    while (j < 2) {
      if (h == NULL) {
        seen = 1;
      }
      j++;
    }
    if (seen == 1) {
      total++;
    }
    i++;
  }
  return total;
}
