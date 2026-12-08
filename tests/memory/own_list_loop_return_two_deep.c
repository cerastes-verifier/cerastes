// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 8 and 12 and Audit B's loop note (Audit C SF2): a `return` out of TWO nested loops (an outer integer loop that holds the inner list loop, so it is a predicate loop; the `return` sits in the inner one): every block of the intermediate frame is gone by then (`q` freed before the inner loop), so the `return` meets the function's end rows with nothing open and the inner list is the null instance
// Pre-registered: record 0071 item 8 ('a `return` leaves its loops and meets the function's end rows') and item 12, before any run; verifies in both modes (the Audit C probe ret2.c `ret_inner_ok`)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void ret_two_deep(int k)
    CERASTES_REQUIRES(k >= 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    int *q = (int *)malloc(sizeof(int));
    if (q == NULL) {
      abort();
    }
    *q = 1;
    free(q);
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = 0;
    CERASTES_INVARIANT(m == NULL || cerastes_owns_block(m))
    while (m != NULL) {
      struct node *next = m->next;
      free(m);
      m = next;
      if (m == NULL) {
        return;
      }
    }
    i++;
  }
}
