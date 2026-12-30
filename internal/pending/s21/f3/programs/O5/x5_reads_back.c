#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int gz;
void put(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_reads(*pp))
{
  *pp = &gz;
}

int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int off = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) {
      if (off) { free(a.b->x); a.b->x = NULL; }
      if (i > 1) { free(a.b); a.b = NULL; }
      else { put(&a.b->x); }
    }
    i = i + 1;
  }
  return 0;
}
