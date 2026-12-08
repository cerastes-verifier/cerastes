// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 8 and 10 and Audit B's loop note (Audit C SF2): a `for` loop with a step (`k++`) and a `continue` whose branch frees the node and advances `n`: the `continue` jumps to the step and the back edge, where the new `n` is folded on demand; a second list loop disposes what the first leaves when `k` reaches its bound
// Pre-registered: record 0071 items 8 and 10, before any run; verifies in both modes (UNSURE: the implied measure of a `for` loop whose condition has a second conjunct and a step; the Audit C probe t1.c T4 is this shape without the `free`, and reported the leak)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void cont_for(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && k == 0)
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(0 <= k && k <= 1000)
  for (; n != NULL && k < 1000; k++) {
    struct node *next = n->next;
    if (n->value == 0) {
      free(n);
      n = next;
      continue;
    }
    free(n);
    n = next;
  }
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
