// a14_pin_and_dropped.c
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
  s.data = (int *)malloc(sizeof(int));
  if (s.data != NULL) {
    *s.data = 1;
  }
  struct buf t = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct buf u = { NULL, 0 };
    u.data = (int *)malloc(sizeof(int));
    u.n = i;
    free(t.data);
    t = u;
    u.data = NULL;
    if (i == 1) {
      free(s.data);
      s.data = NULL;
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
