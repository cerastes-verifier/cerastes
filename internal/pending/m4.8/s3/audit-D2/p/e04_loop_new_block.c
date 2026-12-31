#include <cerastes.h>
#include <stdlib.h>
struct buffer { int data[4]; int len; };
int f(int n) CERASTES_REQUIRES(0 <= n && n <= 10) CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct buffer *b CERASTES_OWNING = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (b == NULL || cerastes_owns_block(b)))
  CERASTES_DECREASES(n - i)
  while (i < n) { free(b); b = (struct buffer *)calloc(1, sizeof(struct buffer)); i = i + 1; }
  int x = -1;
  if (b != NULL) { x = b->len; }
  free(b);
  return x < 0 ? -1 : 0;
}
