#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int a[4];
};

void f(int c)
    CERASTES_REQUIRES(0 <= c && c <= 1)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return;
  }
  *x = 0;
  struct buf *s = NULL;
  if (c == 1) {
    s = (struct buf *)calloc(1, sizeof(struct buf));
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *x = i;
    if (s != NULL) {
      s->a[0] = i;
    }
    i += 1;
  }
  free(s);
  free(x);
}
