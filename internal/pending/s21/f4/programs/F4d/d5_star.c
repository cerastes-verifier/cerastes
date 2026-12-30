// Right: `spin` never returns, so no iteration ends and `s.data` is null at every head that is reached.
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
  CERASTES_DECREASES(*)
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
    if (s.data != NULL) {
      s.n = *s.data;
      free(s.data);
    }
    s.data = (int *)malloc(sizeof(int));
    spin();
    i = i + 1;
  }
  free(s.data);
  s.data = NULL;
  return 0;
}
