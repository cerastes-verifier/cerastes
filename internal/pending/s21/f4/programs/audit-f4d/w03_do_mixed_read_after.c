// wrong: d01 with a read after the loop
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
  int r = 0;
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
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  return r * 0;
}
