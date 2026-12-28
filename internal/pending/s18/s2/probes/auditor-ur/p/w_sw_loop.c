#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int sink(int x) { return x; }
#define PAIR(x) CERASTES_FOLD(cerastes_owns_block(x)); CERASTES_UNFOLD(cerastes_owns_block(x));
int w_sw_loop(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n));
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL)
  CERASTES_INVARIANT(0 <= i && i <= 3)
  while (i < 3) { switch (k) { case 1: switch (have && n->next != NULL && n->next->value > 0) { case 1: have = 0; break; default: break; } break; case 2: i = i + 1; continue; default: v = have && n->next != NULL && n->next->value > 0; } i = i + 1; }
  return v;
}
