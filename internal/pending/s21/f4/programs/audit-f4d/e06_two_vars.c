// right: two structures, one filled
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};
int main(void)
{
  struct buf a = { NULL, 0 };
  struct buf b = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (b.data != NULL) {
      b.n = *b.data;
    }
    if (b.data == NULL) {
      b.data = (int *)malloc(sizeof(int));
      if (b.data != NULL) {
        *b.data = i;
      }
    }
    free(a.data);
    a.data = (int *)malloc(sizeof(int));
    a.n = i;
    i = i + 1;
  }
  free(a.data);
  a.data = NULL;
  free(b.data);
  b.data = NULL;
  return 0;
}
