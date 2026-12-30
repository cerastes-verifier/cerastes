// r22_struct_callee_cells.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct in {
  int x;
  int y;
};
struct buf {
  struct in *data CERASTES_OWNING;
  struct in c;
  int n;
};

void init(CERASTES_MUST_INIT struct in *p)
    CERASTES_REQUIRES(cerastes_owns(p->x) && cerastes_owns(p->y))
    CERASTES_ENSURES(cerastes_owns(p->x) && cerastes_owns(p->y))
{
  p->x = 1;
  p->y = 2;
}

int f(void)
{
  struct buf s = { NULL, { 0, 0 }, 0 };
  struct in z = { 1, 2 };
  struct in z2 = { 0, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s.data == NULL) {
      s.data = (struct in *)malloc(sizeof(struct in));
      if (s.data != NULL) {
        init(s.data);
      }
    }
    z2 = z;
    i = i + 1;
  }
  int r = 0;
  if (s.data != NULL) {
    r = s.data->x;
  }
  free(s.data);
  s.data = NULL;
  return r;
}
