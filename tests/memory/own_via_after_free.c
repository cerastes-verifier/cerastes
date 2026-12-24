// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18: the second node is freed through a local and its link cleared (the control of the chain through a freed node)
// Pre-registered from record 0073 item 18 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int drop_second(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m != NULL && m->next == NULL) {
    free(m);
    n->next = NULL;
  }
  return 0;
}
