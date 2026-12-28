#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int sink(int x) { return x; }
#define PAIR(x) CERASTES_FOLD(cerastes_owns_block(x)); CERASTES_UNFOLD(cerastes_owns_block(x));
int w_nested_switch(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  switch (k) { case 1: switch (have) { case 2: CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n)); break; default: break; } break; default: break; }
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
