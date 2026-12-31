// h01b_chain3_dangling.c
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
struct top { struct mid *m CERASTES_OWNING; int t; };
int f(void)
{
  struct top t = { NULL, 0 };
  t.m = (struct mid *)calloc(1, sizeof(struct mid));
  if (t.m == NULL) { return 0; }
  t.m->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (t.m->b != NULL) {
    t.m->b->x = (int *)malloc(sizeof(int));
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i < 3 || t.m == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (t.m != NULL) {
      if (t.m->b != NULL) {
        free(t.m->b->x);
        free(t.m->b);
      }
      free(t.m);
      if (i == 2) { t.m = NULL; }
    }
    i = i + 1;
  }
  return 0;
}
