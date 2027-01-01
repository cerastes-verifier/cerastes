#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

struct buf mk(void)
{
  struct buf b;
  b.n = 0;
  b.data = (int *)malloc(sizeof(int));
  if (b.data != NULL) {
    *b.data = 0;
  }
  return b;
}

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct buf c = mk();
    i = i + c.n * 0 + 1;
  }
  return 0;
}
