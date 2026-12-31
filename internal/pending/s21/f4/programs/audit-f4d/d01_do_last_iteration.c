// right: only the last iteration gets past the store, and a do loop leaves by its condition before the row of the back edge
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
    free(s.data);
    s.data = (int *)malloc(sizeof(int));
    i = i + 1;
  } while (i < 3);
  free(s.data);
  s.data = NULL;
  return 0;
}
