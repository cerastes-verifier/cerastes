#include <cerastes.h>
#include <stdlib.h>

struct pair {
  int a;
  int b;
};

void f(int c)
    CERASTES_REQUIRES(0 <= c && c <= 1)
{
  struct pair *p = (struct pair *)calloc(1, sizeof(struct pair));
  if (p == NULL) {
    return;
  }
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    free(p);
    return;
  }
  *x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (p != NULL) {
      p->a = i;
    }
    *x = i;
    i += 1;
  }
  free(x);
  free(p);
}
