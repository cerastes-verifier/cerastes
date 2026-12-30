// wrong: a second loop reads the block the first left unwritten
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
    struct buf t = { NULL, 0 };
    t.data = (int *)malloc(sizeof(int));
    free(s.data);
    s = t;
    t.data = NULL;
    i = i + 1;
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 2)
  CERASTES_DECREASES(2 - j)
  while (j < 2) {
    if (s.data != NULL) {
      s.n = *s.data;
    }
    j = j + 1;
  }
  free(s.data);
  s.data = NULL;
  return 0;
}
