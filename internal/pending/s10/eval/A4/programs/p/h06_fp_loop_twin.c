#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int *mk_fn(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));

static int *mk(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  int *p = (int *)malloc(sizeof(int));
  if (p != NULL) {
    *p = 0;
  }
  return p;
}

int run(mk_fn *f, int n)
    CERASTES_REQUIRES(f != NULL && 0 <= n && n <= 10)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    [[maybe_unused]] int *p = mk();
    i++;
  }
  return 0;
}

int main(void)
{
  return run(mk, 3);
}
