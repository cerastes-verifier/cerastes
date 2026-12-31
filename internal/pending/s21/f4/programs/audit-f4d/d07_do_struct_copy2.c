// right: do loop, struct copy form (t.n not written), the store runs only in the last turn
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
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(3 - i)
  do {
    if (i < 2) {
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
    struct buf t = { NULL, 0 };
    t.data = (int *)malloc(sizeof(int));

    free(s.data);
    s = t;
    t.data = NULL;
    i = i + 1;
  } while (i < 3);
  free(s.data);
  s.data = NULL;
  return 0;
}
