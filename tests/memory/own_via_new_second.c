// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18: a new node linked and read back through the link
// Pre-registered from record 0073 item 18 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int new_second_value(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next != NULL) {
    return 0;
  }
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = NULL;
  m->value = 5;
  n->next = m;
  int v = n->next->value;
  n->next->value = 0;
  return v;
}
