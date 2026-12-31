#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

struct box {
  struct buf in;
  int k;
};

int f(void)
{
  struct box o = { { NULL, 0 }, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  for (; i < 3; i = i + 1) {
    free(o.in.data);
    o.in.data = (int *)malloc(sizeof(int));
    o.k = i;
    CERASTES_CHECK(i < 3);
  }
  free(o.in.data);
  o.in.data = NULL;
  return 0;
}
