// r37_move_read_in.c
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
    if (s.data != NULL) {
      s.n = *s.data;
    }
    if (i == 1) {
      free(s.data);
      s.data = t.data;
      t.data = NULL;
    }
    i = i + 1;
  }
  free(s.data);
  s.data = NULL;
  free(t.data);
  t.data = NULL;
  return 0;
}
