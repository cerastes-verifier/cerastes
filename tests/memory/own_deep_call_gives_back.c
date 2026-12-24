// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17: `touch` takes the list of `n`, which the call's nested fold closes over the open `m`, and gives it back; `n->next` is loaded again to reach the node
// Pre-registered from record 0073 item 17 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void touch(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  (void)n;
}

int poke_second(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m == NULL) {
    return 0;
  }
  m->value = 1;
  touch(n);
  struct node *again = n->next;
  if (again == NULL) {
    return 0;
  }
  return again->value;
}
