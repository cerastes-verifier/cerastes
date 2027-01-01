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

int run(mk_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  [[maybe_unused]] int *p = f();
  return 0;
}

int main(void)
{
  return run(mk);
}
