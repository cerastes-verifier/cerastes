// n07_for_step_through_pointer.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct buf s = { NULL, 0 };
  int i;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  for (i = 0; i < 3 && (s.data == NULL || (s.n = *s.data = i) >= 0); i = i + 1) {
    if (s.data == NULL) {
      s.data = (int *)malloc(sizeof(int));
    }
  }
  int r = 0;
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  return r;
}
