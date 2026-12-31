// right: verified (control, I object, tag member)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct rec { const int tag[2]; long n; };
struct box { struct rec *arr; };
void f(struct box *b, int k)
    CERASTES_REQUIRES(k == 0 && cerastes_owns(*b) && cerastes_owns(*b->arr) && b->arr->tag[1] == 1)
{
  struct rec *c = &b->arr[k];
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    c->n = 1;
    i++;
  }
  CERASTES_CHECK(c->tag[1] == 1);
}
