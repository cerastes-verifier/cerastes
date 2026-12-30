// m09_typedef_const
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};
typedef int word;
typedef word *wordp;

int f(void)
{
  struct buf s = { NULL, 0 };
  struct buf t = { NULL, 0 };
  t.data = (int *)malloc(sizeof(int));
  if (t.data != NULL) {
    *t.data = 9;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *x = (int *)malloc(sizeof(int));
    free(x);
    if (s.data == NULL) {
      int *k = (int *)realloc(t.data, sizeof(int));
      if (k != NULL) {
        t.data = NULL;
        s.data = k;
        s.n = i;
      }
    }
    i = i + 1;
  }
  int r = 0;
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  free(t.data);
  t.data = NULL;
  return r;
}
