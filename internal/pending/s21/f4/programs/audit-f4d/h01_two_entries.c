// right: where the member is null at the entry no iteration gets past the store; where it holds a block without a value every one does
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(bool mode)
{
  struct buf s = { NULL, 0 };
  if (mode) {
    s.data = (int *)malloc(sizeof(int));
  }
  bool had = s.data != NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (!had) {
      if (s.data != NULL) {
        s.n = *s.data;
      } else {
        s.data = (int *)malloc(sizeof(int));
        if (s.data != NULL) {
          *s.data = i;
        }
      }
      i = i + 1;
      continue;
    }
    free(s.data);
    s.data = (int *)malloc(sizeof(int));
    i = i + 1;
  }
  free(s.data);
  s.data = NULL;
  return 0;
}

int main(void)
{
  f(false);
  f(true);
  return 0;
}
