// w19
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

struct buf make(void)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(s.data);
    s.data = (int *)malloc(sizeof(int));
    s.n = i;
    i = i + 1;
  }
  return s;
}

int main(void)
{
  struct buf b = make();
  int r = 0;
  if (b.data != NULL) {
    r = *b.data;
  }
  free(b.data);
  b.data = NULL;
  return r - r;
}
