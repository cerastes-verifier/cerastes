// z12a_global_to_local.c
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

static struct buf g;

void f(void)
{
  struct buf s = { NULL, 0 };
  s = g;
  g.data = NULL;
  free(s.data);
  s.data = NULL;
}
