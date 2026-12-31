// r70_inner_struct.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct in {
  int *data CERASTES_OWNING;
  int n;
};
struct out {
  struct in in;
  int k;
};

int f(void)
{
  struct out o = { { NULL, 0 }, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct in t = { NULL, 1 };
    if (o.in.data == NULL) {
      t.data = (int *)malloc(sizeof(int));
      if (t.data != NULL) {
        *t.data = 5;
      }
      o.in = t;
      t.data = NULL;
    }
    i = i + 1;
  }
  int r = 0;
  if (o.in.data != NULL) {
    r = *o.in.data;
  }
  free(o.in.data);
  o.in.data = NULL;
  return r;
}
