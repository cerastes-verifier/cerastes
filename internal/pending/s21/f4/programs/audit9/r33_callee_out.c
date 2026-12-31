// r33_callee_out.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

void setup(struct buf *b)
    CERASTES_REQUIRES(cerastes_owns(b->data) && b->data == NULL)
    CERASTES_ENSURES(cerastes_owns(b->data) && (b->data == NULL || cerastes_owns_block(b->data)))
{
  b->data = (int *)malloc(sizeof(int));
  if (b->data != NULL) {
    *b->data = 3;
  }
}

int f(void)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s.data == NULL) {
      setup(&s);
    }
    s.n = i;
    i = i + 1;
  }
  int r = 0;
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  return r;
}
