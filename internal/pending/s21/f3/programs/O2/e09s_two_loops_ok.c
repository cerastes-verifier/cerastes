// e09s_two_loops_ok.c
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(int c)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  a.b->x = (int *)malloc(sizeof(int));
  if (a.b->x != NULL) { *a.b->x = 1; }
  a.b->k = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL && c != 0) {
      free(a.b->x);
      free(a.b);
      a.b = NULL;
    }
    i = i + 1;
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 3)
  CERASTES_INVARIANT(j == 0 || a.b == NULL)
  CERASTES_DECREASES(3 - j)
  while (j < 3) {
    if (a.b != NULL) {
      free(a.b->x);
      free(a.b);
      a.b = NULL;
    }
    j = j + 1;
  }
  return 0;
}
