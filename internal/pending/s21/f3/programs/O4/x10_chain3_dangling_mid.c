// WRONG (use after free): three levels; the middle block r.p->b is freed (with its x) before the loop and left; the loop reads *r.p->b->x
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
struct top { struct mid *p CERASTES_OWNING; int t; };

int f(void)
{
  struct top r = { NULL, 0 };
  r.p = (struct mid *)calloc(1, sizeof(struct mid));
  if (r.p == NULL) { return 0; }
  r.p->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (r.p->b == NULL) { free(r.p); return 0; }
  r.p->b->x = (int *)calloc(1, sizeof(int));
  if (r.p->b->x == NULL) { free(r.p->b); free(r.p); return 0; }
  free(r.p->b->x);
  free(r.p->b);
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i == 0 || r.p == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (r.p != NULL) {
      s = *r.p->b->x;
      free(r.p);
      r.p = NULL;
    }
    i = i + 1;
  }
  return s;
}
