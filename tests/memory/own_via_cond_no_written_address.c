// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 19, 'Where' (question 1738): in a function with no written fold or unfold of a node no step has a condition, so `&n->next->value` behind
// a read under a flag, stored or passed, keeps the node open as it did before item 19
// Written after Audit U; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void set_seven(int *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_owns(*x) && *x == 7)
{
  *x = 7;
}

int stored(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  int *q = &n->next->value;
  v = *q > v;
  return v;
}

int passed(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  set_seven(&n->next->value);
  return v;
}
