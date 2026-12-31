// right: verified
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct item { const int id; int count; };
struct rec { const int tag[2]; long n; };
struct box { struct item *it; int k; };
struct rec *curr(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r) && r->tag[0] == 0 && r->tag[1] == 1)
{
  struct rec *p = (struct rec *)malloc(sizeof(struct rec));
  if (p == NULL) { exit(1); }
  *(int *)&p->tag[0] = 0;
  *(int *)&p->tag[1] = 1;
  p->n = 0;
  return p;
}
void f(void) 
{
  struct rec *c = curr();
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { c->n = 1; i++; }
  CERASTES_CHECK(c->tag[1] == 1);
  free(c);
}
