// e03_ptr_to_struct.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct buf s = { NULL, 0 };
  struct buf t = { NULL, 0 };
  t.data = (int *)malloc(sizeof(int));
  if (t.data != NULL) {
    *t.data = 9;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *x = (int *)malloc(sizeof(int));
    free(x);
    struct buf *q = &t;
    if (s.data == NULL) {
      s.data = q->data;
      s.n = i;
      q->data = NULL;
    }
    i = i + 1;
  }
  int r = 0;
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  free(t.data);
  t.data = NULL;
  return r;
}
