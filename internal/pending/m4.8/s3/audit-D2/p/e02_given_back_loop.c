#include <cerastes.h>
#include <stdlib.h>
struct buffer { int data[4]; int len; };
struct buffer *id(struct buffer *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, r == p && cerastes_owns(*r))
{ return p; }
int g(struct buffer *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p))
{
  struct buffer *q = id(p);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { q->data[i] = 0; i = i + 1; }
  return 0;
}
