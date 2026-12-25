#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
int f(struct node *h, int n)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  touch(h);
  int i = 0;
  CERASTES_INVARIANT(0 <= i)
  CERASTES_DECREASES(n - i)
  for (; i < n; i++) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j)
    CERASTES_DECREASES(n - j)
    for (; j < n; j++) {
      if (i + 1 == j) { return i; }
    }
    if (i == 7) { return 7; }
  }
  return 0;
}
