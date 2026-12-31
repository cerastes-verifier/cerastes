#include <cerastes.h>
#include <stdlib.h>
struct buffer { int data[4]; int len; };
struct buffer *get(void) CERASTES_ENSURES(r, cerastes_owns(*r))
{ static struct buffer s; return &s; }
void g(void)
{
  struct buffer *q = get();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { q->data[i] = 0; i = i + 1; }
}
