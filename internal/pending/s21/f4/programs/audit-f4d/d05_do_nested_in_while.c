// right: the inner do loop runs once; the outer loop reads what it wrote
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
    int j = 0;
    CERASTES_INVARIANT(j == 0)
    CERASTES_DECREASES(1 - j)
    do {
      if (s.data != NULL) {
        s.n = *s.data;
        free(s.data);
      }
      s.data = (int *)malloc(sizeof(int));
      j = j + 1;
    } while (j < 1);
    if (s.data != NULL) {
      *s.data = i;
    }
    i = i + 1;
  }
  free(s.data);
  s.data = NULL;
  return 0;
}
