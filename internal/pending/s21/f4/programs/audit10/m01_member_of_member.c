// m01_member_of_member
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

struct outer {
  struct buf in;
  int k;
};

int f(void)
{
  struct outer s = { { NULL, 0 }, 0 };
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
    if (s.in.data == NULL) {
      s.in = t;
      s.k = i;
      t.data = NULL;
    }
    i = i + 1;
  }
  int r = 0;
  if (s.in.data != NULL) {
    r = *s.in.data;
  }
  free(s.in.data);
  s.in.data = NULL;
  free(t.data);
  t.data = NULL;
  return r;
}
