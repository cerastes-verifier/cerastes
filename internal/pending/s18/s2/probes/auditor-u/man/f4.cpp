#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
void ret(struct node *n, int a, int b, int *out)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(cerastes_owns(*out))
{
  if (n->next == NULL) {
    return;
  }
  return (void)(*out = a && n->next->value > 0), b ? (void)(*out = n->next->value) : (void)0;
}
