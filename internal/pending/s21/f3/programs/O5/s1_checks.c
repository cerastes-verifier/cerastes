#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(int c)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i == 0 || a.b == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (c == 1) { CERASTES_CHECK(i == 77); }
    if (a.b != NULL) {
      if (c == 2) { CERASTES_CHECK(i == 77); }
      if (i > 0) { free(a.b->x); }
      free(a.b);
      a.b = NULL;
      if (c == 3) { CERASTES_CHECK(i == 77); }
    }
    if (c == 4) { CERASTES_CHECK(i == 77); }
    i = i + 1;
  }
  if (c == 5) { CERASTES_CHECK(i == 77); }
  return 0;
}
