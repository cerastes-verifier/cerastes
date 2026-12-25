#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
int f(struct node *h, int k)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  int a[3] = {1, 2, 3};
  touch(h);
  if (k >= 0 && k < 3) { int b = a[k]; return b; }
  int i = 0;
  CERASTES_DECREASES(3 - i)
  for (; i < 3; i++) { }
  return a[0];
}
