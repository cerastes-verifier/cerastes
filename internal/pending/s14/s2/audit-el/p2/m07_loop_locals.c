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
  while (i < n) {
    int a[2] = {i, 0};
    struct { int x; } s = {i};
    if (a[0] == 5) { return a[1]; }
    if (s.x == 6) { return s.x; }
    int *p = &i;
    if (*p == 7) { return *p; }
    i++;
  }
  return 0;
}
