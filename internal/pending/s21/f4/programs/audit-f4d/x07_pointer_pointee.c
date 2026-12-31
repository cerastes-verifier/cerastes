// right: the block holds a pointer
#include <cerastes.h>
#include <stdlib.h>

struct box {
  int **data CERASTES_OWNING;
  int n;
};

int main(void)
{
  int v = 3;
  struct box s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *q = &v;
    free(s.data);
    s.data = (int **)malloc(sizeof(int *));
    q = &v;
    s.n = i;
    i = i + 1;
  }
  free(s.data);
  s.data = NULL;
  return 0;
}
