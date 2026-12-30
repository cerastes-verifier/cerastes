// a user's invariant reads the block (do loop, left after the store)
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
  CERASTES_INVARIANT(s.data == NULL || *s.data >= 0)
  CERASTES_DECREASES(3 - i)
  do {
    if (i < 2) {
      if (s.data == NULL) {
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
