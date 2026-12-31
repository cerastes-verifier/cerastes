#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct hold { struct leaf *p; };
struct top { struct hold *h; int n; };
int main(void)
{
  struct leaf *l = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (l == NULL) { return 0; }
  l->k = 7;
  struct hold s = { l };
  struct top t = { &s, 0 };
  struct top u = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(t.h == &s && s.p == l && cerastes_owns_block(t.h->p))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    u.h = NULL;
    i = i + 1;
  }
  CERASTES_CHECK(l->k == 7);
  free(l);
  return 0;
}
