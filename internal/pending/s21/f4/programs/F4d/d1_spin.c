#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

void spin(void)
    CERASTES_ENSURES(false)
{
  CERASTES_INVARIANT(true)
  while (1) {
  }
}

int f(void)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(s.data);
    if (i == 0) {
      s.data = NULL;
    }
    s.data = (int *)malloc(sizeof(int));
    spin();
    i = i + 1;
  }
  free(s.data);
  s.data = NULL;
  return 0;
}
