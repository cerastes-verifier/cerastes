// wrong: frees the block twice on the last turn
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int main(void)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 2) {
      free(s.data);
    }
    free(s.data);
    s.data = (int *)malloc(sizeof(int));
    s.n = i;
    i = i + 1;
  }
  free(s.data);
  s.data = NULL;
  return 0;
}
