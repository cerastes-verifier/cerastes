#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid a;
  a.m = 1;
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct mid t = a;
    a.b = NULL;
    t.m = i;
    a = t;
    t.b = NULL;
    i = i + 1;
  }
  free(a.b);
  a.b = NULL;
  return 0;
}
int main(void) { return f(); }
