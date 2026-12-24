#include "base.h"
void k(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && (a != b || nodes(b)))
{
  (void)a;
  (void)b;
}
