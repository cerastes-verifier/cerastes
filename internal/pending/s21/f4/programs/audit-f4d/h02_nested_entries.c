// right: the inner loop is entered with a null member in the first turn and with an unwritten block in the second
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int main(void)
{
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    struct buf s = { NULL, 0 };
    if (k == 1) {
      s.data = (int *)malloc(sizeof(int));
    }
    const bool had = s.data != NULL;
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
    k = k + 1;
  }
  return 0;
}
