#include <cerastes.h>
#include <stdlib.h>
struct buffer { int data[4]; int len; };
CERASTES_PURE bool z(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 0; }
int f(void) CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct buffer *b = (struct buffer *)malloc(sizeof(struct buffer));
  if (b == NULL) { return -1; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(z, b->data, i))
  CERASTES_DECREASES(4 - i)
  while (i < 4) { b->data[i] = 0; i = i + 1; }
  int x = b->data[0];
  free(b);
  return x;
}
