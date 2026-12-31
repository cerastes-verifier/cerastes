#include <cerastes.h>
#include <stdlib.h>
struct buffer { int data[4]; int len; };
int f(void) CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct buffer *b = (struct buffer *)malloc(sizeof(struct buffer));
  if (b == NULL) { return -1; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { b->data[i] = 0; i = i + 1; }
  int x = b->data[0];
  free(b);
  return x == 0 ? 0 : -1;
}
