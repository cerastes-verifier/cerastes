#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct top { struct leaf **h; int n; };
int main(void)
{
  struct leaf *l = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (l == NULL) { return 0; }
  struct top t = { &l, 0 };
  struct top u = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(t.h == &l && l != NULL && cerastes_owns_block(*t.h))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    u.h = NULL;
    i = i + 1;
  }
  free(l);
  return 0;
}
