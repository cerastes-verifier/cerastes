// right: a.b->x is null and unused; an invariant and the body name an element of an int* array
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  int z = 0;
  int *q[1] = { &z };
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i == 0 || a.b == NULL)
  CERASTES_INVARIANT(a.b == NULL || a.b->x == NULL)
  CERASTES_INVARIANT(q[0] == &z)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *q[0] = i;
    if (a.b != NULL) {
      free(a.b);
      a.b = NULL;
    }
    i = i + 1;
  }
  return 0;
}
