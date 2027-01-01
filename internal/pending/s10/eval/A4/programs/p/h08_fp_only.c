#include <cerastes.h>
#include <stddef.h>

typedef int *mk_fn(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));

int run(mk_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  [[maybe_unused]] int *p = f();
  return 0;
}
