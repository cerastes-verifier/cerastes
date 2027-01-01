// A5 H14: a loop frees the middle of a chain a.b->x and leaves the pointer; the chain is used after the loop
#include <cerastes.h>
#include <stdlib.h>

struct leaf {
  int *x CERASTES_OWNING;
  int k;
};

struct mid {
  struct leaf *b CERASTES_OWNING;
  int m;
};

int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) {
    return 0;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) {
      free(a.b);
    }
    i = i + 1;
  }
  if (a.b != NULL) {
    free(a.b->x);
    free(a.b);
  }
  return 0;
}

int main(void)
{
  return f();
}
