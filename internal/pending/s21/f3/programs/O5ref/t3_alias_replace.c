// expect: verified
#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  struct leaf **pb = &a.b;
  int *q = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(pb == &a.b)
  CERASTES_INVARIANT(a.b == NULL || a.b->k == 0)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (*pb != NULL) { q = a.b->x; free(a.b); *pb = NULL; }
    *pb = (struct leaf *)calloc(1, sizeof(struct leaf));
    i = i + 1;
  }
  if (a.b != NULL) { free(a.b->x); free(a.b); a.b = NULL; }
  return 0;
}
int main(void) { return f(); }
