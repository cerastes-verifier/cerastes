// class or not: the store then a check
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
    free(s.data);
    s.data = NULL;
    s.data = (int *)malloc(sizeof(int));
    CERASTES_CHECK(s.data == NULL || i < 3);
    s.n = i;
    i = i + 1;
  }
  free(s.data);
  s.data = NULL;
  return 0;
}
